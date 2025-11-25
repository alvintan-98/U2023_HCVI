/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "hcviDriver.h" // assure can build standalone
#include "hcviProperties.h"
#include "hcviCommonSupport.h"
#include "target_name.h" // for BUILD_ID
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"

using namespace LTXC;
using namespace LTXC::PHX_HCVI;

namespace {
  // pointers to singleton managers
  UTL_PROPERTY_MANAGER *prMgr(nullptr);
  UTL_DELAY_MANAGER *delayMgr(nullptr);

  // ********** Idriver Property helpers **********
  // A safe way to use local cache is to declare derived class with private inheritance.
  // The connotation of private inheritance is to disable calling the base member functions
  // rather than SetCache and GetCache. A local cache doesn't connect to PropertyManager. Trying to access
  // PropertyManager will cause segment fault.
  VI_PR HCVI_PR_LOCAL(static_cast<VI_PR>(-1));

  // HCVI is a plugin idriver. It is loaded by our instrument ConfigDriver
  // This eliminates the "extern C get_<>_driver_instance() method.
  class HCVIFactory : public UTL_DRIVER_MANAGER::PluginFactory<HCVI_DRIVER> {
  public:
    HCVIFactory() : UTL_DRIVER_MANAGER::PluginFactory<HCVI_DRIVER>(UTL_DRIVER_NAME_HCVI) {
      prMgr = getPropertyManager();
      delayMgr = UTL_DELAY_MANAGER::GetDelayManager();
    }
    ~HCVIFactory() {}
  };
  HCVIFactory myFac;  // Our load-time instantiator. Replaces the extern C get_driver interface.

  constexpr unsigned HCVI_SAMPLE_PERIOD_MIN_HW(0); // TODO
  constexpr unsigned HCVI_MEASURE_SAMPLES_MIN(1);
  constexpr unsigned HCVI_MEASURE_SAMPLES_MAX(262144);
  constexpr unsigned HCVI_MEASURE_SAMPLES_DEF(HCVI_MEASURE_SAMPLES_MIN);
  constexpr unsigned HCVI_MEASURE_SAMPLES_AVERAGE_COUNT_MIN(1); // TODO: need review
  constexpr unsigned HCVI_MEASURE_SAMPLES_AVERAGE_COUNT_MAX(4096); // TODO: need review
  constexpr unsigned HCVI_MEASURE_SAMPLES_AVERAGE_COUNT_DEF(1); // TODO: need review
  constexpr double VIC_RTC_TICK(500.0e-9);
  constexpr double DIG_STEP_LSB(10e-9);
  constexpr double HCVI_MEASURE_DELAY_MIN(VIC_RTC_TICK);
  constexpr double HCVI_MEASURE_DELAY_MAX(VIC_RTC_TICK+(SEG1::HCVI::DIG_STEP_DLY * DIG_STEP_LSB));
  constexpr double HCVI_MEASURE_DELAY_DEF(VIC_RTC_TICK);
  constexpr double HCVI_MEASURE_TRIGGER_DELAY_MIN(0.0); // TODO: need review
  constexpr double HCVI_MEASURE_TRIGGER_DELAY_MAX(120.0); // TODO: need review
  constexpr double HCVI_MEASURE_TRIGGER_DELAY_DEF(0.0); // TODO: need review
  constexpr double HCVI_CURRENT_MIN(-30.0);
  constexpr double HCVI_CURRENT_MAX(30.0);
  constexpr double HCVI_CURRENT_DEF(5.0e-3);
  constexpr double HCVI_CURRENT_CONTINUOUS_MIN(-2.5);
  constexpr double HCVI_CURRENT_CONTINUOUS_MAX( 2.5);
  constexpr double HCVI_VOLTAGE_MIN(-60.0);
  constexpr double HCVI_VOLTAGE_MAX(60.0);
  constexpr double HCVI_VOLTAGE_DEF(2.5);
  constexpr double HCVI_CI_MIN_DEF(-HCVI_CURRENT_DEF);
  constexpr double HCVI_CI_MAX_DEF(HCVI_CURRENT_DEF);
  constexpr double HCVI_CV_MIN_DEF(-25.0); // TODO
  constexpr double HCVI_CV_MAX_DEF(25.0); // TODO
  constexpr double HCVI_WF_SRATE_MIN(1.0 / (AWG_TRG_TIMER_VAL_MIN + AWG_TRG_TIMER_VAL_LSB * SEG1::HCVI::AWG_TRG_TIMER_VAL));
  constexpr double HCVI_WF_SRATE_MAX(1.0 / AWG_TRG_TIMER_VAL_MIN);
  constexpr double HCVI_WF_SRATE_DEF(HCVI_WF_SRATE_MAX);
  constexpr double HCVI_TIMEOUT_MIN(0.0);
  constexpr double HCVI_TIMEOUT_MAX(120.0);
  constexpr double HCVI_TIMEOUT_DEF(1.0); 
  constexpr double HCVI_FV_DEF(0.0);
  constexpr double HCVI_FI_DEF(0.0);
  constexpr double HCVI_FVRANGE_DEF(HCVI_VOLTAGE_DEF);
  constexpr double HCVI_IRANGE_DEF(HCVI_CURRENT_DEF);
  constexpr double HCVI_MVRANGE_MIN(HCVI_VOLTAGE_MIN); // TODO: Check minimum voltage range value for the instrument
  constexpr double HCVI_MVRANGE_MAX(HCVI_VOLTAGE_MAX); // TODO: Check maximum voltage range value for the instrument
  constexpr double HCVI_MVRANGE_DEF(HCVI_VOLTAGE_MAX);
  constexpr double HCVI_MEASURE_SAMPLE_MIN(0.0);
  constexpr unsigned HCVI_WF_LOOP_MIN(0.0);
  constexpr unsigned HCVI_WF_LOOP_MAX(1+(SEG1::HCVI::AWG_NUM_LOOPS_LOOPS>>1));
  constexpr unsigned HCVI_WF_LOOP_DEF(0.0);
  constexpr unsigned HCVI_WF_SAMPLE_POINTS_MIN(2);     // Ramp need at least 2 points
  constexpr unsigned HCVI_WF_SAMPLE_POINTS_MAX(1+(SEG1::HCVI::AWG_NUM_POINTS_POINTS>>1)); // 64K, not all bitfield values is usable
  constexpr unsigned HCVI_WF_SAMPLE_POINTS_DEF(HCVI_WF_SAMPLE_POINTS_MIN);
  constexpr double HCVI_BANDWIDTH_MIN(5e3);    // BANDWIDTHV_MIN is same as BANDWIDTHI_MIN
  constexpr double HCVI_BANDWIDTHV_MAX(160e3); // TODO: need review
  constexpr double HCVI_BANDWIDTHI_MAX(640e3);
  constexpr double HCVI_BANDWIDTH_DEF(HCVI_BANDWIDTH_MIN);
  constexpr double HCVI_MAX_CONFIG_I_DEF(30.0);
  constexpr double HCVI_MIN_CONFIG_I_DEF(-30.0);
  constexpr double HCVI_MAX_CONFIG_V_DEF(60.0);
  constexpr double HCVI_MIN_CONFIG_V_DEF(-60.0);
  constexpr double HCVI_RAILSV_BAL_MIN(-25.0);
  constexpr double HCVI_RAILSV_BAL_MAX( 25.0);
  constexpr double HCVI_RAILSV_POS_MIN(-1.0);
  constexpr double HCVI_RAILSV_POS_MAX( 60.0);
  constexpr double HCVI_RAILSV_NEG_MIN(-60.0);
  constexpr double HCVI_RAILSV_NEG_MAX( 1.0);
  constexpr double HCVI_RAILSV_HIGHCURRENT_MIN(-5.0);
  constexpr double HCVI_RAILSV_HIGHCURRENT_MAX( 5.0);
  const VI_TRIGGER_TYPE HCVI_TRIGGER_TYPE_DEF(static_cast<VI_TRIGGER_TYPE>((int)UTL_VOID_VALUE));
  constexpr char HCVI_TRIGGER_SYNCREF_DEF[] = "";
  constexpr int HCVI_TRIGGER_SYNCREF_LINE_DEF(-1);
  const     double HCVI_MEASURE_VALUE_DEF((double)UTL_VOID_VALUE);
  unsigned constexpr HCVI_RSC_FLUSH_TIME_US(50000);//Relay Switch Count flush to NVRAM duration. CPinFS mention worst case is 41ms but we want to guard band it 
}

int HCVI_DRIVER::hwType(0);

// constructor creates single object
HCVI_DRIVER::HCVI_DRIVER() :
  UTL_DRIVER(UTL_DRIVER_NAME_HCVI, "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // register all supported hardware types
  hwType = RegisterHardwareType(UTL_HWTYPE_HCVI);
}

HCVI_DRIVER::~HCVI_DRIVER()
{
  for (auto property : needResetLocalProperties) {
    delete property;
  }
}

void HCVI_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crateBoardInfo, bool &okayToUnload)
{
  okayToUnload = true;
  // Determine tester type
  // This must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || testerType.compare("PHX"))
    return; // non PHX or no tester type found or unsupported tester type

  // BoardIDs is defined in the driver base class.
  UTL_DRIVER::SetBoardIDs(crateBoardInfo, okayToUnload, BoardIDs, UTL_BOARD_NAME_HCVI);
  UTL_DRIVER::SetBoardIDs(crateBoardInfo, okayToUnload, BoardIDs, UTL_BOARD_NAME_HCVI_EMUL);
}

void HCVI_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // Determine tester type
  // This must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || testerType.compare("PHX"))
    return; // non PHX or no tester type found or unsupported tester type

  if (UTL_DRIVER_MODE_RUNTIME == mode) {
    // register the resource descriptor
    std::vector<std::string> suffixes { "A", "B", "AB" };

    UTL_RESOURCE_DESCRIPTOR *rsrcs(new UTL_RESOURCE_DESCRIPTOR(UTL_HWTYPE_HCVI, NUM_CHANNELS_PER_BOARD_HCVI, suffixes.size(), 1, EVc_AnalogPin, PINTYPE_VI_PIN));
    rsrcs->AddHardwareType(hwType, UTL_RESOURCE_BOARD_INFO(UTL_BOARD_NAME_HCVI, "979-2046", "", 0, 255, hwType));
    rsrcs->AddHardwareType(hwType, UTL_RESOURCE_BOARD_INFO(UTL_BOARD_NAME_HCVI_EMUL, "979-2046", "", 0, 255, hwType));
    rsrcs->SetPrefix("VI");
    rsrcs->SetSuffixes(suffixes);
    RegisterResource(rsrcs);
  }

  Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
  int const numRsrcPerBucket(translator.getMaxPhysicalSlotsPerCage() * NUM_RESOURCES_PER_BOARD_HCVI);    
  int const numRsrcPerChannel(NUM_RESOURCES_PER_CHANNEL_HCVI);

  UTL_PROPERTY_DESCRIPTION HCVI_PROPERTY_THREAD_SAFE(UTL_PROPERTY_NORMAL);
  UTL_PROPERTY_DESCRIPTION NO_SUPPORT = UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS);

  // channel/local cache (non-ganged value)
  HCVI_PR_MEASURE_VRANGE_SE_LOCAL *prMeasureVrangeSeLocal(new HCVI_PR_MEASURE_VRANGE_SE_LOCAL(HCVI_PR_LOCAL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), numRsrcPerBucket, numRsrcPerChannel, HCVI_MVRANGE_MIN, HCVI_MVRANGE_MAX, UTL_VOID_VALUE));
  needResetLocalProperties.push_back(prMeasureVrangeSeLocal);
  UTL_PROPERTY_ENUM_MUX_PM1D<VI_GATE_STATE> *prevGateOffState(new UTL_PROPERTY_ENUM_MUX_PM1D(HCVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_GATE_OFF_LOZ, numRsrcPerChannel, {VI_GATE_OFF_LOZ, VI_GATE_OFF_HIZ}));
  needResetLocalProperties.push_back(prevGateOffState);
  HCVI_PR_FLOAT_MUX_PM1D *prRailsVBal(new HCVI_PR_FLOAT_MUX_PM1D(HCVI_PR_LOCAL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, numRsrcPerChannel, HCVI_RAILSV_BAL_MIN, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MAX));
  needResetLocalProperties.push_back(prRailsVBal);
  HCVI_PR_FLOAT_MUX_PM1D *prRailsVPos(new HCVI_PR_FLOAT_MUX_PM1D(HCVI_PR_LOCAL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, numRsrcPerChannel, HCVI_RAILSV_POS_MIN, HCVI_RAILSV_POS_MAX, HCVI_RAILSV_POS_MAX));
  needResetLocalProperties.push_back(prRailsVPos);
  HCVI_PR_FLOAT_MUX_PM1D *prRailsVNeg(new HCVI_PR_FLOAT_MUX_PM1D(HCVI_PR_LOCAL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, numRsrcPerChannel, HCVI_RAILSV_NEG_MIN, HCVI_RAILSV_NEG_MAX, HCVI_RAILSV_NEG_MAX));
  needResetLocalProperties.push_back(prRailsVNeg);
  HCVI_PR_FLOAT_MUX_PM1D *prRailsVHighCurrent(new HCVI_PR_FLOAT_MUX_PM1D(HCVI_PR_LOCAL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, numRsrcPerChannel, HCVI_RAILSV_HIGHCURRENT_MIN, HCVI_RAILSV_HIGHCURRENT_MAX, HCVI_RAILSV_NEG_MAX));
  needResetLocalProperties.push_back(prRailsVHighCurrent);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampVMax(new UTL_PROPERTY_FLOAT_MUX_PM1D(HCVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_VOLTAGE_MAX, numRsrcPerChannel));
  needResetLocalProperties.push_back(prPerChannelClampVMax);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampVMin(new UTL_PROPERTY_FLOAT_MUX_PM1D(HCVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_VOLTAGE_MIN, numRsrcPerChannel));
  needResetLocalProperties.push_back(prPerChannelClampVMin);
  // TODO: need review, do we still need per channel non-ganged values?
  UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelForceV(new UTL_PROPERTY_FLOAT_MUX_PM1D(HCVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_FV_DEF, numRsrcPerChannel));
  needResetLocalProperties.push_back(prPerChannelForceV);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampIMax(new UTL_PROPERTY_FLOAT_MUX_PM1D(HCVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_CURRENT_MAX, numRsrcPerChannel));
  needResetLocalProperties.push_back(prPerChannelClampIMax);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelClampIMin(new UTL_PROPERTY_FLOAT_MUX_PM1D(HCVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_CURRENT_MIN, numRsrcPerChannel));
  needResetLocalProperties.push_back(prPerChannelClampIMin);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prPerChannelIRange(new UTL_PROPERTY_FLOAT_MUX_PM1D(HCVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_IRANGE_DEF, numRsrcPerChannel));
  needResetLocalProperties.push_back(prPerChannelIRange);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prLastMeasureVValue(new UTL_PROPERTY_FLOAT_MUX_PM1D(HCVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_MEASURE_VALUE_DEF, numRsrcPerChannel));
  needResetLocalProperties.push_back(prLastMeasureVValue);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prLastMeasureIValue(new UTL_PROPERTY_FLOAT_MUX_PM1D(HCVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_MEASURE_VALUE_DEF, numRsrcPerChannel));
  needResetLocalProperties.push_back(prLastMeasureIValue);
  UTL_PROPERTY_ENUM_MUX_PM1D<VI_TRIGGER_TYPE> *prPreparedSourceTriggerType(new UTL_PROPERTY_ENUM_MUX_PM1D<VI_TRIGGER_TYPE>(HCVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_TRIGGER_TYPE_DEF, numRsrcPerChannel, {VI_TRIGGER_START, VI_TRIGGER_STEP}));
  needResetLocalProperties.push_back(prPreparedSourceTriggerType);
  UTL_PROPERTY_INT_MUX_PM1D *prPreparedSourceTriggerSyncLine(new UTL_PROPERTY_INT_MUX_PM1D(HCVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_TRIGGER_SYNCREF_LINE_DEF, numRsrcPerChannel));
  needResetLocalProperties.push_back(prPreparedSourceTriggerSyncLine);
  HCVI_PR_FLOAT_MUX_PM1D *prContinuousCurrentLimit(new HCVI_PR_FLOAT_MUX_PM1D(HCVI_PR_LOCAL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, numRsrcPerChannel, HCVI_CURRENT_CONTINUOUS_MIN, HCVI_CURRENT_CONTINUOUS_MAX, HCVI_CURRENT_CONTINUOUS_MAX));
  needResetLocalProperties.push_back(prContinuousCurrentLimit);
  HCVI_PR_FLOAT_MUX_PM1D *prWaveformVrailMin(new HCVI_PR_FLOAT_MUX_PM1D(HCVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, HCVI_VOLTAGE_MIN, 0, HCVI_FV_DEF));
  needResetLocalProperties.push_back(prWaveformVrailMin);
  HCVI_PR_FLOAT_MUX_PM1D *prWaveformVrailMax(new HCVI_PR_FLOAT_MUX_PM1D(HCVI_PR_LOCAL, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, 0, HCVI_VOLTAGE_MAX, HCVI_FV_DEF));
  needResetLocalProperties.push_back(prWaveformVrailMax);

  // register all required properties
  // Initialize
  HCVI_PR_INITIALIZE *prInitialize(new HCVI_PR_INITIALIZE(VI_PR_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prInitialize);

  // Ganging Config
  UTL_PROPERTY_FLOAT_MUX_PM1D *prConfigVmax(new UTL_PROPERTY_FLOAT_MUX_PM1D(VI_PR_CONFIG_V, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, HCVI_MAX_CONFIG_V_DEF, numRsrcPerChannel));
  RegisterProperty(prConfigVmax);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prConfigVmin(new UTL_PROPERTY_FLOAT_MUX_PM1D(VI_PR_CONFIG_V_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, HCVI_MIN_CONFIG_V_DEF, numRsrcPerChannel));
  RegisterProperty(prConfigVmin);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prConfigImax(new UTL_PROPERTY_FLOAT_MUX_PM1D(VI_PR_CONFIG_I, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, HCVI_MAX_CONFIG_I_DEF, numRsrcPerChannel));
  RegisterProperty(prConfigImax);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prConfigImin(new UTL_PROPERTY_FLOAT_MUX_PM1D(VI_PR_CONFIG_I_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, HCVI_MIN_CONFIG_I_DEF, numRsrcPerChannel));
  RegisterProperty(prConfigImin);
  HCVI_PR_CONFIG_MODE *prConfigMode(new HCVI_PR_CONFIG_MODE(VI_PR_CONFIG_MODE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_CONFIG_PULSED, numRsrcPerChannel, {VI_CONFIG_PULSED, VI_CONFIG_CONTINUOUS}));
  RegisterProperty(prConfigMode);
  HCVI_PR_FLOAT_MUX_PM1D *prConfigVChannelLimit(new HCVI_PR_FLOAT_MUX_PM1D(VI_PR_CONFIG_V_CHANNEL_LIMIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, numRsrcPerChannel, HCVI_VOLTAGE_MIN, HCVI_VOLTAGE_MAX, HCVI_VOLTAGE_MAX));
  RegisterProperty(prConfigVChannelLimit);
  HCVI_PR_FLOAT_MUX_PM1D *prConfigIChannelLimit(new HCVI_PR_FLOAT_MUX_PM1D(VI_PR_CONFIG_I_CHANNEL_LIMIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, numRsrcPerChannel, HCVI_CURRENT_MIN, HCVI_CURRENT_MAX, HCVI_CURRENT_MAX));
  RegisterProperty(prConfigIChannelLimit);

  // Connect
  HCVI_PR_CONNECT_PATH *prConnectPath(new HCVI_PR_CONNECT_PATH(VI_PR_CONNECT_PATH, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_DISCONNECTED, UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer(), {VI_TO_DUT, VI_DISCONNECTED}));
  RegisterProperty(prConnectPath);
  HCVI_PR_GATE_STATE *prGateState(new HCVI_PR_GATE_STATE(VI_PR_GATE_STATE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), numRsrcPerBucket, VI_GATE_OFF_LOZ, numRsrcPerChannel, {VI_GATE_ON, VI_GATE_OFF_LOZ, VI_GATE_OFF_HIZ}));
  RegisterProperty(prGateState);
  HCVI_PR_CONNECT_SETUP *prConnectSetup(new HCVI_PR_CONNECT_SETUP(VI_PR_CONNECT_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | HCVI_PROPERTY_THREAD_SAFE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), numRsrcPerBucket));
  RegisterProperty(prConnectSetup);
  HCVI_PR_HS_CONNECT_MODE *prHSConnectMode(new HCVI_PR_HS_CONNECT_MODE(VI_PR_HS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_MODE_LOCAL, UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer(), {VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_VM}));
  RegisterProperty(prHSConnectMode);
  HCVI_PR_LS_CONNECT_MODE *prLSConnectMode(new HCVI_PR_LS_CONNECT_MODE(VI_PR_LS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_MODE_REMOTE, numRsrcPerChannel, {VI_MODE_LOCAL, VI_MODE_REMOTE}));
  RegisterProperty(prLSConnectMode);
  HCVI_PR_REMOTE_SENSE_MODE *prRemoteSenseMode(new HCVI_PR_REMOTE_SENSE_MODE(VI_PR_REMOTE_SENSE_MODE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_REMOTE_SENSE_DEFAULT, UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer(), {VI_REMOTE_SENSE_NONE, VI_REMOTE_SENSE_HS, VI_REMOTE_SENSE_LS, VI_REMOTE_SENSE_BOTH, VI_REMOTE_SENSE_DEFAULT}));
  RegisterProperty(prRemoteSenseMode);
  HCVI_PR_SWITCH_MODE *prSwitchMode(new HCVI_PR_SWITCH_MODE(VI_PR_SWITCH_MODE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_SWITCH_AUTO, UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer(), {VI_SWITCH_AUTO}));
  RegisterProperty(prSwitchMode);
  // TODO: ConnectMS could be used for Hex sense
  // HCVI_PR_MS_CONNECT_MODE *prMSConnectMode(new HCVI_PR_MS_CONNECT_MODE(VI_PR_MS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_CONNECT_MS_BOTH, UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer(), {VI_CONNECT_MS_HS, VI_CONNECT_MS_LS, VI_CONNECT_MS_BOTH}));
  // RegisterProperty(prMSConnectMode);
  // HCVI_PR_MS_CONNECT *prMSConnect(new HCVI_PR_MS_CONNECT(VI_PR_MS_CONNECT, ..));
  // RegisterProperty(prMSConnect);

  // Calibration Bus and Analog Bus
  HCVI_PR_ABUS_CONNECT_QUERY *prAbusConnectQuery(new HCVI_PR_ABUS_CONNECT_QUERY(VI_PR_ABUS_CONNECT_QUERY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prAbusConnectQuery);
  HCVI_PR_ABUS_CONNECT_SETUP *prAbusConnectSetup(new HCVI_PR_ABUS_CONNECT_SETUP(VI_PR_ABUS_CONNECT_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prAbusConnectSetup);

  // Trigger
  HCVI_PR_TRIGGER_STATUS *prMeasureTriggerStatusStart(new HCVI_PR_TRIGGER_STATUS(VI_PR_MEASURE_TRIGGER_STATUS_START, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, CONNECT_OFF, numRsrcPerChannel, {CONNECT_OFF, CONNECT_ON}));
  RegisterProperty(prMeasureTriggerStatusStart);
  HCVI_PR_TRIGGER_STATUS *prMeasureTriggerStatusStep(new HCVI_PR_TRIGGER_STATUS(VI_PR_MEASURE_TRIGGER_STATUS_STEP, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, CONNECT_OFF, numRsrcPerChannel, {CONNECT_OFF, CONNECT_ON}));
  RegisterProperty(prMeasureTriggerStatusStep);

  HCVI_PR_TRIGGER_STATUS *prSourceTriggerStatusStart(new HCVI_PR_TRIGGER_STATUS(VI_PR_SOURCE_TRIGGER_STATUS_START, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, CONNECT_OFF, numRsrcPerChannel, {CONNECT_OFF, CONNECT_ON}));
  RegisterProperty(prSourceTriggerStatusStart);
  HCVI_PR_TRIGGER_STATUS *prSourceTriggerStatusStep(new HCVI_PR_TRIGGER_STATUS(VI_PR_SOURCE_TRIGGER_STATUS_STEP, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, CONNECT_OFF, numRsrcPerChannel, {CONNECT_OFF, CONNECT_ON}));
  RegisterProperty(prSourceTriggerStatusStep);

  HCVI_PR_TRIGGER_CONNECT *prTriggerConnect(new HCVI_PR_TRIGGER_CONNECT(VI_PR_TRIGGER_CONNECT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prTriggerConnect);

  UTL_PROPERTY_STRING_MUX_PM1D *prMeasureTriggerSyncrefStart(new UTL_PROPERTY_STRING_MUX_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_START, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_TRIGGER_SYNCREF_DEF, numRsrcPerChannel));
  RegisterProperty(prMeasureTriggerSyncrefStart);
  UTL_PROPERTY_STRING_MUX_PM1D *prMeasureTriggerSyncrefStep(new UTL_PROPERTY_STRING_MUX_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_STEP, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_TRIGGER_SYNCREF_DEF, numRsrcPerChannel));
  RegisterProperty(prMeasureTriggerSyncrefStep);
  UTL_PROPERTY_INT_MUX_PM1D *prMeasureTrigSyncrefLineStart(new UTL_PROPERTY_INT_MUX_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_TRIGGER_SYNCREF_LINE_DEF, numRsrcPerChannel));
  RegisterProperty(prMeasureTrigSyncrefLineStart);
  UTL_PROPERTY_INT_MUX_PM1D *prMeasureTrigSyncrefLineStep(new UTL_PROPERTY_INT_MUX_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_TRIGGER_SYNCREF_LINE_DEF, numRsrcPerChannel));
  RegisterProperty(prMeasureTrigSyncrefLineStep);

  UTL_PROPERTY_STRING_MUX_PM1D *prSourceTriggerSyncrefStart(new UTL_PROPERTY_STRING_MUX_PM1D(VI_PR_SOURCE_TRIGGER_SYNCREF_START, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_TRIGGER_SYNCREF_DEF, numRsrcPerChannel));
  RegisterProperty(prSourceTriggerSyncrefStart);
  UTL_PROPERTY_STRING_MUX_PM1D *prSourceTriggerSyncrefStep(new UTL_PROPERTY_STRING_MUX_PM1D(VI_PR_SOURCE_TRIGGER_SYNCREF_STEP, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_TRIGGER_SYNCREF_DEF, numRsrcPerChannel));
  RegisterProperty(prSourceTriggerSyncrefStep);
  UTL_PROPERTY_INT_MUX_PM1D *prSourceTrigSyncrefLineStart(new UTL_PROPERTY_INT_MUX_PM1D(VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_START, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_TRIGGER_SYNCREF_LINE_DEF, numRsrcPerChannel));
  RegisterProperty(prSourceTrigSyncrefLineStart);
  UTL_PROPERTY_INT_MUX_PM1D *prSourceTrigSyncrefLineStep(new UTL_PROPERTY_INT_MUX_PM1D(VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_STEP, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, HCVI_TRIGGER_SYNCREF_LINE_DEF, numRsrcPerChannel));
  RegisterProperty(prSourceTrigSyncrefLineStep);

  // Clamps
  HCVI_PR_FLOAT_MUX_PM1D *prClampIMin(new HCVI_PR_FLOAT_MUX_PM1D(VI_PR_ICLAMP_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, HCVI_CURRENT_MIN, 0.0, HCVI_CI_MIN_DEF));
  RegisterProperty(prClampIMin);
  HCVI_PR_FLOAT_MUX_PM1D *prClampIMax(new HCVI_PR_FLOAT_MUX_PM1D(VI_PR_ICLAMP_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, 0.0, HCVI_CURRENT_MAX, HCVI_CI_MAX_DEF));
  RegisterProperty(prClampIMax);
  HCVI_PR_FLOAT_MUX_PM1D *prClampVMin(new HCVI_PR_FLOAT_MUX_PM1D(VI_PR_VCLAMP_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, HCVI_VOLTAGE_MIN, 0.0, HCVI_CV_MIN_DEF));
  RegisterProperty(prClampVMin);
  HCVI_PR_FLOAT_MUX_PM1D *prClampVMax(new HCVI_PR_FLOAT_MUX_PM1D(VI_PR_VCLAMP_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, 0.0, HCVI_VOLTAGE_MAX, HCVI_CV_MAX_DEF));
  RegisterProperty(prClampVMax);

  // Force
  HCVI_PR_FORCE_TYPE *prForceType(new HCVI_PR_FORCE_TYPE(VI_PR_FORCE_TYPE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_FORCE_V, numRsrcPerChannel, {VI_FORCE_V, VI_FORCE_I}));
  RegisterProperty(prForceType);
  HCVI_PR_FLOAT_MUX_PM1D *prForceV(new HCVI_PR_FLOAT_MUX_PM1D(VI_PR_VFORCE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, HCVI_VOLTAGE_MIN, HCVI_VOLTAGE_MAX, HCVI_FV_DEF));
  RegisterProperty(prForceV);
  HCVI_PR_FLOAT_MUX_PM1D *prForceI(new HCVI_PR_FLOAT_MUX_PM1D(VI_PR_IFORCE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, HCVI_CURRENT_MIN, HCVI_CURRENT_MAX, HCVI_FI_DEF));
  RegisterProperty(prForceI);
  HCVI_PR_FORCEV_SETUP *prForceVSetup(new HCVI_PR_FORCEV_SETUP(VI_PR_FORCEV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | HCVI_PROPERTY_THREAD_SAFE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prForceVSetup);
  HCVI_PR_FORCEI_SETUP *prForceISetup(new HCVI_PR_FORCEI_SETUP(VI_PR_FORCEI_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | HCVI_PROPERTY_THREAD_SAFE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prForceISetup);
  HCVI_PR_FLOAT_MUX_PM1D *prForceVRange(new HCVI_PR_RANGE_FLOAT_MUX_PM1D(VI_PR_VFORCE_RANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, HCVI_VOLTAGE_MIN, HCVI_VOLTAGE_MAX, HCVI_FVRANGE_DEF));
  RegisterProperty(prForceVRange);
  HCVI_PR_FLOAT_MUX_PM1D *prForceIRange(new HCVI_PR_RANGE_FLOAT_MUX_PM1D(VI_PR_IFORCE_RANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, HCVI_CURRENT_MIN, HCVI_CURRENT_MAX, HCVI_IRANGE_DEF, true));
  RegisterProperty(prForceIRange);
  HCVI_PR_PREPARE_MEASURE_VRANGE *prPrepareMeasureVrange(new HCVI_PR_PREPARE_MEASURE_VRANGE(VI_PR_PREPARE_MEASURE_VRANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prPrepareMeasureVrange);

  // Measure
  HCVI_PR_MEASURE_INITIALIZE *prMeasureInitialize(new HCVI_PR_MEASURE_INITIALIZE(VI_PR_MEASURE_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prMeasureInitialize);
  HCVI_PR_MEASURE_CLEAR *prMeasureClear(new HCVI_PR_MEASURE_CLEAR(VI_PR_MEASURE_CLEAR, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prMeasureClear);
  HCVI_PR_FLOAT_MUX_PM1D *prMeasureIRange(new HCVI_PR_RANGE_FLOAT_MUX_PM1D(VI_PR_MEASURE_IRANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, HCVI_CURRENT_MIN, HCVI_CURRENT_MAX, HCVI_IRANGE_DEF, true));
  RegisterProperty(prMeasureIRange);
  HCVI_PR_FLOAT_MUX_PM1D *prMeasureVRange(new HCVI_PR_RANGE_FLOAT_MUX_PM1D(VI_PR_MEASURE_VRANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), numRsrcPerBucket, numRsrcPerChannel, HCVI_VOLTAGE_MIN, HCVI_VOLTAGE_MAX, HCVI_MVRANGE_DEF));
  RegisterProperty(prMeasureVRange);
  UTL_PROPERTY_FLOAT_MUX_PM1D *prInvalidMeasureValue(new UTL_PROPERTY_FLOAT_MUX_PM1D(VI_PR_INVALID_MEASURE_VALUE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), numRsrcPerBucket, UTL_FAIL_VALUE, numRsrcPerChannel));
  RegisterProperty(prInvalidMeasureValue);
  HCVI_PR_UNSIGNED_MUX_PM1D *prMeasureSamples(new HCVI_PR_UNSIGNED_MUX_PM1D(VI_PR_MEASURE_SAMPLES, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, HCVI_MEASURE_SAMPLES_MIN, HCVI_MEASURE_SAMPLES_MAX, HCVI_MEASURE_SAMPLES_DEF));
  RegisterProperty(prMeasureSamples);
  HCVI_PR_UNSIGNED_MUX_PM1D *prMeasureSamplesAverageCount(new HCVI_PR_UNSIGNED_MUX_PM1D(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, HCVI_MEASURE_SAMPLES_AVERAGE_COUNT_MIN, HCVI_MEASURE_SAMPLES_AVERAGE_COUNT_MAX, HCVI_MEASURE_SAMPLES_AVERAGE_COUNT_DEF));
  RegisterProperty(prMeasureSamplesAverageCount);
  HCVI_PR_READ_MEASURE_COUNT *prReadMeasureCount(new HCVI_PR_READ_MEASURE_COUNT(VI_PR_READ_MEASURE_COUNT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_NORMAL | UTL_PROPERTY_WITHOUT_GLOBAL_SS), numRsrcPerBucket, 0, numRsrcPerChannel));
  RegisterProperty(prReadMeasureCount);
  HCVI_PR_MEASURE_SETUP *prMeasureSetup(new HCVI_PR_MEASURE_SETUP(VI_PR_MEASURE_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | HCVI_PROPERTY_THREAD_SAFE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prMeasureSetup);
  HCVI_PR_READ_MEASURE_AVERAGE *prReadMeasureAverage(new HCVI_PR_READ_MEASURE_AVERAGE(VI_PR_READ_MEASURE_AVERAGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_NORMAL | UTL_PROPERTY_WITHOUT_GLOBAL_SS), numRsrcPerBucket, 0));
  RegisterProperty(prReadMeasureAverage);
  HCVI_PR_READ_MEASURE_SAMPLES *prReadMeasureSamples(new HCVI_PR_READ_MEASURE_SAMPLES(VI_PR_READ_MEASURE_SAMPLES, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_NORMAL | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prReadMeasureSamples);
  UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE> *prMeasureType(new UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE>(VI_PR_MEASURE_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, VI_MEASURE_V, numRsrcPerChannel, {VI_MEASURE_V, VI_MEASURE_I, VI_MEASURE_V_I}));
  RegisterProperty(prMeasureType);
  UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_MODE> *prMeasureMode(new UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_MODE>(VI_PR_MEASURE_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, VI_MEASURE_AVERAGE, numRsrcPerChannel, {VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES}));
  RegisterProperty(prMeasureMode);
  HCVI_PR_FLOAT_MUX_PM1D *prMeasureDelay(new HCVI_PR_FLOAT_MUX_PM1D(VI_PR_MEASURE_DELAY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, numRsrcPerChannel, HCVI_MEASURE_DELAY_MIN, HCVI_MEASURE_DELAY_MAX, HCVI_MEASURE_DELAY_DEF));
  RegisterProperty(prMeasureDelay);
  // Not support
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE> (VI_PR_MEASURE_FILTER_TYPE     , NO_SUPPORT, 0, VI_FILTER_BYPASS));
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D                (VI_PR_MEASURE_FILTER_FREQUENCY, NO_SUPPORT, 0, 1e6));
  RegisterProperty(new UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>(VI_PR_MEASURE_METHOD         , NO_SUPPORT, MEASURE_PARALLEL));

  // Ammeter & Load Compensation
  HCVI_PR_AMMETER_COMPENSATION *prAmmeterCompensation(new HCVI_PR_AMMETER_COMPENSATION(VI_PR_AMMETER_COMPENSATION, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), numRsrcPerBucket, false, numRsrcPerChannel));
  RegisterProperty(prAmmeterCompensation);
  HCVI_PR_BANDWIDTH_FREQUENCY *prBandwidthFrequency(new HCVI_PR_BANDWIDTH_FREQUENCY(VI_PR_BANDWIDTH_FREQUENCY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS), numRsrcPerBucket, numRsrcPerChannel, HCVI_BANDWIDTH_MIN, HCVI_BANDWIDTHI_MAX, HCVI_BANDWIDTHV_MAX, HCVI_BANDWIDTH_DEF));
  RegisterProperty(prBandwidthFrequency);
  HCVI_PR_DEFAULT_BANDWIDTH *prDefaultBandwidth(new HCVI_PR_DEFAULT_BANDWIDTH(VI_PR_DEFAULT_BANDWIDTH, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prDefaultBandwidth);
  // Not support
  RegisterProperty(new UTL_PROPERTY_STRUCT_PINML                    (VI_PR_BANDWIDTHV_SETUP   , NO_SUPPORT));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<VI_COMPENSATION_TYPE> (VI_PR_COMPENSATIONV_TYPE , NO_SUPPORT, 0, VI_COMP_MIN_OVERSHOOT));
  // property VI_PR_COMPENSATIONV_CLOAD is not supported, but cannot set cache size to zero
  // it needs to implement GetConstraints(), otherwise a "GetConstraints method needs to be implemented" error will be reported.
  RegisterProperty(new HCVI_PR_FLOAT_MUX_PM1D                       (VI_PR_COMPENSATIONV_CLOAD, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, numRsrcPerChannel, 0.0, DBL_MAX, 0.0));

  // Waveform
  HCVI_PR_WAVEFORM_DELETE *prWfDelete(new HCVI_PR_WAVEFORM_DELETE(VI_PR_WAVEFORM_DELETE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ |UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prWfDelete);
  HCVI_PR_WAVEFORM_SETUP_READ *prWfSetupRead(new HCVI_PR_WAVEFORM_SETUP_READ(VI_PR_WAVEFORM_SETUP_READ, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ |UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prWfSetupRead);
  HCVI_PR_WAVEFORM_LOAD *prWfLoad(new HCVI_PR_WAVEFORM_LOAD(VI_PR_WAVEFORM_LOAD, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ |UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prWfLoad);
  HCVI_PR_WAVEFORM_PREPARE *prWfPrepare(new HCVI_PR_WAVEFORM_PREPARE(VI_PR_WAVEFORM_PREPARE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prWfPrepare);
  HCVI_PR_WAVEFORM_START *prWfStart(new HCVI_PR_WAVEFORM_START(VI_PR_WAVEFORM_START, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prWfStart);
  RegisterProperty(new HCVI_PR_WAVEFORM_STOP(VI_PR_WAVEFORM_STOP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  HCVI_PR_UNSIGNED_MUX_PM1D *prWfLoop(new HCVI_PR_UNSIGNED_MUX_PM1D(VI_PR_WAVEFORM_LOOP_COUNT, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, HCVI_WF_LOOP_MIN, HCVI_WF_LOOP_MAX, HCVI_WF_LOOP_DEF));
  RegisterProperty(prWfLoop);
  HCVI_PR_UNSIGNED_MUX_PM1D *prWfSpoint(new HCVI_PR_UNSIGNED_MUX_PM1D(VI_PR_WAVEFORM_SAMPLES, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, HCVI_WF_SAMPLE_POINTS_MIN, HCVI_WF_SAMPLE_POINTS_MAX, HCVI_WF_SAMPLE_POINTS_DEF));
  RegisterProperty(prWfSpoint);
  HCVI_PR_FLOAT_MUX_PM1D *prWfSrate(new HCVI_PR_FLOAT_MUX_PM1D(VI_PR_WAVEFORM_SAMPLE_RATE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, numRsrcPerChannel, HCVI_WF_SRATE_MIN, HCVI_WF_SRATE_MAX, HCVI_WF_SRATE_DEF));
  RegisterProperty(prWfSrate);
  HCVI_PR_WAVEFORM_RANGE *prWfRange(new HCVI_PR_WAVEFORM_RANGE(VI_PR_WAVEFORM_RANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), numRsrcPerBucket, numRsrcPerChannel, HCVI_VOLTAGE_MIN, HCVI_VOLTAGE_MAX, HCVI_FVRANGE_DEF, HCVI_CURRENT_MIN, HCVI_CURRENT_MAX, HCVI_IRANGE_DEF));
  RegisterProperty(prWfRange);

  // Miscellaneous Instructions
  UTL_PROPERTY_BOOL_MUX_PM1D *prRailsAutoEnabled(new UTL_PROPERTY_BOOL_MUX_PM1D(VI_PR_RAILS_AUTO_ENABLED, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), numRsrcPerBucket, true, numRsrcPerChannel));
  RegisterProperty(prRailsAutoEnabled);
  HCVI_PR_DUTY_CYCLE_CREDIT *prDutyCycleCredit(new HCVI_PR_DUTY_CYCLE_CREDIT(VI_PR_DUTY_CYCLE_CREDIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), numRsrcPerBucket, 0, 100.0, 0.0));
  RegisterProperty(prDutyCycleCredit);
  HCVI_PR_RAILS_MODE *prRailsMode(new HCVI_PR_RAILS_MODE(VI_PR_RAILS_MODE, UTL_PROPERTY_CACHE_ONLY, numRsrcPerBucket, VI_RAILS_BALANCED, numRsrcPerChannel, {VI_RAILS_POSITIVE, VI_RAILS_BALANCED, VI_RAILS_NEGATIVE}));
  RegisterProperty(prRailsMode);
  HCVI_PR_RAILSV_SETUP *prRailsVSetup(new HCVI_PR_RAILSV_SETUP(VI_PR_RAILSV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prRailsVSetup);
  HCVI_PR_CONFIG_SETUP *prConfigSetup(new HCVI_PR_CONFIG_SETUP(VI_PR_CONFIG_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(prConfigSetup);
  HCVI_PR_FLOAT_MUX_PM1D *prVrailMin(new HCVI_PR_FLOAT_MUX_PM1D(VI_PR_VRAIL_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, numRsrcPerChannel, HCVI_VOLTAGE_MIN, 0, HCVI_RAILSV_BAL_MIN));
  RegisterProperty(prVrailMin);
  HCVI_PR_FLOAT_MUX_PM1D *prVrailMax(new HCVI_PR_FLOAT_MUX_PM1D(VI_PR_VRAIL_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, numRsrcPerChannel, 0, HCVI_VOLTAGE_MAX, HCVI_RAILSV_BAL_MAX));
  RegisterProperty(prVrailMax);
  HCVI_PR_TIMEOUT *prTimeout(new HCVI_PR_TIMEOUT(VI_PR_TIMEOUT, UTL_PROPERTY_CACHE_ONLY, HCVI_TIMEOUT_MIN, HCVI_TIMEOUT_MAX, HCVI_TIMEOUT_DEF));
  RegisterProperty(prTimeout);
  HCVI_PR_WAIT *prWait(new HCVI_PR_WAIT(VI_PR_WAIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), numRsrcPerBucket, false));
  RegisterProperty(prWait);
  HCVI_PR_WAIT_FOR_CHARGE *prWaitForCharge(new HCVI_PR_WAIT_FOR_CHARGE(VI_PR_WAIT_FOR_CHARGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), numRsrcPerBucket, false));
  RegisterProperty(prWaitForCharge);
  RegisterProperty(new HCVI_PR_MANAGE_ALARM(VI_PR_MANAGE_ALARM, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
  RegisterProperty(new HCVI_PR_ALARM_STATUS(VI_PR_ALARM_STATUS, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE)));
  UTL_PROPERTY_ENUM_MUX_PM1D<VI_ACCURACY_MODE> *prAccuracy(new UTL_PROPERTY_ENUM_MUX_PM1D<VI_ACCURACY_MODE>(VI_PR_ACCURACY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), numRsrcPerBucket, VI_ACCURACY_HIGH, numRsrcPerChannel, {VI_ACCURACY_HIGH, VI_ACCURACY_LOW}));
  RegisterProperty(prAccuracy);

  // Levels object and pin type support
  HCVI_PIN_TYPE_INTERPRETER *prPinType = new HCVI_PIN_TYPE_INTERPRETER(this, hwType);
  RegisterProperty(prPinType);
  RegisterProperty(new VI_LEVELS_INTERPRETER(this, hwType));
  HCVI_PR_MCL_EXECUTIVE *prMclExecutive = new HCVI_PR_MCL_EXECUTIVE (this, hwType);
  RegisterProperty(prMclExecutive);

  // SetProperties
  // prGateState is used by prConnectSetup
  prGateState->setProperties(prMgr, delayMgr, prHSConnectMode, prevGateOffState, prConnectSetup, prRailsMode, prForceType, prForceI, prForceV, prClampVMin, prClampVMax, prClampIMin, prClampIMax, prMeasureIRange, prMeasureVRange, prBandwidthFrequency);
  prConnectSetup->setProperties(prMgr, delayMgr, prHSConnectMode, prLSConnectMode, prConnectPath, prGateState, prRailsMode, prForceType, prForceI, prRemoteSenseMode, prForceIRange, prClampVMin, prClampVMax, prMeasureVRange);
  prRemoteSenseMode->setProperties(prMgr);
  prAbusConnectQuery->setProperties(prMgr, prAbusConnectSetup);
  prAbusConnectSetup->setProperties(prMgr, delayMgr);
  prTriggerConnect->setProperties(prMeasureTriggerStatusStart, prMeasureTriggerStatusStep,
                                  prMeasureTriggerSyncrefStart, prMeasureTriggerSyncrefStep, prMeasureTrigSyncrefLineStart, prMeasureTrigSyncrefLineStep,
                                  prSourceTriggerStatusStart, prSourceTriggerStatusStep,
                                  prSourceTriggerSyncrefStart, prSourceTriggerSyncrefStep, prSourceTrigSyncrefLineStart, prSourceTrigSyncrefLineStep);
  prClampIMin->setProperties(prConfigImin, nullptr);
  prClampIMax->setProperties(nullptr, prConfigImax);
  prClampVMin->setProperties(prConfigVmin, nullptr);
  prClampVMax->setProperties(nullptr, prConfigVmax);
  prForceV->setProperties(prConfigVmin, prConfigVmax);
  prForceVRange->setProperties(prConfigVmin, prConfigVmax);
  prForceIRange->setProperties(prConfigImin, prConfigImax);
  // prPrepareMeasureVrange depends on prMeasureVrangeSeLocal
  prMeasureIRange->setProperties(prConfigImin, prConfigImax);
  prMeasureVRange->setProperties(prConfigVmin, prConfigVmax);
  prMeasureVrangeSeLocal->setProperties(prMgr);
  prMeasureSetup->setProperties(prMgr                        ,
                                prMeasureIRange              ,
                                prMeasureVRange              ,
                                prAccuracy                   ,
                                prForceType                  ,
                                prClampIMin                  ,
                                prClampIMax                  ,
                                prClampVMin                  ,
                                prClampVMax                  ,
                                prForceIRange                ,
                                prForceVSetup                ,
                                prInvalidMeasureValue        ,
                                prLastMeasureVValue          ,
                                prLastMeasureIValue          ,
                                prMeasureSamples             ,
                                prMeasureSamplesAverageCount ,
                                prMeasureDelay               ,
                                prMeasureType                ,
                                prMeasureMode                ,
                                prMeasureTriggerStatusStart  ,
                                prMeasureTriggerStatusStep   ,
                                prMeasureTrigSyncrefLineStart,
                                prMeasureTrigSyncrefLineStep ,
                                prConnectSetup               ,
                                prRailsMode                  ,
                                prGateState                  ,
                                prHSConnectMode              );
  prPrepareMeasureVrange->setProperties(prMeasureVrangeSeLocal);
  prBandwidthFrequency->setProperties(prMgr, prForceType);
  prDefaultBandwidth->setProperties(prMgr, prBandwidthFrequency);
  // prRailsVSetup is used by prForceVSetup and prForceISetup
  prRailsVSetup->setProperties(prMgr, prVrailMin, prVrailMax, prRailsMode, prForceType, prForceIRange, prGateState, prMeasureType, prRailsVBal, prRailsVPos, prRailsVNeg, prRailsVHighCurrent, prRailsAutoEnabled, prConfigMode, prForceV, prForceI, prClampIMin, prClampIMax, prTimeout);
  prForceVSetup->setProperties(prMgr, delayMgr, prForceV, prForceVRange, prForceType, prMeasureVRange, prMeasureIRange, prClampIMin, prClampIMax, prGateState, prConfigMode, prBandwidthFrequency, prRailsAutoEnabled, prVrailMin, prVrailMax, prRailsMode, prRailsVSetup, prAmmeterCompensation, prPerChannelForceV, prPerChannelClampIMin, prPerChannelClampIMax, prPerChannelIRange, prConnectSetup, prHSConnectMode, prContinuousCurrentLimit);
  prForceISetup->setProperties(prMgr, prConfigMode, prGateState, prHSConnectMode, prClampVMin, prClampVMax, prForceType, prForceI, prForceIRange, prMeasureVRange, prVrailMin, prVrailMax, prPrepareMeasureVrange, prMeasureIRange, prRailsAutoEnabled, prAmmeterCompensation, prMeasureType, prRailsVSetup, prConnectSetup, prRailsMode, prPerChannelClampVMin, prPerChannelClampVMax);
  prConfigSetup->setProperties(prMgr, prConfigVmax, prConfigVmin, prConfigImax, prConfigImin, prConfigMode, prConfigVChannelLimit, prConfigIChannelLimit, prGateState, prConnectPath, prForceV, prForceI, prContinuousCurrentLimit, prRailsVSetup, prRailsMode);
  prMeasureInitialize->setProperties(prMgr, prForceVRange, prForceIRange, prMeasureVRange, prMeasureIRange, prInvalidMeasureValue, prMeasureSamples, prMeasureSamplesAverageCount, prMeasureDelay, prMeasureMode, prAccuracy, prMeasureType, prLastMeasureVValue, prLastMeasureIValue, prHSConnectMode);
  // prInitialize depends on many other properties that must be initialized first
  prInitialize->setProperties(prConfigVmax, prConfigVmin, prConfigImax, prConfigImin, prConfigMode, prConnectSetup, prGateState, prForceVSetup, prForceISetup, prRailsVSetup, prMeasureSetup, prAmmeterCompensation, prBandwidthFrequency, prTriggerConnect, prWfDelete, prWfPrepare, prRemoteSenseMode, prConfigVChannelLimit, prConfigIChannelLimit);
  prWfDelete->setProperties(prMgr);
  prWfSetupRead->setProperties(prMgr, prWfSrate, prWfRange);
  prWfLoad->setProperties(prMgr, prForceI, prForceV, prForceVRange, prForceIRange, prWfLoop, prWfSpoint, prWfSrate, prWfRange);
  prWfPrepare->setProperties(prMgr, prForceIRange, prForceVRange, prMeasureVRange, prForceType, prWfLoop, prWfSpoint, prWfSrate, prWfRange, prSourceTriggerStatusStart, prSourceTriggerStatusStep, prSourceTriggerSyncrefStart, prSourceTriggerSyncrefStep, prSourceTrigSyncrefLineStart, prSourceTrigSyncrefLineStep, prPreparedSourceTriggerType, prPreparedSourceTriggerSyncLine, prConnectSetup, prRailsMode, prRailsAutoEnabled, prVrailMin, prVrailMax, prRailsVBal, prRailsVPos, prRailsVNeg, prRailsVSetup, prWaveformVrailMin, prWaveformVrailMax);
  prWfStart->setProperties(prMgr, prForceType, prWfRange, prForceVRange, prForceIRange, prPreparedSourceTriggerType, prPreparedSourceTriggerSyncLine, prSourceTriggerStatusStart, prSourceTriggerStatusStep, prSourceTrigSyncrefLineStart, prSourceTrigSyncrefLineStep, prGateState, prHSConnectMode, prForceI, prForceV, prVrailMin, prVrailMax, prWaveformVrailMin, prWaveformVrailMax);
  prWait->setProperties(prMgr, prTimeout);
  prWaitForCharge->setProperties(prGateState);
  prPinType->setProperties(prMgr,
                           prConfigVmin,
                           prConfigVmax,
                           prConfigImin,
                           prConfigImax,
                           prForceV,
                           prForceI,
                           prForceVRange,
                           prForceIRange,
                           prMeasureVRange,
                           prMeasureIRange,
                           prClampVMin,
                           prClampVMax,
                           prPerChannelClampIMin,
                           prPerChannelClampIMax,
                           prClampIMin,
                           prClampIMax);
  prMclExecutive->setProperties(prMgr, prClampIMin, prClampIMax, prClampVMin, prClampVMax, prForceVSetup, prForceISetup, prPrepareMeasureVrange);
  LbPresentChecker::getInstance().setProperties(prGateState, prConnectSetup);
  MeasureHelperInterface::setProperties(prInvalidMeasureValue       ,
                                        prMeasureType               ,
                                        prMeasureIRange             ,
                                        prMeasureVRange             ,
                                        prMeasureSamples            ,
                                        prMeasureSamplesAverageCount,
                                        prTimeout                   ,
                                        prLastMeasureVValue         ,
                                        prLastMeasureIValue         
                                        );
}

void HCVI_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
  switch (event) {
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
    break; // hw already inited with config fullreset
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP: { // In between the test program pre load and post load
    BasicTableInfo::InitDelegator{getAllHcviInstanceRsrcs()};
    bool hasError = false;
    std::ostringstream ostr;
    if (hasError) {
      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, ostr.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    else {
      // initialize all property cache to match the hardware
      for (int idx = GetPropertiesNum(); --idx >= 0;) {
        if (GetProperty(idx))
          GetProperty(idx)->InitializeCache();
      }

      // initilize all local property cache to match the hardware
      for (auto property : needResetLocalProperties) {
        property->InitializeCache();
      }
    }
    break;
  }
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:{ 
      // need to process all the HCVI boards detected in the system config; not limited to the boards used by the currently loaded adapterboard.
      // the program may have swapped the adapterboard without flushing the queued relay switch counts from the FW to the NVRAM.
      Core::Resource hcviRsrc(getAllHcviInstanceRsrcs());
      Core::SitelessHwResource rsrc_lastHcviSlot;
      LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
      LTXC::Core::HWContext::ResourcePusher push(hwc, hcviRsrc);
      
      for (LTXC::Core::InstrItemRsrcIter itr(LTXC::Core::SitelessHwResource(hwc.getResource())); !itr.atEnd(); ++itr) {
          LTXC::Core::Instrument &instr(itr.getInstrument());
          LTXC::Core::HWContext::ResourcePusher push(hwc, *itr);
          instr.fastReset(hwc);
          rsrc_lastHcviSlot = itr.getFirstResourceItem();
      }
      
      // Flush the bus, allow time for FW to complete the flush of the RSC to NVRAM
      Core::Register &reg(hwc.getRegister());
      reg.setResource(rsrc_lastHcviSlot);
      hwc.usDelay().wait(reg.getTag(HCVI_RSC_FLUSH_TIME_US).get());//Relay Switch Count flush to NVRAM duration. CPinFS mention worst case is 41ms but we want to guard band it 
      break;
  }
      
  
  case UTL_DRIVER_EVENT_RESET_TEST: { // When user press reset button
    // initialize all property cache to match the hardware
    for (int idx = GetPropertiesNum(); --idx >= 0;) {
      if (GetProperty(idx))
        GetProperty(idx)->InitializeCache();
    }

    // initilize all local property cache to match the hardware
    for (auto property : needResetLocalProperties) {
      property->InitializeCache();
    }
    break;
  }
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: {// = EOT
    PinML const &allPins(TestProg.GetActiveAdapterboard().GetPinList());
    utl_IPinML iPins(UTL_GetInternalPinML(allPins));
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    Core::TesterBus::ErrorStatus errStatus;
    for (Core::InstrItemRsrcIter itr(iPins.GetFilteredTesterBusResource()); !itr.atEnd(); ++itr) {
      Core::Instrument &instr(itr.getInstrument());
      Core::HWContext::ResourcePusher push(hwc, *itr);
      instr.checkAndClearStatus(errStatus);
    }
    break;
  }
  case UTL_DRIVER_EVENT_TRANSIENT_DETECT:
  case UTL_DRIVER_EVENT_POWER_CYCLED:
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:
  case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:
  case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:
  case UTL_DRIVER_MESSAGE_SYNCBUS_FREE:
  case UTL_DRIVER_EVENT_POST_INITIALIZE:
  default:
    break;
  }
}

