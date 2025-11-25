/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "viFpviEUT.h"
#include "config/phx_fpvi/FPVIGlobals.h"
#include "config/phx_fpvi/FPVI_MatrixDefines.h"
#include "UTL_CosmosExceptions.h"
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"
#include <iomanip>
#include <unordered_map>
#include <functional>   // std::function, std::negate

using namespace LTXC;
using namespace LTXC::UT_DEBUG;
using namespace LTXC::PHX_FPVI;
using namespace LTXC::PHX_FPVI::SEG1::FPVI;

namespace {
  /* verbose levels:
     0 - test names
     1 - fail + all of above
     2 - subtest names + all of above
     3 - subtest3 names + cout objects + all of above
     4 - all calls + P/F + all of above
     5 - expected vs actual + all of above
  */

  // false = skip test      true = run test
  bool DEF_TEST_OPTION(true);
  bool IsCheckResources(DEF_TEST_OPTION);
  bool IsTestSystem(DEF_TEST_OPTION);
  bool IsNegativeUnsupported(DEF_TEST_OPTION);
  bool IsNegativeUnsupportedSYS(DEF_TEST_OPTION);
  bool IsNegativeUnsupportedSEQ(DEF_TEST_OPTION);
  bool IsTestDefaults(DEF_TEST_OPTION);
  bool IsTestGangingConfiguration(DEF_TEST_OPTION);
  bool IsTestInitialize(DEF_TEST_OPTION);
  bool IsTestConnection(DEF_TEST_OPTION);
  bool IsTestConnectionSEQ(DEF_TEST_OPTION);
  bool IsTestTriggers(DEF_TEST_OPTION);
  bool IsTestTriggersSEQ(DEF_TEST_OPTION);
  bool IsTestClamps(DEF_TEST_OPTION);
  bool IsTestClampsSEQ(DEF_TEST_OPTION);
  bool IsTestForceV(DEF_TEST_OPTION);
  bool IsTestForceVSEQ(DEF_TEST_OPTION);
  bool IsTestForceI(DEF_TEST_OPTION);
  bool IsTestForceISEQ(DEF_TEST_OPTION);
  bool IsTestDCTEST(DEF_TEST_OPTION);
  bool IsTestMeasure(DEF_TEST_OPTION);
  bool IsTestMeasureGang(DEF_TEST_OPTION);
  bool IsTestMeasureSeq(DEF_TEST_OPTION);
  bool IsTestRipple(DEF_TEST_OPTION);
  bool IsTestRippleSEQ(DEF_TEST_OPTION);
  bool IsTestAmmeterAndLoadCompensation(DEF_TEST_OPTION);
  bool IsTestAmmeterAndLoadCompensationGang(DEF_TEST_OPTION);
  bool IsTestAmmeterAndLoadCompensationSeq(DEF_TEST_OPTION);
  bool IsTestTransientDetect(DEF_TEST_OPTION);
  bool IsTestTransientDetectSeq(DEF_TEST_OPTION);
  bool IsTestMiscellaneous(DEF_TEST_OPTION);
  bool IsTestMiscellaneousSeq(DEF_TEST_OPTION);
  bool IsTestEotState(DEF_TEST_OPTION);
  bool IsTestCalibrationBusAndAnalogBus(DEF_TEST_OPTION);
  bool IsTestWaveformTrigger(DEF_TEST_OPTION);
  bool IsTestWaveformTriggerSEQ(DEF_TEST_OPTION);
  bool IsTestNegativeStaticGanging(DEF_TEST_OPTION);
  bool IsTestSPR188025(false); // TODO Should be enable after SPR190355 being fixed.
  bool IsTestSPR188025_Complex(false); // TODO Should be enable after SPR190355 being fixed.
  bool IsTestForceComplex(DEF_TEST_OPTION);
  bool IsTestSPR(DEF_TEST_OPTION);

  constexpr double INVALID_MEASURE_VALUE(999.666e-3);
  constexpr double QFVI_SAMPLE_PERIOD_MINIMUM_R(3.33e-6); // from QFVIGlobals.h
  constexpr double QFVI_SAMPLE_PERIOD_MAX_VALID(983e-6); // QFVI max sample period
  constexpr double FPVI_SAMPLE_PERIOD_MAX_QFVI(65565 * FPVI_SAMPLE_PERIOD_LSB); // Erroneously calculated as 0x1001d*30.0ns=1.96695ms in QFVI (SPR176183), keeping to maintain VI.SetMeasureDelay() behavior
  constexpr double FPVI_SAMPLE_PERIOD_DEF(FPVI_SAMPLE_PERIOD_MIN);
  constexpr double EXACT_PRECISION(0.0);
  constexpr double FPVI_COMP_MAX(DBL_MAX);
  constexpr double FPVI_BANDWIDTHI_MAX(640000.0);
  constexpr double FPVI_BANDWIDTHV_MAX(160000.0);

  // share with forceI and forceV
  constexpr uint32_t regFVRng2p5V (1); //0x0009 
  constexpr uint32_t regFVRng5V   (2); //0x000a
  constexpr uint32_t regFVRng10V  (3); //0x000b
  constexpr uint32_t regFVRng25V  (4); //0x000c
  constexpr uint32_t regFVRng60V  (5); //0x000d
  constexpr uint32_t regFIRng5UA  (0);
  constexpr uint32_t regFIRng50UA (1);
  constexpr uint32_t regFIRng500UA(2);
  constexpr uint32_t regFIRng5MA  (3);
  constexpr uint32_t regFIRng50MA (4);
  constexpr uint32_t regFIRng500MA(5);
  constexpr uint32_t regFIRng5A   (6);


  PinM const pin1ah("pin1ah");
  PinML const vi1("vi1");
  PinML const viah("viah");
  PinML const vibh("vibh");
  PinML const vich("vich");
  PinML const vidh("vidh");
  PinML const viAh("viAh");
  PinML const viBh("viBh");
  PinML const allVi("allVi");

  StringS const emptyString("");
  StringS const SyncRefTrigOutShared1ToallVi("SyncRefTrigOutShared1ToallVi");
  StringS const SyncRefTrigOutShared5ToallVi("SyncRefTrigOutShared5ToallVi");

  struct RsrcDescByHwType {
    std::string const hwTypeName;
    UTL_RESOURCE_DESCRIPTOR const *rsrcDesc;

    RsrcDescByHwType(char const *const hwTypeName) :
      hwTypeName(hwTypeName), rsrcDesc(0) {}
  };

  UTL_DRIVER_MANAGER *drvMgr(UTL_DRIVER_MANAGER::GetDriverManager());

  void setExtendedValidation(bool value) {
      drvMgr->SetExtendedValidation(value);
      EV_CURTP->SetExtendedValidationMode(value);
  }

  // Warning: do not move to .h (because of static variables) unless it's rewritten to use a singleton
  bool isAllPinsFPVI(PinML const &pins) {
    typedef std::unordered_map<int, bool> AllFPVIsByPgid;// [pgid]=bool true=AllPins are FPVI
    static AllFPVIsByPgid allFPVIsByPgids;
    static Resource allFpviRscs("FPVI");

    // For empty pins, check num of allFpviRscs
    // if allFpviRscs is empty, we are running FPVIx testing; otherwise we are running FPVI testing.
    // TODO: shoud we need handle the case which FPVI/FPVIx instruments are installed?
    if (pins.GetNumPins() == 0) {
      // not put this case into map since empty pins is special case
      return (allFpviRscs.getNumResourceItems() > 0);
    }

    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    int const pgid(ipins.GetPgid());
    AllFPVIsByPgid::iterator itr(allFPVIsByPgids.find(pgid));
    if (itr == allFPVIsByPgids.end()) { // not found: insert
      auto result(allFPVIsByPgids.emplace(pgid, allFpviRscs.fullyContains(ipins.GetFilteredTesterBusResource())));
      itr = result.first;
    }
    return (*itr).second;
  }

  unsigned calculateFDac(const double force, const double lsb) {
    double hwForceVal(force);
    hwForceVal /= lsb;
    unsigned int regVal(static_cast<unsigned int>(hwForceVal + 32768));
    return regVal;
  }

  void checkDefaults(PinML const &pins, bool isInitialized = false)
  {
    IMPORT_UT_CONTEXT();
    StringS emptyString("");

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Ganging Configuration", 3);
    VERBOSE_CHECK_CLOSE(pins, FPVI_VOLTAGE_MAX, VI.GetConfigV(pins), 0.0);
    VERBOSE_CHECK_CLOSE(pins, FPVI_CURRENT_MAX, VI.GetConfigI(pins), 0.0);
    VERBOSE_CHECK_EQUAL(pins, VI_CONFIG_PULSED, VI.GetConfigMode(pins));

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Connection", 3);
    VERBOSE_CHECK_EQUAL(pins, VI_DISCONNECTED, VI.GetConnectPath(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_SWITCH_AUTO, VI.GetSwitchMode(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_GATE_NO_AUTO_OFF, VI.GetGateMode(pins));
    VERBOSE_CHECK_CLOSE(pins, FPVI_GATE_TIME_MIN, VI.GetGateTime(pins), 0.0);

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Triggers", 3);
    // Trigger connection - disconnected
    VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
    VERBOSE_CHECK_EQUAL(pins, emptyString, VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(pins, emptyString, VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));
#if 0
    if (isAllPinsFPVI(pins)){
      VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_START));
      VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_STEP));
      VERBOSE_CHECK_EQUAL(pins, emptyString, VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_START));
      VERBOSE_CHECK_EQUAL(pins, emptyString, VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_STEP));
    }
      VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, VI.GetSourceTriggerConnectState(pins, VI_TRIGGER_GATE));
      VERBOSE_CHECK_EQUAL(pins, emptyString, VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_GATE));
#endif

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Clamps", 3);
    VERBOSE_CHECK_CLOSE(pins, 5, VI.GetClampImax(pins), 0.0);
    VERBOSE_CHECK_CLOSE(pins, -5, VI.GetClampImin(pins), 0.0);
    if (isInitialized) { //initial values
      VERBOSE_CHECK_CLOSE(pins, 25, VI.GetClampVmax(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, -25, VI.GetClampVmin(pins), 0.0);
    } else { //values that are set by FPVI_PIN_TYPE_INTERPRETER::Write and FPVI_PR_CONFIG_SETUP::SetPinsIndependent
      VERBOSE_CHECK_CLOSE(pins, 60, VI.GetClampVmax(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, -60, VI.GetClampVmin(pins), 0.0);
    }

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Force", 3);
    VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType(pins));
    VERBOSE_CHECK_CLOSE(pins, FPVI_FV_DEF, VI.GetForceV(pins), 0.0);
    VERBOSE_CHECK_CLOSE(pins, FPVI_VOLTAGE_MAX, VI.GetForceVRange(pins), 0.0);

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Measure", 3);
    VERBOSE_CHECK_CLOSE(pins, UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 0.0);
    VERBOSE_CHECK_CLOSE(pins, (isAllPinsFPVI(pins)) ? FPVI_SAMPLE_PERIOD_DEF : QFVI_SAMPLE_PERIOD_MINIMUM_R, VI.GetMeasureDelay(pins), 0.0);
    VERBOSE_CHECK_CLOSE(pins, FPVI_MEASURE_FILTER_FREQUENCY_DEF, VI.GetMeasureFilterFrequency(pins), 0.0);
    VERBOSE_CHECK_EQUAL(pins, VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
    VERBOSE_CHECK_CLOSE(pins, FPVI_IRANGE_DEF, VI.GetMeasureIRange(pins), 0.0);
    VERBOSE_CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
    VERBOSE_CHECK_EQUAL(pins, FPVI_MEASURE_SAMPLES_DEF, VI.GetMeasureSamples(pins));
    VERBOSE_CHECK_CLOSE(pins, FPVI_MVRANGE_DEF, VI.GetMeasureVRange(pins), 0.0);
    if (isInitialized) {
      // user cannot set meas type to VI_MEASURE_UNDEFINED except by VI.Initialize
      VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_UNDEFINED, VI.GetMeasureType(pins));
    }

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Ripple (Modulation)", 3);
    VERBOSE_CHECK_EQUAL(pins, VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_RIPPLE_INVERTED, VI.GetRippleMode(pins));
    VERBOSE_CHECK_CLOSE(pins, FPVI_RIPPLE_GAIN_DEF, VI.GetRippleGain(pins), 0.0);

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Ammeter and Load Compensation", 3);
    VERBOSE_CHECK_EQUAL(pins, false, VI.GetAmmeterCompensationState(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
    VERBOSE_CHECK_CLOSE(pins, FPVI_COMP_DEF, VI.GetCompensationVCload(pins), 0.0);
    VERBOSE_CHECK_CLOSE(pins, FPVI_BANDWIDTH_DEF, VI.GetBandwidth(pins), 0.0);

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Waveform", 3);

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Transient Detect", 3);
    VERBOSE_CHECK_EQUAL(pins, false, VI.GetTransientEnable(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_V, VI.GetTransientType(pins));
    VERBOSE_CHECK_CLOSE(pins, FPVI_VOLTAGE_MAX, VI.GetTransientHighLimit(pins), 0.0);
    VERBOSE_CHECK_CLOSE(pins, FPVI_VOLTAGE_MIN, VI.GetTransientLowLimit(pins), 0.0);

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Sequence Definition", 3);

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Sequence Control", 3);

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Miscellaneous Instructions", 3);
    VERBOSE_CHECK_CLOSE(1.0, VI.GetTimeout(), 0.0);
    VERBOSE_CHECK_EQUAL(pins, VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
    VERBOSE_CHECK_CLOSE(pins, UTL_VOID_VALUE, VI.GetKelvinAlarmThreshold(pins), 0.0);
    VERBOSE_CHECK_CLOSE(pins, FPVI_RAILSV_BAL_MAX, VI.GetRailVmax(pins), 0.0);
    VERBOSE_CHECK_CLOSE(pins, FPVI_RAILSV_BAL_MIN, VI.GetRailVmin(pins), 0.0);
    VERBOSE_CHECK_EQUAL(pins, VI_RAILS_BALANCED, VI.GetRailsMode(pins));
    VERBOSE_CHECK_EQUAL(pins, true, VI.GetAutoRailsState(pins));
  }

  #define FPVI_CHECK_REGISTER(pins,reg,mask,offset,expected) { \
    if (isAllPinsFPVI(pins)) CHECK_REGISTER(pins,reg,mask,offset,expected); \
  }

  double constexpr AWG_TRG_TIMER_VAL_MIN(4e-6); // min wf sample period
  double constexpr AWG_TRG_TIMER_VAL_LSB(20e-9); // wf sample period step
  double constexpr FPVI_WF_SRATE_MIN(1.0 / (AWG_TRG_TIMER_VAL_MIN + AWG_TRG_TIMER_VAL_LSB * AWG_TRG_TIMER_VAL)); // ~2.98 Hz
  double constexpr FPVI_WF_SRATE_MAX(1.0 / AWG_TRG_TIMER_VAL_MIN); // 250kHz
  double constexpr FPVI_WF_SRATE_DEF(FPVI_WF_SRATE_MAX);
  unsigned constexpr FPVI_WF_LOOP_MAX(1+(AWG_NUM_LOOPS_LOOPS>>1));
  unsigned constexpr FPVI_WF_SAMPLES_MIN(2);
  unsigned constexpr FPVI_WF_SAMPLES_MAX(1+(AWG_NUM_POINTS_POINTS>>1));

  const double FVRange[] = {
     2.5,  // F2P5V,
     5.0,  // F5V,
    10.0,  // F10V,
    25.0,  // F25V,
    60.0,  // F60V,
    9999   // Last value
  };

  const double FIRange[] = {
    0.000005,  // F5UA
    0.00005,   // F50UA
    0.0005,    // F500UA
    0.005,     // F5MA
    0.05,      // F50MA
    0.5,       // F500MA
    5.0,       // F5A
    9999       // Last value
  };

  const double HwFullRange[] = {
     2.56,  // F2P5V,
     5.20,  // F5V,
    10.502, // F10V,
    25.6,   // F25V,
    61.44,  // F60V,
    0.00000563040, // F5UA
    0.0000563092,  // F50UA
    0.000563645,   // F500UA
    0.00569236,    // F5MA
    0.0568779,     // F50MA
    0.569287,      // F500MA
    5.69287,       // F5A
  };

  double getActualRange(const double range, const VI_FORCE_TYPE forceType, const int multiplier) {
    if (forceType == VI_FORCE_V) {
      for (int idx(0); FVRange[idx] < 9999; idx++) {
        double actualRange = FVRange[idx] * multiplier;
        if(range >= -actualRange && range <= actualRange)
          return actualRange;
      }
      return FPVI_FVRANGE_DEF;
    }

    for (int idx(0); FIRange[idx] < 9999; idx++) {
      double actualRange = FIRange[idx] * multiplier;
      if(range >= -actualRange && range <= actualRange)
        return actualRange;
    }
    return FPVI_IRANGE_DEF;
  }

  int getHWRangeIndex(const double range, const VI_FORCE_TYPE forceType) {
    if (forceType == VI_FORCE_V) {
      for (int idx(0); FVRange[idx] < 9999; idx++) {
        double actualRange = FVRange[idx];
        if(range >= -actualRange && range <= actualRange)
          return idx;
      }
      return 0;
    }

    const int hwFIStartIndex = 5;
    for (int idx(0); FIRange[idx] < 9999; idx++) {
      double actualRange = FIRange[idx];
      if(range >= -actualRange && range <= actualRange)
        return idx + hwFIStartIndex;
    }
    return 0 + hwFIStartIndex;
  }

  struct gangStackMultiplier { int gangMultiplier; int stackMultiplier; };

  class Waveform {
    public:
      Waveform(const VIWaveformTypeS type, const StringS &name, const PinML &pins, double startLevel, double endLevel, const unsigned samples, const unsigned loopCount, double forceValue, double range, const double sampleRate, const VIForceTypeS forceType, const gangStackMultiplier config = {1, 1})
        : type(type), name(name), pins(pins), startLevel(startLevel), endLevel(endLevel), samples(samples), loopCount(loopCount), forceValue(forceValue), range(range), sampleRate(sampleRate), forceType(forceType), multiplier((forceType == VI_FORCE_V) ? config.stackMultiplier : config.gangMultiplier)
      {
        if (multiplier == 0) std::cout << "multiplier should not be zero" << std::endl;
        startLevel *= multiplier;
        endLevel *= multiplier;
        forceValue *= multiplier;
        range *= multiplier;
      }

      ~Waveform(){};

      const StringS& getName() { return name; }

      virtual void setup() {
        const double minLevel(std::min(startLevel, endLevel));
        const double maxLevel(std::max(startLevel, endLevel));
        if (forceType == VI_FORCE_V && FPVI_VOLTAGE_MAX * multiplier >= range && FPVI_VOLTAGE_MAX * multiplier >= maxLevel && FPVI_VOLTAGE_MIN * multiplier <= minLevel) {
          VERBOSE(VI.ForceV(pins, forceValue, range));
        }
        else if (forceType == VI_FORCE_I && FPVI_CURRENT_MAX * multiplier >= range && FPVI_CURRENT_MAX * multiplier >= maxLevel && FPVI_CURRENT_MIN * multiplier <= minLevel) {
          VERBOSE(VI.SetClampsV(pins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
          VERBOSE(VI.ForceI(pins, forceValue, range));
        }
        else {
          std::cout << "Start or end values are not allowed to do force setup " << std::endl;
        }

        define();
        VERBOSE(VI.SetWaveformRange(name, range));
        VERBOSE(VI.SetWaveformSampleRate(name, sampleRate));
        VERBOSE(VI.SetWaveformLoopCount(name, loopCount));
        load();
      }

      void select() { VERBOSE(VI.SelectWaveform(name, pins)); }
      void start() { VERBOSE(VI.Gate(pins, VI_GATE_ON)); VERBOSE(VI.StartWaveform(pins)); }
      void stop() { VERBOSE(VI.StopWaveform(pins)); }
      void deleteWf() { VERBOSE(VI.DeleteWaveform(name)); }

      virtual void checkCache() {
        IMPORT_UT_CONTEXT();
        checkLevelCache();
        VERBOSE_CHECK_EQUAL(type, VI.GetWaveformType(name));
        VERBOSE_CHECK_EQUAL(forceType, VI.GetWaveformForceType(name));
        VERBOSE_CHECK_EQUAL(pins, samples, VI.GetWaveformSamples(name));
        VERBOSE_CHECK_EQUAL(pins, loopCount, VI.GetWaveformLoopCount(name));
        VERBOSE_CHECK_CLOSE(pins, getActualRange(range, forceType, multiplier), VI.GetWaveformRange(name, pins), EXACT_PRECISION);
        VERBOSE_CHECK_CLOSE(pins, (sampleRate == 0 ? FPVI_WF_SRATE_DEF : sampleRate), VI.GetWaveformSampleRate(name, pins), EXACT_PRECISION);
      }

      virtual void checkRegisterAfterPrepare() {
        IMPORT_UT_CONTEXT();
        FPVI_CHECK_REGISTER(pins, AWG_START, AWG_START_VAL, AWG_START_VAL_OFFSET, getAwgStartRegVal(startLevel, range) & AWG_START_VAL);
        FPVI_CHECK_REGISTER(pins, AWG_END, AWG_END_VAL, AWG_END_VAL_OFFSET, getAwgEndRegVal(endLevel, range) & AWG_END_VAL);
        FPVI_CHECK_REGISTER(pins, AWG_STEP_SZ, AWG_STEP_SZ_VAL, AWG_STEP_SZ_VAL_OFFSET, getAwgStepSzRegVal(startLevel, endLevel, range));
        FPVI_CHECK_REGISTER(pins, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS, AWG_NUM_POINTS_POINTS_OFFSET, getAwgNumPointsRegVal());
        if (loopCount != 0)
          FPVI_CHECK_REGISTER(pins, AWG_NUM_LOOPS, AWG_NUM_LOOPS_LOOPS, AWG_NUM_LOOPS_LOOPS_OFFSET, loopCount);
        FPVI_CHECK_REGISTER(pins, AWG_TRG_TIMER, AWG_TRG_TIMER_VAL, AWG_TRG_TIMER_VAL_OFFSET, getAwgTrgTimerRegVal(sampleRate));
        FPVI_CHECK_REGISTER(pins, AWG_CSR, AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET, (loopCount == 0 ? 0 : 1));
        FPVI_CHECK_REGISTER(pins, AWG_CSR, AWG_CSR_TYPE, AWG_CSR_TYPE_OFFSET, getAwgCsrTypeRegVal());
        FPVI_CHECK_REGISTER(pins, AWG_CSR, AWG_CSR_TR_SRC, AWG_CSR_TR_SRC_OFFSET, 0); // 0:cpu trigger
      }

      virtual void checkRegisterAfterStart() {
        IMPORT_UT_CONTEXT();
        FPVI_CHECK_REGISTER(pins, AWG_CSR, AWG_CSR_ARM, AWG_CSR_ARM_OFFSET, 1); // 1: ready to start
        FPVI_CHECK_REGISTER(pins, AWG_CSR, AWG_CSR_RUN, AWG_CSR_RUN_OFFSET, 1); // 1: AWG has been started
      }

      virtual void checkRegisterAfterStop() {
        IMPORT_UT_CONTEXT();
        FPVI_CHECK_REGISTER(pins, AWG_CSR, AWG_CSR_RUN, AWG_CSR_RUN_OFFSET, 0); // 0: AWG has not been started
      }
      
    protected:
      const VIWaveformTypeS type;
      const StringS name;
      const PinML pins;
      const unsigned samples;
      const unsigned loopCount;
      const double sampleRate;
      const VIForceTypeS forceType;
      const int multiplier;
      double startLevel;
      double endLevel;
      double forceValue;
      double range;

      void debug() const {
        std::cout << "[debug] Waveform::debug"
          ", type," << type <<
          ", name," << name <<
          ", pins," << pins <<
          ", samples," << samples <<
          ", loopCount," << loopCount <<
          ", sampleRate," << sampleRate <<
          ", forceType," << forceType <<
          ", multiplier," << multiplier <<
          ", startLevel," << startLevel <<
          ", endLevel," << endLevel <<
          ", forceValue," << forceValue <<
          ", range," << range << "\n";
      }

      virtual void define() const = 0;
      virtual void checkLevelCache() const = 0;
      virtual unsigned getAwgStepSzRegVal(const double startLevel, const double endLevel, const double forceRange) const = 0;
      virtual unsigned getAwgNumPointsRegVal() const = 0;

      void load() {
        VERBOSE(VI.LoadWaveform(name));
      }

      unsigned getAwgStartRegVal(double startValue, double forceRange) {
        startValue /= multiplier;
        forceRange /= multiplier;
        return round(startValue/AWG_START_VAL_LSB_arr[getHWRangeIndex(forceRange, forceType)]);
      }
  
      unsigned getAwgEndRegVal(double endValue, double forceRange) {
        endValue /= multiplier;
        forceRange /= multiplier;
        return round(endValue/AWG_END_VAL_LSB_arr[getHWRangeIndex(forceRange, forceType)]);
      }

      unsigned getAwgTrgTimerRegVal(double sampleRate) {
        if (sampleRate == 0) {
          sampleRate = FPVI_WF_SRATE_DEF;
        }
        else if (sampleRate < FPVI_WF_SRATE_MIN) {
          sampleRate = FPVI_WF_SRATE_MIN; // ~2.98Hz
        }
        else if (sampleRate > FPVI_WF_SRATE_MAX) {
          sampleRate = FPVI_WF_SRATE_MAX; // 250Khz
        }

        return (static_cast<unsigned>(static_cast<int>(((1 / sampleRate) - AWG_TRG_TIMER_VAL_MIN) / AWG_TRG_TIMER_VAL_LSB)) << AWG_TRG_TIMER_VAL_OFFSET);
      }

      unsigned getAwgCsrTypeRegVal() {
        switch(type) {
          case VI_WAVEFORM_RAMP:
            return 0; // 00
          case VI_WAVEFORM_SINE:
            return 1; // 01
          case VI_WAVEFORM_ARBITRARY:
            return 2; // 10
          case VI_WAVEFORM_TRIANGLE:
            return 3; // 11
          default:
            return 0;
        }
      }
  };

  class RampWaveform : public Waveform {
    public:
      RampWaveform(const StringS &name, const PinML &pins, double startLevel, double stopLevel, const unsigned samples, const unsigned loopCount, double forceValue, double range, const double sampleRate, const VIForceTypeS forceType, const gangStackMultiplier config = {1, 1})
        : Waveform(VI_WAVEFORM_RAMP, name, pins, startLevel, stopLevel, samples, loopCount, forceValue, range, sampleRate, forceType, config) {}

    protected:
      void define() const {  
        VERBOSE(VI.DefineRampWaveform(name, pins, startLevel, endLevel, samples, forceType));
      }

      void checkLevelCache() const {
        IMPORT_UT_CONTEXT();
        VERBOSE_CHECK_CLOSE(pins, startLevel, VI.GetRampWaveformStartLevel(name), EXACT_PRECISION);
        VERBOSE_CHECK_CLOSE(pins, endLevel, VI.GetRampWaveformStopLevel(name),  EXACT_PRECISION);
      }

      unsigned getAwgStepSzRegVal(double startLevel, double endLevel, double forceRange) const {
        startLevel /= multiplier;
        endLevel /= multiplier;
        forceRange /= multiplier;
        return round(((endLevel-startLevel)/(samples-1))/AWG_STEP_SZ_VAL_LSB_arr[getHWRangeIndex(forceRange, forceType)]);
      }

      unsigned getAwgNumPointsRegVal() const {
        return samples;
      }
  };
  
  class TriangleWaveform : public Waveform {
    public:
      TriangleWaveform(const StringS &name, const PinML &pins, const double startLevel, const double peakLevel, const unsigned samples, const unsigned loopCount, const double forceValue, const double range, const double sampleRate, const VIForceTypeS forceType, const gangStackMultiplier config = {1, 1})
        : Waveform(VI_WAVEFORM_TRIANGLE, name, pins, startLevel, peakLevel, samples, loopCount, forceValue, range, sampleRate, forceType, config) {}
  
    protected:
      void define() const {  
        VERBOSE(VI.DefineTriangleWaveform(name, pins, startLevel, endLevel, samples, forceType));
      }
  
      void checkLevelCache() const {
        IMPORT_UT_CONTEXT();
        VERBOSE_CHECK_CLOSE(pins, startLevel, VI.GetTriangleWaveformStartLevel(name), EXACT_PRECISION);
        VERBOSE_CHECK_CLOSE(pins, endLevel, VI.GetTriangleWaveformPeakLevel(name),  EXACT_PRECISION);
      }

      unsigned getAwgStepSzRegVal(double startLevel, double endLevel, double forceRange) const {
        startLevel /= multiplier;
        endLevel /= multiplier;
        forceRange /= multiplier;
        return round(((endLevel-startLevel)/(samples/2))/AWG_STEP_SZ_VAL_LSB_arr[getHWRangeIndex(forceRange, forceType)]);
      }

      unsigned getAwgNumPointsRegVal() const {
        return round(samples/2);
      }
  };

  class ArbitraryWaveform : public Waveform {
    public:
      struct WFData {
        unsigned getSize() const { return vals.size(); }

        void multiply(int multiplier) {
          const unsigned numData(vals.size());
          for (unsigned i(0); i < numData; ++i) {
            vals[i] *= multiplier;
          }

          min *= multiplier;
          max *= multiplier;
        }

        std::vector<double> vals;
        double min;
        double max;
      };

      ArbitraryWaveform(const StringS &name, const PinML &pins, const WFData &data, const unsigned samples, const unsigned loopCount, double forceValue, double range, const double sampleRate, const VIForceTypeS forceType, const gangStackMultiplier config = {1, 1})
        : Waveform(VI_WAVEFORM_ARBITRARY, name, pins, 0, data.getSize(), data.getSize(), loopCount, forceValue, range, sampleRate, forceType, config), data(data) {
        if (multiplier == 0) std::cout << "multiplier should not be zero" << std::endl;

        // overwrite, different definition when using arbi wf
        startLevel = 0;
        endLevel = samples;

        if (multiplier > 1) {
          this->data.multiply(multiplier);
        }
      }

      const std::vector<double> &getData() const { return data.vals; }

      virtual void setup() {
        const double minLevel(data.min);
        const double maxLevel(data.max);
        if (forceType == VI_FORCE_V && FPVI_VOLTAGE_MAX * multiplier >= range && FPVI_VOLTAGE_MAX * multiplier >= maxLevel && FPVI_VOLTAGE_MIN * multiplier <= minLevel) {
          VERBOSE(VI.ForceV(pins, forceValue, range));
        }
        else if (forceType == VI_FORCE_I && FPVI_CURRENT_MAX * multiplier >= range && FPVI_CURRENT_MAX * multiplier >= maxLevel && FPVI_CURRENT_MIN * multiplier <= minLevel) {
          VERBOSE(VI.SetClampsV(pins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
          VERBOSE(VI.ForceI(pins, forceValue, range));
        }
        else {
          std::cout << "Start or end values are not allowed to do force setup " << std::endl;
        }

        define();
        VERBOSE(VI.SetWaveformRange(name, range));
        VERBOSE(VI.SetWaveformSampleRate(name, sampleRate));
        VERBOSE(VI.SetWaveformLoopCount(name, loopCount));

        const unsigned size = data.getSize();
        const std::vector<double> &vals(data.vals);
        FloatS1D wfData(size, 0);
        for (unsigned i(0); i < size; ++i) {
          wfData[i] = vals[i];
        }

        VERBOSE(VI.LoadWaveform(name, FloatM1D(wfData)));
      }

      virtual void checkRegisterAfterPrepare() {
        IMPORT_UT_CONTEXT();
        FPVI_CHECK_REGISTER(pins, AWG_START, AWG_START_VAL, AWG_START_VAL_OFFSET, 0 & AWG_START_VAL);
        FPVI_CHECK_REGISTER(pins, AWG_END, AWG_END_VAL, AWG_END_VAL_OFFSET, (data.getSize() - 1) & AWG_END_VAL);
        FPVI_CHECK_REGISTER(pins, AWG_STEP_SZ, AWG_STEP_SZ_VAL, AWG_STEP_SZ_VAL_OFFSET, 1);
        FPVI_CHECK_REGISTER(pins, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS, AWG_NUM_POINTS_POINTS_OFFSET, getAwgNumPointsRegVal());
        if (loopCount != 0)
          FPVI_CHECK_REGISTER(pins, AWG_NUM_LOOPS, AWG_NUM_LOOPS_LOOPS, AWG_NUM_LOOPS_LOOPS_OFFSET, loopCount);
        FPVI_CHECK_REGISTER(pins, AWG_TRG_TIMER, AWG_TRG_TIMER_VAL, AWG_TRG_TIMER_VAL_OFFSET, getAwgTrgTimerRegVal(sampleRate));
        FPVI_CHECK_REGISTER(pins, AWG_CSR, AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET, (loopCount == 0 ? 0 : 1));
        FPVI_CHECK_REGISTER(pins, AWG_CSR, AWG_CSR_TYPE, AWG_CSR_TYPE_OFFSET, getAwgCsrTypeRegVal());
        FPVI_CHECK_REGISTER(pins, AWG_CSR, AWG_CSR_TR_SRC, AWG_CSR_TR_SRC_OFFSET, 0); // 0:cpu trigger
      }

    protected:
      virtual void define() const {
        VERBOSE(VI.DefineWaveform(name, pins, forceType));
      }

      void checkLevelCache() const {}
      unsigned getAwgStepSzRegVal(double startLevel, double endLevel, double forceRange) const { return 1; }
      unsigned getAwgNumPointsRegVal() const { return data.getSize(); };

    private:
      WFData data;
  };

  class SineWaveform : public Waveform {
    public:
      SineWaveform(const StringS &name, const PinML &pins, const double amplitude, const double offset, const double frequency, const double phase, const unsigned samples, const unsigned loopCount, double forceValue, double range, const VIForceTypeS forceType, const gangStackMultiplier config = {1, 1})
        : Waveform(VI_WAVEFORM_SINE, name, pins, 0, 1023, samples, loopCount, forceValue, range, 0, forceType, config), amplitude(amplitude), offset(offset), frequency(frequency), phase(phase)
      {}

    protected:
      void define() const {  
        VERBOSE(VI.DefineSineWaveform(name, pins, amplitude, offset, frequency, phase, samples, forceType));
      }

      virtual void setup() {
        const double posLevel = offset + amplitude;
        const double negLevel = offset - amplitude;
        const double minLevel(std::min(posLevel, negLevel));
        const double maxLevel(std::max(posLevel, negLevel));

        if (forceType == VI_FORCE_V && FPVI_VOLTAGE_MAX * multiplier >= range && FPVI_VOLTAGE_MAX * multiplier >= maxLevel && FPVI_VOLTAGE_MIN * multiplier <= minLevel) {
          VERBOSE(VI.ForceV(pins, forceValue, range));
        }
        else if (forceType == VI_FORCE_I && FPVI_CURRENT_MAX * multiplier >= range && FPVI_CURRENT_MAX * multiplier >= maxLevel && FPVI_CURRENT_MIN * multiplier <= minLevel) {
          VERBOSE(VI.SetClampsV(pins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
          VERBOSE(VI.ForceI(pins, forceValue, range));
        }
        else {
          std::cout << "Start or end values are not allowed to do force setup " << std::endl;
        }

        define();
        VERBOSE(VI.SetWaveformRange(name, range));
        VERBOSE(VI.SetWaveformSampleRate(name, sampleRate));
        VERBOSE(VI.SetWaveformLoopCount(name, loopCount));
        load();
      }

      virtual void checkRegisterAfterPrepare() {
        IMPORT_UT_CONTEXT();
        const bool useTable = (samples >= 4) && (samples <= FPVI_WF_SINE_SAMPLES) && (FPVI_WF_SINE_SAMPLES % samples == 0);
        const bool isArbitrary = (offset != 0.0) || (!useTable);
        const int sampleRate = frequency * samples;

        auto amp2RegVal = [] (double amplitude, double range, VI_FORCE_TYPE forceType, int multiplier) -> unsigned {
          const int index = getHWRangeIndex(range / multiplier, forceType);
          const double fullRange = HwFullRange[index];
          const double dVal = (fullRange == 0.0) ? 0.0 : (0x10000 * (amplitude / multiplier / fullRange));
          const unsigned iVal = static_cast<unsigned>(static_cast<int>(dVal));
          return iVal;
        };

        if (isArbitrary) {
          FPVI_CHECK_REGISTER(pins, AWG_START, AWG_START_VAL, AWG_START_VAL_OFFSET, 0 & AWG_START_VAL);
          FPVI_CHECK_REGISTER(pins, AWG_END, AWG_END_VAL, AWG_END_VAL_OFFSET, (samples - 1) & AWG_END_VAL);
          FPVI_CHECK_REGISTER(pins, AWG_STEP_SZ, AWG_STEP_SZ_VAL, AWG_STEP_SZ_VAL_OFFSET, 1);
          FPVI_CHECK_REGISTER(pins, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS, AWG_NUM_POINTS_POINTS_OFFSET, getAwgNumPointsRegVal());
          if (loopCount != 0)
            FPVI_CHECK_REGISTER(pins, AWG_NUM_LOOPS, AWG_NUM_LOOPS_LOOPS, AWG_NUM_LOOPS_LOOPS_OFFSET, loopCount);
          FPVI_CHECK_REGISTER(pins, AWG_TRG_TIMER, AWG_TRG_TIMER_VAL, AWG_TRG_TIMER_VAL_OFFSET, getAwgTrgTimerRegVal(sampleRate));
          FPVI_CHECK_REGISTER(pins, AWG_CSR, AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET, (loopCount == 0 ? 0 : 1));
          FPVI_CHECK_REGISTER(pins, AWG_CSR, AWG_CSR_TYPE, AWG_CSR_TYPE_OFFSET, 2);
          FPVI_CHECK_REGISTER(pins, AWG_CSR, AWG_CSR_TR_SRC, AWG_CSR_TR_SRC_OFFSET, 0); // 0:cpu trigger
        }
        else {
          const int awgStart = [] (double phase, unsigned length) -> int {
              constexpr double PI(M_PI);
              return static_cast<unsigned>(static_cast<int>(phase * length / (2 * PI)));
            } (phase, FPVI_WF_SINE_SAMPLES);

          FPVI_CHECK_REGISTER(pins, AWG_START, AWG_START_VAL, AWG_START_VAL_OFFSET, awgStart & AWG_START_VAL);
          FPVI_CHECK_REGISTER(pins, AWG_END, AWG_END_VAL, AWG_END_VAL_OFFSET, FPVI_WF_SINE_INDEX_DEF & AWG_END_VAL);
          FPVI_CHECK_REGISTER(pins, AWG_STEP_SZ, AWG_STEP_SZ_VAL, AWG_STEP_SZ_VAL_OFFSET, FPVI_WF_SINE_SAMPLES / samples);
          FPVI_CHECK_REGISTER(pins, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS, AWG_NUM_POINTS_POINTS_OFFSET, getAwgNumPointsRegVal());
          FPVI_CHECK_REGISTER(pins, AWG_AMPL, AWG_AMPL_VAL, AWG_AMPL_VAL_OFFSET, amp2RegVal(amplitude, range, forceType, multiplier));
          if (loopCount != 0)
            FPVI_CHECK_REGISTER(pins, AWG_NUM_LOOPS, AWG_NUM_LOOPS_LOOPS, AWG_NUM_LOOPS_LOOPS_OFFSET, loopCount);
          FPVI_CHECK_REGISTER(pins, AWG_TRG_TIMER, AWG_TRG_TIMER_VAL, AWG_TRG_TIMER_VAL_OFFSET, getAwgTrgTimerRegVal(sampleRate));
          FPVI_CHECK_REGISTER(pins, AWG_CSR, AWG_CSR_NUM_LOOPS_EN, AWG_CSR_NUM_LOOPS_EN_OFFSET, (loopCount == 0 ? 0 : 1));
          FPVI_CHECK_REGISTER(pins, AWG_CSR, AWG_CSR_TYPE, AWG_CSR_TYPE_OFFSET, getAwgCsrTypeRegVal());
          FPVI_CHECK_REGISTER(pins, AWG_CSR, AWG_CSR_TR_SRC, AWG_CSR_TR_SRC_OFFSET, 0); // 0:cpu trigger
        }

        FPVI_CHECK_REGISTER(pins, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS, AWG_NUM_POINTS_POINTS_OFFSET, getAwgNumPointsRegVal());
      }

      void checkLevelCache() const {}
      unsigned getAwgStepSzRegVal(double startLevel, double endLevel, double forceRange) const { return 1; }
      unsigned getAwgNumPointsRegVal() const {
        return samples;
      }

      void debug() const {
        Waveform::debug();
        std::cout << "[debug] SineWaveform::debug"
          ", amplitude," << amplitude <<
          ", offset," << offset <<
          ", frequency," << frequency <<
          ", phase," << phase << "\n";
      }

    private:
      double amplitude;
      double offset;
      double frequency;
      double phase;
  };

#ifdef UNUSED_CODE
  bool checkClose(double expected, double actual, double tolerance) {
    double tol(fabs(tolerance) * getGuardBand());
    double lo(expected - tol);
    double hi(expected + tol);
    bool pass((std::isnan(expected) && std::isnan(actual)) ||
              (lo <= actual) && (actual <= hi));

    if (!pass || verboseLevel() >= 4) {
      dprintf("   %14s%14s%10s%5s\n", "actual", "expected", "+/-", "P/F");
      dprintf("   %14s%14s%10s%5s\n", "------", "--------", "---", "---");
      dprintf("   %14.6g%14.6g%10.3e%5s\n\n", actual, expected, tol, passFail[pass]);
    }
    return pass;
  }
#endif
}

TEST(CheckResources)
{
  PrintTestName(IsCheckResources);

  UTL_RESOURCE_MANAGER *utlRsrcMgr(UTL_RESOURCE_MANAGER::instance());
  int descSize = utlRsrcMgr->GetDescriptorNum();
  if (verboseLevel() > 2)
    std::cout << "Descriptor count is " << descSize << std::endl;
  std::vector<RsrcDescByHwType> rsrcDescsByHwType {"FPVI", "QFVI"};
  int rdx(rsrcDescsByHwType.size());
  for (int ddx(0); rdx && ddx < descSize; ++ddx) {
    UTL_RESOURCE_DESCRIPTOR *rsrcDesc(utlRsrcMgr->GetDescriptorByIndex(ddx));
    for (auto &rsrcDescByHwType : rsrcDescsByHwType)
      if (!rsrcDescByHwType.rsrcDesc && rsrcDescByHwType.hwTypeName == rsrcDesc->GetResourceTypeName()) {
        rsrcDescByHwType.rsrcDesc = rsrcDesc; // 1 unique hwTypeName can only belong to 1 rsrcDesc
        --rdx;
      }
  }
  for (auto const &rsrcDescByHwType : rsrcDescsByHwType) {
    UTL_RESOURCE_DESCRIPTOR const *rsrcDesc(rsrcDescByHwType.rsrcDesc);
    if (!rsrcDesc)
      continue;
    int const rsrcSize(rsrcDesc->GetResourceNum());
    int const rsrcBase(rsrcDesc->GetFirstResource());
    if (verboseLevel() > 2)
      std::cout << rsrcDescByHwType.hwTypeName << " Descriptor, ResourceNum," << rsrcSize
                << ", NumChannelsPerBoard," << rsrcDesc->GetNumChannelsPerBoard()
                << ", FirstResource," << rsrcBase << std::endl;
    bool failed = false;
    for (int resource(rsrcBase); resource < rsrcBase + rsrcSize; ++resource) {
      bool valid;
      int slot(-1), channel(-1);
      utlRsrcMgr->GetSlotAndChannel(resource, slot, channel);
      int instance(utlRsrcMgr->GetInstance(resource));
      char const *rsrcName(utlRsrcMgr->GetResourceName(resource));
      Core::Resource tbRsrc(rsrcName, &valid);

      utl_PinSRec const &pinSRec(utl_PinSRec::Lookup(tbRsrc.getFirstResourceItem()));
      if (slot     != pinSRec.GetBoardSlot())    valid = false;
      if (channel  != pinSRec.GetBoardChannel()) valid = false;
      if (instance != pinSRec.GetInstance())     valid = false;

      Core::ResourceItem const &rItem(pinSRec.GetTesterBusResourceItem());
      int const instRelId(rItem.getInstrRelativeId());
      int cid(FPVI_MatrixDefines::calcChanId(instRelId));
      cid += (rItem.getInstrInfo().getInstanceIndex() * FPVI_MatrixDefines::ChanSize) + 1;

      if (verboseLevel() > 2) {
        std::cout <<"  " << std::setw(20) << std::left << rsrcName 
                  <<"  s" << std::right << std::setw(2) << slot <<"c" << channel <<"i" <<std::setw(3) <<instance
                  <<", cid," << std::setw(2) << cid
                  <<", rid," << std::setw(2) << instRelId
                  <<", pgid," << std::setw(5) << pinSRec.GetPgid()
                  <<", pinName," << pinSRec.GetPinName()
                  <<", tbRsrc," << tbRsrc;
      }
      if (!valid) {
        failed = true;
        if (verboseLevel() > 2) std::cout << " **NotValid";
      }
      if (verboseLevel() > 2) std::cout << std::endl;
    }
    VERBOSE_CHECK_FALSE(failed); //if (failed && verboseLevel() > 2) std::cout << "Check Resources is failed." << std::endl;
  }
}

TEST(TestSystem)
{
  PrintTestName(IsTestSystem && isAllPinsFPVI(allVi));

  // Test the SYS API's that return information specific to this instrument
  struct Test_SysInfo {
    int     slot;
    int     prefix;
    int     partNumber;
    StringS revision;
    int     variation;
  };

  // Test_SysInfo needs to match the unison_config
  std::vector<Test_SysInfo> const fpviSysInfo {
    {  3, 979, 2034, "GA", 0},
    {  4, 979, 2034, "AZ", 1},
    { 34, 979, 2034, "AZ", 0},
  };

  subTestHeader("GetHardwareType");
  for (auto const &fpviInfo : fpviSysInfo) {
    BoolS slotValid(false);
    StringS1D hwTypeS1D;
    VERBOSE(hwTypeS1D = SYS.GetHardwareType(fpviInfo.slot, slotValid));
    VERBOSE_CHECK_TRUE(slotValid);
    for (RStringS1DIter instr = hwTypeS1D.Begin(); ! instr.End(); ++instr) { // RStringS1DIter for read-only
      VERBOSE_CHECK_EQUAL("FPVI", *instr);
    }
    VERBOSE_CHECK_EQUAL(1, hwTypeS1D.GetSize());
  }

  subTestHeader("TesterBoardInfo");
  for (auto const &fpviInfo : fpviSysInfo) {
    BoolS slotValid(false);
    BoardInfoStruct boardInfo;
    VERBOSE(boardInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, fpviInfo.slot, slotValid));
    VERBOSE_CHECK_TRUE(slotValid);
    VERBOSE_CHECK_EQUAL("PHX_FPVI", boardInfo.PartName);
    VERBOSE_CHECK_EQUAL(fpviInfo.partNumber, boardInfo.PartNumber);
    VERBOSE_CHECK_EQUAL(fpviInfo.prefix, boardInfo.Prefix);
    VERBOSE_CHECK_EQUAL(fpviInfo.revision, boardInfo.Revision);
    VERBOSE_CHECK_EQUAL("0", boardInfo.SerialNumber);
    VERBOSE_CHECK_EQUAL(fpviInfo.variation, boardInfo.Variation);
  }
}

TEST(TestDefaults)
{
  PrintTestName(IsTestDefaults);

  // loops: 1st for POST_LOAD, 2nd for PROGRAM_START and 3rd for END_OF_TEST
  std::map<int, std::string> drvEvents{{UTL_DRIVER_EVENT_PROGRAM_POST_LOAD, "UTL_DRIVER_EVENT_PROGRAM_POST_LOAD"},
                                       {UTL_DRIVER_EVENT_PROGRAM_START, "UTL_DRIVER_EVENT_PROGRAM_START"},
                                       {UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD, "UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD"},
                                       {UTL_DRIVER_EVENT_END_OF_TEST, "UTL_DRIVER_EVENT_END_OF_TEST"}};
  for (auto const &eventItr : drvEvents) {
    subTestHeader("The following tests are running after process event " + eventItr.second);
    VERBOSE(drvMgr->ProcessEvent(static_cast<UTL_DRIVER_EVENT>(eventItr.first)));
    checkDefaults(allVi);
  }
}

namespace {
  PinM const pinMempty;
  PinM const pinMvoid(UTL_VOID);
  PinML const pinMLempty;
  PinML const pinMLvoid(UTL_VOID);
  FloatS const floatSvoid(UTL_VOID);
  FloatM const floatMvoid(UTL_VOID);
  FloatS1D const floatS1Dvoid(UTL_VOID);
  FloatM1D const floatM1Dvoid(UTL_VOID);
  FloatM2D const floatM2Dvoid(UTL_VOID);
  UnsignedM const unsignedMvoid(UTL_VOID);
  UnsignedM1D const unsignedM1Dvoid(UTL_VOID);
  StringS const stringSvoid(UTL_VOID);
}
TEST(NegativeUnsupported)
{
  PrintTestName(IsNegativeUnsupported);
  const VIMeasureTypeS unsupportedMeasureTypes[] = {VI_MEASURE_RAIL_MAX, VI_MEASURE_RAIL_MIN, VI_MEASURE_MS_HS, VI_MEASURE_MS_LS,
                                                    VI_MEASURE_MS_DIFF, VI_MEASURE_V_I, VI_MEASURE_GROUND, VI_MEASURE_THEVENIN,
                                                    VI_MEASURE_VDIFF, VI_MEASURE_VCHARGE, VI_MEASURE_V_SEQUENTIAL_CONTINUITY, VI_MEASURE_V_SEQUENTIAL_LEAKAGE};
  const PinML testPins("pin1ah + pin2ah");
  const unsigned numPins(testPins.GetNumPins());

  ////////////////////////////////////////////////////////////////////////////
  subTestHeader("Initialization");
  VERBOSE(VI.Initialize(pinMLvoid)); // noop
  VERBOSE(VI.Initialize(pinMLempty)); // noop

  ////////////////////////////////////////////////////////////////////////////
  subTestHeader("Ganging Configuration");

  subTestHeader("DisableDynamicGanging(PinML)", 3);
  VERBOSE(VI.DisableDynamicGanging(pinMLvoid)); // noop
  VERBOSE(VI.DisableDynamicGanging(pinMLempty)); // noop

  subTestHeader("EnableDynamicGanging(PinML)", 3);
  VERBOSE(VI.EnableDynamicGanging(pinMLvoid)); // noop
  VERBOSE(VI.EnableDynamicGanging(pinMLempty)); // noop

  subTestHeader("GetConfigI(PinM)", 3);
  VERBOSE(VI.GetConfigI(pinMvoid)); // noop
  VERBOSE(VI.GetConfigI(pinMempty)); // noop

  subTestHeader("GetConfigI(PinML)", 3);
  VERBOSE(VI.GetConfigI(pinMLvoid)); // noop
  VERBOSE(VI.GetConfigI(pinMLempty)); // noop

  subTestHeader("GetConfigMode(PinM)", 3);
  VERBOSE(VI.GetConfigMode(pinMvoid)); // noop
  VERBOSE(VI.GetConfigMode(pinMempty)); // noop

  subTestHeader("GetConfigMode(PinML)", 3);
  VERBOSE(VI.GetConfigMode(pinMLvoid)); // noop
  VERBOSE(VI.GetConfigMode(pinMLempty)); // noop

  subTestHeader("GetConfigV(PinM)", 3);
  VERBOSE(VI.GetConfigV(pinMvoid)); // noop
  VERBOSE(VI.GetConfigV(pinMempty)); // noop

  subTestHeader("GetConfigV(PinML)", 3);
  VERBOSE(VI.GetConfigV(pinMLvoid)); // noop
  VERBOSE(VI.GetConfigV(pinMLempty)); // noop

  subTestHeader("GetDynamicGangingEnable(PinM)", 3);
  VERBOSE(VI.GetDynamicGangingEnable(pinMvoid)); // noop
  VERBOSE(VI.GetDynamicGangingEnable(pinMempty)); // noop
  VERBOSE_CHECK_EQUAL(pin1ah, true, VI.GetDynamicGangingEnable(pin1ah));

  subTestHeader("GetDynamicGangingEnable(PinML)", 3);
  VERBOSE(VI.GetDynamicGangingEnable(pinMLvoid)); // noop
  VERBOSE(VI.GetDynamicGangingEnable(pinMLempty)); // noop
  VERBOSE_CHECK_EQUAL(viah, true, VI.GetDynamicGangingEnable(viah));

  const PinML illegalMasterPins("pin2ah + pin4ah");
  const PinML masterPins("pin1ah + pin3ah");
  {
    const PinML pin3ah("pin3ah");
    subTestHeader("SetConfig(PinML, FloatM, FloatM)", 3);
    VERBOSE(VI.SetConfig(pinMLvoid, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX)); // noop
    VERBOSE(VI.SetConfig(pinMLempty, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX)); // noop
    NEGATIVE(VI.SetConfig(pin1ah, floatMvoid, floatMvoid)); //Invalid parameters: Not a valid combination of MaxV and MaxI
    // pin1 - gang by 5
    NEGATIVE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 5)); //Invalid parameters: Not a valid combination of MaxV and MaxI.
    // pin1 - stack by 5
    NEGATIVE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 5, FPVI_CURRENT_MAX)); //Invalid parameters: Not a valid combination of MaxV and MaxI.
    // pin1 - gang by 2 & stack by 3
    NEGATIVE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX * 3)); //Invalid parameters: Not a valid combination of MaxV and MaxI.
    // pin1 - gang by 3 & stack by 2
    NEGATIVE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 3, FPVI_CURRENT_MAX * 2)); //Invalid parameters: Not a valid combination of MaxV and MaxI.

    // pin3 - gang by 3
    NEGATIVE(VI.SetConfig(pin3ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 3)); //Channel usage error - specified pin is not master channel of ganged group
    // pin3 - gang by 4
    NEGATIVE(VI.SetConfig(pin3ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 4)); //Channel usage error - specified pin is not master channel of ganged group
    // pin3 - stack by 3
    NEGATIVE(VI.SetConfig(pin3ah, FPVI_VOLTAGE_MAX * 3, FPVI_CURRENT_MAX)); //Channel usage error - specified pin is not master channel of ganged group
    // pin3 - stack by 4
    NEGATIVE(VI.SetConfig(pin3ah, FPVI_VOLTAGE_MAX * 4, FPVI_CURRENT_MAX)); //Channel usage error - specified pin is not master channel of ganged group
    // pin3 - gang by 2 & stack by 2
    NEGATIVE(VI.SetConfig(pin3ah, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX * 2)); //Channel usage error - specified pin is not master channel of ganged group

    // illegalMasterPins - gang by 2
    NEGATIVE(VI.SetConfig(illegalMasterPins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 2)); //Channel usage error - specified pin is not master channel of ganged group
    // illegalMasterPins - gang by 3
    NEGATIVE(VI.SetConfig(illegalMasterPins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 3)); //Channel usage error - specified pin is not master channel of ganged group
    // illegalMasterPins - gang by 4
    NEGATIVE(VI.SetConfig(illegalMasterPins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 4)); //Channel usage error - specified pin is not master channel of ganged group
    // illegalMasterPins - stack by 2
    NEGATIVE(VI.SetConfig(illegalMasterPins, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX)); //Channel usage error - specified pin is not master channel of ganged group
    // illegalMasterPins - stack by 3
    NEGATIVE(VI.SetConfig(illegalMasterPins, FPVI_VOLTAGE_MAX * 3, FPVI_CURRENT_MAX)); //Channel usage error - specified pin is not master channel of ganged group
    // illegalMasterPins - stack by 4
    NEGATIVE(VI.SetConfig(illegalMasterPins, FPVI_VOLTAGE_MAX * 4, FPVI_CURRENT_MAX)); //Channel usage error - specified pin is not master channel of ganged group
    // illegalMasterPins - gang by 2 & stack by 2
    NEGATIVE(VI.SetConfig(illegalMasterPins, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX * 2)); //Channel usage error - specified pin is not master channel of ganged group

    VIConfigModeM const configModevoidM(UTL_VOID);
    VIConfigModeM const configModePulseM(VI_CONFIG_PULSED);
    subTestHeader("SetConfig(PinML, FloatM, FloatM, VIConfigModeM)", 3);
    VERBOSE(VI.SetConfig(pinMvoid, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX, configModePulseM)); // noop
    VERBOSE(VI.SetConfig(pinMempty, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX, configModePulseM)); // noop
    NEGATIVE(VI.SetConfig(pin1ah, floatMvoid, floatMvoid, configModevoidM)); // Invalid parameters: Not a valid combination of MaxV and MaxI.

    // continuous mode: max current become 2.5A
    // pin1 - gang by 5
    NEGATIVE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_CONTINUOUS_MODE_MAX * 5, VI_CONFIG_CONTINUOUS)); //Invalid parameters: Not a valid combination of MaxV and MaxI.
    // pin1 - stack by 5
    NEGATIVE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 5, FPVI_CURRENT_CONTINUOUS_MODE_MAX, VI_CONFIG_CONTINUOUS)); //Invalid parameters: Not a valid combination of MaxV and MaxI.
    // pin1 - gang by 2 & stack by 3
    NEGATIVE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_CONTINUOUS_MODE_MAX * 3, VI_CONFIG_CONTINUOUS)); //Invalid parameters: Not a valid combination of MaxV and MaxI.
    // pin1 - gang by 3 & stack by 2
    NEGATIVE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 3, FPVI_CURRENT_CONTINUOUS_MODE_MAX * 2, VI_CONFIG_CONTINUOUS)); //Invalid parameters: Not a valid combination of MaxV and MaxI.

    // pin3 - gang by 3
    NEGATIVE(VI.SetConfig(pin3ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_CONTINUOUS_MODE_MAX * 3, VI_CONFIG_CONTINUOUS)); //Channel usage error - specified pin is not master channel of ganged group
    // pin3 - gang by 4
    NEGATIVE(VI.SetConfig(pin3ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_CONTINUOUS_MODE_MAX * 4, VI_CONFIG_CONTINUOUS)); //Channel usage error - specified pin is not master channel of ganged group
    // pin3 - stack by 3
    NEGATIVE(VI.SetConfig(pin3ah, FPVI_VOLTAGE_MAX * 3, FPVI_CURRENT_CONTINUOUS_MODE_MAX, VI_CONFIG_CONTINUOUS)); //Channel usage error - specified pin is not master channel of ganged group
    // pin3 - stack by 4
    NEGATIVE(VI.SetConfig(pin3ah, FPVI_VOLTAGE_MAX * 4, FPVI_CURRENT_CONTINUOUS_MODE_MAX, VI_CONFIG_CONTINUOUS)); //Channel usage error - specified pin is not master channel of ganged group
    // pin3 - gang by 2 & stack by 2
    NEGATIVE(VI.SetConfig(pin3ah, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_CONTINUOUS_MODE_MAX * 2, VI_CONFIG_CONTINUOUS)); //Channel usage error - specified pin is not master channel of ganged group

    // illegalMasterPins - gang by 2
    NEGATIVE(VI.SetConfig(illegalMasterPins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_CONTINUOUS_MODE_MAX * 2, VI_CONFIG_CONTINUOUS)); //Channel usage error - specified pin is not master channel of ganged group
    // illegalMasterPins - gang by 3
    NEGATIVE(VI.SetConfig(illegalMasterPins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_CONTINUOUS_MODE_MAX * 3, VI_CONFIG_CONTINUOUS)); //Channel usage error - specified pin is not master channel of ganged group
    // illegalMasterPins - gang by 4
    NEGATIVE(VI.SetConfig(illegalMasterPins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_CONTINUOUS_MODE_MAX * 4, VI_CONFIG_CONTINUOUS)); //Channel usage error - specified pin is not master channel of ganged group
    // illegalMasterPins - stack by 2
    NEGATIVE(VI.SetConfig(illegalMasterPins, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_CONTINUOUS_MODE_MAX, VI_CONFIG_CONTINUOUS)); //Channel usage error - specified pin is not master channel of ganged group
    // illegalMasterPins - stack by 3    
    NEGATIVE(VI.SetConfig(illegalMasterPins, FPVI_VOLTAGE_MAX * 3, FPVI_CURRENT_CONTINUOUS_MODE_MAX, VI_CONFIG_CONTINUOUS)); //Channel usage error - specified pin is not master channel of ganged group
    // illegalMasterPins - stack by 4    
    NEGATIVE(VI.SetConfig(illegalMasterPins, FPVI_VOLTAGE_MAX * 4, FPVI_CURRENT_CONTINUOUS_MODE_MAX, VI_CONFIG_CONTINUOUS)); //Channel usage error - specified pin is not master channel of ganged group
    // illegalMasterPins - gang by 2 & stack by 2
    NEGATIVE(VI.SetConfig(illegalMasterPins, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_CONTINUOUS_MODE_MAX * 2, VI_CONFIG_CONTINUOUS)); //Channel usage error - specified pin is not master channel of ganged group
  }

  subTestHeader("SetConfigIndependent(PinML)", 3);
  VERBOSE(VI.SetConfigIndependent(pinMLvoid)); // noop
  VERBOSE(VI.SetConfigIndependent(pinMLempty)); // noop
  NEGATIVE(VI.SetConfigIndependent(illegalMasterPins)); //noop

  // restore
  VERBOSE(VI.SetConfigIndependent(PinML("allVi")));

  ////////////////////////////////////////////////////////////////////////////
  subTestHeader("Connection");
  VIConnectMSModeM const connectMSModeMvoid(UTL_VOID);
  VIConnectMSModeM1D const connectMSModeM1Dvoid(UTL_VOID);
  VIGuardModeM const guardModeMvoid(UTL_VOID);
  VIGuardModeM1D const guardModeM1Dvoid(UTL_VOID);

  subTestHeader("Connect");
  {
    const VIConnectPathM pathVoidM(UTL_VOID);
    const VIConnectPathM pathInvalidM(static_cast<VI_CONNECT_PATH>(-1));
    const VIConnectPathM pathToDutM(VI_TO_DUT);
    const VIConnectModeM modeVoidM(UTL_VOID);
    const VIConnectModeM modeInvalidM(static_cast<VI_CONNECT_MODE>(-1));
    const VIConnectModeM modeLocalM(VI_MODE_LOCAL);
    const VIConnectModeM modeRemoveM(VI_MODE_REMOTE);

    subTestHeader("Connect(PinML, VIConnectPathM, VIConnectModeM)", 3);
    VERBOSE(VI.Connect(pinMLvoid, pathToDutM, modeLocalM)); // noop
    VERBOSE(VI.Connect(pinMLempty, pathToDutM, modeRemoveM)); // noop
    NEGATIVE(VI.Connect(testPins, pathVoidM, modeLocalM)); // Inconsistent pin and data sizes
    NEGATIVE(VI.Connect(testPins, pathInvalidM, modeLocalM)); // Inconsistent pin and data sizes
    NEGATIVE(VI.Connect(testPins, pathToDutM, modeVoidM)); // Inconsistent pin and data sizes
    NEGATIVE(VI.Connect(testPins, pathToDutM, modeInvalidM)); // Inconsistent pin and data sizes
    NEGATIVE(VI.Connect(testPins, VIConnectPathM(VI_TO_ABUS) , modeLocalM)); // Value out of range
    NEGATIVE(VI.Connect(testPins, VIConnectPathM(VI_LOOPBACK), modeRemoveM)); // Value out of range
    NEGATIVE(VI.Connect(testPins, pathToDutM, VIConnectModeM(VI_MODE_REMOTE_HIZ))); // Value out of range
    NEGATIVE(VI.Connect(testPins, pathToDutM, VIConnectModeM(VI_MODE_THROUGH))); // Value out of range
    NEGATIVE(VI.Connect(testPins, pathToDutM, VIConnectModeM(VI_MODE_DISCHARGE))); // Value out of range

    subTestHeader("Connect(PinML, VIConnectPathM1D, VIConnectModeM1D)", 3);
    NEGATIVE(VI.Connect(testPins, VIConnectPathM1D(numPins, UTL_VOID), VIConnectModeM1D(numPins, VI_MODE_LOCAL))); // Inconsistent pin and data sizes
    NEGATIVE(VI.Connect(testPins, VIConnectPathM1D(numPins, VI_TO_DUT), VIConnectModeM1D(numPins, UTL_VOID))); // Inconsistent pin and data sizes

    subTestHeader("ConnectDZ(PinML, VIConnectModeM)", 3);
    VERBOSE(VI.ConnectDZ(pinMLvoid, modeLocalM)); // noop
    VERBOSE(VI.ConnectDZ(pinMLempty, modeRemoveM)); // noop
    NEGATIVE(VI.ConnectDZ(testPins, pathVoidM)); // Inconsistent pin and data sizes

    subTestHeader("Disconnect(PinML)", 3);
    VERBOSE(VI.Disconnect(pinMLvoid)); // noop
    VERBOSE(VI.Disconnect(pinMLempty)); // noop

    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX));
    NEGATIVE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL)); // It is not allowed to connect while the pin is a slave pin.
    VERBOSE(VI.SetConfigIndependent(pin1ah));
  }

  subTestHeader("ConnectMS(PinML)", 3);
  VERBOSE(VI.ConnectMS(pinMLvoid)); // noop
  VERBOSE(VI.ConnectMS(pinMLempty)); // noop
  NEGATIVE(VI.ConnectMS(testPins)); // Property not found

  subTestHeader("ConnectMS(PinML, VIConnectMSModeM)", 3);
  VERBOSE(VI.ConnectMS(pinMLvoid, connectMSModeMvoid)); // noop
  VERBOSE(VI.ConnectMS(pinMLempty, connectMSModeMvoid)); // noop
  NEGATIVE(VI.ConnectMS(testPins, connectMSModeMvoid)); // Inconsistent pin and data sizes, property not found
  
  subTestHeader("ConnectMS(PinML, VIConnectMSModeM1D)", 3);
  VERBOSE(VI.ConnectMS(pinMLvoid, connectMSModeM1Dvoid)); // noop
  VERBOSE(VI.ConnectMS(pinMLempty, connectMSModeM1Dvoid)); // noop
  NEGATIVE(VI.ConnectMS(testPins, connectMSModeM1Dvoid)); // Inconsistent pin and data sizes, property not found

  subTestHeader("DisconnectMS(PinML)", 3);
  VERBOSE(VI.DisconnectMS(pinMLvoid)); // noop
  VERBOSE(VI.DisconnectMS(pinMLempty)); // noop
  NEGATIVE(VI.DisconnectMS(testPins)); // Property not found

  subTestHeader("Gate(PinML, VIGateStateM)", 3);
  const VIGateStateM invalidState(static_cast<VI_GATE_STATE>(-1));
  const VIGateStateM1D invalidStateM1D(numPins, invalidState);
  const VIGateStateM gateStateMvoid(UTL_VOID);
  const VIGateStateM1D gateStateM1Dvoid(UTL_VOID);
  VERBOSE(VI.Gate(pinMLvoid, gateStateMvoid));   // noop
  VERBOSE(VI.Gate(pinMLempty,  gateStateMvoid)); // noop
  NEGATIVE(VI.Gate(testPins,    gateStateMvoid));    // Inconsistent pin and data sizes.
  NEGATIVE(VI.Gate(testPins,    invalidState));      // Gate state is invalid.
  
  subTestHeader("Gate(PinML, VIGateStateM1D)", 3);
  VERBOSE(VI.Gate(pinMLvoid, gateStateM1Dvoid));   // noop
  VERBOSE(VI.Gate(pinMLempty,  gateStateM1Dvoid)); // noop
  NEGATIVE(VI.Gate(testPins,    gateStateM1Dvoid));    // Inconsistent pin and data sizes.
  NEGATIVE(VI.Gate(testPins,    invalidStateM1D));     // Gate state is invalid.

  subTestHeader("Gate on for pins which is in VI_MODE_VM", 3);
  VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_VM));
  NEGATIVE(VI.Gate(testPins, VI_GATE_ON)); // Not allowed to gate on while VI_MODE_VM
  VERBOSE(VI.Disconnect(testPins));

  subTestHeader("Gate on for pins pair with different config mode", 3);
  const PinML pin5ah("pin5ah");
  VERBOSE(VI.SetConfig(pin1ah, 120.0_V, 5_A, VI_CONFIG_CONTINUOUS)); // gang by 2 stack by 2
  VERBOSE(VI.SetConfig(pin5ah, 180.0_V, 2.5_A, VI_CONFIG_CONTINUOUS)); // gang by 3 for a different configuration
  VERBOSE(VI.Gate(pin5ah, VI_GATE_ON));
  NEGATIVE(VI.Gate(pin1ah, VI_GATE_ON)); // The paired pin is gate on with different ganging configuration in continuous mode
  VERBOSE(VI.Gate(pin5ah, VI_GATE_OFF_LOZ));
  NEGATIVE(VI.Gate(testPins, VI_GATE_ON)); // Slave pins are not allowed to be programmed.
  NEGATIVE(VI.Gate(testPins, VI_GATE_OFF_LOZ)); // Slave pins are not allowed to be programmed.
  VERBOSE(VI.SetConfigIndependent(pin1ah));
  VERBOSE(VI.SetConfigIndependent(pin5ah));

  subTestHeader("GetConnectMSMode(PinM)", 3);
  VERBOSE(VI.GetConnectMSMode(pinMvoid)); // noop
  VERBOSE(VI.GetConnectMSMode(pinMempty)); // noop
  VERBOSE_CHECK_EQUAL(pin1ah, UTL_VOID_VALUE, VI.GetConnectMSMode(pin1ah));

  subTestHeader("GetConnectMSMode(PinML)", 3);
  VERBOSE(VI.GetConnectMSMode(pinMLvoid)); // noop
  VERBOSE(VI.GetConnectMSMode(pinMLempty)); // noop
  VERBOSE_CHECK_EQUAL(viah, UTL_VOID_VALUE, VI.GetConnectMSMode(viah));

  subTestHeader("GetGateMode(PinM)", 3);
  VERBOSE(VI.GetGateMode(pinMvoid)); // noop
  VERBOSE(VI.GetGateMode(pinMempty)); // noop
  
  subTestHeader("GetGateMode(PinML)", 3);
  VERBOSE(VI.GetGateMode(pinMLvoid)); // noop
  VERBOSE(VI.GetGateMode(pinMLempty)); // noop

  subTestHeader("GetGateState(PinM)", 3);
  VERBOSE(VI.GetGateState(pinMvoid)); // noop
  VERBOSE(VI.GetGateState(pinMempty)); // noop

  subTestHeader("GetGateState(PinML)", 3);
  VERBOSE(VI.GetGateState(pinMLvoid)); // noop
  VERBOSE(VI.GetGateState(pinMLempty)); // noop

  subTestHeader("GetGateTime(PinM)", 3);
  VERBOSE(VI.GetGateTime(pinMvoid)); // noop
  VERBOSE(VI.GetGateTime(pinMempty)); // noop

  subTestHeader("GetGateTime(PinML)", 3);
  VERBOSE(VI.GetGateTime(pinMLvoid)); // noop
  VERBOSE(VI.GetGateTime(pinMLempty)); // noop

  subTestHeader("GetGuardDisconnectMode(PinM)", 3);
  VERBOSE(VI.GetGuardDisconnectMode(pinMvoid)); // noop
  VERBOSE(VI.GetGuardDisconnectMode(pinMempty)); // noop
  VERBOSE_CHECK_EQUAL(pin1ah, UTL_VOID_VALUE, VI.GetGuardDisconnectMode(pin1ah));

  subTestHeader("GetGuardDisconnectMode(PinML)", 3);
  VERBOSE(VI.GetGuardDisconnectMode(pinMLvoid)); // noop
  VERBOSE(VI.GetGuardDisconnectMode(pinMLempty)); // noop
  VERBOSE_CHECK_EQUAL(viah, UTL_VOID_VALUE, VI.GetGuardDisconnectMode(viah));

  subTestHeader("GetMSState(PinM)", 3);
  VERBOSE(VI.GetMSState(pinMvoid)); // noop
  VERBOSE(VI.GetMSState(pinMempty)); // noop
  VERBOSE_CHECK_EQUAL(pin1ah, UTL_VOID_VALUE, VI.GetMSState(pin1ah));

  subTestHeader("GetMSState(PinML)", 3);
  VERBOSE(VI.GetMSState(pinMLvoid)); // noop
  VERBOSE(VI.GetMSState(pinMLempty)); // noop
  VERBOSE_CHECK_EQUAL(viah, UTL_VOID_VALUE, VI.GetMSState(viah));

  subTestHeader("GetSwitchMode(PinM)", 3);
  VERBOSE(VI.GetSwitchMode(pinMvoid)); // noop
  VERBOSE(VI.GetSwitchMode(pinMempty)); // noop

  subTestHeader("GetSwitchMode(PinML)", 3);
  VERBOSE(VI.GetSwitchMode(pinMLvoid)); // noop
  VERBOSE(VI.GetSwitchMode(pinMLempty)); // noop

  subTestHeader("SetGateMode(PinML, VIGateModeM)", 3);
  VIGateModeM gateModeMvoid(UTL_VOID);
  VERBOSE(VI.SetGateMode(pinMLvoid, gateModeMvoid));
  VERBOSE(VI.SetGateMode(pinMLempty, gateModeMvoid));
  NEGATIVE(VI.SetGateMode(testPins, VI_GATE_AUTO_OFF)); // unsupported mode

  subTestHeader("SetGateMode(PinML, VIGateModeM1D)", 3);
  VIGateModeM1D gateModeM1Dvoid(UTL_VOID);
  VERBOSE(VI.SetGateMode(pinMLvoid, gateModeM1Dvoid));
  VERBOSE(VI.SetGateMode(pinMLempty, gateModeM1Dvoid));
  NEGATIVE(VI.SetGateMode(testPins, VIGateModeM1D(numPins, VI_GATE_AUTO_OFF))); // unsupported mode

  subTestHeader("SetGateTime(PinML, FloatM)", 3);
  VERBOSE(VI.SetGateTime(pinMLvoid, floatMvoid));
  VERBOSE(VI.SetGateTime(pinMLempty, floatMvoid));
  NEGATIVE(VI.SetGateTime(testPins, FPVI_GATE_TIME_MIN - std::numeric_limits<double>::epsilon())); // out of range
  NEGATIVE(VI.SetGateTime(testPins, FPVI_GATE_TIME_MAX + std::numeric_limits<double>::epsilon())); // out of range

  subTestHeader("SetGateTime(PinML, FloatM1D)", 3);
  VERBOSE(VI.SetGateTime(pinMLvoid, floatM1Dvoid));
  VERBOSE(VI.SetGateTime(pinMLempty, floatM1Dvoid));
  NEGATIVE(VI.SetGateTime(testPins, FloatM1D(numPins, FPVI_GATE_TIME_MIN - std::numeric_limits<double>::epsilon()))); // out of range
  NEGATIVE(VI.SetGateTime(testPins, FloatM1D(numPins, FPVI_GATE_TIME_MAX + std::numeric_limits<double>::epsilon()))); // out of range

  subTestHeader("SetGuardDisconnectMode(PinML, VIGuardModeM)", 3);
  VERBOSE(VI.SetGuardDisconnectMode(pinMLvoid, guardModeMvoid)); // noop
  VERBOSE(VI.SetGuardDisconnectMode(pinMLempty, guardModeMvoid)); // noop
  NEGATIVE(VI.SetGuardDisconnectMode(testPins, guardModeMvoid)); // Inconsistent pin and data sizes

  subTestHeader("SetGuardDisconnectMode(PinML, VIGuardModeM1D)", 3);
  VERBOSE(VI.SetGuardDisconnectMode(pinMLvoid, guardModeM1Dvoid)); // noop
  VERBOSE(VI.SetGuardDisconnectMode(pinMLempty, guardModeM1Dvoid)); // noop
  NEGATIVE(VI.SetGuardDisconnectMode(testPins, guardModeM1Dvoid)); // Inconsistent pin and data sizes

  subTestHeader("SetSwitchMode(PinML, VISwitchModeM)", 3);
  VISwitchModeM const switchModeMvoid(UTL_VOID);
  VERBOSE(VI.SetSwitchMode(pinMLvoid, switchModeMvoid)); // noop
  VERBOSE(VI.SetSwitchMode(pinMLempty, switchModeMvoid)); // noop 
  NEGATIVE(VI.SetSwitchMode(testPins, switchModeMvoid)); // Inconsistent pin and data sizes
  NEGATIVE(VI.SetSwitchMode(testPins, VI_SWITCH_HOT)); // Value out of range

  subTestHeader("SetSwitchMode(PinML, VISwitchModeM1D)", 3);
  VISwitchModeM1D const switchModeM1Dvoid(UTL_VOID);
  VERBOSE(VI.SetSwitchMode(pinMLvoid, switchModeM1Dvoid)); // noop
  VERBOSE(VI.SetSwitchMode(pinMLempty, switchModeM1Dvoid)); // noop 
  NEGATIVE(VI.SetSwitchMode(testPins, switchModeM1Dvoid)); // Inconsistent pin and data sizes
  NEGATIVE(VI.SetSwitchMode(testPins, VISwitchModeM1D(numPins, VI_SWITCH_HOT))); // Value out of range

  ////////////////////////////////////////////////////////////////////////////
  subTestHeader("Triggers");

  {
    UnitTestSetupObjects setupObjects("SyncTableBasic");
    VERBOSE_CHECK(setupObjects.Valid());

    VITriggerTypeS const viTriggerTypeSvoid(UTL_VOID);
    
    subTestHeader("ConnectMeasureTrigger(PinML, VITriggerTypeS, StringS)", 3);
    NEGATIVE(VI.ConnectMeasureTrigger(pinMLvoid, viTriggerTypeSvoid, stringSvoid)); // Failed to find valid sync
    NEGATIVE(VI.ConnectMeasureTrigger(pinMLempty, viTriggerTypeSvoid, stringSvoid)); // Failed to find valid sync
    NEGATIVE(VI.ConnectMeasureTrigger(pinMLvoid, viTriggerTypeSvoid, SyncRefTrigOutShared1ToallVi)); // IntM1D::op= Attempt to assign to array with no size, failed to find valid sync
    NEGATIVE(VI.ConnectMeasureTrigger(pinMLempty, viTriggerTypeSvoid, SyncRefTrigOutShared1ToallVi)); // IntM1D::op= Attempt to assign to array with no size, failed to find valid sync
    VERBOSE(VI.ConnectMeasureTrigger(testPins, viTriggerTypeSvoid, SyncRefTrigOutShared1ToallVi)); // noop
    NEGATIVE(VI.ConnectMeasureTrigger(testPins, VI_TRIGGER_GATE, SyncRefTrigOutShared1ToallVi)); // Measure trigger Type is not supported
    NEGATIVE(VI.ConnectMeasureTrigger(testPins, VI_TRIGGER_START, stringSvoid)); // Failed to find valid sync
    NEGATIVE(VI.ConnectMeasureTrigger(testPins, VI_TRIGGER_START, "SyncReferenceNotDefinedInSyncTable")); // Failed to find valid sync

    subTestHeader("DisconnectMeasureTrigger(PinML, VITriggerTypeS)", 3);
    VERBOSE(VI.DisconnectMeasureTrigger(pinMLvoid, viTriggerTypeSvoid)); // noop
    VERBOSE(VI.DisconnectMeasureTrigger(pinMLempty, viTriggerTypeSvoid)); // noop
    VERBOSE(VI.DisconnectMeasureTrigger(testPins, viTriggerTypeSvoid)); // noop
    NEGATIVE(VI.DisconnectMeasureTrigger(testPins, VI_TRIGGER_GATE)); // Measure trigger Type is not supported

    subTestHeader("ConnectSourceTrigger(PinML, VITriggerTypeS, StringS)", 3);
    NEGATIVE(VI.ConnectSourceTrigger(pinMLvoid, viTriggerTypeSvoid, stringSvoid)); // Failed to find valid sync
    NEGATIVE(VI.ConnectSourceTrigger(pinMLempty, viTriggerTypeSvoid, stringSvoid)); // Failed to find valid sync
    NEGATIVE(VI.ConnectSourceTrigger(pinMLvoid, viTriggerTypeSvoid, SyncRefTrigOutShared1ToallVi)); // IntM1D::op= Attempt to assign to array with no size, failed to find valid sync
    NEGATIVE(VI.ConnectSourceTrigger(pinMLempty, viTriggerTypeSvoid, SyncRefTrigOutShared1ToallVi)); // IntM1D::op= Attempt to assign to array with no size, failed to find valid sync
    NEGATIVE(VI.ConnectSourceTrigger(pinMLvoid, VI_TRIGGER_GATE, stringSvoid)); // Failed to find valid sync
    NEGATIVE(VI.ConnectSourceTrigger(pinMLempty, VI_TRIGGER_START, stringSvoid)); // Failed to find valid sync
    NEGATIVE(VI.ConnectSourceTrigger(pinMLempty, VI_TRIGGER_STEP, stringSvoid)); // Failed to find valid sync
    NEGATIVE(VI.ConnectSourceTrigger(pinMLvoid, VI_TRIGGER_GATE, SyncRefTrigOutShared1ToallVi)); // IntM1D::op= Attempt to assign to array with no size, failed to find valid sync
    NEGATIVE(VI.ConnectSourceTrigger(pinMLempty, VI_TRIGGER_START, SyncRefTrigOutShared1ToallVi)); // IntM1D::op= Attempt to assign to array with no size, failed to find valid sync
    NEGATIVE(VI.ConnectSourceTrigger(pinMLvoid, VI_TRIGGER_START, SyncRefTrigOutShared1ToallVi)); // IntM1D::op= Attempt to assign to array with no size, failed to find valid sync
    NEGATIVE(VI.ConnectSourceTrigger(testPins, viTriggerTypeSvoid, stringSvoid)); // Failed to find valid sync
    VERBOSE(VI.ConnectSourceTrigger(testPins, viTriggerTypeSvoid, SyncRefTrigOutShared1ToallVi)); // noop
    NEGATIVE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_START, stringSvoid)); // Failed to find valid sync
    NEGATIVE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_STEP, "SyncReferenceNotDefinedInSyncTable")); // Failed to find valid sync

    subTestHeader("DisconnectSourceTrigger(PinML, VITriggerTypeS)", 3);
    VERBOSE(VI.DisconnectSourceTrigger(pinMLvoid, viTriggerTypeSvoid)); // noop
    VERBOSE(VI.DisconnectSourceTrigger(pinMLempty, viTriggerTypeSvoid)); // noop
    VERBOSE(VI.DisconnectSourceTrigger(testPins, viTriggerTypeSvoid)); // noop
  }

  subTestHeader("GetMeasureTriggerDelay(PinM)", 3);
  NEGATIVE(VI.GetMeasureTriggerDelay(pinMvoid)); // FloatM1D::op[] Attempt to index beyond array
  NEGATIVE(VI.GetMeasureTriggerDelay(pinMempty)); // FloatM1D::op[] Attempt to index beyond array
  VERBOSE_CHECK_CLOSE(pin1ah, UTL_VOID_VALUE, VI.GetMeasureTriggerDelay(pin1ah), 0.0);

  subTestHeader("GetMeasureTriggerDelay(PinML)", 3);
  VERBOSE_CHECK_CLOSE(pinMLvoid, 0, VI.GetMeasureTriggerDelay(pinMLvoid), 0.0);
  VERBOSE_CHECK_CLOSE(pinMLempty, 0, VI.GetMeasureTriggerDelay(pinMLempty), 0.0);
  VERBOSE_CHECK_CLOSE(testPins, UTL_VOID_VALUE, VI.GetMeasureTriggerDelay(testPins), 0.0);

  subTestHeader("SetMeasureTriggerDelay(PinML, FloatM)", 3);
  VERBOSE(VI.SetMeasureTriggerDelay(pinMLvoid, floatMvoid)); // noop
  VERBOSE(VI.SetMeasureTriggerDelay(pinMLempty, floatMvoid)); // noop
  NEGATIVE(VI.SetMeasureTriggerDelay(testPins, floatMvoid)); // Property not found

  subTestHeader("SetMeasureTriggerDelay(PinML, FloatM1D)", 3);
  VERBOSE(VI.SetMeasureTriggerDelay(pinMLvoid, floatM1Dvoid)); // noop
  VERBOSE(VI.SetMeasureTriggerDelay(pinMLempty, floatM1Dvoid)); // noop
  NEGATIVE(VI.SetMeasureTriggerDelay(testPins, floatM1Dvoid)); // Property not found

  ////////////////////////////////////////////////////////////////////////////
  { subTestHeader("Clamps");
    const double lsb5A = 5.693/0xFFF;
    const double lsb60V = 62.53/0xFFF;

    //ClampI
    struct CITest {
      const char* id;
      const PinML pins;
      const double clampMin;
      const double clampMax;
      const double measureIRange;
      const int gang; // current
      const int stack; // voltage
      const VI_CONFIG_MODE configType; //VI_CONFIG_PULSED VI_CONFIG_CONTINUOUS
    };
    //get max and min with PinM and Pin ML
    std::vector<CITest> const testsI {
      //id                          pins           clampMin     clampMax     measureIRange  gang  stack  configType 
      {"5A min - LSB/2"           , pin1ah      , -5-lsb5A/2  , 5          , 5            , 1   , 1    , VI_CONFIG_PULSED}, // Min Clamp out of range
      {"5A max + LSB/2"           , pin1ah      , -5          , 5+lsb5A/2  , 5            , 1   , 1    , VI_CONFIG_PULSED}, // Max Clamp out of range
      {"5A max 0 - LSB/2"         , pin1ah      , -5          , 0-lsb5A/2  , 5            , 1   , 1    , VI_CONFIG_PULSED}, // Max Clamp out of range on the lower end
      {"5A min 0 + LSB/2"         , pin1ah      ,  0+lsb5A/2  , 5          , 5            , 1   , 1    , VI_CONFIG_PULSED}, // Min Clamp out of range on the lower end
      {"5A max and min both 0"    , pin1ah      ,  0          , 0          , 5            , 1   , 1    , VI_CONFIG_PULSED}, // Both clamps equal to 0
      {"2.5A over max continuous" , pin1ah      , -0.75       , 3          , 2.5          , 1   , 1    , VI_CONFIG_CONTINUOUS}, // Max out of range for continuous
      {"2.5A over min continuous" , pin1ah      , -2.6        , 2.5        , 2.5          , 1   , 1    , VI_CONFIG_CONTINUOUS}, // Min out of range for continuous
      {"gang2 stack1 continuous"  , pin1ah      , -7          , 11         , 10           , 2   , 1    , VI_CONFIG_PULSED}, // Max out of range for continuous 2 gang
      {"gang2 stack1 continuous"  , pin1ah      , -7          , 7          , 5            , 2   , 1    , VI_CONFIG_CONTINUOUS}, // Min out of range for continuous 2 gang
      {"gang2 stack2 pulsed"      , pin1ah      , -7          , 11         , 10           , 2   , 2    , VI_CONFIG_PULSED}, // Max out of range for pulsed 2 gang 2 stack
      {"gang2 stack2 continuous"  , pin1ah      , -7          , 7          , 5            , 2   , 2    , VI_CONFIG_CONTINUOUS}, // Min out of range for continuous 2 gang 2 stack
      {"gang3 stack1 pulsed"      , pin1ah      , -9          , 16         , 15           , 3   , 1    , VI_CONFIG_PULSED}, // Max out of range for pulsed 3 gang
      {"gang3 stack1 continuous"  , pin1ah      , -9          , 9          , 7.5          , 3   , 1    , VI_CONFIG_CONTINUOUS}, // Min out of range for continuous 3 gang
      {"gang4 stack1 pulsed"      , pin1ah      , -12         , 21         , 20           , 4   , 1    , VI_CONFIG_PULSED}, // Max out of range for pulsed 4 gang
      {"gang4 stack1 continuous"  , pin1ah      , -12         , 12         , 10           , 4   , 1    , VI_CONFIG_CONTINUOUS}, // Min out of range for continuous 4 gang
      {"gang1 stack2 pulsed"      , pin1ah      , -5          , 6          , 5            , 1   , 2    , VI_CONFIG_PULSED}, // Max out of range for pulsed 2 stack
      {"gang1 stack2 continuous"  , pin1ah      , -5          , 5          , 5            , 1   , 2    , VI_CONFIG_CONTINUOUS}, // Min out of range for continuous 2 stack
      {"gang1 stack3 pulsed"      , pin1ah      , -5          , 6          , 5            , 1   , 3    , VI_CONFIG_PULSED}, // Max out of range for pulsed 3 stack
      {"gang1 stack3 continuous"  , pin1ah      , -5          , 5          , 5            , 1   , 3    , VI_CONFIG_CONTINUOUS}, // Min out of range for continuous 3 stack
      {"gang1 stack4 pulsed"      , pin1ah      , -5          , 6          , 5            , 1   , 4    , VI_CONFIG_PULSED}, // Max out of range for pulsed 4 stack
      {"gang1 stack4 continuous"  , pin1ah      , -5          , 5          , 5            , 1   , 4    , VI_CONFIG_CONTINUOUS}, // Min out of range for continuous 4 stack
      {"empty pinML"              , pinMLempty  , -0.000001   , 0.000001   , 0.000005     , 1   , 1    , VI_CONFIG_PULSED}, // NO OP
      {"empty pinML"              , pinMLvoid   , -0.000001   , 0.000001   , 0.000005     , 1   , 1    , VI_CONFIG_PULSED}, // NO OP
    };

    VERBOSE(VI.Gate(allVi, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(allVi));

    unsigned idx(0);
    std::ostringstream stmTitle;
    stmTitle<<" of "<<testsI.size()<<", Negative ClampI Tests, ";
    for (auto const &test : testsI) {
      std::ostringstream stm;
      stm<<"Subtest "<<(++idx)<<stmTitle.str()<<test.id;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetConfig(test.pins, (60 * test.stack), (((test.configType == VI_CONFIG_PULSED) ? 5 : 2.5) * test.gang), test.configType));
      NEGATIVE(VI.SetClampsI(test.pins, test.clampMax, test.clampMin));
      VERBOSE_CHECK_EQUAL(test.pins, test.configType, VI.GetConfigMode(test.pins));
      VERBOSE(VI.SetConfigIndependent(test.pins));
    }

    //set clamp on non master pins Stacked //TODO: error in FPVI but not fpvix
    VERBOSE(VI.SetConfig(pin1ah, 60 * 2, 5, VI_CONFIG_PULSED));
    NEGATIVE(VI.SetClampsI(PinML("pin2ah"), 5, -5));
    VERBOSE(VI.SetConfigIndependent(pin1ah));

    //set clamp on non master pins Ganged
    VERBOSE(VI.SetConfig(pin1ah, 60, 10, VI_CONFIG_PULSED));
    NEGATIVE(VI.SetClampsI(PinML("pin2ah"), 10, -10));
    VERBOSE(VI.SetConfigIndependent(pin1ah));

    //ClampV
    struct CVTest {
      const char* id;
      const PinML pins;
      const double clampMin;
      const double clampMax;
      const int gang; // current
      const int stack; // voltage
    };

    std::vector<CVTest> const testsV {
      //Testing rails
      //id                              pins    clampMin                      clampMax                      gang  stack
      {"Balanced Rail min lower limit", pin1ah, FPVI_RAILSV_BAL_MIN - lsb60V, FPVI_RAILSV_BAL_MAX         , 1   , 1    },
      {"Balanced Rail min upper limit", pin1ah,                 0.0 + lsb60V,                 0.0         , 1   , 1    },
      {"Balanced Rail max lower limit", pin1ah, FPVI_RAILSV_BAL_MIN         , FPVI_RAILSV_BAL_MAX + lsb60V, 1   , 1    },
      {"Balanced Rail max upper limit", pin1ah,                 0.0         ,                 0.0 - lsb60V, 1   , 1    },
      {"Positive Rail min lower limit", pin1ah, FPVI_RAILSV_POS_MIN - lsb60V, FPVI_RAILSV_POS_MAX         , 1   , 1    },
      {"Positive Rail min upper limit", pin1ah,                 0.0 + lsb60V,                 0.0         , 1   , 1    },
      {"Positive Rail max lower limit", pin1ah, FPVI_RAILSV_POS_MIN         , FPVI_RAILSV_POS_MAX + lsb60V, 1   , 1    },
      {"Positive Rail max upper limit", pin1ah,                 0.0         ,                 0.0 - lsb60V, 1   , 1    },
      {"Negative Rail min lower limit", pin1ah, FPVI_RAILSV_NEG_MIN - lsb60V, FPVI_RAILSV_NEG_MAX         , 1   , 1    },
      {"Negative Rail min upper limit", pin1ah,                 0.0 + lsb60V,                 0.0         , 1   , 1    },
      {"Negative Rail max lower limit", pin1ah, FPVI_RAILSV_NEG_MIN         , FPVI_RAILSV_NEG_MAX + lsb60V, 1   , 1    },
      {"Negative Rail max upper limit", pin1ah,                 0.0         ,                 0.0 - lsb60V, 1   , 1    },
      {"clampMax <= clampMin"         , pin1ah,                 0.0         ,                 0.0         , 1   , 1    },
      //Testing Ganging
      //id                        pins      clampMin                       clampMax                       gang  stack
      {"gang2 stack1 min limit" , pin1ah  , FPVI_RAILSV_BAL_MIN-lsb60V   , FPVI_RAILSV_BAL_MAX          , 2   , 1    },
      {"gang2 stack1 max limit" , pin1ah  , FPVI_RAILSV_BAL_MIN          , FPVI_RAILSV_BAL_MAX+lsb60V   , 2   , 1    },
      {"gang2 stack2 min limit" , pin1ah  , FPVI_RAILSV_BAL_MIN*2-lsb60V , FPVI_RAILSV_BAL_MAX*2        , 2   , 2    },
      {"gang2 stack2 max limit" , pin1ah  , FPVI_RAILSV_BAL_MIN*2        , FPVI_RAILSV_BAL_MAX*2+lsb60V , 2   , 2    },
      {"gang3 stack1 min limit" , pin1ah  , FPVI_RAILSV_BAL_MIN-lsb60V   , FPVI_RAILSV_BAL_MAX          , 3   , 1    },
      {"gang3 stack1 max limit" , pin1ah  , FPVI_RAILSV_BAL_MIN          , FPVI_RAILSV_BAL_MAX+lsb60V   , 3   , 1    },
      {"gang4 stack1 min limit" , pin1ah  , FPVI_RAILSV_BAL_MIN-lsb60V   , FPVI_RAILSV_BAL_MAX          , 4   , 1    },
      {"gang4 stack1 max limit" , pin1ah  , FPVI_RAILSV_BAL_MIN          , FPVI_RAILSV_BAL_MAX+lsb60V   , 4   , 1    },
      {"gang1 stack2 min limit" , pin1ah  , FPVI_RAILSV_BAL_MIN*2-lsb60V , FPVI_RAILSV_BAL_MAX*2        , 1   , 2    },
      {"gang1 stack2 max limit" , pin1ah  , FPVI_RAILSV_BAL_MIN*2        , FPVI_RAILSV_BAL_MAX*2+lsb60V , 1   , 2    },
      {"gang1 stack3 min limit" , pin1ah  , FPVI_RAILSV_BAL_MIN*3-lsb60V , FPVI_RAILSV_BAL_MAX*3        , 1   , 3    },
      {"gang1 stack3 max limit" , pin1ah  , FPVI_RAILSV_BAL_MIN*3        , FPVI_RAILSV_BAL_MAX*3+lsb60V , 1   , 3    },
      {"gang1 stack4 min limit" , pin1ah  , FPVI_RAILSV_BAL_MIN*4-lsb60V , FPVI_RAILSV_BAL_MAX*4        , 1   , 4    },
      {"gang1 stack4 max limit" , pin1ah  , FPVI_RAILSV_BAL_MIN*4        , FPVI_RAILSV_BAL_MAX*4+lsb60V , 1   , 4    },
      //Testing nullpins
      //id           pins        clampMin             clampMax             gang stack
      {"pinMLempty", pinMLempty, FPVI_RAILSV_BAL_MIN, FPVI_RAILSV_BAL_MAX, 1   ,1    },
      {"pinMLvoid" , pinMLvoid , FPVI_RAILSV_BAL_MIN, FPVI_RAILSV_BAL_MAX, 1   ,1    },
    };

    idx = 0;
    stmTitle.str(""); stmTitle.clear();
    stmTitle<<" of "<<testsV.size()<<", Negative ClampV Tests, ";
    for (auto const &test : testsV) {
      std::ostringstream stm;
      stm<<"Subtest "<<(++idx)<<stmTitle.str()<<test.id;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetConfig(test.pins, (60 * test.stack), (5 * test.gang), VI_CONFIG_PULSED));
      NEGATIVE(VI.SetClampsV(test.pins, test.clampMax, test.clampMin));
      VERBOSE(VI.SetConfigIndependent(test.pins));
    }

    //set clamp on non master pins Stacked //TODO: error in FPVI but not fpvix
    VERBOSE(VI.SetConfig(pin1ah, 60*2, 5, VI_CONFIG_PULSED));
    NEGATIVE(VI.SetClampsV(PinML("pin2ah"), FPVI_RAILSV_BAL_MAX*2, FPVI_RAILSV_BAL_MIN*2));
    VERBOSE(VI.SetConfigIndependent(pin1ah));

    //set clamp on non master pins Ganged
    VERBOSE(VI.SetConfig(pin1ah, 60, 5*2, VI_CONFIG_PULSED));
    NEGATIVE(VI.SetClampsV(PinML("pin2ah"), FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN));
    VERBOSE(VI.SetConfigIndependent(pin1ah));

    //set clamp on VI_CONFIG_CONTINUOUS pin
    VERBOSE(VI.SetConfig(pin1ah, 60, 5, VI_CONFIG_CONTINUOUS));
    NEGATIVE(VI.SetClampsV(pin1ah, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN));
    VERBOSE(VI.SetConfigIndependent(pin1ah));

    //set clamp on VI_CONFIG_CONTINUOUS paired pin
    VERBOSE(VI.SetConfig(pin5ah, 60, 5, VI_CONFIG_CONTINUOUS));
    NEGATIVE(VI.SetClampsV(pin1ah, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN));
    VERBOSE(VI.SetConfigIndependent(pin5ah));

    //restore
    VERBOSE(VI.SetClampsI(allVi, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF));
    VERBOSE(VI.SetClampsV(allVi, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
  }

  ////////////////////////////////////////////////////////////////////////////
  subTestHeader("Force");
  {
    struct ForceTest {
      VIForceTypeS forceType;
      double force;
      double forceRange;
      double clampMax;
      double clampMIn;
      double invalidPositiveForce;
      double invalidNegativeForce;
      double invalidPositiveClamp;
      double invalidNegativeClamp;
    };

    std::vector<ForceTest> const forceTests {
      // forceType, force,            forceRange,       clampMax,         clampMin,         invalidPositiveForce,   invalidNegativeForce,   invalidPositiveClamp,   invalidNegativeClamp
      { VI_FORCE_V, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX, FPVI_CURRENT_MIN, (FPVI_VOLTAGE_MAX + 1), (FPVI_VOLTAGE_MIN - 1), (FPVI_CURRENT_MAX + 1), (FPVI_CURRENT_MIN - 1) },
      { VI_FORCE_I, FPVI_CURRENT_MAX, FPVI_CURRENT_MAX, FPVI_CV_MAX_DEF,  FPVI_CV_MIN_DEF,  (FPVI_CURRENT_MAX * NUM_CHANNELS_PER_BOARD_FPVI + 1), (FPVI_CURRENT_MIN * NUM_CHANNELS_PER_BOARD_FPVI - 1), (FPVI_VOLTAGE_MAX + 1), (-FPVI_VOLTAGE_MAX - 1) }
    };

    const VIForceTypeS forceTypeVoidS(UTL_VOID);
    const VIForceControlS forceControlS(VI_FORCE_APPLY);
    const VIForceControlS forceControlVoidS(UTL_VOID);
    const PinM pin2ah("pin2ah"); // slave pin

    unsigned idx(0);
    std::ostringstream stmTitle;
    stmTitle<<" of "<<forceTests.size()<<", Negative Force Tests, ";
    for (auto const &testcase : forceTests) {
      std::ostringstream stm;
      stm<<"Subtest "<<(++idx)<<stmTitle.str()<<testcase.forceType;
      subTestHeader(stm.str(), 3);

      const VIForceTypeS forceTypeS(testcase.forceType);
      const FloatM1D forceM1D(numPins, testcase.force);
      const FloatM1D clampsM1D(numPins, testcase.clampMax);
      const FloatM1D measRangeM1D(numPins, testcase.clampMax);
      const FloatM forceM(testcase.force);
      const FloatM clampsM(testcase.clampMax);
      const FloatM measRangeM(testcase.clampMax);

      const FloatM invalidPositiveForceM(testcase.invalidPositiveForce);
      const FloatM invalidNegativeForceM(testcase.invalidNegativeForce);
      const FloatM1D invalidPositiveForceM1D(numPins, testcase.invalidPositiveForce);
      const FloatM1D invalidNegativeForceM1D(numPins, testcase.invalidNegativeForce);

      const FloatM invalidPositiveClampM(testcase.invalidPositiveClamp);
      const FloatM invalidNegativeClampM(testcase.invalidNegativeClamp);
      const FloatM1D invalidPositiveClampM1D(numPins, testcase.invalidPositiveClamp);
      const FloatM1D invalidNegativeClampM1D(numPins, testcase.invalidNegativeClamp);

      subTestHeader("Force(PinM, VIForceTypeS, FloatM, FloatM, FloatM)", 4);
      VERBOSE(VI.Force(pinMvoid, forceTypeS, forceM, forceM, clampsM)); //noop
      VERBOSE(VI.Force(pinMempty, forceTypeS, forceM, forceM, clampsM)); //noop
      NEGATIVE(VI.Force(pin1ah, forceTypeS, floatMvoid, forceM, clampsM)); // Attempt to use iterator before proper initialization
      NEGATIVE(VI.Force(pin1ah, forceTypeS, forceM, floatMvoid, clampsM)); // Force voltage/current out of range
      NEGATIVE(VI.Force(pin1ah, forceTypeS, forceM, forceM, floatMvoid)); // Max clamp cannot be less than Min clamp

      NEGATIVE(VI.Force(pin1ah, forceTypeS, invalidPositiveForceM, forceM, clampsM)); //Value out of range
      NEGATIVE(VI.Force(pin1ah, forceTypeS, invalidNegativeForceM, forceM, clampsM)); //Value out of range
      NEGATIVE(VI.Force(pin1ah, forceTypeS, forceM, invalidPositiveForceM, clampsM)); //Value out of range
      NEGATIVE(VI.Force(pin1ah, forceTypeS, forceM, invalidNegativeForceM, clampsM)); //Value out of range
      NEGATIVE(VI.Force(pin1ah, forceTypeS, forceM, forceM, invalidPositiveClampM)); //Value out of range
      NEGATIVE(VI.Force(pin1ah, forceTypeS, forceM, forceM, invalidNegativeClampM)); //Value out of range
      VERBOSE(VI.SetConfig(pin1ah, 60_V, 10_A)); // gang 2
      NEGATIVE(VI.Force(pin2ah, forceTypeS, forceM, forceM, clampsM)); // Slave channel can't be used for Force API in ganging mode
      VERBOSE(VI.SetConfigIndependent(pin1ah));
      // reset ClampsV which would be changed to +-60V by SetConfig()
      VERBOSE(VI.SetClampsV(allVi, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));

      subTestHeader("Force(PinML, VIForceTypeS, FloatM, FloatM, FloatM)", 4);
      VERBOSE(VI.Force(pinMLvoid, forceTypeS, forceM, forceM, clampsM)); //noop
      VERBOSE(VI.Force(pinMLempty, forceTypeS, forceM, forceM, clampsM)); //noop
      NEGATIVE(VI.Force(testPins, forceTypeS, floatMvoid, forceM, clampsM));  // Attempt to use iterator before proper initialization
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, floatMvoid, clampsM)); // Force voltage/current out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, forceM, floatMvoid)); // Max clamp cannot be less than Min clamp

      NEGATIVE(VI.Force(testPins, forceTypeS, invalidPositiveForceM, forceM, clampsM)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, invalidNegativeForceM, forceM, clampsM)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, invalidPositiveForceM, clampsM)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, invalidNegativeForceM, clampsM)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, forceM, invalidPositiveClampM)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, forceM, invalidNegativeClampM)); //Value out of range
    
      subTestHeader("Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)", 4);
      VERBOSE(VI.Force(pinMLvoid, forceTypeS, forceM1D, forceM1D, clampsM1D)); //noop
      VERBOSE(VI.Force(pinMLempty, forceTypeS, forceM1D, forceM1D, clampsM1D)); //noop
      NEGATIVE(VI.Force(testPins, forceTypeS, floatM1Dvoid, forceM1D, clampsM1D)); // Attempt to use iterator before proper initialization
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, floatM1Dvoid, clampsM1D)); // Force voltage/current out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, forceM1D, floatM1Dvoid)); // Max clamp cannot be less than Min clamp

      NEGATIVE(VI.Force(testPins, forceTypeS, invalidPositiveForceM1D, forceM1D, clampsM1D)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, invalidNegativeForceM1D, forceM1D, clampsM1D)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, invalidPositiveForceM1D, clampsM1D)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, invalidNegativeForceM1D, clampsM1D)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, forceM1D, invalidPositiveClampM1D)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, forceM1D, invalidNegativeClampM1D)); //Value out of range
    
      subTestHeader("Force(PinM, VIForceTypeS, FloatM, FloatM, FloatM, FloatM)", 4);
      VERBOSE(VI.Force(pinMvoid, forceTypeS, forceM, forceM, clampsM, -clampsM)); //noop
      VERBOSE(VI.Force(pinMempty, forceTypeS, forceM, forceM, clampsM, -clampsM)); //noop
      NEGATIVE(VI.Force(pin1ah, forceTypeS, floatMvoid, forceM, clampsM, -clampsM)); //Attempt to use iterator before proper initialization
      NEGATIVE(VI.Force(pin1ah, forceTypeS, forceM, floatMvoid, clampsM, -clampsM)); //Force voltage/current out of range
      NEGATIVE(VI.Force(pin1ah, forceTypeS, forceM, forceM, floatMvoid, -clampsM)); //Attempt to use iterator before proper initialization
      NEGATIVE(VI.Force(pin1ah, forceTypeS, forceM, forceM, clampsM, floatMvoid)); //Attempt to use iterator before proper initialization

      NEGATIVE(VI.Force(pin1ah, forceTypeS, invalidPositiveForceM, forceM, clampsM, -clampsM)); //Value out of range
      NEGATIVE(VI.Force(pin1ah, forceTypeS, invalidNegativeForceM, forceM, clampsM, -clampsM)); //Value out of range
      NEGATIVE(VI.Force(pin1ah, forceTypeS, forceM, invalidPositiveForceM, clampsM, -clampsM)); //Value out of range
      NEGATIVE(VI.Force(pin1ah, forceTypeS, forceM, invalidNegativeForceM, clampsM, -clampsM)); //Value out of range
      NEGATIVE(VI.Force(pin1ah, forceTypeS, forceM, forceM, invalidPositiveClampM, -clampsM)); //Value out of range
      NEGATIVE(VI.Force(pin1ah, forceTypeS, forceM, forceM, clampsM, invalidNegativeClampM)); //Value out of range
      NEGATIVE(VI.Force(pin1ah, forceTypeS, forceM, forceM, -clampsM, clampsM)); //Value out of range

      VERBOSE(VI.SetConfig(pin1ah, 60_V, 10_A)); // gang 2
      NEGATIVE(VI.Force(pin2ah, forceTypeS, forceM, forceM, clampsM, -clampsM)); // Slave channel can't be used for Force API in ganging mode
      VERBOSE(VI.SetConfigIndependent(pin1ah));
      // reset ClampsV which would be changed to +-60V by SetConfig()
      VERBOSE(VI.SetClampsV(allVi, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
    
      subTestHeader("Force(PinML, VIForceTypeS, FloatM, FloatM, FloatM, FloatM)", 4);
      VERBOSE(VI.Force(pinMLvoid, forceTypeS, forceM, forceM, clampsM, -clampsM)); //noop
      VERBOSE(VI.Force(pinMLempty, forceTypeS, forceM, forceM, clampsM, -clampsM)); //noop
      NEGATIVE(VI.Force(testPins, forceTypeS, floatMvoid, forceM, clampsM, -clampsM)); //Attempt to use iterator before proper initialization
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, floatMvoid, clampsM, -clampsM)); //Force voltage/current out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, forceM, floatMvoid, -clampsM)); //Attempt to use iterator before proper initialization
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, forceM, clampsM, floatMvoid)); //Attempt to use iterator before proper initialization

      NEGATIVE(VI.Force(testPins, forceTypeS, invalidPositiveForceM, forceM, clampsM, -clampsM)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, invalidNegativeForceM, forceM, clampsM, -clampsM)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, invalidPositiveForceM, clampsM, -clampsM)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, invalidNegativeForceM, clampsM, -clampsM)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, forceM, invalidPositiveClampM, -clampsM)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, forceM, clampsM, invalidNegativeClampM)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, forceM, -clampsM, clampsM)); //Value out of range
    
      subTestHeader("Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)", 4);
      VERBOSE(VI.Force(pinMLvoid, forceTypeS, forceM1D, forceM1D, clampsM1D, -clampsM1D)); //noop
      VERBOSE(VI.Force(pinMLempty, forceTypeS, forceM1D, forceM1D, clampsM1D, -clampsM1D)); //noop
      NEGATIVE(VI.Force(testPins, forceTypeS, floatM1Dvoid, forceM1D, clampsM1D, -clampsM1D)); //Attempt to use iterator before proper initialization
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, floatM1Dvoid, clampsM1D, -clampsM1D)); //Force voltage/current out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, forceM1D, floatM1Dvoid, -clampsM1D)); //Attempt to use iterator before proper initialization
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, forceM1D, clampsM1D, floatM1Dvoid)); //Attempt to use iterator before proper initialization

      NEGATIVE(VI.Force(testPins, forceTypeS, invalidPositiveForceM1D, forceM1D, clampsM1D, -clampsM1D)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, invalidNegativeForceM1D, forceM1D, clampsM1D, -clampsM1D)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, invalidPositiveForceM1D, clampsM1D, -clampsM1D)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, invalidNegativeForceM1D, clampsM1D, -clampsM1D)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, forceM1D, invalidPositiveClampM1D, -clampsM1D)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, forceM1D, clampsM1D, invalidNegativeClampM1D)); //Value out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, forceM1D, -clampsM1D, clampsM1D)); //Value out of range

      subTestHeader("Force(PinM, VIForceTypeS, FloatM, FloatM, FloatM, FloatM, FloatM, VIForceControlS)", 4);
      VERBOSE(VI.Force(pinMLvoid, forceTypeS, forceM, forceM, measRangeM, clampsM, -clampsM, forceControlS)); //noop
      VERBOSE(VI.Force(pinMLempty, forceTypeS, forceM, forceM, measRangeM, clampsM, -clampsM, forceControlS)); //noop
      NEGATIVE(VI.Force(testPins, forceTypeS, floatMvoid, forceM, measRangeM, clampsM, -clampsM, forceControlS)); //Attempt to use iterator before proper initialization
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, floatMvoid, measRangeM, clampsM, -clampsM, forceControlS)); //Force voltage/current out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, forceM, floatMvoid, clampsM, -clampsM, forceControlS)); //Inconsistent pin and data sizes
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, forceM, measRangeM, floatMvoid, -clampsM, forceControlS)); //Attempt to use iterator before proper initialization
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, forceM, measRangeM, clampsM, floatMvoid, forceControlS)); //Attempt to use iterator before proper initialization

      subTestHeader("Force(PinML, VIForceTypeS, FloatM, FloatM, FloatM, FloatM, FloatM, VIForceControlS)", 4);
      VERBOSE(VI.Force(pinMLvoid, forceTypeS, forceM, forceM, measRangeM, clampsM, -clampsM, forceControlS)); //noop
      VERBOSE(VI.Force(pinMLempty, forceTypeS, forceM, forceM, measRangeM, clampsM, -clampsM, forceControlS)); //noop
      NEGATIVE(VI.Force(testPins, forceTypeS, floatMvoid, forceM, measRangeM, clampsM, -clampsM, forceControlS)); //Attempt to use iterator before proper initialization
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, floatMvoid, measRangeM, clampsM, -clampsM, forceControlS)); //Force voltage/current out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, forceM, floatMvoid, clampsM, -clampsM, forceControlS)); //Inconsistent pin and data sizes
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, forceM, measRangeM, floatMvoid, -clampsM, forceControlS)); //Attempt to use iterator before proper initialization
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM, forceM, measRangeM, clampsM, floatMvoid, forceControlS)); //Attempt to use iterator before proper initialization
    
      subTestHeader("Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)", 4);
      VERBOSE(VI.Force(pinMLvoid, forceTypeS, forceM1D, forceM1D, measRangeM1D, clampsM1D, -clampsM1D, forceControlS)); //noop
      VERBOSE(VI.Force(pinMLempty, forceTypeS, forceM1D, forceM1D, measRangeM1D, clampsM1D, -clampsM1D, forceControlS)); //noop
      NEGATIVE(VI.Force(testPins, forceTypeS, floatM1Dvoid, forceM1D, measRangeM1D, clampsM1D, -clampsM1D, forceControlS)); //Attempt to use iterator before proper initialization
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, floatM1Dvoid, measRangeM1D, clampsM1D, -clampsM1D, forceControlS)); //Force voltage/current out of range
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, forceM1D, floatM1Dvoid, clampsM1D, -clampsM1D, forceControlS)); //Inconsistent pin and data sizes
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, forceM1D, measRangeM1D, floatM1Dvoid, -clampsM1D, forceControlS)); //Attempt to use iterator before proper initialization
      NEGATIVE(VI.Force(testPins, forceTypeS, forceM1D, forceM1D, measRangeM1D, clampsM1D, floatM1Dvoid, forceControlS)); //Attempt to use iterator before proper initialization
    
      if (forceTypeS == VI_FORCE_V) {
        subTestHeader("ForceV(PinML, FloatM)", 4);
        VERBOSE(VI.ForceV(pinMLvoid, forceM)); //noop
        VERBOSE(VI.ForceV(pinMLempty, forceM)); //noop
        NEGATIVE(VI.ForceV(pin1ah, floatMvoid)); //Attempt to use iterator before proper initialization
        NEGATIVE(VI.ForceV(pin1ah, invalidPositiveForceM)); //Value out of range
        NEGATIVE(VI.ForceV(pin1ah, invalidNegativeForceM)); //Value out of range
        {
          VERBOSE(VI.SetConfig(pin1ah, 60_V, 10_A)); // gang 2
          NEGATIVE(VI.ForceV(pin2ah, forceM)); // Slave channel can't be used for Force API in ganging mode
          VERBOSE(VI.SetConfigIndependent(pin1ah));
          // reset ClampsV which would be changed to +-60V by SetConfig()
          VERBOSE(VI.SetClampsV(allVi, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
        }
        
        subTestHeader("ForceV(PinML, FloatM1D)", 4);
        VERBOSE(VI.ForceV(pinMLvoid, forceM1D)); //noop
        VERBOSE(VI.ForceV(pinMLempty, forceM1D)); //noop
        NEGATIVE(VI.ForceV(testPins, floatM1Dvoid)); //Attempt to use iterator before proper initialization 
        NEGATIVE(VI.ForceV(testPins, invalidPositiveForceM1D)); //Value out of range
        NEGATIVE(VI.ForceV(testPins, invalidNegativeForceM1D)); //Value out of range
        
        subTestHeader("ForceV(PinML, FloatM, FloatM)", 4);
        VERBOSE(VI.ForceV(pinMLvoid, forceM, forceM)); //noop
        VERBOSE(VI.ForceV(pinMLempty, forceM, forceM)); //noop
        NEGATIVE(VI.ForceV(testPins, floatMvoid, forceM)); //Attempt to use iterator before proper initialization
        NEGATIVE(VI.ForceV(testPins, forceM, floatMvoid)); //Force voltage/current out of range
        NEGATIVE(VI.ForceV(pin1ah, invalidPositiveForceM, forceM)); //Value out of range
        NEGATIVE(VI.ForceV(pin1ah, invalidNegativeForceM, forceM)); //Value out of range
        NEGATIVE(VI.ForceV(pin1ah, forceM, invalidPositiveForceM)); //Value out of range
        NEGATIVE(VI.ForceV(pin1ah, forceM, invalidNegativeForceM)); //Value out of range
        {
          VERBOSE(VI.SetConfig(pin1ah, 60_V, 10_A)); // gang 2
          NEGATIVE(VI.ForceV(pin2ah, forceM, forceM)); // Slave channel can't be used for Force API in ganging mode
          VERBOSE(VI.SetConfigIndependent(pin1ah));
          // reset ClampsV which would be changed to +-60V by SetConfig()
          VERBOSE(VI.SetClampsV(allVi, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
        }
        
        subTestHeader("ForceV(PinML, FloatM1D, FloatM1D)", 4);
        VERBOSE(VI.ForceV(pinMLvoid, forceM, forceM)); //noop
        VERBOSE(VI.ForceV(pinMLempty, forceM, forceM)); //noop
        NEGATIVE(VI.ForceV(testPins, floatM1Dvoid, forceM1D)); //Attempt to use iterator before proper initialization
        NEGATIVE(VI.ForceV(testPins, forceM1D, floatM1Dvoid)); //Force voltage/current out of range
        NEGATIVE(VI.ForceV(pin1ah, invalidPositiveForceM1D, forceM1D)); //Value out of range
        NEGATIVE(VI.ForceV(pin1ah, invalidNegativeForceM1D, forceM1D)); //Value out of range
        NEGATIVE(VI.ForceV(pin1ah, forceM1D, invalidPositiveForceM1D)); //Value out of range
        NEGATIVE(VI.ForceV(pin1ah, forceM1D, invalidNegativeForceM1D)); //Value out of range

        subTestHeader("Force(PinML, VIForceTypeS, ...) with forceType = UTL_VOID", 4);
        // forceType = UTL_VOID would be taken as Force with VI_FORCE_I
        NEGATIVE(VI.Force(pin1ah, forceTypeVoidS, forceM, forceM, clampsM)); // Value out of range
        NEGATIVE(VI.Force(testPins, forceTypeVoidS, forceM, forceM, clampsM)); // Value out of range
        NEGATIVE(VI.Force(testPins, forceTypeVoidS, forceM1D, forceM1D, clampsM1D)); // Value out of range 
        NEGATIVE(VI.Force(pin1ah, forceTypeVoidS, forceM, forceM, clampsM, -clampsM)); // Value out of range 
        NEGATIVE(VI.Force(testPins, forceTypeVoidS, forceM, forceM, clampsM, -clampsM)); // Value out of range 
        NEGATIVE(VI.Force(testPins, forceTypeVoidS, forceM1D, forceM1D, clampsM1D, -clampsM1D)); // Value out of range 
        NEGATIVE(VI.Force(testPins, forceTypeVoidS, forceM, forceM, measRangeM, clampsM, -clampsM, forceControlS));  // Value out of range 
        NEGATIVE(VI.Force(testPins, forceTypeVoidS, forceM, forceM, measRangeM, clampsM, -clampsM, forceControlS)); // Value out of range 
        NEGATIVE(VI.Force(testPins, forceTypeVoidS, forceM1D, forceM1D, measRangeM1D, clampsM1D, -clampsM1D, forceControlS)); // Value out of range 
      }

      if (forceTypeS == VI_FORCE_I) {
        subTestHeader("ForceI(PinML, FloatM)", 4);
        VERBOSE(VI.ForceI(pinMLvoid, forceM)); //noop
        VERBOSE(VI.ForceI(pinMLempty, forceM)); //noop
        NEGATIVE(VI.ForceI(pin1ah, floatMvoid)); //Attempt to use iterator before proper initialization
        NEGATIVE(VI.ForceI(pin1ah, invalidPositiveForceM)); //Value out of range
        NEGATIVE(VI.ForceI(pin1ah, invalidNegativeForceM)); //Value out of range
        {
          VERBOSE(VI.SetConfig(pin1ah, 60_V, 10_A)); // gang 2
          NEGATIVE(VI.ForceI(pin2ah, forceM)); // Slave channel can't be used for Force API in ganging mode
          VERBOSE(VI.SetConfigIndependent(pin1ah));
          // reset ClampsV which would be changed to +-60V by SetConfig()
          VERBOSE(VI.SetClampsV(allVi, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));

          VERBOSE(VI.SetConfig(pin1ah, 60_V, 5_A, VI_CONFIG_CONTINUOUS)); // continuous mode
          NEGATIVE(VI.ForceI(pin1ah, forceM)); // Can not force current while pin is in voltage supply mode
          VERBOSE(VI.SetConfigIndependent(pin1ah));
          // reset ClampsV which would be changed to +-60V by SetConfig()
          VERBOSE(VI.SetClampsV(allVi, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));

          VERBOSE(VI.SetConfig(pin5ah, 60_V, 5_A, VI_CONFIG_CONTINUOUS)); // set pair pin continuous mode
          NEGATIVE(VI.ForceI(pin1ah, forceM)); // Can not force current while Paired pin is in voltage supply mode
          VERBOSE(VI.SetConfigIndependent(pin5ah));
          // reset ClampsV which would be changed to +-60V by SetConfig()
          VERBOSE(VI.SetClampsV(allVi, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
        }

        subTestHeader("ForceI(PinML, FloatM1D)", 4);
        VERBOSE(VI.ForceI(pinMLvoid, forceM1D)); //noop
        VERBOSE(VI.ForceI(pinMLempty, forceM1D)); //noop
        NEGATIVE(VI.ForceI(testPins, floatM1Dvoid)); //Attempt to use iterator before proper initialization 
        NEGATIVE(VI.ForceI(testPins, invalidPositiveForceM1D)); //Value out of range
        NEGATIVE(VI.ForceI(testPins, invalidNegativeForceM1D)); //Value out of range
        
        subTestHeader("ForceI(PinML, FloatM, FloatM)", 4);
        VERBOSE(VI.ForceI(pinMLvoid, forceM, forceM)); //noop
        VERBOSE(VI.ForceI(pinMLempty, forceM, forceM)); //noop
        NEGATIVE(VI.ForceI(testPins, floatMvoid, forceM)); //Attempt to use iterator before proper initialization
        NEGATIVE(VI.ForceI(testPins, forceM, floatMvoid)); //Force voltage/current out of range
        NEGATIVE(VI.ForceI(pin1ah, invalidPositiveForceM, forceM)); //Value out of range
        NEGATIVE(VI.ForceI(pin1ah, invalidNegativeForceM, forceM)); //Value out of range
        NEGATIVE(VI.ForceI(pin1ah, forceM, invalidPositiveForceM)); //Value out of range
        NEGATIVE(VI.ForceI(pin1ah, forceM, invalidNegativeForceM)); //Value out of range
        {
          VERBOSE(VI.SetConfig(pin1ah, 60_V, 10_A)); // gang 2
          NEGATIVE(VI.ForceI(pin2ah, forceM, forceM)); // Slave channel can't be used for Force API in ganging mode
          VERBOSE(VI.SetConfigIndependent(pin1ah));
          // reset ClampsV which would be changed to +-60V by SetConfig()
          VERBOSE(VI.SetClampsV(allVi, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
        
          VERBOSE(VI.SetConfig(pin1ah, 60_V, 5_A, VI_CONFIG_CONTINUOUS)); // continuous mode
          NEGATIVE(VI.ForceI(pin1ah, forceM, forceM)); //Can not force current while pin is in voltage supply mode
          VERBOSE(VI.SetConfigIndependent(pin1ah));
          // reset ClampsV which would be changed to +-60V by SetConfig()
          VERBOSE(VI.SetClampsV(allVi, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));

          VERBOSE(VI.SetConfig(pin5ah, 60_V, 5_A, VI_CONFIG_CONTINUOUS)); // set pair pin continuous mode
          NEGATIVE(VI.ForceI(pin1ah, forceM, forceM)); // Can not force current while Paired pin is in voltage supply mode
          VERBOSE(VI.SetConfigIndependent(pin5ah));
          // reset ClampsV which would be changed to +-60V by SetConfig()
          VERBOSE(VI.SetClampsV(allVi, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
        }
        
        subTestHeader("ForceI(PinML, FloatM1D, FloatM1D)", 4);
        VERBOSE(VI.ForceI(pinMLvoid, forceM, forceM)); //noop
        VERBOSE(VI.ForceI(pinMLempty, forceM, forceM)); //noop
        NEGATIVE(VI.ForceI(testPins, floatM1Dvoid, forceM1D)); //Attempt to use iterator before proper initialization
        NEGATIVE(VI.ForceI(testPins, forceM1D, floatM1Dvoid)); //Force voltage/current out of range
        NEGATIVE(VI.ForceI(pin1ah, invalidPositiveForceM1D, forceM1D)); //Value out of range
        NEGATIVE(VI.ForceI(pin1ah, invalidNegativeForceM1D, forceM1D)); //Value out of range
        NEGATIVE(VI.ForceI(pin1ah, forceM1D, invalidPositiveForceM1D)); //Value out of range
        NEGATIVE(VI.ForceI(pin1ah, forceM1D, invalidNegativeForceM1D)); //Value out of range

        subTestHeader("Force(PinML, VI_FORCE_I, .....) not support in continuous mode", 4);
        VERBOSE(VI.SetConfig(pin1ah, 60_V, 5_A, VI_CONFIG_CONTINUOUS)); // continuous mode
        NEGATIVE(VI.Force(pin2ah, forceTypeS, forceM, forceM, clampsM)); // Can not force current while pin is in voltage supply mode
        VERBOSE(VI.SetConfigIndependent(pin1ah));
        // reset ClampsV which would be changed to +-60V by SetConfig()
        VERBOSE(VI.SetClampsV(allVi, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));

        VERBOSE(VI.SetConfig(pin5ah, 60_V, 5_A, VI_CONFIG_CONTINUOUS)); // set pair pin continuous mode
        NEGATIVE(VI.Force(pin1ah, forceTypeS, forceM, forceM, clampsM)); // Can not force current while pin is in voltage supply mode
        VERBOSE(VI.SetConfigIndependent(pin5ah));
        // reset ClampsV which would be changed to +-60V by SetConfig()
        VERBOSE(VI.SetClampsV(allVi, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));

        VERBOSE(VI.SetConfig(pin1ah, 60_V, 5_A, VI_CONFIG_CONTINUOUS)); // continuous mode
        NEGATIVE(VI.Force(pin2ah, forceTypeS, forceM, forceM, clampsM, -clampsM)); // Can not force current while pin is in voltage supply mode
        VERBOSE(VI.SetConfigIndependent(pin1ah));
        // reset ClampsV which would be changed to +-60V by SetConfig()
        VERBOSE(VI.SetClampsV(allVi, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));

        VERBOSE(VI.SetConfig(pin5ah, 60_V, 5_A, VI_CONFIG_CONTINUOUS)); // set pair pin continuous mode
        NEGATIVE(VI.Force(pin1ah, forceTypeS, forceM, forceM, clampsM, -clampsM)); // Can not force current while pin is in voltage supply mode
        VERBOSE(VI.SetConfigIndependent(pin5ah));
        // reset ClampsV which would be changed to +-60V by SetConfig()
        VERBOSE(VI.SetClampsV(allVi, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
      }
    } //forloop testCases
    
    subTestHeader("GetForceType(PinM)", 3);
    VERBOSE(VI.GetForceType(pinMvoid)); // noop
    VERBOSE(VI.GetForceType(pinMempty)); // noop

    subTestHeader("GetForceType(PinML)", 3);
    VERBOSE(VI.GetForceType(pinMLvoid)); // noop
    VERBOSE(VI.GetForceType(pinMLempty)); // noop

    subTestHeader("GetForceV(PinM)", 3);
    VERBOSE(VI.GetForceV(pinMvoid)); // noop
    VERBOSE(VI.GetForceV(pinMempty)); // noop

    subTestHeader("GetForceV(PinML)", 3);
    VERBOSE(VI.GetForceV(pinMLvoid)); // noop
    VERBOSE(VI.GetForceV(pinMLempty)); // noop

    subTestHeader("GetForceVRange(PinM)", 3);
    VERBOSE(VI.GetForceVRange(pinMvoid)); // noop
    VERBOSE(VI.GetForceVRange(pinMempty)); // noop

    subTestHeader("GetForceVRange(PinML)", 3);
    VERBOSE(VI.GetForceVRange(pinMLvoid)); // noop
    VERBOSE(VI.GetForceVRange(pinMLempty)); // noop

    subTestHeader("GetForceI(PinM)", 3);
    VERBOSE(VI.GetForceI(pinMvoid)); // noop
    VERBOSE(VI.GetForceI(pinMempty)); // noop

    subTestHeader("GetForceI(PinML)", 3);
    VERBOSE(VI.GetForceI(pinMLvoid)); // noop
    VERBOSE(VI.GetForceI(pinMLempty)); // noop

    subTestHeader("GetForceIRange(PinM)", 3);
    VERBOSE(VI.GetForceIRange(pinMvoid)); // noop
    VERBOSE(VI.GetForceIRange(pinMempty)); // noop

    subTestHeader("GetForceIRange(PinML)", 3);
    VERBOSE(VI.GetForceIRange(pinMLvoid)); // noop
    VERBOSE(VI.GetForceIRange(pinMLempty)); // noop

    std::function<void(const PinML&, double, double, double)> forceVCalls[] {
      [](const PinML& pins, double force, double range, double clamps) {
        unsigned numPins(pins.GetNumPins());
        NEGATIVE(VI.ForceV(pins, FloatM1D(numPins, force)));
      },

      [](const PinML& pins, double force, double range, double clamps) {
        unsigned numPins(pins.GetNumPins());
        NEGATIVE(VI.ForceV(pins, FloatM1D(numPins, force), FloatM1D(numPins, range)));
      },

      [](const PinML& pins, double force, double range, double clamps) {
        unsigned numPins(pins.GetNumPins());
        NEGATIVE(VI.Force(pins, VI_FORCE_V, FloatM1D(numPins, force), FloatM1D(numPins, range), FloatM1D(numPins, clamps)));
      }
    };

    for (const auto& func : forceVCalls) {
      subTestHeader("Force value over the rails value when the rail is in manual mode", 3);
      VERBOSE(VI.SetRailsV(testPins, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      func(testPins, (FPVI_RAILSV_BAL_MAX + 1), FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF); // Force voltage out of rails range

      VERBOSE(VI.SetRailsV(testPins, FPVI_RAILSV_NEG_MAX, FPVI_RAILSV_NEG_MIN, VI_RAILS_NEGATIVE));
      func(testPins, (FPVI_RAILSV_NEG_MAX + 1), FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF); // Force voltage out of rails range

      VERBOSE(VI.SetRailsV(testPins, FPVI_RAILSV_POS_MAX, FPVI_RAILSV_POS_MIN, VI_RAILS_POSITIVE));
      func(testPins, (FPVI_RAILSV_POS_MIN - 1), FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF); // Force voltage out of rails range

      VERBOSE(VI.SetRailsV(testPins, FPVI_RAILSV_POS_MAX, FPVI_RAILSV_POS_MIN, VI_RAILS_POSITIVE));
      VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX, VI_CONFIG_CONTINUOUS));
      func(pin1ah, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF); // CONTINUOUS mode only operates with the power rails in the AUTOMATIC mode
      //restore
      VERBOSE(VI.SetConfigIndependent(pin1ah));
      VERBOSE(VI.SetRailsV(pin1ah, 0, 0, VI_RAILS_BALANCED));
      VERBOSE(VI.Wait(pin1ah));
      VERBOSE(VI.EnableAutomaticRails(pin1ah));
    
      // pair channels are in continuous mode but not using the same configuration
      VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 2, VI_CONFIG_CONTINUOUS));
      VERBOSE(VI.SetConfig(pin5ah, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX, VI_CONFIG_CONTINUOUS));
      VERBOSE(VI.Gate(pin5ah, VI_GATE_ON));
      func(pin1ah, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF); // It is not allowed to force while the paired pin is Gated ON with a different ganging configuration in Continuous Mode
      //restore
      VERBOSE(VI.SetConfigIndependent(pin1ah+pin5ah));
      VERBOSE(VI.Gate(pin5ah, VI_GATE_OFF_LOZ));

      subTestHeader("ForceV validate bandwidth", 3);
      VERBOSE(VI.Force(pin1ah, VI_FORCE_I, 5e-2, 5e-2, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
      VERBOSE(VI.SetBandwidth(pin1ah, FPVI_BANDWIDTHI_MAX)); //set out of FPVI_BANDWIDTHV_MAX
      func(pin1ah, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF); //Please at first set correct Bandwidth frequency value.

      //restore
      VERBOSE(VI.SetBandwidth(pin1ah, FPVI_BANDWIDTH_DEF));
      VERBOSE(VI.ForceV(pin1ah, FPVI_FV_DEF));
    }


    subTestHeader("ForceI right after SetConfig", 3);
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 2));
    VERBOSE(VI.ForceI(pin1ah, 5e-1)); //FPVI would not raise error because it only set independent when the channel has been ganged versus QFVI would raise error.
    // config on the channels already been ganged would set property cache to default value (vclamps to +-60V)
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 3));
    NEGATIVE(VI.ForceI(pin1ah, 5e-2)); // VClamps don't match any VRails region
    NEGATIVE(VI.ForceI(pin1ah, 5e-2, 5e-2)); // VClamps don't match any VRails region
    VERBOSE(VI.SetConfigIndependent(pin1ah));

    // restore: forceV first then rails
    VERBOSE(VI.Force(allVi, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
    VERBOSE(VI.SetRailsV(allVi, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN));
    VERBOSE(VI.Force(allVi, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
    VERBOSE(VI.Disconnect(allVi));
    VERBOSE_CHECK_CLOSE(allVi, FPVI_FV_DEF, VI.GetForceV(allVi), EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(allVi, FPVI_MVRANGE_DEF, VI.GetForceVRange(allVi), EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(allVi, FPVI_FI_DEF, VI.GetForceI(allVi), EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(allVi, FPVI_IRANGE_DEF, VI.GetForceIRange(allVi), EXACT_PRECISION);
  }

  ////////////////////////////////////////////////////////////////////////////
  subTestHeader("DCTEST");
  {
    OptimizationMethodS const optMethodS(OPTIMIZE_FOR_SPEED);
    VIConnectSequenceS const connectSeqS(VI_NO_BREAK);
    VIForceTypeS const forceVTypeS(VI_FORCE_V);
    VIForceTypeS const forceITypeS(VI_FORCE_I);
    VIMeasureTypeS const measVTypeS(VI_MEASURE_V);
    VIMeasureTypeS const measITypeS(VI_MEASURE_I);
    MeasureMethodS const measMethodS(MEASURE_PARALLEL);
    FloatS const settleDelayS(10e-6);
    FloatM const forceM(FPVI_FV_DEF);
    FloatM const measDelayM(10e-6);
    FloatM resultM;
    FloatM const simValueM(0.0);
    FloatM1D const forceM1D(viah.GetNumPins(), FPVI_FV_DEF);
    FloatM1D const measDelayM1D(viah.GetNumPins(), 10e-6);
    FloatM1D resultM1D;
    FloatM1D const simValueM1D(viah.GetNumPins(), 0.0);
    UnsignedM const averageM(1);
    UnsignedM1D const averageM1D(viah.GetNumPins(), 1);
    double const force(FPVI_FV_DEF);
    unsigned const average(1);

    subTestHeader("GetHighLimits(PinML)", 3);
    VERBOSE(DCTEST.GetHighLimits(pinMLvoid));
    VERBOSE(DCTEST.GetHighLimits(pinMLempty));

    subTestHeader("GetHighLimits(PinM)", 3);
    NEGATIVE(DCTEST.GetHighLimits(pinMvoid)); // Attempt to index beyond array
    NEGATIVE(DCTEST.GetHighLimits(pinMempty)); // Attempt to index beyond array

    subTestHeader("GetInfo(PinML)", 3);
    NEGATIVE(DCTEST.GetInfo(pinMLvoid)); // BasicEnumS1D & FloatM1D::op= Attempt to assign to array with no size
    NEGATIVE(DCTEST.GetInfo(pinMLempty)); // BasicEnumS1D & FloatM1D::op= Attempt to assign to array with no size

    subTestHeader("GetLowLimits(PinML)", 3);
    VERBOSE(DCTEST.GetLowLimits(pinMLvoid));
    VERBOSE(DCTEST.GetLowLimits(pinMLempty));

    subTestHeader("GetLowLimits(PinM)", 3);
    NEGATIVE(DCTEST.GetLowLimits(pinMvoid)); // Attempt to index beyond array
    NEGATIVE(DCTEST.GetLowLimits(pinMempty)); // Attempt to index beyond array

    subTestHeader("Measure (SV) without Setup", 3);
    NEGATIVE(DCTEST.Measure(viah, measMethodS, optMethodS, connectSeqS, settleDelayS, measDelayM1D, averageM1D, resultM1D, simValueM1D)); // no valid DCTEST setup for following pin

    subTestHeader("Setup + Measure (SV) non-constant forceType", 3);
    VERBOSE(DCTEST.Setup(pin1ah, forceVTypeS, forceM, forceM, measVTypeS, forceM, forceM, forceM));
    VERBOSE(DCTEST.Setup(PinML("viah-pin1ah"), forceITypeS, forceM, forceM, measVTypeS, forceM, forceM, floatMvoid));
    NEGATIVE(DCTEST.Measure(viah, measMethodS, optMethodS, connectSeqS, settleDelayS, measDelayM1D, averageM1D, resultM1D, simValueM1D)); // force & meas types must be the same for all pins and sites

    subTestHeader("Setup + Measure (SV) non-constant measType", 3);
    VERBOSE(DCTEST.Setup(pin1ah, forceVTypeS, forceM, forceM, measVTypeS, forceM, forceM, forceM));
    VERBOSE(DCTEST.Setup(PinML("viah-pin1ah"), forceITypeS, forceM, forceM, measITypeS, forceM, forceM, floatMvoid));
    NEGATIVE(DCTEST.Measure(viah, measMethodS, optMethodS, connectSeqS, settleDelayS, measDelayM1D, averageM1D, resultM1D, simValueM1D)); // force & meas types must be the same for all pins and sites

    VERBOSE(DCTEST.Setup(viah, forceVTypeS, forceM, forceM, measVTypeS, forceM, forceM+1.0, forceM)); // need this setup for DCTEST to work below, need: clamp max > clamp min
    subTestHeader("Measure (SV) (PinML, MeasureMethodS, OptimizationMethodS, VIConnectSequenceS, FloatS, FloatM1D, UnsignedM1D, FloatM1D, FloatM1D", 3);
    VERBOSE(DCTEST.Measure(pinMLvoid, measMethodS, optMethodS, connectSeqS, settleDelayS, measDelayM1D, averageM1D, resultM1D, simValueM1D));
    VERBOSE(DCTEST.Measure(pinMLempty, measMethodS, optMethodS, connectSeqS, settleDelayS, measDelayM1D, averageM1D, resultM1D, simValueM1D));
    VERBOSE(DCTEST.Measure(viah, MeasureMethodS(UTL_VOID), optMethodS, connectSeqS, settleDelayS, measDelayM1D, averageM1D, resultM1D, simValueM1D));
    VERBOSE(DCTEST.Measure(viah, measMethodS, OptimizationMethodS(UTL_VOID), connectSeqS, settleDelayS, measDelayM1D, averageM1D, resultM1D, simValueM1D));
    VERBOSE(DCTEST.Measure(viah, measMethodS, optMethodS, VIConnectSequenceS(UTL_VOID), settleDelayS, measDelayM1D, averageM1D, resultM1D, simValueM1D));
    VERBOSE(DCTEST.Measure(viah, measMethodS, optMethodS, connectSeqS, floatSvoid, measDelayM1D, averageM1D, resultM1D, simValueM1D));
    VERBOSE(DCTEST.Measure(viah, measMethodS, optMethodS, connectSeqS, settleDelayS, floatM1Dvoid, averageM1D, resultM1D, simValueM1D));
    NEGATIVE(DCTEST.Measure(viah, measMethodS, optMethodS, connectSeqS, settleDelayS, measDelayM1D, unsignedM1Dvoid, resultM1D, simValueM1D)); // Inconsistent pin and data sizes (Measure Samples)

    subTestHeader("Measure (SV) (PinML, MeasureMethodS, OptimizationMethodS, VIConnectSequenceS, FloatS, FloatM, UnsignedM, FloatM1D, FloatM1D", 3);
    VERBOSE(DCTEST.Measure(pinMLvoid, measMethodS, optMethodS, connectSeqS, settleDelayS, measDelayM, averageM, resultM1D, simValueM1D));
    VERBOSE(DCTEST.Measure(pinMLempty, measMethodS, optMethodS, connectSeqS, settleDelayS, measDelayM, averageM, resultM1D, simValueM1D));
    VERBOSE(DCTEST.Measure(viah, MeasureMethodS(UTL_VOID), optMethodS, connectSeqS, settleDelayS, measDelayM, averageM, resultM1D, simValueM1D));
    VERBOSE(DCTEST.Measure(viah, measMethodS, OptimizationMethodS(UTL_VOID), connectSeqS, settleDelayS, measDelayM, averageM, resultM1D, simValueM1D));
    VERBOSE(DCTEST.Measure(viah, measMethodS, optMethodS, VIConnectSequenceS(UTL_VOID), settleDelayS, measDelayM, averageM, resultM1D, simValueM1D));
    VERBOSE(DCTEST.Measure(viah, measMethodS, optMethodS, connectSeqS, floatSvoid, measDelayM, averageM, resultM1D, simValueM1D));
    VERBOSE(DCTEST.Measure(viah, measMethodS, optMethodS, connectSeqS, settleDelayS, floatMvoid, averageM, resultM1D, simValueM1D));
    NEGATIVE(DCTEST.Measure(viah, measMethodS, optMethodS, connectSeqS, settleDelayS, measDelayM, unsignedMvoid, resultM1D, simValueM1D)); // Inconsistent pin and data sizes (Measure Samples)

    subTestHeader("Measure (SV) (PinML, MeasureMethodS, OptimizationMethodS, VIConnectSequenceS, FloatS, FloatM, UnsignedM, FloatM1D, FloatM", 3);
    VERBOSE(DCTEST.Measure(pinMLvoid, measMethodS, optMethodS, connectSeqS, settleDelayS, measDelayM, averageM, resultM1D, simValueM));
    VERBOSE(DCTEST.Measure(pinMLempty, measMethodS, optMethodS, connectSeqS, settleDelayS, measDelayM, averageM, resultM1D, simValueM));
    VERBOSE(DCTEST.Measure(viah, MeasureMethodS(UTL_VOID), optMethodS, connectSeqS, settleDelayS, measDelayM, averageM, resultM1D, simValueM));
    VERBOSE(DCTEST.Measure(viah, measMethodS, OptimizationMethodS(UTL_VOID), connectSeqS, settleDelayS, measDelayM, averageM, resultM1D, simValueM));
    VERBOSE(DCTEST.Measure(viah, measMethodS, optMethodS, VIConnectSequenceS(UTL_VOID), settleDelayS, measDelayM, averageM, resultM1D, simValueM));
    VERBOSE(DCTEST.Measure(viah, measMethodS, optMethodS, connectSeqS, floatSvoid, measDelayM, averageM, resultM1D, simValueM));
    VERBOSE(DCTEST.Measure(viah, measMethodS, optMethodS, connectSeqS, settleDelayS, floatMvoid, averageM, resultM1D, simValueM));
    NEGATIVE(DCTEST.Measure(viah, measMethodS, optMethodS, connectSeqS, settleDelayS, measDelayM, unsignedMvoid, resultM1D, simValueM)); // Inconsistent pin and data sizes (Measure Samples)

    subTestHeader("Measure (SV) (PinML, MeasureMethodS, OptimizationMethodS, VIConnectSequenceS, FloatS, FloatM, UnsignedM, FloatM, FloatM", 3);
    VERBOSE(DCTEST.Measure(pinMvoid, measMethodS, optMethodS, connectSeqS, settleDelayS, measDelayM, averageM, resultM, simValueM));
    VERBOSE(DCTEST.Measure(pinMempty, measMethodS, optMethodS, connectSeqS, settleDelayS, measDelayM, averageM, resultM, simValueM));
    VERBOSE(DCTEST.Measure(pin1ah, MeasureMethodS(UTL_VOID), optMethodS, connectSeqS, settleDelayS, measDelayM, averageM, resultM, simValueM));
    VERBOSE(DCTEST.Measure(pin1ah, measMethodS, OptimizationMethodS(UTL_VOID), connectSeqS, settleDelayS, measDelayM, averageM, resultM, simValueM));
    VERBOSE(DCTEST.Measure(pin1ah, measMethodS, optMethodS, VIConnectSequenceS(UTL_VOID), settleDelayS, measDelayM, averageM, resultM, simValueM));
    VERBOSE(DCTEST.Measure(pin1ah, measMethodS, optMethodS, connectSeqS, floatSvoid, measDelayM, averageM, resultM, simValueM));
    VERBOSE(DCTEST.Measure(pin1ah, measMethodS, optMethodS, connectSeqS, settleDelayS, floatMvoid, averageM, resultM, simValueM));
    NEGATIVE(DCTEST.Measure(pin1ah, measMethodS, optMethodS, connectSeqS, settleDelayS, measDelayM, unsignedMvoid, resultM, simValueM)); // Inconsistent pin and data sizes (Measure Samples)

    subTestHeader("Setup(PinML, VIforceVTypeS, FloatM1D, FloatM1D, VIMeasureTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, FloatM1D", 3);
    NEGATIVE(DCTEST.Setup(pinMLvoid, forceVTypeS, forceM1D, forceM1D, measVTypeS, forceM1D, forceM1D, forceM1D, forceM1D, forceM1D)); // Invalid Pins arg
    VERBOSE(DCTEST.Setup(viah, VIForceTypeS(UTL_VOID), forceM1D, forceM1D, measVTypeS, forceM1D, forceM1D, forceM1D, forceM1D, forceM1D));
    NEGATIVE(DCTEST.Setup(viah, forceVTypeS, floatM1Dvoid, forceM1D, measVTypeS, forceM1D, forceM1D, forceM1D, forceM1D, forceM1D)); // Invalid Force Value arg
    VERBOSE(DCTEST.Setup(viah, forceVTypeS, forceM1D, floatM1Dvoid, measVTypeS, forceM1D, forceM1D, forceM1D, forceM1D, forceM1D));
    VERBOSE(DCTEST.Setup(viah, forceVTypeS, forceM1D, forceM1D, VIMeasureTypeS(UTL_VOID), forceM1D, forceM1D, forceM1D, forceM1D, forceM1D));
    NEGATIVE(DCTEST.Setup(viah, forceVTypeS, forceM1D, forceM1D, measVTypeS, floatM1Dvoid, forceM1D, forceM1D, forceM1D, forceM1D)); // Invalid Measure Range arg
    VERBOSE(DCTEST.Setup(viah, forceVTypeS, forceM1D, forceM1D, measVTypeS, forceM1D, floatM1Dvoid, forceM1D, forceM1D, forceM1D));
    VERBOSE(DCTEST.Setup(viah, forceVTypeS, forceM1D, forceM1D, measVTypeS, forceM1D, forceM1D, floatM1Dvoid, forceM1D, forceM1D));
    VERBOSE(DCTEST.Setup(viah, forceVTypeS, forceM1D, forceM1D, measVTypeS, forceM1D, forceM1D, forceM1D, floatM1Dvoid, forceM1D));
    VERBOSE(DCTEST.Setup(viah, forceVTypeS, forceM1D, forceM1D, measVTypeS, forceM1D, forceM1D, forceM1D, forceM1D, floatM1Dvoid));

    subTestHeader("Setup(PinML, VIforceVTypeS, FloatM1D, FloatM1D, VIMeasureTypeS, FloatM1D, FloatM1D, FloatM1D", 3);
    NEGATIVE(DCTEST.Setup(pinMLvoid, forceVTypeS, forceM1D, forceM1D, measVTypeS, forceM1D, forceM1D, forceM1D)); // Invalid Pins arg
    NEGATIVE(DCTEST.Setup(pinMLempty, forceVTypeS, forceM1D, forceM1D, measVTypeS, forceM1D, forceM1D, forceM1D));
    VERBOSE(DCTEST.Setup(viah, VIForceTypeS(UTL_VOID), forceM1D, forceM1D, measVTypeS, forceM1D, forceM1D, forceM1D));
    NEGATIVE(DCTEST.Setup(viah, forceVTypeS, floatM1Dvoid, forceM1D, measVTypeS, forceM1D, forceM1D, forceM1D)); // Invalid Force Value arg
    VERBOSE(DCTEST.Setup(viah, forceVTypeS, forceM1D, floatM1Dvoid, measVTypeS, forceM1D, forceM1D, forceM1D));
    VERBOSE(DCTEST.Setup(viah, forceVTypeS, forceM1D, forceM1D, VIMeasureTypeS(UTL_VOID), forceM1D, forceM1D, forceM1D));
    NEGATIVE(DCTEST.Setup(viah, forceVTypeS, forceM1D, forceM1D, measVTypeS, floatM1Dvoid, forceM1D, forceM1D)); // Invalid Measure Range arg
    VERBOSE(DCTEST.Setup(viah, forceVTypeS, forceM1D, forceM1D, measVTypeS, forceM1D, floatM1Dvoid, forceM1D));
    VERBOSE(DCTEST.Setup(viah, forceVTypeS, forceM1D, forceM1D, measVTypeS, forceM1D, forceM1D, floatM1Dvoid));

    subTestHeader("Setup(PinML, VIforceVTypeS, FloatM, FloatM, VIMeasureTypeS, FloatM, FloatM, FloatM, FloatM, FloatM", 3);
    NEGATIVE(DCTEST.Setup(pinMLvoid, forceVTypeS, forceM, forceM, measVTypeS, forceM, forceM, forceM, forceM, forceM)); // Invalid Pins arg
    NEGATIVE(DCTEST.Setup(pinMLempty, forceVTypeS, forceM, forceM, measVTypeS, forceM, forceM, forceM, forceM, forceM));
    VERBOSE(DCTEST.Setup(pin1ah, VIForceTypeS(UTL_VOID), forceM, forceM, measVTypeS, forceM, forceM, forceM, forceM, forceM));
    NEGATIVE(DCTEST.Setup(pin1ah, forceVTypeS, floatMvoid, forceM, measVTypeS, forceM, forceM, forceM, forceM, forceM)); // Invalid Force Value arg
    VERBOSE(DCTEST.Setup(pin1ah, forceVTypeS, forceM, floatMvoid, measVTypeS, forceM, forceM, forceM, forceM, forceM));
    VERBOSE(DCTEST.Setup(pin1ah, forceVTypeS, forceM, forceM, VIMeasureTypeS(UTL_VOID), forceM, forceM, forceM, forceM, forceM));
    NEGATIVE(DCTEST.Setup(pin1ah, forceVTypeS, forceM, forceM, measVTypeS, floatMvoid, forceM, forceM, forceM, forceM)); // Invalid Measure Range arg
    VERBOSE(DCTEST.Setup(pin1ah, forceVTypeS, forceM, forceM, measVTypeS, forceM, floatMvoid, forceM, forceM, forceM));
    VERBOSE(DCTEST.Setup(pin1ah, forceVTypeS, forceM, forceM, measVTypeS, forceM, forceM, floatMvoid, forceM, forceM));
    VERBOSE(DCTEST.Setup(pin1ah, forceVTypeS, forceM, forceM, measVTypeS, forceM, forceM, forceM, floatMvoid, forceM));
    VERBOSE(DCTEST.Setup(pin1ah, forceVTypeS, forceM, forceM, measVTypeS, forceM, forceM, forceM, forceM, floatMvoid));

    subTestHeader("Setup(PinML, VIforceVTypeS, FloatM, FloatM, VIMeasureTypeS, FloatM, FloatM, FloatM", 3);
    NEGATIVE(DCTEST.Setup(pinMLvoid, forceVTypeS, forceM, forceM, measVTypeS, forceM, forceM, forceM)); // Invalid Pins arg
    NEGATIVE(DCTEST.Setup(pinMLempty, forceVTypeS, forceM, forceM, measVTypeS, forceM, forceM, forceM));
    VERBOSE(DCTEST.Setup(pin1ah, VIForceTypeS(UTL_VOID), forceM, forceM, measVTypeS, forceM, forceM, forceM));
    NEGATIVE(DCTEST.Setup(pin1ah, forceVTypeS, floatMvoid, forceM, measVTypeS, forceM, forceM, forceM)); // Invalid Force Value arg
    VERBOSE(DCTEST.Setup(pin1ah, forceVTypeS, forceM, floatMvoid, measVTypeS, forceM, forceM, forceM));
    VERBOSE(DCTEST.Setup(pin1ah, forceVTypeS, forceM, forceM, VIMeasureTypeS(UTL_VOID), forceM, forceM, forceM));
    NEGATIVE(DCTEST.Setup(pin1ah, forceVTypeS, forceM, forceM, measVTypeS, floatMvoid, forceM, forceM)); // Invalid Measure Range arg
    VERBOSE(DCTEST.Setup(pin1ah, forceVTypeS, forceM, forceM, measVTypeS, forceM, floatMvoid, forceM));
    VERBOSE(DCTEST.Setup(pin1ah, forceVTypeS, forceM, forceM, measVTypeS, forceM, forceM, floatMvoid));
    
    // test DCTEST.Measure (Pins, ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue, MeasureType, MeasureRange, Samples, SettlingDelay, Sequence, Results, SimulatedValue);
    if (isAllPinsFPVI(allVi)) {
      PinML const testPin("pin1ah");
      double const forceI(FPVI_FI_DEF);
      FloatM1D measAverageM1D;
      FloatM const simValueM(1.0);
      const VI_CONNECT_SEQUENCE unsupportedConnectSeq[] = {VI_MAKE_BEFORE_BREAK, VI_BREAK_BEFORE_MAKE, VI_NO_BREAK};
      std::vector<gangStackMultiplier> const validConfig = {{1, 1}, {1, 2} , {1, 3}, {1, 4}, {2, 1}, {2, 2}, {3, 1}, {4, 1}}; // gangMultiplier, stackMultiplier

      // void value
      NEGATIVE(DCTEST.Measure(pinMLvoid, VI_FORCE_V, force, force, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF, VI_MEASURE_V, FPVI_MVRANGE_DEF, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); //Invalid Pins argument
      NEGATIVE(DCTEST.Measure(pinMLempty, VI_FORCE_V, force, force, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF, VI_MEASURE_V, FPVI_MVRANGE_DEF, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); //Empty Pins argument

      for (auto const &config : validConfig) {
        NEGATIVE(VI.SetConfig(testPin, FPVI_VOLTAGE_MAX * config.stackMultiplier, FPVI_CURRENT_MAX * config.gangMultiplier));
        // FV
        NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_V, 61.0 * config.stackMultiplier , force, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF, VI_MEASURE_V, FPVI_MVRANGE_DEF, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range
        NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_V, force, 61.0 * config.stackMultiplier, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF, VI_MEASURE_V, FPVI_MVRANGE_DEF, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range
        NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_V, force, force, 5.1 * config.gangMultiplier, FPVI_CI_MIN_DEF, VI_MEASURE_V, FPVI_MVRANGE_DEF, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range
        NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_V, force, force, forceI, -5.1 * config.gangMultiplier, VI_MEASURE_V, FPVI_MVRANGE_DEF, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range
        NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_V, force, force, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF, VI_MEASURE_V, 61.0 * config.stackMultiplier, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range
        NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_V, force, force, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF, VI_MEASURE_I, 5.1 * config.gangMultiplier, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range

        // FI
        NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_I, (FPVI_CURRENT_MAX * NUM_CHANNELS_PER_BOARD_FPVI + 1), forceI, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF, VI_MEASURE_I, FPVI_IRANGE_DEF, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range (special constraints value which follows QFVI)
        NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_I, forceI, 5.1 * config.gangMultiplier, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF, VI_MEASURE_I, FPVI_IRANGE_DEF, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range
        NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_I, forceI, forceI, 61.0 * config.stackMultiplier, FPVI_CV_MIN_DEF, VI_MEASURE_I, FPVI_IRANGE_DEF, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range
        NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_I, forceI, forceI, FPVI_CV_MAX_DEF, -61.0 * config.stackMultiplier, VI_MEASURE_I, FPVI_IRANGE_DEF, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range
        NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_I, forceI, forceI, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF, VI_MEASURE_I, 5.1 * config.gangMultiplier, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range
        NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_I, forceI, forceI, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF, VI_MEASURE_V, 61.0 * config.stackMultiplier, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range
      }

      // forceType, MeasType, ConnectSeq
      NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_R, force, force, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF, VI_MEASURE_V, FPVI_MVRANGE_DEF, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range
      for (const VIMeasureTypeS &type :unsupportedMeasureTypes) {
        NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_V, force, force, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF, type, FPVI_MVRANGE_DEF, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range
      }

      for (const VI_CONNECT_SEQUENCE &connSeq :unsupportedConnectSeq) {
        NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_V, force, force, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF, VI_MEASURE_V, FPVI_MVRANGE_DEF, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN, connSeq, measAverageM1D, simValueM)); // Unsupported Connect Sequence
      }

      // delay & samples
      NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_V, force, force, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF, VI_MEASURE_V, FPVI_MVRANGE_DEF, (FPVI_MEASURE_SAMPLES_MIN - 1), FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range 
      NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_V, force, force, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF, VI_MEASURE_V, FPVI_MVRANGE_DEF, (FPVI_MEASURE_SAMPLES_MAX + 1), FPVI_SAMPLE_PERIOD_MIN, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range
      NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_V, force, force, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF, VI_MEASURE_V, FPVI_MVRANGE_DEF, FPVI_MEASURE_SAMPLES_MIN, (FPVI_SAMPLE_PERIOD_MIN - FPVI_SAMPLE_PERIOD_LSB), VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range
      NEGATIVE(DCTEST.Measure(testPin, VI_FORCE_V, force, force, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF, VI_MEASURE_V, FPVI_MVRANGE_DEF, FPVI_MEASURE_SAMPLES_MIN, (FPVI_SAMPLE_PERIOD_MAX_QFVI + FPVI_SAMPLE_PERIOD_LSB), VI_CONNECT_BEFORE, measAverageM1D, simValueM)); // Value out of range
    }
  }

  ////////////////////////////////////////////////////////////////////////////
  subTestHeader("Measure");
  VIMeasureTypeS const measureTypeSvoid(UTL_VOID);
  VIMeasureModeM const measureModeMvoid(UTL_VOID);
  VIMeasureModeM1D const measureModeM1Dvoid(UTL_VOID);
  subTestHeader("ClearMeasurements(PinML)", 3);
  VERBOSE(VI.ClearMeasurements(pinMLvoid)); // noop
  VERBOSE(VI.ClearMeasurements(pinMLempty)); // noop
  {
    const PinML pin2ah("pin2ah"); // slave pin
    VERBOSE(VI.SetConfig(pin1ah, 60_V, 10_A)); // gang 2
    NEGATIVE(VI.ClearMeasurements(pin2ah)); // It is not allowed to clear measure for non-master pin
    VERBOSE(VI.SetConfigIndependent(pin1ah));
  }

  subTestHeader("GetInvalidMeasureValue(PinM)", 3);
  VERBOSE(VI.GetInvalidMeasureValue(pinMvoid)); // noop
  VERBOSE(VI.GetInvalidMeasureValue(pinMempty)); // noop

  subTestHeader("GetInvalidMeasureValue(PinML)", 3);
  VERBOSE(VI.GetInvalidMeasureValue(pinMLvoid)); // noop
  VERBOSE(VI.GetInvalidMeasureValue(pinMLempty)); // noop

  subTestHeader("GetMeasureDelay(PinM)", 3);
  VERBOSE(VI.GetMeasureDelay(pinMvoid)); // noop
  VERBOSE(VI.GetMeasureDelay(pinMempty)); // noop

  subTestHeader("GetMeasureDelay(PinML)", 3);
  VERBOSE(VI.GetMeasureDelay(pinMLvoid)); // noop
  VERBOSE(VI.GetMeasureDelay(pinMLempty)); // noop

  subTestHeader("GetMeasureDelay(PinM, bool)", 3);
  VERBOSE(VI.GetMeasureDelay(pinMvoid, true)); // noop, TODO API doc says not supported, but doesn't throw error
  VERBOSE(VI.GetMeasureDelay(pinMempty, false)); // noop, TODO API doc says not supported, but doesn't throw error

  subTestHeader("GetMeasureDelay(PinML, bool)", 3);
  VERBOSE(VI.GetMeasureDelay(pinMLvoid, true)); // noop, TODO API doc says not supported, but doesn't throw error
  VERBOSE(VI.GetMeasureDelay(pinMLempty, false)); // noop, TODO API doc says not supported, but doesn't throw error

  subTestHeader("GetMeasureFilterFrequency(PinM)", 3);
  VERBOSE(VI.GetMeasureFilterFrequency(pinMvoid)); // noop
  VERBOSE(VI.GetMeasureFilterFrequency(pinMempty)); // noop

  subTestHeader("GetMeasureFilterFrequency(PinML)", 3);
  VERBOSE(VI.GetMeasureFilterFrequency(pinMLvoid)); // noop
  VERBOSE(VI.GetMeasureFilterFrequency(pinMLempty)); // noop

  subTestHeader("GetMeasureFilterType(PinM)", 3);
  VERBOSE(VI.GetMeasureFilterType(pinMvoid)); // noop
  VERBOSE(VI.GetMeasureFilterType(pinMempty)); // noop

  subTestHeader("GetMeasureFilterType(PinML)", 3);
  VERBOSE(VI.GetMeasureFilterType(pinMLvoid)); // noop
  VERBOSE(VI.GetMeasureFilterType(pinMLempty)); // noop

  subTestHeader("GetMeasureIRange(PinM)", 3);
  VERBOSE(VI.GetMeasureIRange(pinMvoid)); // noop
  VERBOSE(VI.GetMeasureIRange(pinMempty)); // noop

  subTestHeader("GetMeasureIRange(PinML)", 3);
  VERBOSE(VI.GetMeasureIRange(pinMLvoid)); // noop
  VERBOSE(VI.GetMeasureIRange(pinMLempty)); // noop

  subTestHeader("GetMeasureMode(PinM)", 3);
  VERBOSE(VI.GetMeasureMode(pinMvoid)); // noop
  VERBOSE(VI.GetMeasureMode(pinMempty)); // noop

  subTestHeader("GetMeasureMode(PinML)", 3);
  VERBOSE(VI.GetMeasureMode(pinMLvoid)); // noop
  VERBOSE(VI.GetMeasureMode(pinMLempty)); // noop

  subTestHeader("GetMeasureRefPins(void)", 3);
  VERBOSE_CHECK(UTL_VOID == VI.GetMeasureRefPins());

  subTestHeader("MeasureISamples(PinM, FloatM1D, FloatM)", 3);
  {
    FloatM1D resultM1D;
    NEGATIVE(VI.MeasureISamples(pinMvoid, resultM1D, floatMvoid)); // Attempt to index beyond array
    NEGATIVE(VI.MeasureISamples(pinMempty, resultM1D, floatMvoid)); // Attempt to index beyond array
    VERBOSE(VI.MeasureISamples(pin1ah, resultM1D, floatMvoid)); // noop
  }

  subTestHeader("MeasureISamples(PinM, FloatM1D, FloatM1D)", 3);
  {
    FloatM1D resultM1D;
    NEGATIVE(VI.MeasureISamples(pinMvoid, resultM1D, floatM1Dvoid)); // Attempt to index beyond array
    NEGATIVE(VI.MeasureISamples(pinMempty, resultM1D, floatM1Dvoid)); // Attempt to index beyond array
    VERBOSE(VI.MeasureISamples(pin1ah, resultM1D, floatM1Dvoid)); // noop
  }

  subTestHeader("MeasureISamples(PinML, FloatM2D, FloatM)", 3);
  {
    FloatM2D resultM2D;
    VERBOSE(VI.MeasureISamples(pinMLvoid, resultM2D, floatMvoid)); // noop
    VERBOSE(VI.MeasureISamples(pinMLempty, resultM2D, floatMvoid)); // noop
    VERBOSE(VI.MeasureISamples(testPins, resultM2D, floatMvoid)); // noop
  //VERBOSE(VI.SetConfig(pin1ah, 120_V, 10_A));
  //if (isAllPinsFPVI(viah)) //TODO: intermittent fails in fpvix, the order of error messages are different from time to time
  //  NEGATIVE(VI.MeasureISamples(viah, resultM2D, floatMvoid)); // including non-master pins
  //VERBOSE(VI.SetConfigIndependent(pin1ah));
  }

  subTestHeader("MeasureISamples(PinML, FloatM2D, FloatM2D)", 3);
  {
    FloatM2D resultM2D;
    VERBOSE(VI.MeasureISamples(pinMLvoid, resultM2D, floatM2Dvoid)); // noop
    VERBOSE(VI.MeasureISamples(pinMLempty, resultM2D, floatM2Dvoid)); // noop
    VERBOSE(VI.MeasureISamples(testPins, resultM2D, floatM2Dvoid)); // noop
  }

  subTestHeader("MeasureVSamples(PinM, FloatM1D, FloatM)", 3);
  {
    FloatM1D resultM1D;
    NEGATIVE(VI.MeasureVSamples(pinMvoid, resultM1D, floatMvoid)); // Attempt to index beyond array
    NEGATIVE(VI.MeasureVSamples(pinMempty, resultM1D, floatMvoid)); // Attempt to index beyond array
    VERBOSE(VI.MeasureVSamples(pin1ah, resultM1D, floatMvoid)); // noop
  }

  subTestHeader("MeasureVSamples(PinM, FloatM1D, FloatM1D)", 3);
  {
    FloatM1D resultM1D;
    NEGATIVE(VI.MeasureVSamples(pinMvoid, resultM1D, floatM1Dvoid)); // Attempt to index beyond array
    NEGATIVE(VI.MeasureVSamples(pinMempty, resultM1D, floatM1Dvoid)); // Attempt to index beyond array
    VERBOSE(VI.MeasureVSamples(pin1ah, resultM1D, floatM1Dvoid)); // noop
  }

  subTestHeader("MeasureVSamples(PinML, FloatM2D, FloatM)", 3);
  {
    FloatM2D resultM2D;
    VERBOSE(VI.MeasureVSamples(pinMLvoid, resultM2D, floatMvoid)); // noop
    VERBOSE(VI.MeasureVSamples(pinMLempty, resultM2D, floatMvoid)); // noop
    VERBOSE(VI.MeasureVSamples(testPins, resultM2D, floatMvoid)); // noop
  //VERBOSE(VI.SetConfig(pin1ah, 120_V, 10_A));
  //if (isAllPinsFPVI(viah)) //TODO: intermittent fails in fpvix, the order of error messages are different from time to time
  //    NEGATIVE(VI.MeasureVSamples(viah, resultM2D, floatMvoid)); // including non-master pins
  //VERBOSE(VI.SetConfigIndependent(pin1ah));
  }

  subTestHeader("MeasureVSamples(PinML, FloatM2D, FloatM2D)", 3);
  {
    FloatM2D resultM2D;
    VERBOSE(VI.MeasureVSamples(pinMLvoid, resultM2D, floatM2Dvoid)); // noop
    VERBOSE(VI.MeasureVSamples(pinMLempty, resultM2D, floatM2Dvoid)); // noop
    VERBOSE(VI.MeasureVSamples(testPins, resultM2D, floatM2Dvoid)); // noop
  }

  subTestHeader("GetMeasureSamples(PinM)", 3);
  VERBOSE(VI.GetMeasureSamples(pinMvoid)); // noop
  VERBOSE(VI.GetMeasureSamples(pinMempty)); // noop

  subTestHeader("GetMeasureSamples(PinML)", 3);
  VERBOSE(VI.GetMeasureSamples(pinMLvoid)); // noop
  VERBOSE(VI.GetMeasureSamples(pinMLempty)); // noop

  subTestHeader("GetMeasureType(PinM)", 3);
  VERBOSE(VI.GetMeasureType(pinMvoid)); // noop
  VERBOSE(VI.GetMeasureType(pinMempty)); // noop

  subTestHeader("GetMeasureType(PinML)", 3);
  VERBOSE(VI.GetMeasureType(pinMLvoid)); // noop
  VERBOSE(VI.GetMeasureType(pinMLempty)); // noop

  subTestHeader("GetMeasureVRange(PinM)", 3);
  VERBOSE(VI.GetMeasureVRange(pinMvoid)); // noop
  VERBOSE(VI.GetMeasureVRange(pinMempty)); // noop

  subTestHeader("GetMeasureVRange(PinML)", 3);
  VERBOSE(VI.GetMeasureVRange(pinMLvoid)); // noop
  VERBOSE(VI.GetMeasureVRange(pinMLempty)); // noop

  subTestHeader("GetSamplesAverageCount(PinM)", 3);
  VERBOSE(VI.GetSamplesAverageCount(pinMvoid)); // noop
  VERBOSE(VI.GetSamplesAverageCount(pinMempty)); // noop

  subTestHeader("GetSamplesAverageCount(PinML)", 3);
  VERBOSE(VI.GetSamplesAverageCount(pinMLvoid)); // noop
  VERBOSE(VI.GetSamplesAverageCount(pinMLempty)); // noop

  subTestHeader("InitializeMeasure(PinML)", 3);
  VERBOSE(VI.InitializeMeasure(pinMLvoid)); // noop
  VERBOSE(VI.InitializeMeasure(pinMLempty)); // noop
  {
    const PinML pin2ah("pin2ah"); // slave pin
    VERBOSE(VI.SetConfig(pin1ah, 60_V, 10_A)); // gang 2
    NEGATIVE(VI.InitializeMeasure(pin2ah)); // It is not allowed to initialize measure for non-master pin
    VERBOSE(VI.SetConfigIndependent(pin1ah));
  }

  subTestHeader("MeasureIAverage(PinM, FloatM, FloatM)", 3);
  {
    FloatM resultM;
    if (isAllPinsFPVI(viah)) {
      VERBOSE(VI.Gate(viah, VI_GATE_ON));
    }
    NEGATIVE(VI.MeasureIAverage(pinMvoid, resultM, floatMvoid)); // Attempt to index beyond array
    NEGATIVE(VI.MeasureIAverage(pinMempty, resultM, floatMvoid)); // Attempt to index beyond array
    VERBOSE(VI.MeasureIAverage(pin1ah, resultM, floatMvoid)); // noop
  }

  subTestHeader("MeasureIAverage(PinML, FloatM1D, FloatM)", 3);
  {
    FloatM1D resultM1D;
    VERBOSE(VI.MeasureIAverage(pinMLvoid, resultM1D, floatMvoid)); // noop
    VERBOSE(VI.MeasureIAverage(pinMLempty, resultM1D, floatMvoid)); // noop
    VERBOSE(VI.MeasureIAverage(testPins, resultM1D, floatMvoid)); // noop
  }

  subTestHeader("MeasureIAverage(PinML, FloatM1D, FloatM1D)", 3);
  {
    FloatM1D resultM1D;
    VERBOSE(VI.MeasureIAverage(pinMLvoid, resultM1D, floatM1Dvoid)); // noop
    VERBOSE(VI.MeasureIAverage(pinMLempty, resultM1D, floatM1Dvoid)); // noop
    VERBOSE(VI.MeasureIAverage(testPins, resultM1D, floatM1Dvoid)); // noop
  //VERBOSE(VI.SetConfig(pin1ah, 120_V, 10_A));
  //if (isAllPinsFPVI(viah)) //TODO: intermittent fails in fpvix, the order of error messages are different from time to time
  //    NEGATIVE(VI.MeasureIAverage(viah, resultM1D, floatM1Dvoid)); // including non-master pins
  //VERBOSE(VI.SetConfigIndependent(pin1ah));
    //VERBOSE(VI.SetConfig(pin1ah, 120_V, 10_A));
    //NEGATIVE(VI.MeasureIAverage(viah, resultM1D, floatM1Dvoid)); // including non-master pins
    //VERBOSE(VI.SetConfigIndependent(pin1ah));
  }

  subTestHeader("MeasureVAverage(PinM, FloatM, FloatM)", 3);
  {
    FloatM resultM;
    VERBOSE(VI.MeasureVAverage(pinMvoid, resultM, floatMvoid)); // noop
    VERBOSE(VI.MeasureVAverage(pinMempty, resultM, floatMvoid)); // noop
    VERBOSE(VI.MeasureVAverage(pin1ah, resultM, floatMvoid)); // noop
  }

  subTestHeader("MeasureVAverage(PinML, FloatM1D, FloatM)", 3);
  {
    FloatM1D resultM1D;
    VERBOSE(VI.MeasureVAverage(pinMLvoid, resultM1D, floatMvoid)); // noop
    VERBOSE(VI.MeasureVAverage(pinMLempty, resultM1D, floatMvoid)); // noop
    VERBOSE(VI.MeasureVAverage(testPins, resultM1D, floatMvoid)); // noop
  }

  subTestHeader("MeasureVAverage(PinML, FloatM1D, FloatM1D)", 3);
  {
    FloatM1D resultM1D;
    VERBOSE(VI.MeasureVAverage(pinMLvoid, resultM1D, floatM1Dvoid)); // noop
    VERBOSE(VI.MeasureVAverage(pinMLempty, resultM1D, floatM1Dvoid)); // noop
    VERBOSE(VI.MeasureVAverage(testPins, resultM1D, floatM1Dvoid)); // noop
  //VERBOSE(VI.SetConfig(pin1ah, 120_V, 10_A));
  //if (isAllPinsFPVI(viah)) //TODO: intermittent fails in fpvix, the order of error messages are different from time to time
  //    NEGATIVE(VI.MeasureVAverage(viah, resultM1D, floatM1Dvoid)); // including non-master pins
  //VERBOSE(VI.SetConfigIndependent(pin1ah));
    //VERBOSE(VI.SetConfig(pin1ah, 120_V, 10_A));
    //NEGATIVE(VI.MeasureVAverage(viah, resultM1D, floatM1Dvoid)); // including non-master pins
    //VERBOSE(VI.SetConfigIndependent(pin1ah));
  }

  subTestHeader("MeasureVdiffAverage(PinM, PinM, FloatM, FloatM)", 3);
  {
    FloatM resultM;
    NEGATIVE(VI.MeasureVdiffAverage(pinMvoid, pinMvoid, resultM, floatMvoid)); // FloatM1D::op[] Attempt to index beyond array
    NEGATIVE(VI.MeasureVdiffAverage(pinMempty, pinMvoid, resultM, floatMvoid)); // FloatM1D::op[] Attempt to index beyond array
    NEGATIVE(VI.MeasureVdiffAverage(pin1ah, pinMvoid, resultM, floatMvoid)); // Unsupported measure task
    NEGATIVE(VI.MeasureVdiffAverage(pin1ah, pinMempty, resultM, floatMvoid)); // Unsupported measure task
    NEGATIVE(VI.MeasureVdiffAverage(pin1ah, pin1ah, resultM, floatMvoid)); // Unsupported measure task
  }
  
  subTestHeader("MeasureVdiffAverage(PinML, PinML, FloatM1D, FloatM)", 3);
  {
    FloatM1D resultM1D;
    VERBOSE(VI.MeasureVdiffAverage(pinMLvoid, pinMLvoid, resultM1D, floatMvoid)); // noop
    VERBOSE(VI.MeasureVdiffAverage(pinMLempty, pinMLvoid, resultM1D, floatMvoid)); // noop
    NEGATIVE(VI.MeasureVdiffAverage(testPins, pinMLvoid, resultM1D, floatMvoid)); // Unsupported measure task
    NEGATIVE(VI.MeasureVdiffAverage(testPins, pinMLempty, resultM1D, floatMvoid)); // Unsupported measure task
    NEGATIVE(VI.MeasureVdiffAverage(testPins, testPins, resultM1D, floatMvoid)); // Unsupported measure task
  }

  subTestHeader("MeasureVdiffAverage(PinML, PinML, FloatM1D, FloatM1D)", 3);
  {
    FloatM1D resultM1D;
    VERBOSE(VI.MeasureVdiffAverage(pinMLvoid, pinMLvoid, resultM1D, floatM1Dvoid)); // noop
    VERBOSE(VI.MeasureVdiffAverage(pinMLempty, pinMLvoid, resultM1D, floatM1Dvoid)); // noop
    NEGATIVE(VI.MeasureVdiffAverage(testPins, pinMLvoid, resultM1D, floatM1Dvoid)); // Unsupported measure task
    NEGATIVE(VI.MeasureVdiffAverage(testPins, pinMLempty, resultM1D, floatM1Dvoid)); // Unsupported measure task
    NEGATIVE(VI.MeasureVdiffAverage(testPins, testPins, resultM1D, floatM1Dvoid)); // Unsupported measure task
  }

  subTestHeader("MeasureVdiffSamples(PinM, PinM, FloatM1D, FloatM)", 3);
  {
    FloatM1D resultM1D;
    NEGATIVE(VI.MeasureVdiffSamples(pinMvoid, pinMvoid, resultM1D, floatMvoid)); // FloatM2D::op[] Attempt to index into array of size 0
    NEGATIVE(VI.MeasureVdiffSamples(pinMempty, pinMvoid, resultM1D, floatMvoid)); // FloatM2D::op[] Attempt to index into array of size 0
    NEGATIVE(VI.MeasureVdiffSamples(pin1ah, pinMvoid, resultM1D, floatMvoid)); // Unsupported measure task, property not found
    NEGATIVE(VI.MeasureVdiffSamples(pin1ah, pinMempty, resultM1D, floatMvoid)); // Unsupported measure task, property not found
    NEGATIVE(VI.MeasureVdiffSamples(pin1ah, pin1ah, resultM1D, floatMvoid)); // Unsupported measure task, property not found
    }
  
  subTestHeader("MeasureVdiffSamples(PinM, PinM, FloatM1D, FloatM1D)", 3);
  {
    FloatM1D resultM1D;
    NEGATIVE(VI.MeasureVdiffSamples(pinMvoid, pinMvoid, resultM1D, floatM1Dvoid)); // FloatM2D::op[] Attempt to index into array of size 0
    NEGATIVE(VI.MeasureVdiffSamples(pinMempty, pinMvoid, resultM1D, floatM1Dvoid)); // FloatM2D::op[] Attempt to index into array of size 0
    NEGATIVE(VI.MeasureVdiffSamples(pin1ah, pinMvoid, resultM1D, floatM1Dvoid));  // Unsupported measure task, property not found
    NEGATIVE(VI.MeasureVdiffSamples(pin1ah, pinMempty, resultM1D, floatM1Dvoid));  // Unsupported measure task, property not found
    NEGATIVE(VI.MeasureVdiffSamples(pin1ah, pin1ah, resultM1D, floatM1Dvoid));  // Unsupported measure task, property not found
  }

  subTestHeader("MeasureVdiffSamples(PinML, PinML, FloatM2D, FloatM)", 3);
  {
    FloatM2D resultM2D;
    VERBOSE(VI.MeasureVdiffSamples(pinMLvoid, pinMLvoid, resultM2D, floatMvoid)); // noop
    VERBOSE(VI.MeasureVdiffSamples(pinMLempty, pinMLvoid, resultM2D, floatMvoid)); // noop
    NEGATIVE(VI.MeasureVdiffSamples(testPins, pinMLvoid, resultM2D, floatMvoid)); // Unsupported measure task, property not found
    NEGATIVE(VI.MeasureVdiffSamples(testPins, pinMLempty, resultM2D, floatMvoid)); // Unsupported measure task, property not found
    NEGATIVE(VI.MeasureVdiffSamples(testPins, testPins, resultM2D, floatMvoid)); // Unsupported measure task, property not found
  }

  subTestHeader("MeasureVdiffSamples(PinML, PinML, FloatM2D, FloatM2D)", 3);
  {
    FloatM2D resultM2D;
    VERBOSE(VI.MeasureVdiffSamples(pinMLvoid, pinMLvoid, resultM2D, floatM2Dvoid)); // noop
    VERBOSE(VI.MeasureVdiffSamples(pinMLempty, pinMLvoid, resultM2D, floatM2Dvoid)); // noop
    NEGATIVE(VI.MeasureVdiffSamples(testPins, pinMLvoid, resultM2D, floatM2Dvoid)); // Unsupported measure task, property not found
    NEGATIVE(VI.MeasureVdiffSamples(testPins, pinMLempty, resultM2D, floatM2Dvoid)); // Unsupported measure task, property not found
    NEGATIVE(VI.MeasureVdiffSamples(testPins, testPins, resultM2D, floatM2Dvoid)); // Unsupported measure task, property not found
  }

  subTestHeader("ReadLeakageResults(PinML, VILeakageResultStruct, VILeakageResultStruct)", 3);
  {
    VILeakageResultStruct leakageResult;
    VILeakageResultStruct leakageResultVoid(numPins, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID);
    VERBOSE(VI.ReadLeakageResults(pinMLvoid, leakageResult, leakageResultVoid)); // noop
    VERBOSE(VI.ReadLeakageResults(pinMLempty, leakageResult, leakageResultVoid)); // noop
    VERBOSE(VI.ReadLeakageResults(testPins, leakageResult, leakageResultVoid));
    VERBOSE_CHECK_EQUAL(testPins, TM_PASS, leakageResult.TestResult);
  }

  FloatS sampleRateSvoid(UTL_VOID);
  subTestHeader("ReadMeasureWaveform(PinM, FloatS, FloatM1D, FloatM)", 3);
  {
    FloatM1D resultM1D;
    NEGATIVE(VI.ReadMeasureWaveform(pinMvoid, sampleRateSvoid, resultM1D, floatMvoid)); // FloatM2D::op[] Attempt to index into array of size 0
    NEGATIVE(VI.ReadMeasureWaveform(pinMempty, sampleRateSvoid, resultM1D, floatMvoid)); // FloatM2D::op[] Attempt to index into array of size 0
    NEGATIVE(VI.ReadMeasureWaveform(pin1ah, sampleRateSvoid, resultM1D, floatMvoid)); // Property not found, property not found, FloatM2D::op[] Attempt to index into array of size 0
  }

  subTestHeader("ReadMeasureWaveform(PinM, FloatS, FloatM1D, FloatM1D)", 3);
  {
    FloatM1D resultM1D;
    NEGATIVE(VI.ReadMeasureWaveform(pinMvoid, sampleRateSvoid, resultM1D, floatM1Dvoid)); // FloatM1D::op[] Attempt to index into UTL_VOID, FloatM2D::op[] attempt to index into array of size 0
    NEGATIVE(VI.ReadMeasureWaveform(pinMempty, sampleRateSvoid, resultM1D, floatM1Dvoid)); // FloatM1D::op[] Attempt to index into UTL_VOID, FloatM2D::op[] attempt to index into array of size 0
    NEGATIVE(VI.ReadMeasureWaveform(pin1ah, sampleRateSvoid, resultM1D, floatM1Dvoid)); // Property not found, FloatM1D::op[] attempt to index into UTL_VOID, property not found, FloatM2D::op[] Attempt to index into array of size 0
  }

  subTestHeader("ReadMeasureWaveform(PinML, FloatS, FloatM2D, FloatM)", 3);
  {
    FloatM2D resultM2D;
    VERBOSE(VI.ReadMeasureWaveform(pinMLvoid, sampleRateSvoid, resultM2D, floatMvoid)); // noop
    VERBOSE(VI.ReadMeasureWaveform(pinMLempty, sampleRateSvoid, resultM2D, floatMvoid)); // noop
    NEGATIVE(VI.ReadMeasureWaveform(testPins, sampleRateSvoid, resultM2D, floatMvoid)); // Property not found, property not found
  }

/* TODO causes exception --> undefined symbol: _ZN3UTL6UTL_VI19ReadMeasureWaveformERKNS_5PinMLERNS_6FloatSERNS_8FloatM2DERKNS_8FloatM1DE
  subTestHeader("ReadMeasureWaveform(PinML, FloatS, FloatM2D, FloatM1D)", 3);
  {
    FloatM2D resultM2Dvoid(viah.GetNumPins(), 10);
    NEGATIVE(VI.ReadMeasureWaveform(pinMLvoid, sampleRateSvoid, resultM2Dvoid, floatM1Dvoid)); //
    NEGATIVE(VI.ReadMeasureWaveform(pinMLempty, sampleRateSvoid, resultM2Dvoid, floatM1Dvoid)); //
    NEGATIVE(VI.ReadMeasureWaveform(viah, sampleRateSvoid, resultM2Dvoid, floatM1Dvoid)); //
  }
*/

  subTestHeader("ReadMeasureWaveform(PinML, FloatS, FloatM2D, FloatM2D)", 3);
  {
    FloatS sampleRateSvoid;
    FloatM2D resultM2D;
    VERBOSE(VI.ReadMeasureWaveform(pinMLvoid, sampleRateSvoid, resultM2D, floatM2Dvoid)); // noop
    VERBOSE(VI.ReadMeasureWaveform(pinMLempty, sampleRateSvoid, resultM2D, floatM2Dvoid)); // noop
    NEGATIVE(VI.ReadMeasureWaveform(testPins, sampleRateSvoid, resultM2D, floatM2Dvoid)); // Property not found
  }

  subTestHeader("ReadMeasureWaveformCount(PinM, UnsignedM, UnsignedM)", 3);
  {
    UnsignedM resultM;
    VERBOSE(VI.ReadMeasureWaveformCount(pinMvoid, resultM, unsignedMvoid)); // noop
    VERBOSE(VI.ReadMeasureWaveformCount(pinMempty, resultM, unsignedMvoid)); // noop
    VERBOSE(VI.ReadMeasureWaveformCount(pin1ah, resultM, unsignedMvoid)); // noop
    VERBOSE_CHECK(0 == resultM);
  }

  subTestHeader("ReadMeasureWaveformCount(PinML, UnsignedM1D, UnsignedM)", 3);
  {
    UnsignedM1D resultM1D;
    VERBOSE(VI.ReadMeasureWaveformCount(pinMLvoid, resultM1D, unsignedMvoid)); // noop
    VERBOSE(VI.ReadMeasureWaveformCount(pinMLempty, resultM1D, unsignedMvoid)); // noop
    VERBOSE(VI.ReadMeasureWaveformCount(testPins, resultM1D, unsignedMvoid)); // noop
    VERBOSE_CHECK(0 == resultM1D);
  }

  subTestHeader("ReadMeasureWaveformCount(PinML, UnsignedM1D, UnsignedM1D)", 3);
  {
    UnsignedM1D resultM1D;
    VERBOSE(VI.ReadMeasureWaveformCount(pinMLvoid, resultM1D, unsignedM1Dvoid)); // noop
    VERBOSE(VI.ReadMeasureWaveformCount(pinMLempty, resultM1D, unsignedM1Dvoid)); // noop
    VERBOSE(VI.ReadMeasureWaveformCount(testPins, resultM1D, unsignedM1Dvoid)); // noop
    VERBOSE_CHECK(0 == resultM1D);
  }

  {
    subTestHeader("SetInvalidMeasureValue(PinML, FloatM)", 3);
    VERBOSE(VI.SetInvalidMeasureValue(pinMLvoid, floatMvoid)); // noop
    VERBOSE(VI.SetInvalidMeasureValue(pinMLempty, floatMvoid)); // noop
    NEGATIVE(VI.SetInvalidMeasureValue(testPins, floatMvoid)); // Inconsistent pin and data sizes

    subTestHeader("SetInvalidMeasureValue(PinML, FloatM1D)", 3);
    VERBOSE(VI.SetInvalidMeasureValue(pinMLvoid, floatM1Dvoid)); // noop
    VERBOSE(VI.SetInvalidMeasureValue(pinMLempty, floatM1Dvoid)); // noop
    NEGATIVE(VI.SetInvalidMeasureValue(testPins, floatM1Dvoid)); // Inconsistent pin and data sizes
  }

  { // SetMeasureDelay
    const double halfLsb(FPVI_SAMPLE_PERIOD_LSB/2); // out of range by half of resolution
    const FloatM unsupportedMinDelayM(FPVI_SAMPLE_PERIOD_DEF/2);
    const FloatM delayM(QFVI_SAMPLE_PERIOD_MINIMUM_R); // specific delay value to confirm noop (both QFVI/FPVI)
    const FloatM underQFVIMeasDelayM(QFVI_SAMPLE_PERIOD_MINIMUM_R - halfLsb); // Under the supported measure delay range for QFVI
    const FloatM underFPVIMeasDelayM(FPVI_SAMPLE_PERIOD_MIN - halfLsb); // Under the supported measure delay range for FPVI
    const FloatM overMeasDelayM(FPVI_SAMPLE_PERIOD_MAX_QFVI + halfLsb); // Over the supported measure delay range
    const FloatM1D unsupportedMinDelayM1D(numPins, FPVI_SAMPLE_PERIOD_DEF/2); // FPVI not support minDelay, will be ignored
    const FloatM1D delayM1D(numPins, QFVI_SAMPLE_PERIOD_MINIMUM_R);
    const FloatM1D underQFVIMeasDelayM1D(numPins, QFVI_SAMPLE_PERIOD_MINIMUM_R - halfLsb);
    const FloatM1D underFPVIMeasDelayM1D(numPins, FPVI_SAMPLE_PERIOD_MIN - halfLsb);
    const FloatM1D overMeasDelayM1D(numPins, FPVI_SAMPLE_PERIOD_MAX_QFVI + halfLsb);

    subTestHeader("SetMeasureDelay(PinML, FloatM)", 3);
    VERBOSE(VI.SetMeasureDelay(pinMLvoid, delayM)); // noop
    VERBOSE(VI.SetMeasureDelay(pinMLempty, delayM)); // noop
    VERBOSE(VI.SetMeasureDelay(testPins, floatMvoid)); // set to min constraint
    NEGATIVE(VI.SetMeasureDelay(testPins, (isAllPinsFPVI(testPins)) ? underFPVIMeasDelayM : underQFVIMeasDelayM)); // Value out of range
    NEGATIVE(VI.SetMeasureDelay(testPins, overMeasDelayM)); // Value out of range

    subTestHeader("SetMeasureDelay(PinML, FloatM1D)", 3);
    VERBOSE(VI.SetMeasureDelay(pinMLvoid, delayM1D)); // noop
    VERBOSE(VI.SetMeasureDelay(pinMLempty, delayM1D)); // noop
    VERBOSE(VI.SetMeasureDelay(testPins, floatM1Dvoid)); // set to min constraint
    NEGATIVE(VI.SetMeasureDelay(testPins, (isAllPinsFPVI(testPins)) ? underFPVIMeasDelayM1D : underQFVIMeasDelayM1D)); // Value out of range
    NEGATIVE(VI.SetMeasureDelay(testPins, overMeasDelayM1D)); // Value out of range

    subTestHeader("SetMeasureDelay(PinML, FloatM, FloatM)", 3);
    VERBOSE(VI.SetMeasureDelay(pinMLvoid, delayM, unsupportedMinDelayM)); // noop
    VERBOSE(VI.SetMeasureDelay(pinMLempty, delayM, unsupportedMinDelayM)); // noop
    VERBOSE(VI.SetMeasureDelay(testPins, floatMvoid, unsupportedMinDelayM)); // set to min constraint
    VERBOSE(VI.SetMeasureDelay(testPins, delayM, floatMvoid)); // set to delayM
    VERBOSE(VI.SetMeasureDelay(testPins, delayM, unsupportedMinDelayM)); // set to delayM
    NEGATIVE(VI.SetMeasureDelay(testPins, (isAllPinsFPVI(testPins)) ? underFPVIMeasDelayM : underQFVIMeasDelayM, unsupportedMinDelayM)); // Value out of range
    NEGATIVE(VI.SetMeasureDelay(testPins, overMeasDelayM, unsupportedMinDelayM)); // Value out of range

    subTestHeader("SetMeasureDelay(PinML, FloatM, FloatM1D)", 3);
    VERBOSE(VI.SetMeasureDelay(pinMLvoid, delayM, unsupportedMinDelayM1D)); // noop
    VERBOSE(VI.SetMeasureDelay(pinMLempty, delayM, unsupportedMinDelayM1D)); // noop
    VERBOSE(VI.SetMeasureDelay(testPins, floatMvoid, unsupportedMinDelayM1D)); // set to min constraint
    VERBOSE(VI.SetMeasureDelay(testPins, delayM, floatM1Dvoid)); // set to delayM
    VERBOSE(VI.SetMeasureDelay(testPins, delayM, unsupportedMinDelayM1D)); // set to delayM
    NEGATIVE(VI.SetMeasureDelay(testPins, (isAllPinsFPVI(testPins)) ? underFPVIMeasDelayM : underQFVIMeasDelayM, unsupportedMinDelayM1D)); // Value out of range
    NEGATIVE(VI.SetMeasureDelay(testPins, overMeasDelayM, unsupportedMinDelayM1D)); // Value out of range

    subTestHeader("SetMeasureDelay(PinML, FloatM1D, FloatM)", 3);
    VERBOSE(VI.SetMeasureDelay(pinMLvoid, delayM1D, unsupportedMinDelayM)); // noop
    VERBOSE(VI.SetMeasureDelay(pinMLempty, delayM1D, unsupportedMinDelayM)); // noop
    VERBOSE(VI.SetMeasureDelay(testPins, floatM1Dvoid, unsupportedMinDelayM)); // set to min constraint
    VERBOSE(VI.SetMeasureDelay(testPins, delayM1D, floatMvoid)); // set to delayM
    VERBOSE(VI.SetMeasureDelay(testPins, delayM1D, unsupportedMinDelayM)); // set to delayM
    NEGATIVE(VI.SetMeasureDelay(testPins, (isAllPinsFPVI(testPins)) ? underFPVIMeasDelayM1D : underQFVIMeasDelayM1D, unsupportedMinDelayM)); // Value out of range
    NEGATIVE(VI.SetMeasureDelay(testPins, overMeasDelayM1D, unsupportedMinDelayM)); // Value out of range

    subTestHeader("SetMeasureDelay(PinML, FloatM1D, FloatM1D)", 3);
    VERBOSE(VI.SetMeasureDelay(pinMLvoid, delayM1D, unsupportedMinDelayM1D)); // noop
    VERBOSE(VI.SetMeasureDelay(pinMLempty, delayM1D, unsupportedMinDelayM1D)); // noop
    VERBOSE(VI.SetMeasureDelay(testPins, floatM1Dvoid, unsupportedMinDelayM1D)); // set to min constraint
    VERBOSE(VI.SetMeasureDelay(testPins, delayM1D, floatM1Dvoid)); // set to delayM
    VERBOSE(VI.SetMeasureDelay(testPins, delayM1D, unsupportedMinDelayM1D)); // set to delayM
    NEGATIVE(VI.SetMeasureDelay(testPins, (isAllPinsFPVI(testPins)) ? underFPVIMeasDelayM1D : underQFVIMeasDelayM1D, unsupportedMinDelayM1D)); // Value out of range
    NEGATIVE(VI.SetMeasureDelay(testPins, overMeasDelayM1D, unsupportedMinDelayM1D)); // Value out of range

    // Cleanup
    VERBOSE(VI.SetMeasureDelay(allVi, (isAllPinsFPVI(testPins)) ? FPVI_SAMPLE_PERIOD_DEF : QFVI_SAMPLE_PERIOD_MINIMUM_R));

    struct MeasureDelayTest {
      const char*  testId;
      const bool   isExtVal;
      const double setValFPVI;
      const double expValFPVI;
      const double setValQFVI;
      const double expValQFVI;
      const int    expRegFPVI;
    };

    // subtract FPVI_SAMPLE_PERIOD_MIN_HW twice and add one since QFVI_SAMPLE_PERIOD_MAX_VALID is 
    // slightly less than it should be (0x7FFF * 30ns = 983.01us, but is defined as 983us)
    const int CH_MDLY_INTERVAL_QFVI_MAX_VALID((QFVI_SAMPLE_PERIOD_MAX_VALID / FPVI_SAMPLE_PERIOD_LSB) - (FPVI_SAMPLE_PERIOD_MIN_HW));

    std::vector<MeasureDelayTest> const testsMeasureDelays {
      //testId                                  isExtVal  setValFPVI                             expValFPVI                     setValQFVI                              expValQFVI                    expRegFPVI
      {"QFVI/FPVI_SAMPLE_PERIOD_MIN - halfLsb", false   , FPVI_SAMPLE_PERIOD_MIN - halfLsb     , FPVI_SAMPLE_PERIOD_MIN       , QFVI_SAMPLE_PERIOD_MINIMUM_R - halfLsb, QFVI_SAMPLE_PERIOD_MINIMUM_R, CH_MDLY_INTERVAL_RESET},
      {"QFVI/FPVI_SAMPLE_PERIOD_MIN"          , false   , FPVI_SAMPLE_PERIOD_MIN               , FPVI_SAMPLE_PERIOD_MIN       , QFVI_SAMPLE_PERIOD_MINIMUM_R          , QFVI_SAMPLE_PERIOD_MINIMUM_R, CH_MDLY_INTERVAL_RESET},
      {"QFVI_SAMPLE_PERIOD_MAX_VALID"         , false   , QFVI_SAMPLE_PERIOD_MAX_VALID         , QFVI_SAMPLE_PERIOD_MAX_VALID , QFVI_SAMPLE_PERIOD_MAX_VALID          , QFVI_SAMPLE_PERIOD_MAX_VALID, CH_MDLY_INTERVAL_QFVI_MAX_VALID},
      {"FPVI_SAMPLE_PERIOD_MAX"               , false   , FPVI_SAMPLE_PERIOD_MAX               , FPVI_SAMPLE_PERIOD_MAX       , FPVI_SAMPLE_PERIOD_MAX                , FPVI_SAMPLE_PERIOD_MAX      , CH_MDLY_INTERVAL},
      {"FPVI_SAMPLE_PERIOD_MAX_QFVI"          , false   , FPVI_SAMPLE_PERIOD_MAX_QFVI          , FPVI_SAMPLE_PERIOD_MAX       , FPVI_SAMPLE_PERIOD_MAX_QFVI           , FPVI_SAMPLE_PERIOD_MAX_QFVI , CH_MDLY_INTERVAL},
      {"FPVI_SAMPLE_PERIOD_MAX_QFVI + halfLsb", false   , FPVI_SAMPLE_PERIOD_MAX_QFVI + halfLsb, FPVI_SAMPLE_PERIOD_MAX       , FPVI_SAMPLE_PERIOD_MAX_QFVI + halfLsb , FPVI_SAMPLE_PERIOD_MAX_QFVI , CH_MDLY_INTERVAL},
      {"QFVI/FPVI_SAMPLE_PERIOD_MIN - halfLsb", true    , FPVI_SAMPLE_PERIOD_MIN - halfLsb     , FPVI_SAMPLE_PERIOD_MIN       , QFVI_SAMPLE_PERIOD_MINIMUM_R - halfLsb, QFVI_SAMPLE_PERIOD_MINIMUM_R, CH_MDLY_INTERVAL_RESET},
      {"QFVI/FPVI_SAMPLE_PERIOD_MIN"          , true    , FPVI_SAMPLE_PERIOD_MIN               , FPVI_SAMPLE_PERIOD_MIN       , QFVI_SAMPLE_PERIOD_MINIMUM_R          , QFVI_SAMPLE_PERIOD_MINIMUM_R, CH_MDLY_INTERVAL_RESET},
      {"QFVI_SAMPLE_PERIOD_MAX_VALID"         , true    , QFVI_SAMPLE_PERIOD_MAX_VALID         , QFVI_SAMPLE_PERIOD_MAX_VALID , QFVI_SAMPLE_PERIOD_MAX_VALID          , QFVI_SAMPLE_PERIOD_MAX_VALID, CH_MDLY_INTERVAL_QFVI_MAX_VALID},
      {"FPVI_SAMPLE_PERIOD_MAX"               , true    , FPVI_SAMPLE_PERIOD_MAX               , FPVI_SAMPLE_PERIOD_MAX       , FPVI_SAMPLE_PERIOD_MAX                , QFVI_SAMPLE_PERIOD_MAX_VALID, CH_MDLY_INTERVAL},
      {"FPVI_SAMPLE_PERIOD_MAX_QFVI"          , true    , FPVI_SAMPLE_PERIOD_MAX_QFVI          , FPVI_SAMPLE_PERIOD_MAX       , FPVI_SAMPLE_PERIOD_MAX_QFVI           , QFVI_SAMPLE_PERIOD_MAX_VALID, CH_MDLY_INTERVAL},
      {"FPVI_SAMPLE_PERIOD_MAX_QFVI + halfLsb", true    , FPVI_SAMPLE_PERIOD_MAX_QFVI + halfLsb, FPVI_SAMPLE_PERIOD_MAX       , FPVI_SAMPLE_PERIOD_MAX_QFVI + halfLsb , QFVI_SAMPLE_PERIOD_MAX_VALID, CH_MDLY_INTERVAL}
    };

    // Setup
    FloatM1D resultM1D;
    FloatM2D resultM2D;
    VERBOSE(VI.SetMeasureSamples(allVi, 10)); // Need to set samples > 1 to update CH_MDLY in VI.MeasureVAverage()
    unsigned prevExpRegFPVI(CH_MDLY_INTERVAL_RESET);

    unsigned idx(0);
    unsigned const numCases(testsMeasureDelays.size());
    for (auto const &test : testsMeasureDelays) {
      std::ostringstream stm;
      stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", "<<test.testId<<", Extended Validation,"<<((test.isExtVal) ? "On" : "Off");
      subTestHeader(stm.str(), 3);

      VERBOSE(setExtendedValidation(test.isExtVal));

      if ((idx == 1) || (idx == numCases-1))
        NEGATIVE(VI.SetMeasureDelay(allVi, (isAllPinsFPVI(allVi)) ? test.setValFPVI : test.setValQFVI)); // Value out of range
      else if (isAllPinsFPVI(allVi) && test.isExtVal && 
              (test.setValQFVI == FPVI_SAMPLE_PERIOD_MAX) || 
              (test.isExtVal && (test.setValQFVI == FPVI_SAMPLE_PERIOD_MAX_QFVI)))
        NEGATIVE(VI.SetMeasureDelay(allVi, (isAllPinsFPVI(allVi)) ? test.setValFPVI : test.setValQFVI)); // Extended Validation
      else
        VERBOSE(VI.SetMeasureDelay(allVi, (isAllPinsFPVI(allVi)) ? test.setValFPVI : test.setValQFVI));
      VERBOSE_CHECK_CLOSE(allVi, (isAllPinsFPVI(allVi)) ? test.expValFPVI : test.expValQFVI, VI.GetMeasureDelay(allVi), 0.0);
      FPVI_CHECK_REGISTER(allVi, CH_MDLY, CH_MDLY_INTERVAL, CH_MDLY_INTERVAL_OFFSET, prevExpRegFPVI);

      Sites saved_sites = ActiveSites;
      for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) { // site-loop to avoid the random order of multithreading.
        RunTime.SetActiveSites (*siter);
        NEGATIVE(VI.MeasureVAverage(allVi, resultM1D, floatM1Dvoid)); // Extended Validation
      }
      RunTime.SetActiveSites(saved_sites);
      
      FPVI_CHECK_REGISTER(allVi, CH_MDLY, CH_MDLY_INTERVAL, CH_MDLY_INTERVAL_OFFSET, test.expRegFPVI);

      // Reset when starting isExtVal testing, also remember last reg val or reset back to CH_MDLY_INTERVAL_RESET
      if (test.setValFPVI == FPVI_SAMPLE_PERIOD_MAX_QFVI + halfLsb) {
        VERBOSE(VI.SetMeasureDelay(allVi, (isAllPinsFPVI(viah)) ? FPVI_SAMPLE_PERIOD_DEF : QFVI_SAMPLE_PERIOD_MINIMUM_R));
        PinML testPins(isAllPinsFPVI(viah) ? allVi : viah);
        
        Sites saved_sites = ActiveSites;
        for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) { // site-loop to avoid the random order of multithreading.
          RunTime.SetActiveSites (*siter);
          NEGATIVE(VI.MeasureVSamples(testPins, resultM2D, floatM2Dvoid)); // Extended Validation
        }
        RunTime.SetActiveSites(saved_sites);

        prevExpRegFPVI = CH_MDLY_INTERVAL_RESET;
      }
      else
        prevExpRegFPVI = test.expRegFPVI;
    }
    VERBOSE(setExtendedValidation(false));

    // Cleanup
    VERBOSE(VI.SetMeasureDelay(allVi, (isAllPinsFPVI(viah)) ? FPVI_SAMPLE_PERIOD_DEF : QFVI_SAMPLE_PERIOD_MINIMUM_R));
    VERBOSE(VI.MeasureVAverage(allVi, resultM1D, floatM1Dvoid)); // Need to set samples > 1 to update CH_MDLY
    VERBOSE(VI.SetMeasureSamples(allVi, FPVI_MEASURE_SAMPLES_MIN));
    VERBOSE(VI.MeasureVAverage(allVi, resultM1D, floatM1Dvoid)); // Need to call VI.MeasureVAverage() again to set MSMPL_REQ

    // Test when Extended Validation warning on a couple of pins with different values on each.
    // The message stops when 5+ pins fail E.V., so test the case with 4 pins and different values on each.
    subTestHeader("SetMeasureDelay Complex Extended Validation Warning", 3);
    VERBOSE(setExtendedValidation(true));
    const PinML pins("pin1ah+pin2ah"); // 2 sites * 2 pins
    const int numPinsEV(pins.GetNumPins());
    FloatM1D invalidDelaysM(numPinsEV, FPVI_SAMPLE_PERIOD_MAX);
    for (int idx(0); idx < numPinsEV; ++idx)
      invalidDelaysM.SetValue(idx, FPVI_SAMPLE_PERIOD_MAX + ((idx+1) * 100e-6));
    NEGATIVE(VI.SetMeasureDelay(pins, invalidDelaysM)); // Extended Validation (QFVI/FPVI)

    // Cleanup
    VERBOSE(VI.SetMeasureDelay(allVi, (isAllPinsFPVI(viah)) ? FPVI_SAMPLE_PERIOD_DEF : QFVI_SAMPLE_PERIOD_MINIMUM_R));
    VERBOSE(setExtendedValidation(false));
  }

  { // SetMeasureFilter
    constexpr double filterFrequency(FPVI_MEASURE_FILTER_FREQUENCY_DEF); // FPVI does not support Frequency, will be ignored
    const FloatM frequencyM(filterFrequency);
    const FloatM1D frequencyM1D(numPins, filterFrequency);
    const VIFilterTypeS filterTypeSvoid(UTL_VOID);

    subTestHeader("SetMeasureFilter(PinML, VIFilterTypeS, FloatM)", 3);
    VERBOSE(VI.SetMeasureFilter(pinMLvoid, VI_FILTER_BYPASS, frequencyM)); // noop
    VERBOSE(VI.SetMeasureFilter(pinMLempty, VI_FILTER_LOW_PASS, frequencyM)); // noop
    VERBOSE(VI.SetMeasureFilter(testPins, filterTypeSvoid, frequencyM)); // TODO should not throw exception but does "Warning: Attempt to use iterator" on QFVI, noop on FPVI
    VERBOSE(VI.SetMeasureFilter(testPins, VI_FILTER_BYPASS, floatMvoid)); // set to VI_FILTER_BYPASS
    VERBOSE(VI.SetMeasureFilter(testPins, VI_FILTER_LOW_PASS, FloatM(-1000))); // set to VI_FILTER_LOW_PASS

    subTestHeader("SetMeasureFilter(PinML, VIFilterTypeS, FloatM1D)", 3);
    VERBOSE(VI.SetMeasureFilter(pinMLvoid, VI_FILTER_BYPASS, frequencyM1D)); // noop
    VERBOSE(VI.SetMeasureFilter(pinMLempty, VI_FILTER_LOW_PASS, frequencyM1D)); // noop
    VERBOSE(VI.SetMeasureFilter(testPins, filterTypeSvoid, frequencyM1D)); // TODO should not throw exception but does "Warning: Attempt to use iterator" on QFVI, noop on FPVI
    VERBOSE(VI.SetMeasureFilter(testPins, VI_FILTER_BYPASS, floatM1Dvoid)); // set to VI_FILTER_BYPASS
    VERBOSE(VI.SetMeasureFilter(testPins, VI_FILTER_LOW_PASS, FloatM1D(numPins, 1000))); // set to VI_FILTER_LOW_PASS
  }

  { // SetMeasureIRange

    subTestHeader("SetMeasureIRange(PinML, FloatM)", 3);
    VERBOSE(VI.SetMeasureIRange(pinMLvoid, FloatM(1))); // noop
    VERBOSE(VI.SetMeasureIRange(pinMLempty, FloatM(2))); // noop
    NEGATIVE(VI.SetMeasureIRange(testPins, floatMvoid)); // Inconsistent pin and data sizes
    NEGATIVE(VI.SetMeasureIRange(testPins, FloatM(FPVI_IRANGE_DEF + 1))); // Value out of range
    NEGATIVE(VI.SetMeasureIRange(testPins, FloatM(-FPVI_IRANGE_DEF - 1))); // Value out of range

    subTestHeader("SetMeasureIRange(PinML, FloatM1D)", 3);
    const PinML pin2ah("pin2ah");
    VERBOSE(VI.SetMeasureIRange(pinMLvoid, FloatM1D(numPins, 1))); // noop
    VERBOSE(VI.SetMeasureIRange(pinMLempty, FloatM1D(numPins, 2))); // noop
    NEGATIVE(VI.SetMeasureIRange(testPins, floatM1Dvoid)); // Inconsistent pin and data sizes
    NEGATIVE(VI.SetMeasureIRange(testPins, FloatM1D(numPins, FPVI_IRANGE_DEF + 1))); // Value out of range
    NEGATIVE(VI.SetMeasureIRange(testPins, FloatM1D(numPins, -FPVI_IRANGE_DEF - 1))); // Value out of range

    //set clamp on non master pins Stacked
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX, VI_CONFIG_PULSED));
    NEGATIVE(VI.SetMeasureIRange(pin2ah, FloatM1D(1, 1))); // It is not allowed to set current range while the pin is non-master
    VERBOSE(VI.SetConfigIndependent(pin1ah));

    //set clamp on non master pins Ganged
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 2, VI_CONFIG_PULSED));
    NEGATIVE(VI.SetMeasureIRange(pin2ah, FloatM1D(1, 1))); // It is not allowed to set current range while the pin is non-master
    VERBOSE(VI.SetConfigIndependent(pin1ah));
  }

  { // SetMeasureMethod
    subTestHeader("SetMeasureMethod(MeasureMethodS)", 3);
    VERBOSE(VI.SetMeasureMethod(MeasureMethodS(UTL_VOID))); // noop
  }

  { // SetMeasureSamples
    subTestHeader("SetMeasureSamples(PinML, UnsignedM)", 3);
    VERBOSE(VI.SetMeasureSamples(pinMLvoid, UnsignedM(3))); // noop
    VERBOSE(VI.SetMeasureSamples(pinMLempty, UnsignedM(4))); // noop
    NEGATIVE(VI.SetMeasureSamples(testPins, unsignedMvoid)); // Inconsistent pin and data sizes
    NEGATIVE(VI.SetMeasureSamples(testPins, UnsignedM(FPVI_MEASURE_SAMPLES_MIN - 1))); // Value out of range
    NEGATIVE(VI.SetMeasureSamples(testPins, UnsignedM(FPVI_MEASURE_SAMPLES_MAX + 1))); // Value out of range

    subTestHeader("SetMeasureSamples(PinML, UnsignedM1D)", 3);
    VERBOSE(VI.SetMeasureSamples(pinMLvoid, UnsignedM1D(numPins, 3))); // noop
    VERBOSE(VI.SetMeasureSamples(pinMLempty, UnsignedM1D(numPins, 4))); // noop
    NEGATIVE(VI.SetMeasureSamples(testPins, unsignedM1Dvoid)); // Inconsistent pin and data sizes
    NEGATIVE(VI.SetMeasureSamples(testPins, UnsignedM1D(numPins, FPVI_MEASURE_SAMPLES_MIN - 1))); // Value out of range
    NEGATIVE(VI.SetMeasureSamples(testPins, UnsignedM1D(numPins, FPVI_MEASURE_SAMPLES_MAX + 1))); // Value out of range
  }

  { // SetMeasureVRange
    const PinML pin2ah("pin2ah");

    subTestHeader("SetMeasureVRange(PinML, FloatM)", 3);
    VERBOSE(VI.SetMeasureVRange(pinMLvoid, FloatM(1))); // noop
    VERBOSE(VI.SetMeasureVRange(pinMLempty, FloatM(2))); // noop
    NEGATIVE(VI.SetMeasureVRange(testPins, floatMvoid)); // Inconsistent pin and data sizes
    NEGATIVE(VI.SetMeasureVRange(testPins, FloatM(FPVI_MVRANGE_DEF + 1))); // Value out of range
    NEGATIVE(VI.SetMeasureVRange(testPins, FloatM(-FPVI_MVRANGE_DEF - 1))); // Value out of range

    subTestHeader("SetMeasureVRange(PinML, FloatM1D)", 3);
    VERBOSE(VI.SetMeasureVRange(pinMLvoid, FloatM1D(numPins, 1))); // noop
    VERBOSE(VI.SetMeasureVRange(pinMLempty, FloatM1D(numPins, 2))); // noop
    VERBOSE(VI.SetMeasureVRange(testPins, floatM1Dvoid)); // Inconsistent pin and data sizes
    NEGATIVE(VI.SetMeasureVRange(testPins, FloatM1D(numPins, FPVI_MVRANGE_DEF + 1))); // Value out of range
    NEGATIVE(VI.SetMeasureVRange(testPins, FloatM1D(numPins, -FPVI_MVRANGE_DEF - 1))); // Value out of range

    //set clamp on non master pins Stacked
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX, VI_CONFIG_PULSED));
    VERBOSE(VI.SetMeasureVRange(pin2ah, FloatM1D(1, 10)));
    VERBOSE(VI.SetConfigIndependent(pin1ah));

    //set clamp on non master pins Ganged
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 2, VI_CONFIG_PULSED));
    VERBOSE(VI.SetMeasureVRange(pin2ah, FloatM1D(1, 10)));
    VERBOSE(VI.SetConfigIndependent(pin1ah));
  }

  { // SetSamplesAverageCount

    subTestHeader("SetSamplesAverageCount(PinML, UnsignedM)", 3);
    VERBOSE(VI.SetSamplesAverageCount(pinMLvoid, UnsignedM(1))); // noop
    VERBOSE(VI.SetSamplesAverageCount(pinMLempty, UnsignedM(1))); // noop
    VERBOSE(VI.SetSamplesAverageCount(testPins, unsignedMvoid)); // noop
    VERBOSE(VI.SetSamplesAverageCount(testPins, UnsignedM(1))); // noop

    subTestHeader("SetSamplesAverageCount(PinML, UnsignedM1D)", 3);
    VERBOSE(VI.SetSamplesAverageCount(pinMLvoid, UnsignedM1D(numPins, 1))); // noop
    VERBOSE(VI.SetSamplesAverageCount(pinMLempty, UnsignedM1D(numPins, 1))); // noop
    VERBOSE(VI.SetSamplesAverageCount(testPins, unsignedM1Dvoid)); // noop
    VERBOSE(VI.SetSamplesAverageCount(testPins, UnsignedM1D(numPins, 1))); // noop
  }

  { // StartMeasure
    const PinML pin2ah("pin2ah");
    { // UTL_VI_ATOMIC_MEASURE_START_TASK
      subTestHeader("StartMeasure(PinML, MeasureType, MeasureModeM)", 3);
      VERBOSE(VI.StartMeasure(pinMLvoid, measureTypeSvoid, measureModeMvoid)); // noop
      VERBOSE(VI.StartMeasure(pinMLempty, measureTypeSvoid, measureModeMvoid)); // noop

      subTestHeader("StartMeasure(PinML, MeasureType, MeasureModeM1D)", 3);
      VERBOSE(VI.StartMeasure(pinMLvoid, measureTypeSvoid, measureModeM1Dvoid)); // noop
      VERBOSE(VI.StartMeasure(pinMLempty, measureTypeSvoid, measureModeM1Dvoid)); // noop
      for (const VIMeasureTypeS &type :unsupportedMeasureTypes) {
        NEGATIVE(VI.StartMeasure(testPins, type, measureModeM1Dvoid)); // Invalid measurement type
      }
      VERBOSE(VI.SetConfig(pin1ah, 60_V, 10_A)); // gang 2
      if (isAllPinsFPVI(pin1ah)) {
        VERBOSE(VI.Gate(pin1ah, VI_GATE_ON));
      }
      NEGATIVE(VI.StartMeasure(pin2ah, VI_MEASURE_V, VI_MEASURE_AVERAGE)); // It is not allowed to clear measure for non-master pin
      VERBOSE(VI.SetConfigIndependent(pin1ah));

      VERBOSE(VI.Gate(pin1ah, VI_GATE_OFF_HIZ));
      VERBOSE(VI.Connect(pin1ah, VI_TO_DUT, VI_MODE_REMOTE));
      NEGATIVE(VI.StartMeasure(pin1ah, VI_MEASURE_V, VI_MEASURE_AVERAGE)); // Instrument FPVI should be gated on before starting the measurement.(UTL_ERR_GENERIC_ADVISORY only show in learn mode)
    }

    { // UTL_VI_MEASURE_START_TASK
      subTestHeader("StartMeasure(PinML, MeasureType, MeasureModeM, Range(floatM), Samples(unsignedM), Delay(floatM))", 3);
      if (isAllPinsFPVI(pin1ah)) {
        VERBOSE(VI.Gate(pin1ah, VI_GATE_ON));
      }
      VERBOSE(VI.StartMeasure(pinMLvoid, measureTypeSvoid, measureModeMvoid, floatMvoid, unsignedMvoid, floatMvoid)); // noop
      VERBOSE(VI.StartMeasure(pinMLempty, measureTypeSvoid, measureModeMvoid, floatMvoid, unsignedMvoid, floatMvoid)); // noop

      subTestHeader("StartMeasure(PinML, MeasureType, MeasureModeM1D, Range(floatM1D), Samples(unsignedM1D), Delay(floatM1D))", 3);
      VERBOSE(VI.StartMeasure(pinMLvoid, measureTypeSvoid, measureModeM1Dvoid, floatM1Dvoid, unsignedM1Dvoid, floatM1Dvoid)); // noop
      VERBOSE(VI.StartMeasure(pinMLempty, measureTypeSvoid, measureModeM1Dvoid, floatM1Dvoid, unsignedM1Dvoid, floatM1Dvoid)); // noop
      for (const VIMeasureTypeS &type :unsupportedMeasureTypes) {
        NEGATIVE(VI.StartMeasure(testPins, type, measureModeM1Dvoid, floatM1Dvoid, unsignedM1Dvoid, floatM1Dvoid)); // Invalid measurement type
      }
      const double vRangeLSB(61.44 * 2.0 / CH_FDAC_F_DATA);
      NEGATIVE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, FPVI_VOLTAGE_MIN-vRangeLSB/2, unsignedMvoid, floatMvoid)); // Invalid range
      NEGATIVE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, FPVI_VOLTAGE_MAX+vRangeLSB/2, unsignedMvoid, floatMvoid)); // Invalid range
      const double iRangeLSB(5.69287 * 2.0 / CH_FDAC_F_DATA);
      NEGATIVE(VI.StartMeasure(testPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, FPVI_CURRENT_MIN-iRangeLSB/2, unsignedMvoid, floatMvoid)); // Invalid measurement type
      NEGATIVE(VI.StartMeasure(testPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, FPVI_CURRENT_MAX+iRangeLSB/2, unsignedMvoid, floatMvoid)); // Invalid measurement type
      NEGATIVE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, FPVI_VOLTAGE_MAX, FPVI_MEASURE_SAMPLES_MIN-1, floatMvoid)); // Invalid samples
      NEGATIVE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, FPVI_VOLTAGE_MAX, FPVI_MEASURE_SAMPLES_MAX+1, floatMvoid)); // Invalid samples
      NEGATIVE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, FPVI_VOLTAGE_MAX, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MIN-FPVI_SAMPLE_PERIOD_LSB/2)); // Invalid delay
      NEGATIVE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, FPVI_VOLTAGE_MAX, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MAX_QFVI+FPVI_SAMPLE_PERIOD_LSB/2)); // Invalid delay
      VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, FPVI_VOLTAGE_MAX, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MAX_QFVI)); // noop
      NEGATIVE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, FPVI_VOLTAGE_MAX, isAllPinsFPVI(testPins) ? FPVI_MEASURE_SAMPLES_MAX : FPVI_MEASURE_SAMPLES_MAX/2, FPVI_SAMPLE_PERIOD_MAX_QFVI)); // Insufficient measure memory

      VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, FPVI_VOLTAGE_MAX, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MAX_QFVI, 100)); // noop
      VERBOSE(VI.ClearMeasurements(testPins));

      VERBOSE(VI.SetConfig(pin1ah, 60_V, 10_A)); // gang 2
      if (isAllPinsFPVI(pin1ah)) {
        VERBOSE(VI.Gate(pin1ah, VI_GATE_ON));
      }
      NEGATIVE(VI.StartMeasure(pin2ah, VI_MEASURE_V, VI_MEASURE_AVERAGE, FPVI_VOLTAGE_MAX, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MAX_QFVI)); // It is not allowed to start measure for non-master pin
      VERBOSE(VI.SetConfigIndependent(pin1ah));

      //Sample Average count is not supported by FPVI
      subTestHeader("StartMeasure(PinML, MeasureType, MeasureModeM, Range(floatM), Samples(unsignedM), Delay(floatM), SamplesAverageCount(unsignedM))", 3);
      VERBOSE(VI.StartMeasure(pinMLvoid, measureTypeSvoid, measureModeMvoid, floatMvoid, unsignedMvoid, floatMvoid, unsignedMvoid)); // noop
      VERBOSE(VI.StartMeasure(pinMLempty, measureTypeSvoid, measureModeMvoid, floatMvoid, unsignedMvoid, floatMvoid, unsignedMvoid)); // noop

      subTestHeader("StartMeasure(PinML, MeasureType, MeasureModeM1D, Range(floatM1D), Samples(unsignedM1D), Delay(floatM1D), SamplesAverageCount(unsignedM1D))", 3);
      VERBOSE(VI.StartMeasure(pinMLvoid, measureTypeSvoid, measureModeM1Dvoid, floatM1Dvoid, unsignedM1Dvoid, floatM1Dvoid, unsignedM1Dvoid)); // noop
      VERBOSE(VI.StartMeasure(pinMLempty, measureTypeSvoid, measureModeM1Dvoid, floatM1Dvoid, unsignedM1Dvoid, floatM1Dvoid, unsignedM1Dvoid)); // noop

      VERBOSE(VI.Gate(pin1ah, VI_GATE_OFF_HIZ));
      VERBOSE(VI.Connect(pin1ah, VI_TO_DUT, VI_MODE_REMOTE));
      NEGATIVE(VI.StartMeasure(pin1ah, VI_MEASURE_V, VI_MEASURE_AVERAGE, FPVI_VOLTAGE_MAX, FPVI_MEASURE_SAMPLES_MIN, FPVI_SAMPLE_PERIOD_MAX_QFVI, 100)); // Instrument FPVI should be gated on before starting the measurement.(UTL_ERR_GENERIC_ADVISORY only show in learn mode)
    }
  }
  
  subTestHeader("StartMeasureDiff(PinML, PinML, VIMeasureTypeS, VIMeasureModeM)", 3);
  {
    VERBOSE(VI.StartMeasureDiff(pinMLvoid, pinMLvoid, measureTypeSvoid, measureModeMvoid)); // noop
    VERBOSE(VI.StartMeasureDiff(pinMLempty, pinMLvoid, measureTypeSvoid, measureModeMvoid)); // noop
    if (isAllPinsFPVI(testPins)) {
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    }
    NEGATIVE(VI.StartMeasureDiff(testPins, pinMLvoid, measureTypeSvoid, measureModeMvoid)); // Unsupported measure task
    NEGATIVE(VI.StartMeasureDiff(testPins, pinMLempty, measureTypeSvoid, measureModeMvoid)); // Unsupported measure task
    NEGATIVE(VI.StartMeasureDiff(testPins, testPins, measureTypeSvoid, measureModeMvoid)); // Unsupported measure task
  }

  subTestHeader("StartMeasureDiff(PinML, PinML, VIMeasureTypeS, VIMeasureModeM1D)", 3);
  {
    VERBOSE(VI.StartMeasureDiff(pinMLvoid, pinMLvoid, measureTypeSvoid, measureModeM1Dvoid)); // noop
    VERBOSE(VI.StartMeasureDiff(pinMLempty, pinMLvoid, measureTypeSvoid, measureModeM1Dvoid)); // noop
    NEGATIVE(VI.StartMeasureDiff(testPins, pinMLvoid, measureTypeSvoid, measureModeM1Dvoid)); // Unsupported measure task
    NEGATIVE(VI.StartMeasureDiff(testPins, pinMLempty, measureTypeSvoid, measureModeM1Dvoid)); // Unsupported measure task
    NEGATIVE(VI.StartMeasureDiff(testPins, testPins, measureTypeSvoid, measureModeM1Dvoid)); // Unsupported measure task
  }

  subTestHeader("StartMeasureDiff(PinML, PinML, VIMeasureTypeS, VIMeasureModeM, FloatM, UnsignedM, FloatM)", 3);
  {
    VERBOSE(VI.StartMeasureDiff(pinMLvoid, pinMLvoid, measureTypeSvoid, measureModeMvoid, floatMvoid, unsignedMvoid, floatMvoid)); // noop
    VERBOSE(VI.StartMeasureDiff(pinMLempty, pinMLvoid, measureTypeSvoid, measureModeMvoid, floatMvoid, unsignedMvoid, floatMvoid)); // noop
    NEGATIVE(VI.StartMeasureDiff(testPins, pinMLvoid, measureTypeSvoid, measureModeMvoid, floatMvoid, unsignedMvoid, floatMvoid)); // Unsupported measure task
    NEGATIVE(VI.StartMeasureDiff(testPins, pinMLempty, measureTypeSvoid, measureModeMvoid, floatMvoid, unsignedMvoid, floatMvoid)); // Unsupported measure task
    NEGATIVE(VI.StartMeasureDiff(testPins, testPins, measureTypeSvoid, measureModeMvoid, floatMvoid, unsignedMvoid, floatMvoid)); // Unsupported measure task
  }

  subTestHeader("StartMeasureDiff(PinML, PinML, VIMeasureTypeS, VIMeasureModeM1D, FloatM1D, UnsignedM1D, FloatM1D)", 3);
  {
    VERBOSE(VI.StartMeasureDiff(pinMLvoid, pinMLvoid, measureTypeSvoid, measureModeM1Dvoid, floatM1Dvoid, unsignedM1Dvoid, floatM1Dvoid)); // noop
    VERBOSE(VI.StartMeasureDiff(pinMLempty, pinMLvoid, measureTypeSvoid, measureModeM1Dvoid, floatM1Dvoid, unsignedM1Dvoid, floatM1Dvoid)); // noop
    NEGATIVE(VI.StartMeasureDiff(testPins, pinMLvoid, measureTypeSvoid, measureModeM1Dvoid, floatM1Dvoid, unsignedM1Dvoid, floatM1Dvoid)); // Unsupported measure task
    NEGATIVE(VI.StartMeasureDiff(testPins, pinMLempty, measureTypeSvoid, measureModeM1Dvoid, floatM1Dvoid, unsignedM1Dvoid, floatM1Dvoid)); // Unsupported measure task
    NEGATIVE(VI.StartMeasureDiff(testPins, testPins, measureTypeSvoid, measureModeM1Dvoid, floatM1Dvoid, unsignedM1Dvoid, floatM1Dvoid)); // Unsupported measure task
  }

  subTestHeader("StartMeasureDiff(PinML, PinML, VIMeasureTypeS, VIMeasureModeM, FloatM, UnsignedM, FloatM, UnsignedM)", 3);
  {
    VERBOSE(VI.StartMeasureDiff(pinMLvoid, pinMLvoid, measureTypeSvoid, measureModeMvoid, floatMvoid, unsignedMvoid, floatMvoid, unsignedMvoid)); // noop
    VERBOSE(VI.StartMeasureDiff(pinMLempty, pinMLvoid, measureTypeSvoid, measureModeMvoid, floatMvoid, unsignedMvoid, floatMvoid, unsignedMvoid)); // noop
    NEGATIVE(VI.StartMeasureDiff(testPins, pinMLvoid, measureTypeSvoid, measureModeMvoid, floatMvoid, unsignedMvoid, floatMvoid, unsignedMvoid)); // Unsupported measure task
    NEGATIVE(VI.StartMeasureDiff(testPins, pinMLempty, measureTypeSvoid, measureModeMvoid, floatMvoid, unsignedMvoid, floatMvoid, unsignedMvoid)); // Unsupported measure task
    NEGATIVE(VI.StartMeasureDiff(testPins, testPins, measureTypeSvoid, measureModeMvoid, floatMvoid, unsignedMvoid, floatMvoid, unsignedMvoid)); // Unsupported measure task
  }

  subTestHeader("StartMeasureDiff(PinML, PinML, VIMeasureTypeS, VIMeasureModeM1D, FloatM1D, UnsignedM1D, FloatM1D, UnsignedM1D)", 3);
  {
    VERBOSE(VI.StartMeasureDiff(pinMLvoid, pinMLvoid, measureTypeSvoid, measureModeM1Dvoid, floatM1Dvoid, unsignedM1Dvoid, floatM1Dvoid, unsignedM1Dvoid)); // noop
    VERBOSE(VI.StartMeasureDiff(pinMLempty, pinMLvoid, measureTypeSvoid, measureModeM1Dvoid, floatM1Dvoid, unsignedM1Dvoid, floatM1Dvoid, unsignedM1Dvoid)); // noop
    NEGATIVE(VI.StartMeasureDiff(testPins, pinMLvoid, measureTypeSvoid, measureModeM1Dvoid, floatM1Dvoid, unsignedM1Dvoid, floatM1Dvoid, unsignedM1Dvoid)); // Unsupported measure task
    NEGATIVE(VI.StartMeasureDiff(testPins, pinMLempty, measureTypeSvoid, measureModeM1Dvoid, floatM1Dvoid, unsignedM1Dvoid, floatM1Dvoid, unsignedM1Dvoid)); // Unsupported measure task
    NEGATIVE(VI.StartMeasureDiff(testPins, testPins, measureTypeSvoid, measureModeM1Dvoid, floatM1Dvoid, unsignedM1Dvoid, floatM1Dvoid, unsignedM1Dvoid)); // Unsupported measure task
  }

  ////////////////////////////////////////////////////////////////////////////
  subTestHeader("Ripple (Modulation)");
  subTestHeader("ConnectRipple(PinML, VIRipleConnectPathM, VIRippleModeM)", 3);
  {
    VIRippleConnectPathM const rippleConnectPathMvoid(UTL_VOID);
    VIRippleModeM const rippleModeMvoid(UTL_VOID);
    VERBOSE(VI.ConnectRipple(pinMLvoid, rippleConnectPathMvoid, rippleModeMvoid)); // noop
    VERBOSE(VI.ConnectRipple(pinMLempty, rippleConnectPathMvoid, rippleModeMvoid)); // noop
    NEGATIVE(VI.ConnectRipple(testPins, rippleConnectPathMvoid, rippleModeMvoid)); // Inconsistent pin and data sizes and gate on is needed
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    NEGATIVE(VI.ConnectRipple(testPins, VI_RIPPLE_TO_DUT_DIFF, VI_RIPPLE_INVERTED)); // Value out of range
    NEGATIVE(VI.ConnectRipple(testPins, VI_RIPPLE_TO_ABUS, VI_RIPPLE_INVERTED)); // Value out of range
    NEGATIVE(VI.ConnectRipple(testPins, VI_RIPPLE_TO_ABUS_DIFF, VI_RIPPLE_INVERTED)); // Value out of range
    NEGATIVE(VI.ConnectRipple(testPins, VI_RIPPLE_SOURCE, VI_RIPPLE_INVERTED)); // Value out of range
    NEGATIVE(VI.ConnectRipple(testPins, VI_RIPPLE_TO_DUT, VI_RIPPLE_NONINVERTED)); // Value out of range
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
  }

  subTestHeader("ConnectRipple(PinML, VIRipleConnectPathM1D, VIRippleModeM1D)", 3);
  {
    VIRippleConnectPathM1D const rippleConnectPathM1Dvoid(UTL_VOID);
    VIRippleModeM1D const rippleModeM1Dvoid(UTL_VOID);
    VIRippleModeM1D const rippleInvertedM1D(numPins, VI_RIPPLE_INVERTED);
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    VERBOSE(VI.ConnectRipple(pinMLvoid, rippleConnectPathM1Dvoid, rippleModeM1Dvoid)); // noop
    VERBOSE(VI.ConnectRipple(pinMLempty, rippleConnectPathM1Dvoid, rippleModeM1Dvoid)); // noop
    NEGATIVE(VI.ConnectRipple(testPins, rippleConnectPathM1Dvoid, rippleModeM1Dvoid)); // Inconsistent pin and data sizes
    NEGATIVE(VI.ConnectRipple(testPins, VIRippleConnectPathM1D(numPins, VI_RIPPLE_TO_DUT_DIFF), rippleInvertedM1D)); // Value out of range
    NEGATIVE(VI.ConnectRipple(testPins, VIRippleConnectPathM1D(numPins, VI_RIPPLE_TO_ABUS), rippleInvertedM1D)); // Value out of range
    NEGATIVE(VI.ConnectRipple(testPins, VIRippleConnectPathM1D(numPins, VI_RIPPLE_TO_ABUS_DIFF), rippleInvertedM1D)); // Value out of range
    NEGATIVE(VI.ConnectRipple(testPins, VIRippleConnectPathM1D(numPins, VI_RIPPLE_SOURCE), rippleInvertedM1D)); // Value out of range
    NEGATIVE(VI.ConnectRipple(testPins, VIRippleConnectPathM1D(numPins, VI_RIPPLE_TO_DUT), VIRippleModeM1D(numPins, VI_RIPPLE_NONINVERTED))); // Value out of range

    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX, VI_CONFIG_PULSED));
    NEGATIVE(VI.ConnectRipple(PinML("pin2ah"), VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED)); // It is not allowed to connect ripple while the pin is non-master, there is at least one non-master pin inside
    VERBOSE(VI.SetConfigIndependent(pin1ah));
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
  }

  subTestHeader("DisconnectRipple(PinML)", 3);
  {
    VERBOSE(VI.DisconnectRipple(pinMLvoid)); // noop
    VERBOSE(VI.DisconnectRipple(pinMLempty)); // noop

    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX, VI_CONFIG_PULSED));
    NEGATIVE(VI.DisconnectRipple(PinML("pin2ah"))); // It is not allowed to disconnect ripple while the pin is non-master, there is at least one non-master pin inside.
    VERBOSE(VI.SetConfigIndependent(pin1ah));
  }

  subTestHeader("GetRippleConnectPath(PinM)", 3);
  VERBOSE(VI.GetRippleConnectPath(pinMvoid)); // noop
  VERBOSE(VI.GetRippleConnectPath(pinMempty)); // noop
  
  subTestHeader("GetRippleConnectPath(PinML)", 3);
  VERBOSE(VI.GetRippleConnectPath(pinMLvoid)); // noop
  VERBOSE(VI.GetRippleConnectPath(pinMLempty)); // noop

  subTestHeader("GetRippleMode(PinM)", 3);
  VERBOSE(VI.GetRippleMode(pinMvoid)); // noop
  VERBOSE(VI.GetRippleMode(pinMempty)); // noop

  subTestHeader("GetRippleMode(PinML)", 3);
  VERBOSE(VI.GetRippleMode(pinMLvoid)); // noop
  VERBOSE(VI.GetRippleMode(pinMLempty)); // noop

  subTestHeader("SetRippleGain(PinML, FloatM)", 3);
  VERBOSE(VI.SetRippleGain(pinMLvoid, floatMvoid)); // noop
  VERBOSE(VI.SetRippleGain(pinMLempty, floatMvoid)); // noop
  NEGATIVE(VI.SetRippleGain(testPins, floatMvoid)); // Inconsistent pin and data sizes
  NEGATIVE(VI.SetRippleGain(testPins, 1.0 + std::numeric_limits<double>::epsilon())); // Value out of range
  NEGATIVE(VI.SetRippleGain(testPins, 1.0 - std::numeric_limits<double>::epsilon())); // Value out of range

  subTestHeader("GetRippleGain(PinM)", 3);
  VERBOSE(VI.GetRippleGain(pinMvoid)); // noop
  VERBOSE(VI.GetRippleGain(pinMempty)); // noop

  subTestHeader("GetRippleGain(PinML)", 3);
  VERBOSE(VI.GetRippleGain(pinMLvoid)); //noop
  VERBOSE(VI.GetRippleGain(pinMLempty)); //noop

  ////////////////////////////////////////////////////////////////////////////
  subTestHeader("Ammeter and Load Compensation");
  const BoolM boolMvoid(UTL_VOID);
  const BoolM1D boolM1Dvoid(numPins, UTL_VOID);
  constexpr double FPVI_BANDWIDTH_GAIN_MIN(0.0);
  constexpr double FPVI_BANDWIDTH_GAIN_MAX(4.0);
  const VICompensationTypeM compensationTypeMvoid(UTL_VOID);
  const VICompensationTypeM1D compensationTypeM1Dvoid(numPins, UTL_VOID);

  subTestHeader("SetAmmeterCompensation(PinML, BoolM)", 3);
  VERBOSE(VI.SetAmmeterCompensation(pinMLvoid, boolMvoid));
  VERBOSE(VI.SetAmmeterCompensation(pinMLempty, boolMvoid));
  NEGATIVE(VI.SetAmmeterCompensation(testPins, boolMvoid)); // Inconsistent pin and data sizes

  subTestHeader("SetAmmeterCompensation(PinML, BoolM1D)", 3);
  VERBOSE(VI.SetAmmeterCompensation(pinMLvoid, boolM1Dvoid));
  VERBOSE(VI.SetAmmeterCompensation(pinMLempty, boolM1Dvoid));
  NEGATIVE(VI.SetAmmeterCompensation(testPins, boolM1Dvoid)); // Inconsistent pin and data sizes

  subTestHeader("GetAmmeterCompensationState(PinM)", 3);
  VERBOSE(VI.GetAmmeterCompensationState(pinMvoid));
  VERBOSE(VI.GetAmmeterCompensationState(pinMempty));

  subTestHeader("GetAmmeterCompensationState(PinM1D)", 3);
  VERBOSE(VI.GetAmmeterCompensationState(pinMLvoid));
  VERBOSE(VI.GetAmmeterCompensationState(pinMLempty));

  subTestHeader("GetBandwidth(PinM)", 3);
  VERBOSE(VI.GetBandwidth(pinMvoid));
  VERBOSE(VI.GetBandwidth(pinMempty));

  subTestHeader("GetBandwidth(PinML)", 3);
  VERBOSE(VI.GetBandwidth(pinMLvoid));
  VERBOSE(VI.GetBandwidth(pinMLempty));

  subTestHeader("GetBandwidthFactors(PinML, FloatM1D, FloatM1D, FloatM1D)", 3);
  FloatM1D bulkCapResultM1D;
  FloatM1D integratorResultM1D;
  FloatM1D loopGainResultM1D;
  VERBOSE(VI.GetBandwidthFactors(pinMLvoid, bulkCapResultM1D, integratorResultM1D, loopGainResultM1D));
  VERBOSE(VI.GetBandwidthFactors(pinMLempty, bulkCapResultM1D, integratorResultM1D, loopGainResultM1D));

  subTestHeader("GetCompensationVCload(PinM)", 3);
  VERBOSE(VI.GetCompensationVCload(pinMvoid));
  VERBOSE(VI.GetCompensationVCload(pinMempty));

  subTestHeader("GetCompensationVCload(PinML)", 3);
  VERBOSE(VI.GetCompensationVCload(pinMLvoid));
  VERBOSE(VI.GetCompensationVCload(pinMLempty));

  subTestHeader("GetCompensationVType(PinM)", 3);
  VERBOSE(VI.GetCompensationVType(pinMvoid));
  VERBOSE(VI.GetCompensationVType(pinMempty));

  subTestHeader("GetCompensationVType(PinML)", 3);
  VERBOSE(VI.GetCompensationVType(pinMLvoid));
  VERBOSE(VI.GetCompensationVType(pinMLempty));

  subTestHeader("SetBandwidth(PinML, FloatM)", 3);
  VERBOSE(VI.SetBandwidth(pinMLvoid, floatMvoid));
  VERBOSE(VI.SetBandwidth(pinMLempty, floatMvoid));
  NEGATIVE(VI.SetBandwidth(testPins, floatMvoid)); // Inconsistent pin and data sizes
  // Bandwidth depends on force type
  VERBOSE(VI.SetClampsV(testPins, 5_V, 0_V)); // Need to set clamps for ForceI
  VERBOSE(VI.ForceI(testPins, 0));
  NEGATIVE(VI.SetBandwidth(testPins, FloatM(FPVI_BANDWIDTH_MIN - 1))); // Bandwidth frequency out of range
  NEGATIVE(VI.SetBandwidth(testPins, FloatM(FPVI_BANDWIDTHI_MAX + 1))); // Bandwidth frequency out of range
  VERBOSE(VI.SetClampsI(testPins, 1_A, 0_A)); // Need to set clamps for ForceV
  VERBOSE(VI.ForceV(testPins, 0));
  NEGATIVE(VI.SetBandwidth(testPins, FloatM(FPVI_BANDWIDTH_MIN - 1))); // Bandwidth frequency out of range
  NEGATIVE(VI.SetBandwidth(testPins, FloatM(FPVI_BANDWIDTHV_MAX + 1))); // Bandwidth frequency out of range

  subTestHeader("SetBandwidth(PinML, FloatM1D)", 3);
  VERBOSE(VI.SetBandwidth(pinMLvoid, floatM1Dvoid));
  VERBOSE(VI.SetBandwidth(pinMLempty, floatM1Dvoid));
  NEGATIVE(VI.SetBandwidth(testPins, floatM1Dvoid)); // Inconsistent pin and data sizes
  // Bandwidth depends on force type
  VERBOSE(VI.SetClampsV(testPins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
  VERBOSE(VI.ForceI(testPins, FPVI_FV_DEF, FPVI_IRANGE_DEF));
  NEGATIVE(VI.SetBandwidth(testPins, FloatM1D(numPins, FPVI_BANDWIDTH_MIN - 1))); // Bandwidth frequency out of range
  NEGATIVE(VI.SetBandwidth(testPins, FloatM1D(numPins, FPVI_BANDWIDTHI_MAX + 1))); // Bandwidth frequency out of range
  VERBOSE(VI.SetClampsI(testPins, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF));
  VERBOSE(VI.ForceV(allVi, FPVI_FV_DEF, FPVI_FVRANGE_DEF));
  NEGATIVE(VI.SetBandwidth(testPins, FloatM1D(numPins, FPVI_BANDWIDTH_MIN - 1))); // Bandwidth frequency out of range
  NEGATIVE(VI.SetBandwidth(testPins, FloatM1D(numPins, FPVI_BANDWIDTHV_MAX + 1))); // Bandwidth frequency out of range
  
  subTestHeader("SetBandwidth() on non-master pin gang/stack", 3);
  VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX, VI_CONFIG_PULSED));
  NEGATIVE(VI.SetBandwidth("pin2ah", FloatM1D(1, 10000))); // It is not allowed to set bandwidth frequency while pin is non-master
  VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 2, VI_CONFIG_PULSED));
  NEGATIVE(VI.SetBandwidth("pin2ah", FloatM1D(1, 10000))); // It is not allowed to set bandwidth frequency while pin is non-master
  VERBOSE(VI.SetConfigIndependent(pin1ah));

  subTestHeader("SetBandwidthFactors(PinML, FloatM, FloatM, FloatM)", 3);
  const FloatM unsupportedValM(0);
  VERBOSE(VI.SetBandwidthFactors(pinMLvoid, floatMvoid, floatMvoid, floatMvoid));
  VERBOSE(VI.SetBandwidthFactors(pinMLempty, floatMvoid, floatMvoid, floatMvoid));
  NEGATIVE(VI.SetBandwidthFactors(testPins, floatMvoid, floatMvoid, floatMvoid)); // Inconsistent pin and data sizes
  NEGATIVE(VI.SetBandwidthFactors(testPins, unsupportedValM, floatMvoid, floatMvoid)); // Inconsistent pin and data sizes
  NEGATIVE(VI.SetBandwidthFactors(testPins, unsupportedValM, unsupportedValM, floatMvoid)); // Inconsistent pin and data sizes
  NEGATIVE(VI.SetBandwidthFactors(testPins, unsupportedValM, unsupportedValM, FloatM(FPVI_BANDWIDTH_GAIN_MIN - 0.1))); // Value out of range
  NEGATIVE(VI.SetBandwidthFactors(testPins, unsupportedValM, unsupportedValM, FloatM(FPVI_BANDWIDTH_GAIN_MAX + 0.1))); // Value out of range

  subTestHeader("SetBandwidthFactors(PinML, FloatM1D, FloatM1D, FloatM1D)", 3);
  const FloatM1D unsupportedValM1D(numPins, 0);
  VERBOSE(VI.SetBandwidthFactors(pinMLvoid, floatM1Dvoid, floatM1Dvoid, floatM1Dvoid));
  VERBOSE(VI.SetBandwidthFactors(pinMLempty, floatM1Dvoid, floatM1Dvoid, floatM1Dvoid));
  NEGATIVE(VI.SetBandwidthFactors(testPins, floatM1Dvoid, floatM1Dvoid, floatM1Dvoid)); // Inconsistent pin and data sizes
  NEGATIVE(VI.SetBandwidthFactors(testPins, unsupportedValM1D, floatM1Dvoid, floatM1Dvoid)); // Inconsistent pin and data sizes
  NEGATIVE(VI.SetBandwidthFactors(testPins, unsupportedValM1D, unsupportedValM1D, floatM1Dvoid)); // Inconsistent pin and data sizes
  NEGATIVE(VI.SetBandwidthFactors(testPins, unsupportedValM1D, unsupportedValM1D, FloatM1D(numPins, FPVI_BANDWIDTH_GAIN_MIN - 0.1))); // Value out of range
  NEGATIVE(VI.SetBandwidthFactors(testPins, unsupportedValM1D, unsupportedValM1D, FloatM1D(numPins, FPVI_BANDWIDTH_GAIN_MAX + 0.1))); // Value out of range

  subTestHeader("SetBandwidthFactors() on non-master pin gang/stack", 3);
  VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX, VI_CONFIG_PULSED));
  NEGATIVE(VI.SetBandwidthFactors("pin2ah", unsupportedValM1D, unsupportedValM1D, FloatM1D(1, FPVI_BANDWIDTH_GAIN_MAX))); // It is not allowed to set bandwidth frequency while pin is non-master
  VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 2, VI_CONFIG_PULSED));
  VERBOSE(VI.SetBandwidthFactors("pin2ah", unsupportedValM1D, unsupportedValM1D, FloatM1D(1, FPVI_BANDWIDTH_GAIN_MAX)));
  VERBOSE(VI.SetConfigIndependent(pin1ah));
  // Cleanup
  VERBOSE(VI.SetBandwidthFactors("pin2ah", 0.0, 0.0, FPVI_BANDWIDTH_GAIN_DEF));

  subTestHeader("SetBandwidthV(PinML, VICompensationTypeM, FloatM)", 3);
  const FloatM unsupportedCLoadM(0); // FPVI does not support Load Capacitance, will be ignored
  VERBOSE(VI.SetBandwidthV(pinMLvoid, compensationTypeMvoid, floatMvoid));
  VERBOSE(VI.SetBandwidthV(pinMLempty, compensationTypeMvoid, floatMvoid));
  NEGATIVE(VI.SetBandwidthV(testPins, compensationTypeMvoid, floatMvoid)); // TODO Only QFVI: Inconsistent pin and data sizes 
  VERBOSE(VI.SetBandwidthV(testPins, VI_COMP_MIN_SETTLING_TIME, unsupportedCLoadM));
  
  subTestHeader("SetBandwidthV(PinML, VICompensationTypeM1D, FloatM1D)", 3);
  const FloatM1D unsupportedCLoadM1D(numPins, 0); // FPVI does not support Load Capacitance, will be ignored
  VERBOSE(VI.SetBandwidthV(pinMLvoid, compensationTypeM1Dvoid, floatM1Dvoid));
  VERBOSE(VI.SetBandwidthV(pinMLempty, compensationTypeM1Dvoid, floatM1Dvoid));
  NEGATIVE(VI.SetBandwidthV(testPins, compensationTypeM1Dvoid, floatM1Dvoid)); // TODO Only QFVI: Inconsistent pin and data sizes 
  VERBOSE(VI.SetBandwidthV(testPins, VICompensationTypeM1D(numPins, VI_COMP_MIN_SETTLING_TIME), unsupportedCLoadM1D));

  // Cleanup
  VERBOSE(VI.SetBandwidthV(viah, VI_COMP_MIN_OVERSHOOT, FPVI_COMP_DEF));

  subTestHeader("SetDefaultBandwidth(PinML)", 3);
  VERBOSE(VI.SetDefaultBandwidth(pinMLvoid));
  VERBOSE(VI.SetDefaultBandwidth(pinMLempty));

  ////////////////////////////////////////////////////////////////////////////
  subTestHeader("Transient Detect");
  const VITransientStatusS transientStatusSvoid(UTL_VOID);

  subTestHeader("DisableTransientDetect(PinML)", 3);
  VERBOSE(VI.DisableTransientDetect(pinMLvoid));
  VERBOSE(VI.DisableTransientDetect(pinMLempty));

  subTestHeader("EnableTransientDetect(PinML)", 3);
  VERBOSE(VI.EnableTransientDetect(pinMLvoid));
  VERBOSE(VI.EnableTransientDetect(pinMLempty));
  VERBOSE(VI.SetTransientLimits(testPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_NONE, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
  VERBOSE(VI.DisableTransientDetect(testPins));
  NEGATIVE(VI.EnableTransientDetect(testPins)); // Cannot enable with current Transient Detect status
  // Clean-up
  VERBOSE(VI.SetTransientLimits(testPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
  VERBOSE(VI.DisableTransientDetect(testPins));

  subTestHeader("GetTransientEnable(PinM)", 3);
  VERBOSE(VI.GetTransientEnable(pinMvoid));
  VERBOSE(VI.GetTransientEnable(pinMempty));

  subTestHeader("GetTransientEnable(PinML)", 3);
  VERBOSE(VI.GetTransientEnable(pinMLvoid));
  VERBOSE(VI.GetTransientEnable(pinMLempty));

  subTestHeader("GetTransientHighLimit(PinM)", 3);
  VERBOSE(VI.GetTransientHighLimit(pinMvoid));
  VERBOSE(VI.GetTransientHighLimit(pinMempty));

  subTestHeader("GetTransientHighLimit(PinML)", 3);
  VERBOSE(VI.GetTransientHighLimit(pinMLvoid));
  VERBOSE(VI.GetTransientHighLimit(pinMLempty));

  subTestHeader("GetTransientLowLimit(PinM)", 3);
  VERBOSE(VI.GetTransientLowLimit(pinMvoid));
  VERBOSE(VI.GetTransientLowLimit(pinMempty));

  subTestHeader("GetTransientLowLimit(PinML)", 3);
  VERBOSE(VI.GetTransientLowLimit(pinMLvoid));
  VERBOSE(VI.GetTransientLowLimit(pinMLempty));

  subTestHeader("GetTransientMode(PinM)", 3);
  VERBOSE(VI.GetTransientMode(pinMvoid));
  VERBOSE(VI.GetTransientMode(pinMempty));

  subTestHeader("GetTransientMode(PinML)", 3);
  VERBOSE(VI.GetTransientMode(pinMLvoid));
  VERBOSE(VI.GetTransientMode(pinMLempty));

  subTestHeader("GetTransientType(PinM)", 3);
  VERBOSE(VI.GetTransientType(pinMvoid));
  VERBOSE(VI.GetTransientType(pinMempty));

  subTestHeader("GetTransientType(PinML)", 3);
  VERBOSE(VI.GetTransientType(pinMLvoid));
  VERBOSE(VI.GetTransientType(pinMLempty));

  subTestHeader("SetTransientLimits(PinML, VIMeasureTypeS, VITransientStatusS, FloatM, FloatM)", 3);
  VERBOSE(VI.SetTransientLimits(pinMLvoid, measureTypeSvoid, transientStatusSvoid, floatMvoid, floatMvoid));
  NEGATIVE(VI.SetTransientLimits(testPins, measureTypeSvoid, transientStatusSvoid, floatMvoid, floatMvoid)); // Invalid Transient Detect measurement type
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_V, transientStatusSvoid, floatMvoid, floatMvoid)); // Attempt to use iterator before proper initialization
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, floatMvoid, floatMvoid)); // Attempt to use iterator before proper initialization, Minimum limit of Transient Detect cannot be less than the Maximum limit
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, floatMvoid, floatMvoid)); // Attempt to use iterator before proper initialization, Minimum limit of Transient Detect cannot be less than the Maximum limit
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, floatMvoid)); // Attempt to use iterator before proper initialization
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX + 1.1, FPVI_VOLTAGE_MIN)); // Maximum limit of Transient Detect is out of range
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN - 1.1)); // Minimum limit of Transient Detect is out of range
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, FPVI_CURRENT_MAX * 1.11, FPVI_CURRENT_MIN)); // Maximum limit of Transient Detect is out of range
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, FPVI_CURRENT_MAX, FPVI_CURRENT_MIN * 1.11)); // Minimum limit of Transient Detect is out of range
  VERBOSE(VI.SetMeasureIRange(testPins, FPVI_CURRENT_MAX / 1.0e6)); // Set to 5uA range as VI_MEASURE_I range dependent on MeasureIRange
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, FPVI_CURRENT_MAX * 1.11 / 1.0e6, FPVI_CURRENT_MIN / 1.0e6)); // Maximum limit of Transient Detect is out of range
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, FPVI_CURRENT_MAX / 1.0e6, FPVI_CURRENT_MIN * 1.11 / 1.0e6)); // Minimum limit of Transient Detect is out of range
  VERBOSE(VI.SetMeasureIRange(testPins, FPVI_CURRENT_MAX)); // reset to default
  VERBOSE(VI.SetConfig(pin1ah, 120_V, 5_A, VI_CONFIG_CONTINUOUS));
  {
    NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, FPVI_CURRENT_MAX, FPVI_CURRENT_MIN)); // It is not allowed to set transient limits while the pin is non-master
    NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN)); // It is not allowed to set transient limits while the pin is non-master
  }
  VERBOSE(VI.SetConfigIndependent(pin1ah));

  subTestHeader("SetTransientLimits(PinML, VIMeasureTypeS, VITransientStatusS, FloatM1D, FloatM1D)", 3);
  VERBOSE(VI.SetTransientLimits(pinMLvoid, measureTypeSvoid, transientStatusSvoid, floatM1Dvoid, floatM1Dvoid));
  NEGATIVE(VI.SetTransientLimits(testPins, measureTypeSvoid, transientStatusSvoid, floatM1Dvoid, floatM1Dvoid)); // Invalid Transient Detect measurement type
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_V, transientStatusSvoid, floatM1Dvoid, floatM1Dvoid)); // Attempt to use iterator before proper initialization
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, floatM1Dvoid, floatM1Dvoid)); // Attempt to use iterator before proper initialization, Minimum limit of Transient Detect cannot be less than the Maximum limit
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, floatM1Dvoid, floatM1Dvoid)); // Attempt to use iterator before proper initialization, Minimum limit of Transient Detect cannot be less than the Maximum limit
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FloatM1D(numPins, FPVI_VOLTAGE_MAX), floatM1Dvoid)); // Attempt to use iterator before proper initialization
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FloatM1D(numPins, FPVI_VOLTAGE_MAX + 1.1), FloatM1D(numPins, FPVI_VOLTAGE_MIN))); // Maximum limit of Transient Detect is out of range
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FloatM1D(numPins, FPVI_VOLTAGE_MAX), FloatM1D(numPins, FPVI_VOLTAGE_MIN - 1.1))); // Minimum limit of Transient Detect is out of range
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, FloatM1D(numPins, FPVI_CURRENT_MAX * 1.11), FloatM1D(numPins, FPVI_CURRENT_MIN))); // Maximum limit of Transient Detect is out of range
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, FloatM1D(numPins, FPVI_CURRENT_MAX), FloatM1D(numPins, FPVI_CURRENT_MIN * 1.11))); // Minimum limit of Transient Detect is out of range
  VERBOSE(VI.SetMeasureIRange(testPins, FPVI_CURRENT_MAX / 1.0e6)); // Set to 5uA range as VI_MEASURE_I range dependent on MeasureIRange
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, FloatM1D(numPins, FPVI_CURRENT_MAX * 1.11 / 1.0e6), FloatM1D(numPins, FPVI_CURRENT_MIN / 1.0e6))); // Maximum limit of Transient Detect is out of range
  NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, FloatM1D(numPins, FPVI_CURRENT_MAX / 1.0e6), FloatM1D(numPins, FPVI_CURRENT_MIN * 1.11 / 1.0e6))); // Minimum limit of Transient Detect is out of range
  VERBOSE(VI.SetMeasureIRange(testPins, FPVI_CURRENT_MAX)); // reset to default
  VERBOSE(VI.SetConfig(pin1ah, 120_V, 5_A, VI_CONFIG_CONTINUOUS));
  {  
    NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, FPVI_CURRENT_MAX, FPVI_CURRENT_MIN)); // It is not allowed to set transient limits while the pin is non-master
    NEGATIVE(VI.SetTransientLimits(testPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN)); // It is not allowed to set transient limits while the pin is non-master
  }
  // Clean-up
  VERBOSE(VI.SetConfigIndependent(pin1ah));
  VERBOSE(VI.SetTransientLimits(testPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
  VERBOSE(VI.DisableTransientDetect(testPins));

  ////////////////////////////////////////////////////////////////////////////
  subTestHeader("Sequence Definition");
  // The only negative test for Sequence Definition would have been VI.DefineSequence()
  // because the other sequence APIs should not be allowed to call it without a valid sequence,
  // but since it is allowed, there is quick testing on which APIs throw an error. No time to
  // investigate unsupported APIs fully.
  VILeakageWavelet Settings;
  
  subTestHeader("Sequence APIs Outside DefineSequence", 3);
  NEGATIVE(VI.AddWavelet("MySequence", VILeakageWavelet(30_V, 10_ms, UTL_VOID, false, 0))); // Failed to find VI sequence name 
  VERBOSE(VI.DeleteAllSequences());
  VERBOSE(VI.DeleteSequence("MySequence"));
  NEGATIVE(VI.EndSequence("MySequence")); // Failed to find VI sequence name 
  VERBOSE(VI.GetSequenceNames(pin1ah));
  VERBOSE(VI.GetWaveletCount("MySequence"));
  NEGATIVE(VI.GetWaveletSettings("MySequence", 0, Settings)); // Failed to find VI sequence name 
  NEGATIVE(VI.StartSequence("MySequence", testPins)); // Failed to find VI sequence name 
  VERBOSE(VI.StopSequence(testPins));

  subTestHeader("DefineSequence(StringS, PinML)", 3);
  NEGATIVE(VI.DefineSequence("", pinMLvoid)); // Invalid Sequence name
  NEGATIVE(VI.DefineSequence("MySequence", pinMLvoid)); // Invalid Pins
  NEGATIVE(VI.DefineSequence("MySequence", pinMLempty)); // Invalid Pins

  subTestHeader("Defining Unsupported Sequence APIs inside Sequence", 3);
  VERBOSE(VI.DefineSequence("MySequence", testPins));
  VERBOSE(VI.AddWavelet("MySequence", VILeakageWavelet(30_V, 10_ms, UTL_VOID, false, 0)));
  VERBOSE(VI.GetSequenceNames(pin1ah));
  VERBOSE(VI.GetWaveletCount("MySequence"));
  VERBOSE(VI.GetWaveletSettings("MySequence", 0, Settings));
  NEGATIVE(VI.StartSequence("MySequence", testPins)); // Failed to start execution of Sequence
  VERBOSE(VI.StopSequence(testPins));
  VERBOSE(VI.EndSequence("MySequence"));

  ////////////////////////////////////////////////////////////////////////////
  subTestHeader("Sequence Control");

  subTestHeader("Starting Unsupported Sequence APIs inside Sequence)", 3);
  VERBOSE(VI.StartSequence("MySequence", testPins));
  VERBOSE(VI.StopSequence(testPins));

  subTestHeader("DeleteSequence(StringS), DeleteAllSequences())", 3);
  VERBOSE(VI.DeleteSequence(""));
  VERBOSE(VI.DeleteAllSequences());
  
  ////////////////////////////////////////////////////////////////////////////
  subTestHeader("Miscellaneous Instructions");
  const IntS intSvoid(UTL_VOID);

  subTestHeader("SetTimeout(FloatS)", 3);
  NEGATIVE(VI.SetTimeout(floatSvoid)); // void UTL::FloatS::SetUnitsIfUndefined(const UTL::StringS&) Attempt to alter UTL_VOID, out of range
  NEGATIVE(VI.SetTimeout(FloatS(-1))); // Out of range
  NEGATIVE(VI.SetTimeout(FloatS(121))); // Out of range

  subTestHeader("EnableAutomaticRails(PinML)", 3);
  {
    VERBOSE(VI.EnableAutomaticRails(pinMLvoid)); // noop
    VERBOSE(VI.EnableAutomaticRails(pinMLempty)); // noop
    VERBOSE(VI.SetConfig(pin1ah, 120_V, 5_A, VI_CONFIG_CONTINUOUS));
    NEGATIVE(VI.EnableAutomaticRails(testPins)); // including non-master pins
    NEGATIVE(VI.EnableAutomaticRails(pin1ah)); // It's not allowed to enable auto rails in voltage supply mode
    VERBOSE(VI.SetConfig("pin5ah", 120_V, 5_A, VI_CONFIG_CONTINUOUS));
    VERBOSE(VI.SetConfigIndependent(pin1ah));
    NEGATIVE(VI.EnableAutomaticRails(pin1ah)); // It's not allowed to enable auto rails for paired pin in voltage supply mode
    VERBOSE(VI.SetConfigIndependent("pin5ah"));
    VERBOSE(VI.SetConfig(pin1ah, 60_V, 2.5_A, VI_CONFIG_CONTINUOUS));
    NEGATIVE(VI.EnableAutomaticRails(pin1ah)); // It's not allowed to enable auto rails in voltage supply mode
    VERBOSE(VI.SetConfig(pin1ah, 120_V, 10_A));
    VERBOSE(VI.SetConfigIndependent(pin1ah));
  }

  subTestHeader("GetAccuracy(PinM)", 3);
  VERBOSE(VI.GetAccuracy(pinMvoid)); // noop
  VERBOSE(VI.GetAccuracy(pinMempty)); // noop

  subTestHeader("GetAccuracy(PinML)", 3);
  VERBOSE(VI.GetAccuracy(pinMLvoid)); // noop
  VERBOSE(VI.GetAccuracy(pinMLempty)); // noop

  subTestHeader("GetChargeWaitThreshold(PinM)", 3);
  VERBOSE(VI.GetChargeWaitThreshold(pinMvoid)); // noop
  VERBOSE(VI.GetChargeWaitThreshold(pinMempty)); // noop
  VERBOSE_CHECK_CLOSE(pin1ah, UTL_VOID_VALUE, VI.GetChargeWaitThreshold(pin1ah), 0.0); // noop

  subTestHeader("GetChargeWaitThreshold(PinML)", 3);
  VERBOSE(VI.GetChargeWaitThreshold(pinMLvoid)); // noop
  VERBOSE(VI.GetChargeWaitThreshold(pinMLempty)); // noop
  VERBOSE_CHECK_CLOSE(testPins, UTL_VOID_VALUE, VI.GetChargeWaitThreshold(testPins), 0.0); // noop

  subTestHeader("GetKelvinAlarmThreshold(PinM)", 3);
  VERBOSE(VI.GetKelvinAlarmThreshold(pinMvoid)); // noop
  VERBOSE(VI.GetKelvinAlarmThreshold(pinMempty)); // noop
  VERBOSE_CHECK_CLOSE(pin1ah, UTL_VOID_VALUE, VI.GetKelvinAlarmThreshold(pin1ah), 0.0); // noop

  subTestHeader("GetKelvinAlarmThreshold(PinML)", 3);
  VERBOSE(VI.GetKelvinAlarmThreshold(pinMLvoid)); // noop
  VERBOSE(VI.GetKelvinAlarmThreshold(pinMLempty)); // noop
  VERBOSE_CHECK_CLOSE(testPins, UTL_VOID_VALUE, VI.GetKelvinAlarmThreshold(testPins), 0.0); // noop

  subTestHeader("GetSource(PinM)", 3);
  VERBOSE(VI.GetSource(pinMvoid)); // noop
  VERBOSE(VI.GetSource(pinMempty)); // noop
  VERBOSE_CHECK_EQUAL(pin1ah, UTL_VOID_VALUE, VI.GetSource(pin1ah)); // noop

  subTestHeader("GetSource(PinML)", 3);
  VERBOSE(VI.GetSource(pinMLvoid)); // noop
  VERBOSE(VI.GetSource(pinMLempty)); // noop
  VERBOSE_CHECK_EQUAL(testPins, UTL_VOID_VALUE, VI.GetSource(testPins)); // noop

  subTestHeader("ReadAlarms(PinM)", 3);
  VERBOSE(VI.ReadAlarms(pinMvoid)); // noop
  VERBOSE(VI.ReadAlarms(pinMempty)); // noop

  subTestHeader("ReadAlarms(PinML)", 3);
  VERBOSE(VI.ReadAlarms(pinMLvoid)); // noop
  VERBOSE(VI.ReadAlarms(pinMLempty)); // noop

  subTestHeader("ReadAlarms(PinM, IntS)", 3);
  VERBOSE(VI.ReadAlarms(pinMvoid, intSvoid)); // noop
  VERBOSE(VI.ReadAlarms(pinMempty, intSvoid)); // noop
  VERBOSE(VI.ReadAlarms(pin1ah, intSvoid)); // noop

  subTestHeader("ReadAlarms(PinML, IntS)", 3);
  VERBOSE(VI.ReadAlarms(pinMLvoid, intSvoid)); // noop
  VERBOSE(VI.ReadAlarms(pinMLempty, intSvoid)); // noop
  VERBOSE(VI.ReadAlarms(testPins, intSvoid)); // noop

  subTestHeader("ReadOutputResistance(PinM)", 3);
  VERBOSE(VI.ReadOutputResistance(pinMvoid)); // noop
  NEGATIVE(VI.ReadOutputResistance(pinMempty)); // Attempt to index beyond array
  VERBOSE_CHECK_CLOSE(pin1ah, 0, VI.ReadOutputResistance(pin1ah), 0.0); // noop

  subTestHeader("ReadOutputResistance(PinML)", 3);
  VERBOSE(VI.ReadOutputResistance(pinMLvoid)); // noop
  NEGATIVE(VI.ReadOutputResistance(pinMLempty)); // Attempt to index beyond array
  VERBOSE_CHECK_CLOSE(testPins, 0, VI.ReadOutputResistance(testPins), 0.0); // noop

  VIAccuracyS const accuracySvoid(UTL_VOID);
  subTestHeader("SetAccuracy(PinML, VIAccuracyS)", 3);
  VERBOSE(VI.SetAccuracy(pinMLvoid, accuracySvoid)); // noop
  VERBOSE(VI.SetAccuracy(pinMLempty, accuracySvoid)); // noop
  NEGATIVE(VI.SetAccuracy(testPins, accuracySvoid)); // Inconsistent pin and data sizes
  VERBOSE(VI.SetAccuracy(testPins, VI_ACCURACY_HIGH)); // noop

  subTestHeader("SetChargeWaitThreshold(PinML, FloatM)", 3);
  VERBOSE(VI.SetChargeWaitThreshold(pinMLvoid, floatMvoid)); // noop
  VERBOSE(VI.SetChargeWaitThreshold(pinMLempty, floatMvoid)); // noop
  NEGATIVE(VI.SetChargeWaitThreshold(testPins, floatMvoid)); // Inconsistent pin and data sizes

  subTestHeader("SetChargeWaitThreshold(PinML, FloatM1D)", 3);
  VERBOSE(VI.SetChargeWaitThreshold(pinMLvoid, floatM1Dvoid)); // noop
  VERBOSE(VI.SetChargeWaitThreshold(pinMLempty, floatM1Dvoid)); // noop
  NEGATIVE(VI.SetChargeWaitThreshold(testPins, floatM1Dvoid)); // Inconsistent pin and data sizes

  subTestHeader("SetKelvinAlarmThreshold(PinM, FloatM)", 3);
  NEGATIVE(VI.SetKelvinAlarmThreshold(pinMvoid, floatMvoid)); // BoolM1D::op= Attempt to assign to array with no size, attempt to index beyond array
  NEGATIVE(VI.SetKelvinAlarmThreshold(pinMempty, floatMvoid)); // BoolM1D::op= Attempt to assign to array with no size, attempt to index beyond array
  NEGATIVE(VI.SetKelvinAlarmThreshold(pin1ah, floatMvoid)); // Property not found

  subTestHeader("SetKelvinAlarmThreshold(PinML, FloatM)", 3);
  NEGATIVE(VI.SetKelvinAlarmThreshold(pinMLvoid, floatMvoid)); // BoolM1D::op= Attempt to assign to array with no size
  NEGATIVE(VI.SetKelvinAlarmThreshold(pinMLempty, floatMvoid)); // BoolM1D::op= Attempt to assign to array with no size
  NEGATIVE(VI.SetKelvinAlarmThreshold(testPins, floatMvoid)); // Property not found

  subTestHeader("SetKelvinAlarmThreshold(PinML, FloatM1D)", 3);
  NEGATIVE(VI.SetKelvinAlarmThreshold(pinMLvoid, floatM1Dvoid)); // BoolM1D::op= Attempt to assign to array with no size
  NEGATIVE(VI.SetKelvinAlarmThreshold(pinMLempty, floatM1Dvoid)); // BoolM1D::op= Attempt to assign to array with no size
  NEGATIVE(VI.SetKelvinAlarmThreshold(testPins, floatM1Dvoid)); // Property not found

  subTestHeader("SetRailsV(PinML, FloatM, FloatM)", 3);
  {
    VERBOSE(VI.SetRailsV(pinMLvoid, floatMvoid, floatMvoid)); // noop
    VERBOSE(VI.SetRailsV(pinMLempty, floatMvoid, floatMvoid)); // noop
    NEGATIVE(VI.SetRailsV(testPins, floatMvoid, floatMvoid)); // Inconsistent pin and data sizes
    double halfLsb(37.7/4096.0/2.0);
    NEGATIVE(VI.SetRailsV(testPins, 60.0, -60.0 - halfLsb)); // Value out of range
    NEGATIVE(VI.SetRailsV(testPins, 60.0 + halfLsb, -60.0)); // Value out of range
    NEGATIVE(VI.SetRailsV(testPins, 0.0, 0.0)); // Vmin >= Vmax
    NEGATIVE(VI.SetRailsV(testPins, 60, -60)); // Invalid rails setting
  }

  subTestHeader("SetRailsV(PinML, FloatM1D, FloatM1D)", 3);
  {
    VERBOSE(VI.SetRailsV(pinMLvoid, floatM1Dvoid, floatM1Dvoid)); // noop
    VERBOSE(VI.SetRailsV(pinMLempty, floatM1Dvoid, floatM1Dvoid)); // noop
    NEGATIVE(VI.SetRailsV(testPins, floatM1Dvoid, floatM1Dvoid)); // Inconsistent pin and data sizes
    VERBOSE(VI.SetConfig(pin1ah, 120_V, 5_A, VI_CONFIG_CONTINUOUS));
    FloatM1D railsMin(numPins, -5.0);
    FloatM1D railsMax(numPins, 5.0);
    NEGATIVE(VI.SetRailsV(testPins, railsMax, railsMin)); // including non-master pins
    NEGATIVE(VI.SetRailsV(pin1ah, railsMax, railsMin)); // It's not allowed to set rails in voltage supply mode
    VERBOSE(VI.SetConfig("pin5ah", 120_V, 5_A, VI_CONFIG_CONTINUOUS));
    VERBOSE(VI.SetConfigIndependent(pin1ah));
    NEGATIVE(VI.SetRailsV(pin1ah, railsMax, railsMin)); // It's not allowed to set rails for paired pin in voltage supply mode
    VERBOSE(VI.SetConfigIndependent("pin5ah"));
  }

  subTestHeader("SetRailsV(PinML, FloatM, FloatM, VIRailsModeM)", 3);
  {
    VIRailsModeM railsModeMvoid(UTL_VOID);
    VERBOSE(VI.SetRailsV(pinMLvoid, floatMvoid, floatMvoid, railsModeMvoid)); // noop
    VERBOSE(VI.SetRailsV(pinMLempty, floatMvoid, floatMvoid, railsModeMvoid)); // noop
    NEGATIVE(VI.SetRailsV(testPins, floatMvoid, floatMvoid, railsModeMvoid)); // Inconsistent pin and data sizes
    VERBOSE(VI.SetConfig(pin1ah, 120_V, 5_V, VI_CONFIG_CONTINUOUS));
    NEGATIVE(VI.SetRailsV(testPins, 5_V, -5_V, VI_RAILS_BALANCED)); // including non-master pins
    NEGATIVE(VI.SetRailsV(pin1ah, 5_V, -5_V, VI_RAILS_BALANCED)); // It's not allowed to set rails in voltage supply mode
    VERBOSE(VI.SetConfig("pin5ah", 120_V, 5_A, VI_CONFIG_CONTINUOUS));
    VERBOSE(VI.SetConfigIndependent(pin1ah));
    NEGATIVE(VI.SetRailsV(pin1ah, 5_V, -5_V, VI_RAILS_BALANCED)); // It's not allowed to set rails for paired pin in voltage supply mode
    VERBOSE(VI.SetConfigIndependent("pin5ah"));
    NEGATIVE(VI.SetRailsV(pin1ah, 5_V, -5_V, static_cast<VI_RAILS_MODE>(-1))); // unsupported rails mode
  }

  subTestHeader("SetRailsV(PinML, FloatM1D, FloatM1D, VIRailsModeM1D)", 3);
  {
    VIRailsModeM1D railsModeM1Dvoid(UTL_VOID);
    VERBOSE(VI.SetRailsV(pinMLvoid, floatM1Dvoid, floatM1Dvoid, railsModeM1Dvoid)); // noop
    VERBOSE(VI.SetRailsV(pinMLempty, floatM1Dvoid, floatM1Dvoid, railsModeM1Dvoid)); // noop
    NEGATIVE(VI.SetRailsV(testPins, floatM1Dvoid, floatM1Dvoid, railsModeM1Dvoid)); // Inconsistent pin and data sizes
  }

  subTestHeader("SetSource(PinML, VISourceS)", 3);
  VISourceS const sourceSvoid(UTL_VOID);
  VERBOSE(VI.SetSource(pinMLvoid, sourceSvoid)); // noop
  VERBOSE(VI.SetSource(pinMLempty, sourceSvoid)); // noop
  NEGATIVE(VI.SetSource(testPins, sourceSvoid)); // Inconsistent pin and data sizes

  subTestHeader("Wait(PinM)", 3);
  {
    VIRailsModeM1D railsModeM1Dvoid(UTL_VOID);
    VERBOSE(VI.Wait(pinMvoid)); // noop
    VERBOSE(VI.Wait(pinMempty)); // noop
  }

  subTestHeader("Wait(PinML)", 3);
  {
    VIRailsModeM1D railsModeM1Dvoid(UTL_VOID);
    VERBOSE(VI.Wait(pinMLvoid)); // noop
    VERBOSE(VI.Wait(pinMLempty)); // noop

    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX, VI_CONFIG_PULSED));
    NEGATIVE(VI.Wait(PinML("pin2ah"))); // Unable to Wait for a non-master pin, pins contains non-master pin. 
    VERBOSE(VI.SetConfigIndependent(pin1ah));
  }

  subTestHeader("ReadDutyCycleCredit(PinM)", 3);
  {
    VERBOSE(VI.ReadDutyCycleCredit(pinMvoid)); // noop
    VERBOSE(VI.ReadDutyCycleCredit(pinMempty)); // noop
    VERBOSE(VI.SetConfig(pin1ah, 120_V, 10_A));
    NEGATIVE(VI.ReadDutyCycleCredit(PinM("pin2ah"))); // including non-master pins
    VERBOSE(VI.SetConfigIndependent(pin1ah));
  }

  subTestHeader("ReadDutyCycleCredit(PinML)", 3);
  {
    VERBOSE(VI.ReadDutyCycleCredit(pinMLvoid)); // noop
    VERBOSE(VI.ReadDutyCycleCredit(pinMLempty)); // noop
    VERBOSE(VI.SetConfig(pin1ah, 120_V, 10_A));
    NEGATIVE(VI.ReadDutyCycleCredit(testPins)); // including non-master pins
    VERBOSE(VI.SetConfigIndependent(pin1ah));
  }

  subTestHeader("WaitForCharge(PinM)", 3);
  {
    VERBOSE(VI.WaitForCharge(pinMvoid)); // noop
    VERBOSE(VI.WaitForCharge(pinMempty)); // noop
    VERBOSE(VI.SetConfig(pin1ah, 120_V, 10_A));
    NEGATIVE(VI.WaitForCharge(PinM("pin2ah"))); // including non-master pins
    VERBOSE(VI.SetConfigIndependent(pin1ah));
  }

  subTestHeader("WaitForCharge(PinML)", 3);
  {
    VERBOSE(VI.WaitForCharge(pinMLvoid)); // noop
    VERBOSE(VI.WaitForCharge(pinMLempty)); // noop
    VERBOSE(VI.SetConfig(pin1ah, 120_V, 10_A));
    NEGATIVE(VI.WaitForCharge(testPins)); // including non-master pins
    VERBOSE(VI.SetConfigIndependent(pin1ah));
  }

  subTestHeader("Waveform");
  if (isAllPinsFPVI(allVi)) {
    PinML testWfPins("pin1ah");
    // comment out: because invalid waveform and pins paramters would terminate these testcases: Unhandled exception: basic_string::_S_construct null not valid
    //subTestHeader("VI.DefineWaveform(StringS, PinML)", 3);
    //VERBOSE(VI.DefineWaveform(stringSvoid, testWfPins));
    //VERBOSE(VI.DefineWaveform("testWaveform", pinMLempty));
    //VERBOSE(VI.DefineWaveform("testWaveform", pinMLvoid));
    
    //subTestHeader("VI.DefineWaveform(StringS, PinML, VIForceTypeS)", 3);
    //VERBOSE(VI.DefineWaveform(stringSvoid, testWfPins, VI_FORCE_V));
    //VERBOSE(VI.DefineWaveform("testWaveform", pinMLempty, VI_FORCE_V));
    //VERBOSE(VI.DefineWaveform("testWaveform", pinMLvoid, VI_FORCE_V));

    //subTestHeader("VI.DefineRampWaveform(StringS, PinML, FloatM, FloatM, UnsignedM)", 3);
    //VERBOSE(VI.DefineRampWaveform(stringSvoid, testWfPins, 1, 1, 1));
    //VERBOSE(VI.DefineRampWaveform("testWaveform", pinMLempty, 1, 1, 1));
    //VERBOSE(VI.DefineRampWaveform("testWaveform", pinMLvoid, 1, 1, 1));

    //VERBOSE(VI.DefineRampWaveform(stringSvoid, testWfPins, 1, 1, 1, VI_FORCE_V));
    //VERBOSE(VI.DefineRampWaveform("testWaveform", pinMLempty, 1, 1, 1, VI_FORCE_V));
    //VERBOSE(VI.DefineRampWaveform("testWaveform", pinMLvoid, 1, 1, 1, VI_FORCE_V));

    //VERBOSE(VI.DefineTriangleWaveform(stringSvoid, testWfPins, 1, 1, 1));
    //VERBOSE(VI.DefineTriangleWaveform("testWaveform", pinMLempty, 1, 1, 1));
    //VERBOSE(VI.DefineTriangleWaveform("testWaveform", pinMLvoid, 1, 1, 1));

    //VERBOSE(VI.DefineTriangleWaveform(stringSvoid, testWfPins, 1, 1, 1, VI_FORCE_V));
    //VERBOSE(VI.DefineTriangleWaveform("testWaveform", pinMLempty, 1, 1, 1, VI_FORCE_V));
    //VERBOSE(VI.DefineTriangleWaveform("testWaveform", pinMLvoid, 1, 1, 1, VI_FORCE_V));

    subTestHeader("VI.DefineRampWaveform(StringS, PinML, FloatM, FloatM, UnsignedM)", 3);
    NEGATIVE(VI.DefineRampWaveform("testWaveform", testWfPins, floatMvoid, 1, 5)); //Attempt to index into UTL_VOID
    NEGATIVE(VI.DefineRampWaveform("testWaveform", testWfPins, 1, floatMvoid, 5)); //Attempt to index into UTL_VOID

    subTestHeader("VI.DefineRampWaveform(StringS, PinML, FloatM, FloatM, UnsignedM, VIForceTypeS)", 3);
    NEGATIVE(VI.DefineRampWaveform("testWaveform", testWfPins, floatMvoid, 1, 5, VI_FORCE_V)); //Attempt to index into UTL_VOID
    NEGATIVE(VI.DefineRampWaveform("testWaveform", testWfPins, 1, floatMvoid, 5, VI_FORCE_V)); //Attempt to index into UTL_VOID

    subTestHeader("VI.DefineTriangleWaveform(StringS, PinML, FloatM, FloatM, UnsignedM)", 3);
    NEGATIVE(VI.DefineTriangleWaveform("testWaveform", testWfPins, floatMvoid, 1, 10)); //Attempt to index into UTL_VOID
    NEGATIVE(VI.DefineTriangleWaveform("testWaveform", testWfPins, 1, floatMvoid, 10)); //Attempt to index into UTL_VOID
    NEGATIVE(VI.DefineTriangleWaveform("testWaveform", testWfPins, 1, 3, floatMvoid)); //The number of points for a Triangle wave must be an even number.

    subTestHeader("VI.DefineTriangleWaveform(StringS, PinML, FloatM, FloatM, UnsignedM, VIForceTypeS)", 3);
    NEGATIVE(VI.DefineTriangleWaveform("testWaveform", testWfPins, floatMvoid, 1, 10, VI_FORCE_V)); //Attempt to index into UTL_VOID
    NEGATIVE(VI.DefineTriangleWaveform("testWaveform", testWfPins, 1, floatMvoid, 10, VI_FORCE_V)); //Attempt to index into UTL_VOID
    NEGATIVE(VI.DefineTriangleWaveform("testWaveform", testWfPins, 1, 3, floatMvoid, VI_FORCE_V)); //The number of points for a Triangle wave must be an even number.

    subTestHeader("VI.GetWaveformSampleRate(StringS, PinML)", 3);
    NEGATIVE(VI.GetWaveformSampleRate(stringSvoid, testWfPins)); //Waveform not found
    VERBOSE(VI.GetWaveformSampleRate("testWaveform", pinMLempty)); //noop
    VERBOSE(VI.GetWaveformSampleRate("testWaveform", pinMLvoid)); //noop

    subTestHeader("VI.GetWaveformRange(StringS, PinML)", 3);
    NEGATIVE(VI.GetWaveformRange(stringSvoid, testWfPins)); //Waveform not found
    VERBOSE(VI.GetWaveformRange("testWaveform", pinMLempty)); //noop
    VERBOSE(VI.GetWaveformRange("testWaveform", pinMLvoid)); //noop

    subTestHeader("VI.LoadWaveform(StringS)", 3);
    NEGATIVE(VI.LoadWaveform(stringSvoid)); //Waveform not found

    subTestHeader("VI.LoadWaveform(StringS, FloatS1D)", 3);
    NEGATIVE(VI.LoadWaveform(stringSvoid, FloatS1D(testWfPins.GetNumPins(), 1))); //Waveform not found
    NEGATIVE(VI.LoadWaveform("testWaveform", floatS1Dvoid)); //Start and end levels cannot be the same., Waveform number of samples is invalid.

    subTestHeader("VI.LoadWaveform(StringS, FloatM1D)", 3);
    NEGATIVE(VI.LoadWaveform(stringSvoid, FloatM1D(testWfPins.GetNumPins(), 1))); //Waveform not found
    NEGATIVE(VI.LoadWaveform("testWaveform", floatM1Dvoid)); //Start and end levels cannot be the same., Waveform number of samples is invalid.

    subTestHeader("VI.StartWaveform(PinML)", 3);
    NEGATIVE(VI.StartWaveform(pinMLempty)); //Waveform(s) not Prepared
    NEGATIVE(VI.StartWaveform(pinMLvoid)); //Waveform(s) not Prepared
    
    subTestHeader("VI.StopWaveform(PinML)", 3);
    VERBOSE(VI.StopWaveform(pinMLempty)); //noop
    VERBOSE(VI.StopWaveform(pinMLvoid)); //noop
    
    subTestHeader("VI.DeleteWaveform(StringS)", 3);
    NEGATIVE(VI.DeleteWaveform(stringSvoid)); //Waveform not found

    subTestHeader("LoadWaveform Validation", 3);
    {
      VERBOSE(VI.DefineTriangleWaveform("testWaveform", testWfPins, 1, 1, 10));
      NEGATIVE(VI.LoadWaveform("testWaveform")); //Start and end levels cannot be the same.
      VERBOSE(VI.DeleteWaveform("testWaveform"));

      VERBOSE(VI.DefineRampWaveform("testWaveform", testWfPins, 1, 5, 10));
      VERBOSE(VI.SetWaveformRange("testWaveform", FPVI_VOLTAGE_MAX + 1));
      NEGATIVE(VI.LoadWaveform("testWaveform")); //User specified waveform range exceeds hardware capability.
      VERBOSE(VI.SetWaveformRange("testWaveform", FPVI_VOLTAGE_MIN - 1));
      NEGATIVE(VI.LoadWaveform("testWaveform")); //User specified waveform range exceeds hardware capability.
      VERBOSE(VI.DeleteWaveform("testWaveform"));

      VERBOSE(VI.DefineRampWaveform("testWaveform", testWfPins, 1, 5, 10, VI_FORCE_I));
      VERBOSE(VI.SetWaveformRange("testWaveform", FPVI_CURRENT_MAX + 1));
      NEGATIVE(VI.LoadWaveform("testWaveform")); //User specified waveform range exceeds hardware capability.
      VERBOSE(VI.SetWaveformRange("testWaveform", FPVI_CURRENT_MIN - 1));
      NEGATIVE(VI.LoadWaveform("testWaveform")); //User specified waveform range exceeds hardware capability.
      VERBOSE(VI.DeleteWaveform("testWaveform"));

      VERBOSE(VI.DefineRampWaveform("testWaveform", testWfPins, 1, 26.0, 10));
      VERBOSE(VI.SetWaveformRange("testWaveform", 25.0));
      NEGATIVE(VI.LoadWaveform("testWaveform")); //The magnitude of the waveform data is out of Waveform current range.
      VERBOSE(VI.DeleteWaveform("testWaveform"));

      VERBOSE(VI.DefineRampWaveform("testWaveform", testWfPins, FPVI_VOLTAGE_MAX + 1, 5, 10));
      NEGATIVE(VI.LoadWaveform("testWaveform")); //Defined waveform range exceeds hardware capability
      VERBOSE(VI.DeleteWaveform("testWaveform"));

      VERBOSE(VI.DefineRampWaveform("testWaveform", testWfPins, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN - 1, 10));
      NEGATIVE(VI.LoadWaveform("testWaveform")); //Defined waveform range exceeds hardware capability
      VERBOSE(VI.DeleteWaveform("testWaveform"));

      VERBOSE(VI.DefineRampWaveform("testWaveform", testWfPins, 1, 5, FPVI_WF_SAMPLES_MAX + 1));
      VERBOSE(VI.SetWaveformSampleRate("testWaveform", FPVI_WF_SRATE_MAX + 1));
      VERBOSE(VI.SetWaveformLoopCount("testWaveform", FPVI_WF_LOOP_MAX + 1));
      NEGATIVE(VI.LoadWaveform("testWaveform")); //Waveform SampleRate is invalid.,  Waveform loop count is invalid., Waveform number of samples is invalid.
      VERBOSE(VI.DeleteWaveform("testWaveform"));

      VERBOSE(VI.DefineRampWaveform("testWaveform", testWfPins, 1, 5, FPVI_WF_SAMPLES_MIN - 1));
      VERBOSE(VI.SetWaveformSampleRate("testWaveform", FPVI_WF_SRATE_MIN - 1));
      NEGATIVE(VI.LoadWaveform("testWaveform")); //Waveform SampleRate is invalid., Waveform number of samples is invalid.
      VERBOSE(VI.DeleteWaveform("testWaveform"));

      VERBOSE(VI.DefineSineWaveform("testWaveform", testWfPins, 1, 0, 1000, 0, 1024));
      NEGATIVE(VI.LoadWaveform("testWaveform")); //Sine Waveform SampleRate (1.024e+06 = Frequency * Samples) is invalid.
      VERBOSE(VI.DeleteWaveform("testWaveform"));
    }

    subTestHeader("PrepareWaveform Validation", 3);
    {
      VERBOSE(VI.DefineTriangleWaveform("testWaveform", testWfPins, 1.0, 3.0, 10));
      VERBOSE(VI.SelectWaveform("testWaveform", testWfPins));
      NEGATIVE(VI.PrepareWaveform()); // To prepare a waveform, it must be loaded first
      VERBOSE(VI.DeleteWaveform("testWaveform"));

      VERBOSE(VI.DefineTriangleWaveform("testWaveform", testWfPins, 1.0, 3.0, 10, VI_FORCE_I));
      VERBOSE(VI.LoadWaveform("testWaveform"));
      VERBOSE(VI.SelectWaveform("testWaveform", testWfPins));
      NEGATIVE(VI.PrepareWaveform()); // Waveform force type is different from the pin force type.
      VERBOSE(VI.DeleteWaveform("testWaveform"));
      
      VERBOSE(VI.DefineTriangleWaveform("testWaveform", testWfPins, 5.5, 9.5, 10, VI_FORCE_V));
      VERBOSE(VI.LoadWaveform("testWaveform"));
      VERBOSE(VI.SelectWaveform("testWaveform", testWfPins));
      VERBOSE(VI.SetWaveformRange("testWaveform", 10.0));
      VERBOSE(VI.ForceV(testWfPins, 2.5));
      NEGATIVE(VI.PrepareWaveform()); // Waveform range is different from the force voltage range., The magnitude of the waveform data is out of force voltage range.
      VERBOSE(VI.DeleteWaveform("testWaveform"));

      VERBOSE(VI.DefineRampWaveform("testWaveform", testWfPins, 1, 2.5, FPVI_WF_SAMPLES_MAX));
      VERBOSE(VI.LoadWaveform("testWaveform"));
      VERBOSE(VI.SelectWaveform("testWaveform", testWfPins));
      VERBOSE(VI.SetWaveformSampleRate("testWaveform", FPVI_WF_SRATE_MAX + 1));
      VERBOSE(VI.SetWaveformLoopCount("testWaveform", FPVI_WF_LOOP_MAX + 1));
      NEGATIVE(VI.PrepareWaveform()); // Waveform SampleRate out of range., Waveform loop count out of range.
      VERBOSE(VI.DeleteWaveform("testWaveform"));

      VERBOSE(VI.DefineRampWaveform("testWaveform", testWfPins, 1, 5, FPVI_WF_SAMPLES_MIN));
      VERBOSE(VI.LoadWaveform("testWaveform"));
      VERBOSE(VI.SelectWaveform("testWaveform", testWfPins));
      VERBOSE(VI.SetWaveformSampleRate("testWaveform", FPVI_WF_SRATE_MIN - 1));
      NEGATIVE(VI.PrepareWaveform()); // Waveform SampleRate out of range.
      VERBOSE(VI.DeleteWaveform("testWaveform"));

      VERBOSE(VI.DefineRampWaveform("testWaveform", testWfPins, 10.0, 11.0, FPVI_WF_SAMPLES_MIN));
      VERBOSE(VI.LoadWaveform("testWaveform"));
      VERBOSE(VI.SelectWaveform("testWaveform", testWfPins));
      VERBOSE(VI.ForceV(testWfPins, 5.0));
      VERBOSE(VI.SetWaveformRange("testWaveform", 5.0));
      NEGATIVE(VI.PrepareWaveform()); // Waveform data is out of range.
      VERBOSE(VI.DeleteWaveform("testWaveform"));

      VERBOSE(VI.Force(testWfPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));

      VERBOSE(VI.DefineRampWaveform("testWaveform", testWfPins, 60, -60, FPVI_WF_SAMPLES_MIN));
      VERBOSE(VI.LoadWaveform("testWaveform"));
      VERBOSE(VI.SelectWaveform("testWaveform", testWfPins));
      VERBOSE(VI.SetWaveformRange("testWaveform", 60.0));
      NEGATIVE(VI.PrepareWaveform()); //Defined waveform step size exceeds hardware capability.
      VERBOSE(VI.DeleteWaveform("testWaveform"));

      VERBOSE(VI.Force(testWfPins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
      VERBOSE(VI.DefineTriangleWaveform("testWaveform", testWfPins, 5e-5, 9.5e-5, 10, VI_FORCE_I));
      VERBOSE(VI.LoadWaveform("testWaveform"));
      VERBOSE(VI.SelectWaveform("testWaveform", testWfPins));
      VERBOSE(VI.ForceI(testWfPins, 5e-6));
      VERBOSE(VI.SetWaveformRange("testWaveform", 5e-5));
      NEGATIVE(VI.PrepareWaveform()); // Waveform range is different from the force current range., The magnitude of the waveform data is out of force current range., Defined waveform step size exceeds hardware capability., Waveform data is out of range.
      VERBOSE(VI.DeleteWaveform("testWaveform"));
      VERBOSE(VI.Force(testWfPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));

      VERBOSE(setExtendedValidation(true));
      VERBOSE(VI.DefineSineWaveform("testWaveform", testWfPins, 1, 0, 10, 0, 1024));
      NEGATIVE(VI.LoadWaveform("testWaveform")); //Waveform SampleRate is invalid., Waveform number of samples is invalid.
      VERBOSE(VI.SetWaveformSampleRate("testWaveform", 10 * 1024 + 1));
      VERBOSE(VI.SelectWaveform("testWaveform", testWfPins));
      NEGATIVE(VI.PrepareWaveform()); // The SampleRate is not the same with Sine Waveform Frequency * Samples result
      VERBOSE(setExtendedValidation(false));
    }

    subTestHeader("StartWaveform Validation", 3);
    {
      VERBOSE(VI.DefineTriangleWaveform("testWaveform", testWfPins, 1.0, 3.0, 10));
      VERBOSE(VI.LoadWaveform("testWaveform"));
      VERBOSE(VI.Gate(testWfPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Connect(testWfPins, VI_TO_DUT, VI_MODE_VM));
      VERBOSE(VI.SelectWaveform("testWaveform", pin1ah));
      VERBOSE(VI.PrepareWaveform());
      NEGATIVE(VI.StartWaveform(testWfPins)); //Cannot start a waveform that is not GATE_ON for the pin. , Cannot start a waveform that is connected in VI_MODE_VM for the pin. 
    }

    subTestHeader("Validate slave channels", 3);
    {
      VERBOSE(VI.DefineRampWaveform("testWaveform", PinML("pin2ah"), 1, 5, FPVI_WF_SAMPLES_MIN));
      VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX));
      NEGATIVE(VI.LoadWaveform("testWaveform")); //It is not allowed to load waveform with non-master pin.
      NEGATIVE(VI.StartWaveform(PinML("pin2ah"))); //It is not allowed to start waveform with non-master pin.
      NEGATIVE(VI.DeleteWaveform("testWaveform")); //It is not allowed to delete waveform with non-master pin.
      VERBOSE(VI.SetConfigIndependent(pin1ah));
    }

    subTestHeader("Validate load and prepare with same configuration", 3);
    {
      const int loadGang(1);
      const int loadStack(2);
      const int prepareGang(2);
      const int prepareStack(2);

      VERBOSE(VI.SetConfigIndependent(pin1ah));
      setExtendedValidation(true);
      VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * loadStack, FPVI_CURRENT_MAX * loadGang));
      VERBOSE(VI.DefineRampWaveform("testWaveform", pin1ah, 1, 5, FPVI_WF_SAMPLES_MIN));
      VERBOSE(VI.LoadWaveform("testWaveform"));
      VERBOSE(VI.SetConfigIndependent(pin1ah));

      VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * prepareStack, FPVI_CURRENT_MAX * prepareGang));
      VERBOSE(VI.SelectWaveform("testWaveform", pin1ah));
      VERBOSE(VI.PrepareWaveform()); // the ganging configuration are not consistent
      VERBOSE(VI.SetConfigIndependent(pin1ah));

      // set back to same configuration, no error
      VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * loadStack, FPVI_CURRENT_MAX * loadGang));
      VERBOSE(VI.PrepareWaveform());
      NEGATIVE(VI.DeleteWaveform("testWaveform")); //It is not allowed to delete waveform with non-master pin.
      VERBOSE(VI.SetConfigIndependent(pin1ah));
      setExtendedValidation(false);

      // restore
      VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * loadStack, FPVI_CURRENT_MAX * loadGang));
      VERBOSE(VI.SetConfigIndependent(pin1ah));
    }

    VERBOSE(VI.DeleteAllWaveforms());
  }
}

TEST(NegativeUnsupportedSYS)
{
  PrintTestName(IsNegativeUnsupportedSYS);

  SYSConnectPathS const sysConnectPathSvoid(UTL_VOID);
  SYSConnectModeS const sysConnectModeSvoid(UTL_VOID);
  PinML pin1("pin1ah");
  PinML pin2("pin2ah");

  subTestHeader("Calibration Bus and Analog Bus");
  
  subTestHeader("Connect(PinML, SYSConnectPathS, SYSConnectModeS, PinML, SYSConnectPathS, SYSConnectModeS)", 3);
  NEGATIVE(SYS.Connect(pinMLvoid, sysConnectPathSvoid, sysConnectModeSvoid, pinMLvoid, sysConnectPathSvoid, sysConnectModeSvoid)); //Invalid pin
  NEGATIVE(SYS.Connect(pinMLempty, sysConnectPathSvoid, sysConnectModeSvoid, pinMLvoid, sysConnectPathSvoid, sysConnectModeSvoid)); //Invalid pin
  NEGATIVE(SYS.Connect(viah, sysConnectPathSvoid, sysConnectModeSvoid, pinMLvoid, sysConnectPathSvoid, sysConnectModeSvoid)); //Invalid pin
  NEGATIVE(SYS.Connect(viah, SYS_PATH_INSTRUMENT, sysConnectModeSvoid, pinMLvoid, sysConnectPathSvoid, sysConnectModeSvoid)); //Invalid pin

  subTestHeader("Connect(), Use invalid path", 3);
  {
    Sites saved_sites = ActiveSites;
    for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) {
      RunTime.SetActiveSites (*siter);
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_DUT, SYS_VI_MODE_LOCAL, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //Invalid connect path specified. Supported path is SYS_PATH_INSTRUMENT
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_RIPPLE, SYS_VI_MODE_LOCAL, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //Invalid connect path specified. Supported path is SYS_PATH_INSTRUMENT
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_LOCAL, SYS_VI_MODE_LOCAL, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //Invalid connect path specified. Supported path is SYS_PATH_INSTRUMENT
    }
    RunTime.SetActiveSites(saved_sites);
  }

  subTestHeader("Connect(), Use invalid mode", 3);
  {
    Sites saved_sites = ActiveSites;
    for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) {
      RunTime.SetActiveSites (*siter);
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //No dsp driver support for hardware type FPVI for pingroup pin1ah: PinML[1] = pin1ah: pin pin1ah
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE_SHORTED, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //No dsp driver support for hardware type FPVI for pingroup pin1ah: PinML[1] = pin1ah: pin pin1ah
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //No dsp driver support for hardware type FPVI for pingroup pin1ah: PinML[1] = pin1ah: pin pin1ah
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF_SHORTED, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //No dsp driver support for hardware type FPVI for pingroup pin1ah: PinML[1] = pin1ah: pin pin1ah
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF_AC, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //No dsp driver support for hardware type FPVI for pingroup pin1ah: PinML[1] = pin1ah: pin pin1ah
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_DIFF_AC_SHORTED, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //No dsp driver support for hardware type FPVI for pingroup pin1ah: PinML[1] = pin1ah: pin pin1ah
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_PSEUDO_DIFF, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //No dsp driver support for hardware type FPVI for pingroup pin1ah: PinML[1] = pin1ah: pin pin1ah
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //Invalid connect mode specified. Supported mode is SYS_VI_MODE_LOCAL
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE_HIZ, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //Invalid connect mode specified. Supported mode is SYS_VI_MODE_LOCAL
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_VM, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //Invalid connect mode specified. Supported mode is SYS_VI_MODE_LOCAL
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_SE, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //Invalid connect mode specified. Supported mode is SYS_VI_MODE_LOCAL
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_DIFF, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //Invalid connect mode specified. Supported mode is SYS_VI_MODE_LOCAL
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_DIGITAL_MODE_SE_SHORTED, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //No digital driver support for hardware type FPVI for pingroup pin1ah: PinML[1] = pin1ah: pin pin1ah.
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //No system driver support for hardware type FPVI for pingroup pin1ah: PinML[1] = pin1ah: pin pin1ah
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_I, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //No system driver support for hardware type FPVI for pingroup pin1ah: PinML[1] = pin1ah: pin pin1ah
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_R4W, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //No system driver support for hardware type FPVI for pingroup pin1ah: PinML[1] = pin1ah: pin pin1ah
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_R2W, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //No system driver support for hardware type FPVI for pingroup pin1ah: PinML[1] = pin1ah: pin pin1ah
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_MODE_ABUS, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //No system driver support for hardware type FPVI for pingroup pin1ah: PinML[1] = pin1ah: pin pin1ah
      NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_DIGITAL_MODE_LOCAL, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); //Failed to convert connection mode
    }
    RunTime.SetActiveSites(saved_sites);
  }

  subTestHeader("Disconnect(PinML, PinML)", 3);
  NEGATIVE(SYS.Disconnect(pinMLvoid, pinMLvoid)); // Invalid pin
  VERBOSE(SYS.Disconnect(pinMLempty, pinMLempty)); // noop
  NEGATIVE(SYS.Disconnect(viah, pinMLempty)); // Invalid Pin numbers

  subTestHeader("GetConnectState(PinM)", 3);
  NEGATIVE(SYS.GetConnectState(pinMvoid)); //Attempt to index beyond array
  NEGATIVE(SYS.GetConnectState(pinMempty)); //Attempt to index beyond array

  subTestHeader("GetConnectState(PinML)", 3);
  VERBOSE(SYS.GetConnectState(pinMLvoid)); //noop
  VERBOSE(SYS.GetConnectState(pinMLempty)); //noop
}

TEST(NegativeUnsupportedSEQ)
{
  //TODO:: uncomment APIS once they are working or have been implemented
  PrintTestName(IsNegativeUnsupportedSEQ);
  PinML pin1("pin1ah");
  PinML pin2("pin2ah");
  //This test only includes APIs that are supported by FPVI, but are not supported within a sequencer recording
  auto startSequencer = [] (const StringS seqName) {
    VERBOSE(SEQ.Start(seqName));
    bool isTimout(false);
    VERBOSE(isTimout = SEQ.Wait()); // stops further program execution until after the sequence finishes execution or a timeout
    if (isTimout)
        VERBOSE(SEQ.Stop()); // aborts the currently executing sequence
    VERBOSE(SEQ.DeleteAll());
  };

  subTestHeader("Connections");  
  VERBOSE(SEQ.BeginRecording("Connections")); {
    NEGATIVE(VI.Connect(viah, VI_TO_DUT, VI_MODE_LOCAL)); //VI.Connect() not supported in bus sequences.
//    VERBOSE(VI.Connect(viah, VI_TO_DUT, VI_MODE_REMOTE));
//    VERBOSE(VI.Connect(viah, VI_TO_DUT, VI_MODE_VM));

    NEGATIVE(VI.Disconnect(allVi)); //VI.Disconnect() not supported in bus sequences.

    subTestHeader("System Connection", 3);
    NEGATIVE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL)); // SYS.Connect() not supported in bus sequences
    VERBOSE(SYS.Disconnect(pin1, pin2)); //noop
    VERBOSE(SYS.DisconnectAll()); //noop

  } VERBOSE(SEQ.EndRecording());
  startSequencer("Connections");

  subTestHeader("ForceV");
  const double forceV(2.5);
  const int numPins(viah.GetNumPins());
  VERBOSE(SEQ.BeginRecording("ForceV")); {

    NEGATIVE(VI.ForceV(viah, forceV));
    NEGATIVE(VI.ForceV(viah, forceV, forceV));
    NEGATIVE(VI.Force(viah, VI_FORCE_V, forceV, forceV, FPVI_CURRENT_MAX));
    NEGATIVE(VI.Force(viah, VI_FORCE_V, forceV, forceV, FPVI_CURRENT_MAX, FPVI_CURRENT_MIN));
    NEGATIVE(VI.Force(viah, VI_FORCE_V, forceV, forceV, FPVI_CURRENT_MAX, FPVI_CURRENT_MIN));
    
    NEGATIVE(VI.ForceV(viah, FloatM1D(numPins, forceV)));
    NEGATIVE(VI.ForceV(viah, FloatM1D(numPins, forceV), FloatM1D(numPins, forceV)));
    NEGATIVE(VI.Force(viah, VI_FORCE_V, FloatM1D(numPins, forceV), FloatM1D(numPins, forceV), FloatM1D(numPins, FPVI_CURRENT_MAX)));
    NEGATIVE(VI.Force(viah, VI_FORCE_V, FloatM1D(numPins, forceV), FloatM1D(numPins, forceV), FloatM1D(numPins, FPVI_CURRENT_MAX), FloatM1D(numPins, FPVI_CURRENT_MIN)));

    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX, VI_CONFIG_CONTINUOUS));
    NEGATIVE(VI.ForceV(pin1ah, FPVI_FV_DEF)); // Can't use voltage supply mode when running in sequences.
    NEGATIVE(VI.ForceV(pin1ah, FPVI_FV_DEF, FPVI_FVRANGE_DEF)); // Can't use voltage supply mode when running in sequences.
    NEGATIVE(VI.Force(pin1ah, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF)); // Can't use voltage supply mode when running in sequences.

  } VERBOSE(SEQ.EndRecording());
  startSequencer("ForceV");
  // restore
  VERBOSE(VI.SetConfigIndependent(pin1ah));
  VERBOSE(VI.ForceV(allVi, FPVI_FV_DEF, FPVI_FVRANGE_DEF));

  subTestHeader("Measure");
  VERBOSE(SEQ.BeginRecording("Measure")); {
    VERBOSE(VI.InitializeMeasure(allVi)); //noop
  } VERBOSE(SEQ.EndRecording());
  startSequencer("Measure");

  subTestHeader("MeasureVSamples");
  VERBOSE(SEQ.BeginRecording("MeasureVSamples")); {
    FloatM resultM;
    FloatM1D resultM1D;
    FloatM2D resultM2D;

    NEGATIVE(VI.MeasureVSamples(pin1ah, resultM1D, floatMvoid));
    NEGATIVE(VI.MeasureVSamples(pin1ah, resultM1D, floatM1Dvoid));
    NEGATIVE(VI.MeasureVSamples(viah, resultM2D, floatMvoid));
    NEGATIVE(VI.MeasureVSamples(viah, resultM2D, floatM2Dvoid));
  } VERBOSE(SEQ.EndRecording());
  startSequencer("MeasureVSamples");

  subTestHeader("MeasureISamples");
  VERBOSE(SEQ.BeginRecording("MeasureISamples")); {
    FloatM resultM;
    FloatM1D resultM1D;
    FloatM2D resultM2D;

    NEGATIVE(VI.MeasureISamples(pin1ah, resultM1D, floatMvoid));
    NEGATIVE(VI.MeasureISamples(pin1ah, resultM1D, floatM1Dvoid));
    NEGATIVE(VI.MeasureISamples(viah, resultM2D, floatMvoid));
    NEGATIVE(VI.MeasureISamples(viah, resultM2D, floatM2Dvoid));
  } VERBOSE(SEQ.EndRecording());
  startSequencer("MeasureISamples");

  subTestHeader("MeasureVAverage");
  VERBOSE(SEQ.BeginRecording("MeasureVAverage")); {
    FloatM resultM;
    FloatM1D resultM1D;

    NEGATIVE(VI.MeasureVAverage(pin1ah, resultM, floatMvoid));
    NEGATIVE(VI.MeasureVAverage(viah, resultM1D, floatMvoid));
    NEGATIVE(VI.MeasureVAverage(viah, resultM1D, floatM1Dvoid));
  } VERBOSE(SEQ.EndRecording());
  startSequencer("MeasureVAverage");

  subTestHeader("MeasureIAverage");
  VERBOSE(SEQ.BeginRecording("MeasureIAverage")); {
    FloatM resultM;
    FloatM1D resultM1D;

    NEGATIVE(VI.MeasureIAverage(pin1ah, resultM, floatMvoid));
    NEGATIVE(VI.MeasureIAverage(viah, resultM1D, floatMvoid));
    NEGATIVE(VI.MeasureIAverage(viah, resultM1D, floatM1Dvoid));
  } VERBOSE(SEQ.EndRecording());
  startSequencer("MeasureIAverage");

  subTestHeader("ReadAlarms");
  VERBOSE(SEQ.BeginRecording("ReadAlarms")); {
    try {
      NEGATIVE(VI.ReadAlarms(pin1ah));
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(allVi, NO_SITES, "Property", StringS("Alarm Status")); // DataSeqCoordinator::read() illegal operation
    try {
      NEGATIVE(VI.ReadAlarms(viah));
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(allVi, NO_SITES, "Property", StringS("Alarm Status")); // DataSeqCoordinator::read() illegal operation
    try {
      NEGATIVE(VI.ReadAlarms(pin1ah, 0x3fff));
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(allVi, NO_SITES, "Property", StringS("Alarm Status")); // DataSeqCoordinator::read() illegal operation
    try {
      NEGATIVE(VI.ReadAlarms(viah, 0x3fff));
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(allVi, NO_SITES, "Property", StringS("Alarm Status")); // DataSeqCoordinator::read() illegal operation
  } VERBOSE(SEQ.EndRecording());
  startSequencer("ReadAlarms");

  subTestHeader("Rails");
  VERBOSE(SEQ.BeginRecording("Rails")); {
    const int numPins(allVi.GetNumPins());
    const FloatM1D maxRailsVM1D(numPins, FPVI_RAILSV_BAL_MAX);
    const FloatM1D minRailsVM1D(numPins, FPVI_RAILSV_BAL_MIN);
    const VIRailsModeM1D railsModeM1D(numPins, VI_RAILS_NEGATIVE);

    try {
      NEGATIVE(VI.SetRailsV(allVi, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN));
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(allVi, NO_SITES, "Property", StringS("Rails V setup"));
    try {
      NEGATIVE(VI.SetRailsV(allVi, maxRailsVM1D, minRailsVM1D));
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(allVi, NO_SITES, "Property", StringS("Rails V setup"));
    try {
      NEGATIVE(VI.SetRailsV(allVi, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN, VI_RAILS_POSITIVE));
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(allVi, NO_SITES, "Property", StringS("Rails V setup"));
    try {
      NEGATIVE(VI.SetRailsV(allVi, maxRailsVM1D, minRailsVM1D, railsModeM1D));
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(allVi, NO_SITES, "Property", StringS("Rails V setup"));
    try {
      NEGATIVE(VI.EnableAutomaticRails(allVi));
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(allVi, NO_SITES, "Property", StringS("Rails V setup"));
  } VERBOSE(SEQ.EndRecording());
  startSequencer("Rails");

  subTestHeader("Waveforms");
  const StringS wfname("MyWaveform");
  const FloatS1D dataS1D;
  const FloatM1D dataM1D;
  VERBOSE(VI.DefineRampWaveform(wfname, allVi, 1.0, -0.5, 2, VI_FORCE_V));
  VERBOSE(SEQ.BeginRecording("WaveformSEQ1"));
  {
    NEGATIVE(VI.LoadWaveform(wfname));
    NEGATIVE(VI.LoadWaveform(wfname, dataS1D));
    NEGATIVE(VI.LoadWaveform(wfname, dataM1D));
  }
  VERBOSE(SEQ.EndRecording());
  startSequencer("WaveformSEQ1");
  VERBOSE(VI.DeleteWaveform(wfname));

  VERBOSE(VI.DefineRampWaveform(wfname, allVi, 1.0, -0.5, 2, VI_FORCE_V));
  VERBOSE(VI.LoadWaveform(wfname));
  VERBOSE(VI.SelectWaveform(wfname, allVi));
  VERBOSE(SEQ.BeginRecording("WaveformSEQ2"));
  {
    NEGATIVE(VI.PrepareWaveform());
  }
  VERBOSE(SEQ.EndRecording());
  startSequencer("WaveformSEQ2");
  VERBOSE(VI.DeleteWaveform(wfname));

  VERBOSE(VI.DefineRampWaveform(wfname, allVi, 1.0, -0.5, 2, VI_FORCE_V));
  VERBOSE(VI.LoadWaveform(wfname));
  VERBOSE(SEQ.BeginRecording("WaveformSEQ3"));
  {
    NEGATIVE(VI.DeleteWaveform(wfname));
  }
  VERBOSE(SEQ.EndRecording());
  startSequencer("WaveformSEQ3");

  VERBOSE(VI.DefineRampWaveform(wfname, allVi, 1.0, -0.5, 2, VI_FORCE_V));
  VERBOSE(VI.LoadWaveform(wfname));
  VERBOSE(SEQ.BeginRecording("WaveformSEQ4"));
  {
    NEGATIVE(VI.DeleteAllWaveforms());
  }
  VERBOSE(SEQ.EndRecording());
  startSequencer("WaveformSEQ4");

  subTestHeader("DCTest Measure");
  VERBOSE(SEQ.BeginRecording("DCTestMeasure")); {
    FloatM1D measAverageM1D;
    FloatM const simValueM(1.0);
    NEGATIVE(DCTEST.Measure(allVi, VI_FORCE_V, 1.0, 1.0, 5.0, -5.0, VI_MEASURE_V, 1.0, 10, 10e-6, VI_CONNECT_BEFORE, measAverageM1D, simValueM)); //DCTEST.Measure() is not supported in bus sequences.
  } VERBOSE(SEQ.EndRecording());
  startSequencer("DCTestMeasure");
}

TEST(GangingConfiguration)
{
  PrintTestName(IsTestGangingConfiguration);

  PinML masterPins(PinML("pin1ah + pin3ah"));
  PinML illegalMasterPins("pin2ah + pin4ah");
  int numPins = masterPins.GetNumPins();
  FloatM1D defConfigV(numPins, FPVI_VOLTAGE_MAX);
  FloatM1D defConfigI(numPins, FPVI_CURRENT_MAX);

  subTestHeader("SetConfig(PinML, FloatM, FloatM)", 3);
  VERBOSE(VI.SetConfig(masterPins, FPVI_VOLTAGE_MAX / 2, FPVI_CURRENT_MAX / 2));
  VERBOSE_CHECK_CLOSE(masterPins, FloatM1D(numPins, FPVI_VOLTAGE_MAX / 2), VI.GetConfigV(masterPins), 0.0);
  VERBOSE_CHECK_CLOSE(masterPins, FloatM1D(numPins, FPVI_CURRENT_MAX / 2), VI.GetConfigI(masterPins), 0.0);
  VERBOSE_CHECK_CLOSE(viah - masterPins, FloatM1D((viah - masterPins).GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(viah - masterPins), 0.0);
  VERBOSE_CHECK_CLOSE(viah - masterPins, FloatM1D((viah - masterPins).GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(viah - masterPins), 0.0);
  VERBOSE_CHECK_EQUAL(viah, VI_CONFIG_PULSED, VI.GetConfigMode(viah));

  {
    PinML affectedPins(masterPins + illegalMasterPins);
    PinML otherPins(viah - affectedPins);
    subTestHeader("Gang by 2 on Pin1 & Pin3", 3);
    VERBOSE(VI.SetConfig(masterPins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 2));
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_CURRENT_MAX * 2), VI.GetConfigI(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(otherPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(otherPins), 0.0);
    VERBOSE_CHECK_EQUAL(viah, VI_CONFIG_PULSED, VI.GetConfigMode(viah));

    subTestHeader("Stack by 2 on Pin1 & Pin3", 3);
    VERBOSE(VI.SetConfig(masterPins, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX));
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_VOLTAGE_MAX * 2), VI.GetConfigV(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(otherPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(otherPins), 0.0);
    VERBOSE_CHECK_EQUAL(viah, VI_CONFIG_PULSED, VI.GetConfigMode(viah));
    VERBOSE(VI.SetConfigIndependent(masterPins));
  }

  {
    PinML affectedPins("pin1ah+pin2ah+pin3ah");
    PinML otherPins(viah - affectedPins);
    subTestHeader("Gang by 3 on Pin1", 3);
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 3));
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_CURRENT_MAX * 3), VI.GetConfigI(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(otherPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(otherPins), 0.0);
    VERBOSE_CHECK_EQUAL(viah, VI_CONFIG_PULSED, VI.GetConfigMode(viah));

    subTestHeader("Stack by 3 on Pin1", 3);
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 3, FPVI_CURRENT_MAX));
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_VOLTAGE_MAX * 3), VI.GetConfigV(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(otherPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(otherPins), 0.0);
    VERBOSE_CHECK_EQUAL(viah, VI_CONFIG_PULSED, VI.GetConfigMode(viah));
    VERBOSE(VI.SetConfigIndependent(masterPins));
  }

  {
    PinML affectedPins("pin1ah+pin2ah+pin3ah+pin4ah");
    PinML otherPins(viah - affectedPins);
    subTestHeader("Gang by 4 on Pin1", 3);
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 4));
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_CURRENT_MAX * 4), VI.GetConfigI(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(otherPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(otherPins), 0.0);
    VERBOSE_CHECK_EQUAL(viah, VI_CONFIG_PULSED, VI.GetConfigMode(viah));

    subTestHeader("Stack by 4 on Pin1", 3);
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 4, FPVI_CURRENT_MAX));
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_VOLTAGE_MAX * 4), VI.GetConfigV(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(otherPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(otherPins), 0.0);
    VERBOSE_CHECK_EQUAL(viah, VI_CONFIG_PULSED, VI.GetConfigMode(viah));

    subTestHeader("Gang by 2 & Stack by 2 on Pin1", 3);
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX * 2));
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_VOLTAGE_MAX * 2), VI.GetConfigV(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_CURRENT_MAX * 2), VI.GetConfigI(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(otherPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(otherPins), 0.0);
    VERBOSE_CHECK_EQUAL(viah, VI_CONFIG_PULSED, VI.GetConfigMode(viah));
    VERBOSE(VI.SetConfigIndependent(masterPins));
  }

  subTestHeader("SetConfig(PinML, FloatM, FloatM, VIConfigModeM)", 3);
  // continuous mode: max current become 2.5A
  VERBOSE(VI.SetConfig(masterPins, FPVI_VOLTAGE_MAX / 2, FPVI_CURRENT_CONTINUOUS_MODE_MAX / 2, VI_CONFIG_CONTINUOUS));
  VERBOSE_CHECK_CLOSE(masterPins, FloatM1D(numPins, FPVI_VOLTAGE_MAX / 2), VI.GetConfigV(masterPins), 0.0);
  VERBOSE_CHECK_CLOSE(masterPins, FloatM1D(numPins, FPVI_CURRENT_CONTINUOUS_MODE_MAX / 2), VI.GetConfigI(masterPins), 0.0);
  VERBOSE_CHECK_CLOSE(viah - masterPins, FloatM1D((viah - masterPins).GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(viah - masterPins), 0.0);
  VERBOSE_CHECK_CLOSE(viah - masterPins, FloatM1D((viah - masterPins).GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(viah - masterPins), 0.0);
  VERBOSE_CHECK_EQUAL(masterPins, VI_CONFIG_CONTINUOUS, VI.GetConfigMode(masterPins));
  VERBOSE_CHECK_EQUAL(viah - masterPins, VI_CONFIG_PULSED, VI.GetConfigMode(viah - masterPins));

  {
    PinML affectedPins("pin1ah+pin2ah+pin3ah+pin4ah");
    PinML otherPins(viah - affectedPins);
    subTestHeader("Gang by 2 on Pin1 & Pin3", 3);
    VERBOSE(VI.SetConfig(masterPins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_CONTINUOUS_MODE_MAX * 2, VI_CONFIG_CONTINUOUS));
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_CURRENT_CONTINUOUS_MODE_MAX * 2), VI.GetConfigI(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(otherPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(otherPins), 0.0);
    VERBOSE_CHECK_EQUAL(affectedPins, VI_CONFIG_CONTINUOUS, VI.GetConfigMode(affectedPins));
    VERBOSE_CHECK_EQUAL(otherPins, VI_CONFIG_PULSED, VI.GetConfigMode(otherPins));

    subTestHeader("Stack by 2 on Pin1 & Pin3", 3);
    VERBOSE(VI.SetConfig(masterPins, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_CONTINUOUS_MODE_MAX, VI_CONFIG_CONTINUOUS));
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_VOLTAGE_MAX * 2), VI.GetConfigV(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_CURRENT_CONTINUOUS_MODE_MAX), VI.GetConfigI(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(otherPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(otherPins), 0.0);
    VERBOSE_CHECK_EQUAL(affectedPins, VI_CONFIG_CONTINUOUS, VI.GetConfigMode(affectedPins));
    VERBOSE_CHECK_EQUAL(otherPins, VI_CONFIG_PULSED, VI.GetConfigMode(otherPins));
    VERBOSE(VI.SetConfigIndependent(masterPins));
  }

  {
    PinML affectedPins("pin1ah+pin2ah+pin3ah");
    PinML otherPins(viah - affectedPins);
    subTestHeader("Gang by 3 on Pin1", 3);
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_CONTINUOUS_MODE_MAX * 3, VI_CONFIG_CONTINUOUS));
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_CURRENT_CONTINUOUS_MODE_MAX * 3), VI.GetConfigI(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(otherPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(otherPins), 0.0);
    VERBOSE_CHECK_EQUAL(affectedPins, VI_CONFIG_CONTINUOUS, VI.GetConfigMode(affectedPins));
    VERBOSE_CHECK_EQUAL(otherPins, VI_CONFIG_PULSED, VI.GetConfigMode(otherPins));

    subTestHeader("Stack by 3 on Pin1", 3);
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 3, FPVI_CURRENT_CONTINUOUS_MODE_MAX, VI_CONFIG_CONTINUOUS));
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_VOLTAGE_MAX * 3), VI.GetConfigV(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_CURRENT_CONTINUOUS_MODE_MAX), VI.GetConfigI(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(otherPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(otherPins), 0.0);
    VERBOSE_CHECK_EQUAL(affectedPins, VI_CONFIG_CONTINUOUS, VI.GetConfigMode(affectedPins));
    VERBOSE_CHECK_EQUAL(otherPins, VI_CONFIG_PULSED, VI.GetConfigMode(otherPins));
    VERBOSE(VI.SetConfigIndependent(masterPins));
  }

  {
    PinML affectedPins("pin1ah+pin2ah+pin3ah+pin4ah");
    PinML otherPins(viah - affectedPins);
    subTestHeader("Gang by 4 on Pin1", 3);
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_CONTINUOUS_MODE_MAX * 4, VI_CONFIG_CONTINUOUS));
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_CURRENT_CONTINUOUS_MODE_MAX * 4), VI.GetConfigI(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(otherPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(otherPins), 0.0);
    VERBOSE_CHECK_EQUAL(affectedPins, VI_CONFIG_CONTINUOUS, VI.GetConfigMode(affectedPins));
    VERBOSE_CHECK_EQUAL(otherPins, VI_CONFIG_PULSED, VI.GetConfigMode(otherPins));
    VERBOSE(VI.SetConfigIndependent(masterPins));

    subTestHeader("Stack by 4 on Pin1", 3);
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 4, FPVI_CURRENT_CONTINUOUS_MODE_MAX, VI_CONFIG_CONTINUOUS));
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_VOLTAGE_MAX * 4), VI.GetConfigV(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_CURRENT_CONTINUOUS_MODE_MAX), VI.GetConfigI(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(otherPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(otherPins), 0.0);
    VERBOSE_CHECK_EQUAL(affectedPins, VI_CONFIG_CONTINUOUS, VI.GetConfigMode(affectedPins));
    VERBOSE_CHECK_EQUAL(otherPins, VI_CONFIG_PULSED, VI.GetConfigMode(otherPins));

    subTestHeader("Gang by 2 & Stack by 2 on Pin1", 3);
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_CONTINUOUS_MODE_MAX * 2, VI_CONFIG_CONTINUOUS));
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_VOLTAGE_MAX * 2), VI.GetConfigV(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(affectedPins, FloatM1D(affectedPins.GetNumPins(), FPVI_CURRENT_CONTINUOUS_MODE_MAX * 2), VI.GetConfigI(affectedPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_VOLTAGE_MAX), VI.GetConfigV(otherPins), 0.0);
    VERBOSE_CHECK_CLOSE(otherPins, FloatM1D(otherPins.GetNumPins(), FPVI_CURRENT_MAX), VI.GetConfigI(otherPins), 0.0);
    VERBOSE_CHECK_EQUAL(affectedPins, VI_CONFIG_CONTINUOUS, VI.GetConfigMode(affectedPins));
    VERBOSE_CHECK_EQUAL(otherPins, VI_CONFIG_PULSED, VI.GetConfigMode(otherPins));
    VERBOSE(VI.SetConfigIndependent(masterPins));
  }
  

  subTestHeader("SetConfigIndependent(PinML)", 3);
  VERBOSE(VI.SetConfigIndependent(masterPins));
  VERBOSE_CHECK_CLOSE(masterPins, FloatM1D(numPins, FPVI_VOLTAGE_MAX), VI.GetConfigV(masterPins), 0.0);
  VERBOSE_CHECK_CLOSE(masterPins, FloatM1D(numPins, FPVI_CURRENT_MAX), VI.GetConfigI(masterPins), 0.0);
  VERBOSE_CHECK_EQUAL(masterPins, VI_CONFIG_PULSED, VI.GetConfigMode(masterPins));

  subTestHeader("SetConfig() by sub-channels");
  {
    FloatM1D expConfigV(numPins, FPVI_VOLTAGE_MAX);
    PinML configPins;
    for (int pdx(0); pdx < numPins; ++pdx) {
      expConfigV.SetValue(pdx,  FPVI_VOLTAGE_MAX * 2);
      configPins += masterPins[pdx];

      VERBOSE(VI.SetConfig(masterPins[pdx], FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX));
      VERBOSE_CHECK_EQUAL(masterPins, VI_CONFIG_PULSED, VI.GetConfigMode(masterPins));
      VERBOSE_CHECK_CLOSE(masterPins, expConfigV, VI.GetConfigV(masterPins), 0.0);
    }
  }

  subTestHeader("SetConfig() by same channel but different port");
  {
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX));
    VERBOSE_CHECK_CLOSE(vi1, FPVI_VOLTAGE_MAX * 2, VI.GetConfigV(vi1), 0.0);
    VERBOSE_CHECK_CLOSE(vi1, FPVI_CURRENT_MAX, VI.GetConfigI(vi1), 0.0);
    VERBOSE(VI.SetConfig(PinML("pin1ch"), FPVI_VOLTAGE_MAX * 3, FPVI_CURRENT_MAX));
    VERBOSE_CHECK_CLOSE(vi1, FPVI_VOLTAGE_MAX * 3, VI.GetConfigV(vi1), 0.0);
    VERBOSE_CHECK_CLOSE(vi1, FPVI_CURRENT_MAX, VI.GetConfigI(vi1), 0.0);
  }

  subTestHeader("SetConfigIndependent() by sub-channels");
  {
    VERBOSE(VI.SetConfig(masterPins, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX));
    FloatM1D expConfigV(numPins, FPVI_VOLTAGE_MAX * 2);

    PinML configPins;
    for (int pdx(0); pdx < numPins; ++pdx) {
      expConfigV.SetValue(pdx,  FPVI_VOLTAGE_MAX);
      configPins += masterPins[pdx];

      VERBOSE(VI.SetConfigIndependent(masterPins[pdx]));
      VERBOSE_CHECK_EQUAL(masterPins, VI_CONFIG_PULSED, VI.GetConfigMode(masterPins));
      VERBOSE_CHECK_CLOSE(masterPins, expConfigV, VI.GetConfigV(masterPins), 0.0);
    }
  }

  subTestHeader("SetConfigIndependent() more than once"); //SPR 191402
  {
    PinML pin("pin5bh");
    PinML affectedPins("pin5bh + pin6bh + pin7bh + pin8bh");
    VERBOSE(VI.SetConfig(pin, FPVI_VOLTAGE_MAX * 4, FPVI_CURRENT_MAX)); //stack by 4
    VERBOSE(VI.Force(pin, VI_FORCE_V, 0, 60, 5e-3, 5e-3, -5e-3, UTL_VOID));
    VERBOSE(TIME.Wait(5_ms));
    VERBOSE(VI.SetConfigIndependent(pin));
    VERBOSE(VI.SetConfigIndependent(affectedPins));
  }

  // restore back
  VERBOSE(VI.SetConfigIndependent(masterPins));
  VERBOSE_CHECK_CLOSE(masterPins, FloatM1D(numPins, FPVI_VOLTAGE_MAX), VI.GetConfigV(masterPins), 0.0);
  VERBOSE_CHECK_CLOSE(masterPins, FloatM1D(numPins, FPVI_CURRENT_MAX), VI.GetConfigI(masterPins), 0.0);
}

TEST(TestInitialize)
{
  PrintTestName(IsTestInitialize);

  UnitTestSetupObjects setupObjects("SyncTableBasic");
  VERBOSE_CHECK(setupObjects.Valid());

  // gang/stack master + non-gang channels = {1,5,6,7,8}
  // gang/stack slave channels = {2,3,4}
  const PinML gangstackPins("pin1ah"); // Gang 2 Stack 2
  const PinML masterPortPins("pin1ah"); // gang master pins (port AH)
  const PinML gangStackChanPins("vi1");
  const PinML masterChanPins(gangStackChanPins); // gang master pins (channel ports)
  const PinML slavePortPins("pin2ah+pin3ah+pin4ah");
  const PinML slaveChanPins("vi2+vi3+vi4");
  const PinML allPortPins("viah");
  const PinML &allChanPins(allVi);
  const PinML &testPortPins(allPortPins - slavePortPins);
  const PinML &testChanPins(allChanPins - slaveChanPins);

  constexpr unsigned userMeasSamples(7);
  constexpr double userInvalidMeasValue(999.0);
  constexpr double userMeasSamplesDelay(50.0e-6);
  constexpr double userMeasFilterFreq(FPVI_MEASURE_FILTER_FREQUENCY_DEF); // Doesn't change from 20.0e3
  constexpr double userMeasIRange(500.0e-3);
  constexpr double userMeasVRange(25.0);
  constexpr double userMeasAverageDelay(10.0e-6);
  constexpr double userConfigV(FPVI_VOLTAGE_MAX * 2); // stack by 2
  constexpr double userConfigI(FPVI_CURRENT_CONTINUOUS_MODE_MAX * 2); // gang by 2 in continous mode
  constexpr double userBandwidthFreq(10000.0);
  constexpr double userCLoad(300.0);
  constexpr double userTimeout(2.0);
  constexpr double userGateTime(FPVI_GATE_TIME_MIN * 2);
  constexpr double userMeasCutoffFreq(1.0e4);
  constexpr double userTransientHiLim(5.0);
  constexpr double userTransientLoLim(0.5);
  constexpr bool userCapacitorState(true);
  constexpr bool userTransientEnable(true);
  const double userKelvinAlarmThreshold(UTL_VOID_VALUE);
  const VI_CONNECT_PATH userConnectPath(VI_TO_DUT);
  const VI_CONNECT_MODE userConnectMode(VI_MODE_LOCAL);
  const VI_CONNECT_MODE userConnectDZMode(VI_MODE_LOCAL);
  const VI_CONFIG_MODE userConfigMode(VI_CONFIG_CONTINUOUS);
  const VI_GATE_STATE userGateState(VI_GATE_ON);
  const VI_GATE_MODE userGateMode(VI_GATE_TRIGGERED);
  const VI_TRIGGER_TYPE userMeasTrigType(VI_TRIGGER_START);
  const VI_TRIGGER_TYPE userSourceTrigType(VI_TRIGGER_GATE);
  const CONNECT_STATE userMeasTrigState(CONNECT_ON);
  const CONNECT_STATE userSourceTrigState(CONNECT_ON);
  const StringS &userSyncRefS(SyncRefTrigOutShared1ToallVi);
  const VI_RIPPLE_CONNECT_PATH userRipplePath(VI_RIPPLE_TO_DUT);
  const VI_RIPPLE_MODE userRippleMode(VI_RIPPLE_INVERTED);
  const VI_FILTER_TYPE userMeasFilterType(VI_FILTER_LOW_PASS); // VI_FILTER_BYPASS
  const MEASURE_METHOD userMeasMethod(MEASURE_PARALLEL);
  const VI_MEASURE_MODE userMeasMode(VI_MEASURE_AVERAGE); // Cannot change without a VI.StartMeasure(Diff)()
  const VI_MEASURE_TYPE userMeasType(VI_MEASURE_V);
  const VI_ACCURACY_MODE userAccuracyMode(VI_ACCURACY_HIGH);
  const VI_COMPENSATION_TYPE userCompensationType(VI_COMP_MIN_SETTLING_TIME);
  const VI_TRANSIENT_STATUS userTransientMode(VI_TRANSIENT_TRIP_LOW);
  const VI_MEASURE_TYPE userTransientType(VI_MEASURE_I);

  auto checkDefaultRegisters = [] (const PinML &pins) {
    IMPORT_UT_CONTEXT();
    // TODO: measure registers
    FPVI_CHECK_REGISTER(pins, RAIL_MISC  , RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, RAIL_MISC_RAIL_SW_A_RESET); // VI_RAILS_BALANCED
    FPVI_CHECK_REGISTER(pins, CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL, CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET, CH_GATE_OFF_MEAS_TYPE_SEL_RESET); // VI_MEASURE_V
    FPVI_CHECK_REGISTER(pins, CH_MMODE   , CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, CH_MMODE_MEAS_GAIN_RESET); // MVRange = 60V
    FPVI_CHECK_REGISTER(pins, CH_MMODE   , CH_MMODE_FILTER_DIR, CH_MMODE_FILTER_DIR_OFFSET, CH_MMODE_FILTER_DIR_RESET); // VI_FILTER_LOW_PASS
    FPVI_CHECK_REGISTER(pins, CH_MSMPL   , CH_MSMPL_VAL, CH_MSMPL_VAL_OFFSET, 1);
    FPVI_CHECK_REGISTER(pins, GATE_ON    , GATE_ON_GATE_ON, GATE_ON_GATE_ON_OFFSET, GATE_ON_GATE_ON_RESET); // gate off
    FPVI_CHECK_REGISTER(pins, CH_GATE_OFF, CH_GATE_OFF_G_OFF_MODE, CH_GATE_OFF_G_OFF_MODE_OFFSET, CH_GATE_OFF_G_OFF_MODE_RESET); // VI_GATE_OFF_LOZ
    FPVI_CHECK_REGISTER(pins, CH_MDLY    , CH_MDLY_INTERVAL, CH_MDLY_INTERVAL_OFFSET, CH_MDLY_INTERVAL_RESET); // meas delay = 3.33us
    FPVI_CHECK_REGISTER(pins, CH_MSMPL   , CH_MSMPL_VAL, CH_MSMPL_VAL_OFFSET, 1);
    FPVI_CHECK_REGISTER(pins, CH_FMODE   , CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, CH_FMODE_BW_MUX_RESET);
    FPVI_CHECK_REGISTER(pins, CH_FMODE   , CH_FMODE_F_RANGE, CH_FMODE_F_RANGE_OFFSET, 5);
  };

  // gangPins: pins to check gang channel properties
  // stackPins: pins to check stack channel properties
  // portpins: pins to check port based properties
  // channelPins: pins to check channel based properties
  // since FPVIx performs board init, all channels properties are initialized
  auto checkNonDefaults = [&] (const PinML &gangPins, const PinML &stackPins, const PinML &portPins, const PinML &channelPins) {
    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Ganging Configuration", 3);
    if (isAllPinsFPVI(allVi)) {
      // Configuration
      VERBOSE_CHECK(checkClose(gangPins, userConfigI, VI.GetConfigI(gangPins), 0.0));
      VERBOSE_CHECK(checkClose(stackPins, userConfigV, VI.GetConfigV(stackPins), 0.0));
      // Configuration mode
      VERBOSE_CHECK(checkEqual(gangPins, userConfigMode, VI.GetConfigMode(gangPins)));
    }

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Connection", 3);
    if (isAllPinsFPVI(allVi)) {
      // Connect path
      VERBOSE_CHECK(checkEqual(portPins, userConnectPath, VI.GetConnectPath(portPins)));
      VERBOSE_CHECK(checkEqual(portPins, userConnectMode, VI.GetConnectMode(portPins)));
      VERBOSE_CHECK(checkEqual(portPins, userConnectDZMode, VI.GetConnectDZMode(portPins)));
    }
    // Switch mode = VI_SWITCH_AUTO (fixed)
    if (isAllPinsFPVI(allVi)) {
      VERBOSE_CHECK(checkEqual(portPins, userGateState, VI.GetGateState(portPins)));
      VERBOSE_CHECK(checkEqual(portPins, userGateMode, VI.GetGateMode(portPins)));
      VERBOSE_CHECK(checkClose(portPins, userGateTime, VI.GetGateTime(portPins), 0.0));
    }

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Triggers", 3);
    if (isAllPinsFPVI(allVi)) {
      // Trigger connection
      VERBOSE_CHECK(checkEqual(channelPins, userMeasTrigState, VI.GetMeasureTriggerConnectState(channelPins, userMeasTrigType)));
      VERBOSE_CHECK(checkEqual(channelPins, userSyncRefS, VI.GetMeasureTriggerSyncRef(channelPins, userMeasTrigType)));
    }
    VERBOSE_CHECK(checkEqual(channelPins, userSourceTrigState, VI.GetSourceTriggerConnectState(channelPins, userSourceTrigType)));
    VERBOSE_CHECK(checkEqual(channelPins, userSyncRefS, VI.GetSourceTriggerSyncRef(channelPins, userSourceTrigType)));

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Clamps", 3);
    // TODO: need implementation of ClampV and force
    // VERBOSE_CHECK_CLOSE(portPins, 5, VI.GetClampImax(portPins), 0.0); // TODO: different behavior
    // VERBOSE_CHECK_CLOSE(portPins, -5, VI.GetClampImin(portPins), 0.0); // TODO: different behavior
    //Can not set V clamps while pin is in voltage supply mode therefore can not check

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Force", 3);
    // TODO: Force values

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Measure", 3);
    if (isAllPinsFPVI(allVi)) {
      VERBOSE_CHECK(checkClose(portPins, userInvalidMeasValue, VI.GetInvalidMeasureValue(portPins), 0.0));
      VERBOSE_CHECK(checkClose(channelPins, userMeasSamplesDelay, VI.GetMeasureDelay(channelPins), 0.0));
      VERBOSE_CHECK(checkClose(channelPins, userMeasFilterFreq, VI.GetMeasureFilterFrequency(channelPins), 0.0));
      VERBOSE_CHECK(checkClose(channelPins, userMeasIRange, VI.GetMeasureIRange(channelPins), 0.0));
      VERBOSE_CHECK(checkEqual(userMeasMethod, VI.GetMeasureMethod()));
      VERBOSE_CHECK(checkEqual(channelPins, userMeasMode, VI.GetMeasureMode(channelPins)));
      VERBOSE_CHECK(checkEqual(channelPins, userMeasSamples, VI.GetMeasureSamples(channelPins)));
      VERBOSE_CHECK(checkEqual(channelPins, userMeasType, VI.GetMeasureType(channelPins)));
      VERBOSE_CHECK(checkClose(channelPins, userMeasVRange, VI.GetMeasureVRange(channelPins), 0.0));
    }
    VERBOSE_CHECK(checkEqual(channelPins, userMeasFilterType, VI.GetMeasureFilterType(channelPins)));

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Ripple (Modulation)", 3);
    VERBOSE_CHECK(checkEqual(channelPins, userRippleMode, VI.GetRippleMode(channelPins)));
    if (isAllPinsFPVI(allVi)) VERBOSE_CHECK(checkEqual(channelPins, userRipplePath, VI.GetRippleConnectPath(channelPins)));
    // Ripple gain (if applicable) = 1.0 (fixed)

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Ammeter and Load Compensation", 3);
    if (isAllPinsFPVI(allVi)) {
      VERBOSE_CHECK(checkEqual(channelPins, userCapacitorState, VI.GetAmmeterCompensationState(channelPins)));
      VERBOSE_CHECK(checkClose(channelPins, userBandwidthFreq, VI.GetBandwidth(channelPins), 0.0));
      VERBOSE_CHECK(checkClose(channelPins, userCLoad, VI.GetCompensationVCload(channelPins), 0.0));
      VERBOSE_CHECK(checkEqual(channelPins, userCompensationType, VI.GetCompensationVType(channelPins)));
    }

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Waveform", 3);

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Transient Detect", 3);
    /* TODO VI.Initialize should NOT initialize these caches according to API doc but do. Note in dashboard
    if (isAllPinsFPVI(allVi)) {
      VERBOSE_CHECK(checkEqual(channelPins, userTransientEnable, VI.GetTransientEnable(channelPins)));
      VERBOSE_CHECK(checkEqual(channelPins, userTransientMode, VI.GetTransientMode(channelPins)));
      VERBOSE_CHECK(checkEqual(channelPins, userTransientType, VI.GetTransientType(channelPins)));
      VERBOSE_CHECK(checkClose(channelPins, userTransientHiLim, VI.GetTransientHighLimit(channelPins), 0.0));
      VERBOSE_CHECK(checkClose(channelPins, userTransientLoLim, VI.GetTransientLowLimit(channelPins), 0.0));
    }
    */

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Sequence Definition", 3);

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Sequence Control", 3);

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Miscellaneous Instructions", 3);
    // TODO: Rails range
    VERBOSE_CHECK(checkEqual(channelPins, userAccuracyMode, VI.GetAccuracy(channelPins)));
  };

  auto setNonDefaults = [&] () {
    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Ganging Configuration", 3);
    VERBOSE(VI.SetConfig(gangstackPins, userConfigV, userConfigI, userConfigMode)); // Gang 2 Stack 2

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Connection", 3);
    VERBOSE(VI.Connect(testPortPins, userConnectPath, userConnectMode));
    VERBOSE(VI.ConnectDZ(testPortPins, userConnectDZMode)); // Low sense connection
    VERBOSE(VI.Gate(testPortPins, userGateState));
    VERBOSE(VI.SetGateMode(testPortPins, userGateMode));
    VERBOSE(VI.SetGateTime(testPortPins, userGateTime));

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Triggers", 3);
    VERBOSE(VI.ConnectMeasureTrigger(testChanPins, userMeasTrigType, userSyncRefS));
    VERBOSE(VI.ConnectSourceTrigger(testChanPins, userSourceTrigType, userSyncRefS));

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Clamps", 3);
    VERBOSE(VI.SetClampsI(testPortPins, userConfigI, -userConfigI));
    // VERBOSE(VI.SetClampsV(testPortPins, userConfigV, 0)); //Can not set V clamps while pin is in voltage supply mode

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Force", 3);
    // TODO: need implementation

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Measure", 3);
    VERBOSE(VI.SetInvalidMeasureValue(testPortPins, userInvalidMeasValue));
    VERBOSE(VI.SetMeasureDelay(testChanPins, userMeasSamplesDelay));
    VERBOSE(VI.SetMeasureFilter(testChanPins, userMeasFilterType, userMeasFilterFreq));
    VERBOSE(VI.SetMeasureIRange(testChanPins, userMeasIRange));
    VERBOSE(VI.SetMeasureMethod(userMeasMethod));
    VERBOSE(VI.SetMeasureSamples(testChanPins, userMeasSamples));
    VERBOSE(VI.SetMeasureVRange(testChanPins, userMeasVRange));
    if (isAllPinsFPVI(testChanPins)) {
      VERBOSE(VI.StartMeasure(testChanPins, userMeasType, userMeasMode));
      VERBOSE(VI.ClearMeasurements(testChanPins));
    }
    // TODO: read measure

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Ripple (Modulation)", 3);
    VERBOSE(VI.ConnectRipple(testChanPins, userRipplePath, userRippleMode));

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Ammeter and Load Compensation", 3);
    VERBOSE(VI.SetAmmeterCompensation(testChanPins, userCapacitorState));
    VERBOSE(VI.SetBandwidth(testChanPins, userBandwidthFreq));
    VERBOSE(VI.SetBandwidthV(testChanPins, userCompensationType, userCLoad));

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Waveform", 3);

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Transient Detect", 3);
    VERBOSE(VI.SetTransientLimits(testPortPins, userTransientType, userTransientMode, userTransientHiLim, userTransientLoLim));
    VERBOSE(VI.EnableTransientDetect(testPortPins)); // Already enabled from VI.SetTransientLimits()

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Sequence Definition", 3);

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Sequence Control", 3);

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Miscellaneous Instructions", 3);
    VERBOSE(VI.SetTimeout(userTimeout));
    // TODO: Rails
    VERBOSE(VI.SetAccuracy(testChanPins, userAccuracyMode));
  };

  subTestHeader("VI.Initialize() for one pin/channel, gang 2 stack 2 on ch1");
  {
    setNonDefaults();
    const PinML &initPortPins(gangstackPins);
    const PinML &initChanPins(gangStackChanPins);
    const PinML nonDefPortPins(testPortPins - initPortPins);
    const PinML nonDefChanPins(testChanPins - initChanPins - PinML("vi5"));
    checkNonDefaults(gangstackPins, gangstackPins, nonDefPortPins, nonDefChanPins);
    VERBOSE(VI.Initialize(gangstackPins));
    checkDefaults("pin1ah+pin2ah+pin3ah+pin4ah", true);
    checkDefaultRegisters("pin1ah+pin2ah+pin3ah+pin4ah");
  }

  subTestHeader("VI.Initialize() for all pins/channels");
  VERBOSE(VI.Initialize(allVi));
  checkDefaults(allVi, true);
  checkDefaultRegisters(allVi);
}

TEST(TestConnection)
{
  PrintTestName(IsTestConnection);

  subTestHeader("Gate");
  VERBOSE(VI.Gate(allVi, VI_GATE_ON));
  VERBOSE_CHECK_EQUAL(allVi, VI_GATE_ON, VI.GetGateState(allVi));
  FPVI_CHECK_REGISTER(allVi, GATE_ON, GATE_ON_GATE_ON, GATE_ON_GATE_ON_OFFSET, 1);

  VIGateStateM1D gateStateExpM1D(allVi.GetNumPins(), VI_GATE_ON);
  for (int pdx(0); pdx < allVi.GetNumPins(); ++pdx) {
    if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
      gateStateExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = VI_GATE_OFF_LOZ; // 12 ports share 1 channel gate state
    }
    VERBOSE(VI.Gate(allVi[pdx], VI_GATE_OFF_LOZ));
    VERBOSE_CHECK_EQUAL(allVi, gateStateExpM1D, VI.GetGateState(allVi));
  }

  subTestHeader("Gate with non scalar value");
  {
    VIGateStateM1D gateStateExpM1D(allVi.GetNumPins(), VI_GATE_ON);
    for (int pdx(0); pdx < allVi.GetNumPins(); ++pdx) {
      if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
        gateStateExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = VI_GATE_OFF_LOZ; // 12 ports share 1 channel gate state
      }
      VERBOSE(VI.Gate(allVi, gateStateExpM1D));
      VERBOSE_CHECK_EQUAL(allVi, gateStateExpM1D, VI.GetGateState(allVi));
    }
    VERBOSE(VI.Gate(allVi, VI_GATE_OFF_LOZ));
  }
  
  VERBOSE(VI.Gate(allVi, VI_GATE_OFF_HIZ));
  VERBOSE_CHECK_EQUAL(allVi, VI_GATE_OFF_HIZ, VI.GetGateState(allVi));
  FPVI_CHECK_REGISTER(allVi, CH_GDAC, CH_GDAC_G_DATA, CH_GDAC_G_DATA_OFFSET, 0x8000);
  FPVI_CHECK_REGISTER(allVi, CH_GATE_OFF, CH_GATE_OFF_G_OFF_MODE, CH_GATE_OFF_G_OFF_MODE_OFFSET, 2);
  FPVI_CHECK_REGISTER(allVi, GATE_ON, GATE_ON_GATE_ON, GATE_ON_GATE_ON_OFFSET, 0);
  
  VERBOSE(VI.Gate(allVi, VIGateStateM1D(allVi.GetNumPins(), VI_GATE_OFF_LOZ))); // last test with default value
  VERBOSE_CHECK_EQUAL(allVi, VI_GATE_OFF_LOZ, VI.GetGateState(allVi));
  FPVI_CHECK_REGISTER(allVi, CH_GDAC, CH_GDAC_G_DATA, CH_GDAC_G_DATA_OFFSET, 0x8000);
  FPVI_CHECK_REGISTER(allVi, CH_GATE_OFF, CH_GATE_OFF_G_OFF_MODE, CH_GATE_OFF_G_OFF_MODE_OFFSET, 0);
  FPVI_CHECK_REGISTER(allVi, GATE_ON, GATE_ON_GATE_ON, GATE_ON_GATE_ON_OFFSET, 0);

  VERBOSE(VI.SetGateMode(allVi, VI_GATE_TRIGGERED));
  VERBOSE_CHECK_EQUAL(allVi, VI_GATE_TRIGGERED, VI.GetGateMode(allVi));
  VERBOSE(VI.SetGateMode(allVi, VI_GATE_NO_AUTO_OFF));

  VERBOSE(VI.SetGateTime(allVi, isAllPinsFPVI(allVi) ? FPVI_GATE_TIME_MAX : FPVI_GATE_TIME_MAX_QFVI)); // there is some calculation errors in FPVI, the max gate time of FPVIx is fixed.
  if (isAllPinsFPVI(allVi))
  VERBOSE_CHECK_CLOSE(allVi, FPVI_GATE_TIME_MAX, VI.GetGateTime(allVi), 0.0);
  VERBOSE(VI.SetGateTime(allVi, FPVI_GATE_TIME_MIN));

  subTestHeader("Gate with ganging configuration");
  {
    const PinML affectedPins("pin1ah+pin2ah+pin3ah+pin4ah");
    VERBOSE(VI.SetConfig(pin1ah, 120.0_V, 10_A)); // Gang 2 Stack 2
    VERBOSE(VI.Gate(pin1ah, VI_GATE_ON));
    VERBOSE_CHECK_EQUAL(pin1ah, VI_GATE_ON, VI.GetGateState(pin1ah));
    VERBOSE_CHECK_EQUAL(viah - affectedPins, VI_GATE_OFF_LOZ, VI.GetGateState(viah - affectedPins));
    FPVI_CHECK_REGISTER(affectedPins, GATE_ON, GATE_ON_GATE_ON, GATE_ON_GATE_ON_OFFSET, 1);
    FPVI_CHECK_REGISTER(viah - affectedPins, GATE_ON, GATE_ON_GATE_ON, GATE_ON_GATE_ON_OFFSET, 0);
    VERBOSE(VI.Gate(pin1ah, VI_GATE_OFF_LOZ));
    VERBOSE_CHECK_EQUAL(pin1ah, VI_GATE_OFF_LOZ, VI.GetGateState(pin1ah));
    VERBOSE_CHECK_EQUAL(viah - affectedPins, VI_GATE_OFF_LOZ, VI.GetGateState(viah - affectedPins));
    FPVI_CHECK_REGISTER(affectedPins, GATE_ON, GATE_ON_GATE_ON, GATE_ON_GATE_ON_OFFSET, 0);
    FPVI_CHECK_REGISTER(viah - affectedPins, GATE_ON, GATE_ON_GATE_ON, GATE_ON_GATE_ON_OFFSET, 0);
    VERBOSE(VI.SetConfigIndependent(pin1ah));
    VERBOSE(VI.Gate(pin1ah, VI_GATE_ON));
    VERBOSE_CHECK_EQUAL(pin1ah, VI_GATE_ON, VI.GetGateState(pin1ah));
    VERBOSE_CHECK_EQUAL(affectedPins - pin1ah, VI_GATE_OFF_LOZ, VI.GetGateState(affectedPins - pin1ah));
    FPVI_CHECK_REGISTER(pin1ah, GATE_ON, GATE_ON_GATE_ON, GATE_ON_GATE_ON_OFFSET, 1);
    FPVI_CHECK_REGISTER(affectedPins - pin1ah, GATE_ON, GATE_ON_GATE_ON, GATE_ON_GATE_ON_OFFSET, 0);
    VERBOSE(VI.Gate(pin1ah, VI_GATE_OFF_LOZ));
    VERBOSE_CHECK_EQUAL(viah, VI_GATE_OFF_LOZ, VI.GetGateState(viah));
    FPVI_CHECK_REGISTER(affectedPins, GATE_ON, GATE_ON_GATE_ON, GATE_ON_GATE_ON_OFFSET, 0);
    FPVI_CHECK_REGISTER(affectedPins - pin1ah, GATE_ON, GATE_ON_GATE_ON, GATE_ON_GATE_ON_OFFSET, 0);
  }

  subTestHeader("Gate with ripple to dut");
  {
    VERBOSE(VI.ConnectRipple(allVi, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED));
    VERBOSE(VI.Gate(allVi, VI_GATE_OFF_HIZ));
    FPVI_CHECK_REGISTER(allVi, CH_CSR2, CH_CSR2_MOD_IN_RLY, CH_CSR2_MOD_IN_RLY_OFFSET, 0); //close
    VERBOSE(VI.Gate(allVi, VI_GATE_ON));
    FPVI_CHECK_REGISTER(allVi, CH_CSR2, CH_CSR2_MOD_IN_RLY, CH_CSR2_MOD_IN_RLY_OFFSET, 1); //close
    VERBOSE(VI.Gate(pin1ah, VI_GATE_OFF_LOZ));
    VERBOSE(VI.DisconnectRipple(allVi));
  }

  subTestHeader("SwitchMode");
  VERBOSE_CHECK_EQUAL(viah, VI_SWITCH_AUTO, VI.GetSwitchMode(viah));
  VERBOSE(VI.SetSwitchMode(pin1ah, VI_SWITCH_AUTO));
  VERBOSE_CHECK_EQUAL(pin1ah, VI_SWITCH_AUTO, VI.GetSwitchMode(pin1ah));
  VERBOSE(VI.SetSwitchMode(viah, VISwitchModeM1D(viah.GetNumPins(), VI_SWITCH_AUTO)));
  VERBOSE_CHECK_EQUAL(viah, VI_SWITCH_AUTO, VI.GetSwitchMode(viah));

  subTestHeader("Connection");
  {
    subTestHeader("Simple_REMOTE", 3);
    {
      PinML pin1All("vi1h+vi1l");
      PinML pin1_A("pin1ah+pin1al");

      VERBOSE_CHECK_EQUAL(pin1All, VI_DISCONNECTED, VI.GetConnectPath(pin1All));
      // the test
      const bool isLoggingAllowed(Core::TesterBus::TesterItf::isLoggingAllowed());
      if (isLoggingAllowed) {
        Core::TesterBus::TesterItf::enableLog();
        VERBOSE(VI.Connect(pin1_A, VI_TO_DUT, VI_MODE_REMOTE));
        Core::TesterBus::TesterItf::disableLog();
      }
      else {
        VERBOSE(VI.Connect(pin1_A, VI_TO_DUT, VI_MODE_REMOTE));
      }
      VERBOSE_CHECK_EQUAL(pin1_A, VI_TO_DUT, VI.GetConnectPath(pin1_A));
      // VERBOSE_CHECK_EQUAL(pin1All, VI_DISCONNECTED, VI.GetConnectPath(pin1All));
      VERBOSE_CHECK_EQUAL(pin1All - pin1_A, VI_DISCONNECTED, VI.GetConnectPath(pin1All - pin1_A));
      VERBOSE(VI.Disconnect(pin1_A));
      VERBOSE_CHECK_EQUAL(pin1All, VI_DISCONNECTED, VI.GetConnectPath(pin1All));
    }

    subTestHeader("Simple_VM", 3);
    {
      PinML pin1All("vi1h+vi1l");
      PinML pin1_A("pin1ah+pin1al");

      VERBOSE_CHECK_EQUAL(pin1All, VI_DISCONNECTED, VI.GetConnectPath(pin1All));
      // the test
      const bool isLoggingAllowed(Core::TesterBus::TesterItf::isLoggingAllowed());
      if (isLoggingAllowed) {
        Core::TesterBus::TesterItf::enableLog();
        VERBOSE(VI.Connect(pin1_A, VI_TO_DUT, VI_MODE_VM));
        Core::TesterBus::TesterItf::disableLog();
      }
      else {
        VERBOSE(VI.Connect(pin1_A, VI_TO_DUT, VI_MODE_VM));
      }
      VERBOSE_CHECK_EQUAL(pin1_A, VI_TO_DUT, VI.GetConnectPath(pin1_A));
      // VERBOSE_CHECK_EQUAL(pin1All, VI_DISCONNECTED, VI.GetConnectPath(pin1All));
      // same behavior with FPVIx
      VERBOSE_CHECK_EQUAL(pin1All - pin1_A, VI_TO_DUT, VI.GetConnectPath(pin1All - pin1_A));
      VERBOSE(VI.Disconnect(pin1_A));
      VERBOSE_CHECK_EQUAL(pin1All, VI_DISCONNECTED, VI.GetConnectPath(pin1All));
    }

    subTestHeader("Simple_LOCAL", 3);
    {
      PinML pin1All("vi1h+vi1l");
      PinML pin1_A("pin1ah+pin1al");

      VERBOSE_CHECK_EQUAL(pin1All, VI_DISCONNECTED, VI.GetConnectPath(pin1All));
      // the test
      const bool isLoggingAllowed(Core::TesterBus::TesterItf::isLoggingAllowed());
      if (isLoggingAllowed) {
        Core::TesterBus::TesterItf::enableLog();
        VERBOSE(VI.Connect(pin1_A, VI_TO_DUT, VI_MODE_LOCAL));
        Core::TesterBus::TesterItf::disableLog();
      }
      else {
        VERBOSE(VI.Connect(pin1_A, VI_TO_DUT, VI_MODE_LOCAL));
      }
      VERBOSE_CHECK_EQUAL(pin1_A, VI_TO_DUT, VI.GetConnectPath(pin1_A));
      // VERBOSE_CHECK_EQUAL(pin1All, VI_DISCONNECTED, VI.GetConnectPath(pin1All));
      VERBOSE_CHECK_EQUAL(pin1All - pin1_A, VI_DISCONNECTED, VI.GetConnectPath(pin1All - pin1_A));
      VERBOSE(VI.Disconnect(pin1_A));
      VERBOSE_CHECK_EQUAL(pin1All, VI_DISCONNECTED, VI.GetConnectPath(pin1All));
    }

    subTestHeader("Complex", 3);
    {
      struct ConnectTest {
        const char* id;
        PinML viConnectPins;
        PinML viDisconnectPins;
        PinML matrixConnectPins;
        PinML matrixDisconnectPins;
        PinML expConnected;
        PinML expDisconnected;
      };

      const PinML pin1C("pin1ch + pin1cl");
      const PinML pin1D("pin1dh + pin1dl");
      const PinML pin3C("pin3ch + pin3cl");
      const PinML pin3D("pin3dh + pin3dl");
      const PinML pin1C3D(pin1C + pin3D);
      const PinML ch1ch3Pins("vi1 + vi3");
      const PinML x; // empty pins

      std::vector<ConnectTest> const tests {
        // id                         VI.Connect   VI.Disconenct  MATRIX.Connect  MATRIX.Disconnect  Connected    Disconnected
        { "1.a Connect 1C,3D"       , pin1C+pin3D, x            , x             , x                , pin3D+pin1C, ch1ch3Pins-pin1C-pin3D},
        { "1.b Disconnect 1C,3D"    , x          , pin1C+pin3D  , x             , x                , x          , ch1ch3Pins            },
        { "2.a Connect 1C"          , pin1C      , x            , x             , x                , pin1C      , ch1ch3Pins-pin1C      },
        { "2.b Connect 1D"          , pin1D      , x            , x             , x                , pin1D      , ch1ch3Pins-pin1D      },
        { "2.c Disconnect 1C"       , x          , pin1C        , x             , x                , x          , ch1ch3Pins            },
        { "3.a Connect 1C,3D"       , pin1C+pin3D, x            , x             , x                , pin3D+pin1C, ch1ch3Pins-pin3D-pin1C},
        { "3.b Connect 1D"          , pin1D      , x            , x             , x                , pin1D+pin3D, ch1ch3Pins-pin3D-pin1D},
        { "3.c Disconnect 1D,3D"    , x          , pin1D+pin3D  , x             , x                , x          , ch1ch3Pins            },
        { "4.a Connect 1D,3D"       , pin1D+pin3D, x            , x             , x                , pin3D+pin1D, ch1ch3Pins-pin1D-pin3D},
        { "4.b Matrix disconnect 1D", x          , x            , x             , pin1D            , pin3D      , ch1ch3Pins-pin3D      },
        { "4.c Matrix connect 3C"   , x          , x            , pin3C         , x                , pin3C+pin3D, ch1ch3Pins-pin3C-pin3D},
        { "4.d Disconnect 3C"       , x          , pin3C        , x             , x                , x          , ch1ch3Pins            },
        { "5.a Connect 1C3D"        , pin1C3D    , x            , x             , x                , pin1C3D    , ch1ch3Pins-pin1C-pin3D},
        { "5.b Disconnect 1C3D"     , x          , pin1C3D      , x             , x                , x          , ch1ch3Pins            },
      };

      VERBOSE(VI.Disconnect(allVi)); // TODO why is this needed?
      unsigned idx(0);
      unsigned const numCases(tests.size());
      for (auto const &test : tests) {
        std::ostringstream stm;
        stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", "<<test.id;
        subTestHeader(stm.str(), 3);

        VERBOSE(VI.Connect(test.viConnectPins, VI_TO_DUT, VI_MODE_REMOTE));
        FPVI_CHECK_REGISTER(test.expConnected, RLY, RLY_GC  , RLY_GC_OFFSET  , 0);
        VERBOSE(MATRIX.Connect(test.matrixConnectPins));
        VERBOSE(MATRIX.Disconnect(test.matrixDisconnectPins));
        VERBOSE(VI.Disconnect(test.viDisconnectPins));

        VERBOSE_CHECK_EQUAL(test.expConnected, VI_TO_DUT, VI.GetConnectPath(test.expConnected));
        VERBOSE_CHECK_EQUAL(test.expDisconnected, VI_DISCONNECTED, VI.GetConnectPath(test.expDisconnected));

        FPVI_CHECK_REGISTER(test.expConnected, RLY, RLY_RHS1, RLY_RHS1_OFFSET, 1);
        FPVI_CHECK_REGISTER(test.expConnected, RLY, RLY_FH1 , RLY_FH1_OFFSET , 1);
        FPVI_CHECK_REGISTER(test.expConnected, RLY, RLY_FL1 , RLY_FL1_OFFSET , 1);
        FPVI_CHECK_REGISTER(test.expConnected, RLY, RLY_GC  , RLY_GC_OFFSET  , 0);
      }

      subTestHeader("6. Disconnect pin1C and pin3C with instrToMatrix as true.", 3);
      {
        VERBOSE(VI.Connect(pin1C + pin3C, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE(VI.Connect(pin1D, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE(VI.Disconnect(pin1C, true));
        VERBOSE(VI.Disconnect(pin3C, true));
        VERBOSE_CHECK_EQUAL(pin1C, CONNECT_OFF, MATRIX.GetConnectState(pin1C));
        VERBOSE_CHECK_EQUAL(pin1D + pin3C, CONNECT_ON, MATRIX.GetConnectState(pin1D + pin3C));
        VERBOSE(MATRIX.Disconnect(pin1D + pin3C));
        VERBOSE_CHECK_EQUAL(pin1D + pin3C, CONNECT_OFF, MATRIX.GetConnectState(pin1D + pin3C));
      }
    }

    subTestHeader("Connect with Ganging/stacking", 3);
    {
      const PinML masterPins("pin1ah");
      const PinML affectedPins("pin1ah + pin2ah + pin3ah + pin4ah");
      const PinML otherPins(viah - masterPins);

      VERBOSE(VI.Disconnect(affectedPins));
      VERBOSE(VI.SetConfig(masterPins, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX * 2)); // Gang by 2 & Stack by 2 on Pin1
      FPVI_CHECK_REGISTER(masterPins, RLY, RLY_GC  , RLY_GC_OFFSET  , 0);
      VERBOSE(VI.Connect(masterPins, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE_CHECK_EQUAL(masterPins, VI_TO_DUT, VI.GetConnectPath(masterPins));
      VERBOSE_CHECK_EQUAL(masterPins, VI_MODE_REMOTE, VI.GetConnectMode(masterPins));
      VERBOSE_CHECK_EQUAL(otherPins, VI_DISCONNECTED, VI.GetConnectPath(otherPins));
      VERBOSE_CHECK_EQUAL(otherPins, VI_MODE_LOCAL, VI.GetConnectMode(otherPins));
      FPVI_CHECK_REGISTER(affectedPins, RLY, RLY_RHS1, RLY_RHS1_OFFSET, 1);
      FPVI_CHECK_REGISTER(affectedPins, RLY, RLY_FH1 , RLY_FH1_OFFSET , 1);
      FPVI_CHECK_REGISTER(affectedPins, RLY, RLY_FL1 , RLY_FL1_OFFSET , 1);
      FPVI_CHECK_REGISTER(affectedPins, RLY, RLY_GC  , RLY_GC_OFFSET  , 0);

      // test connect with CONFIG_CONTINUOUS
      VERBOSE(VI.SetConfig(masterPins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX, VI_CONFIG_CONTINUOUS));
      VERBOSE(VI.Connect(masterPins, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE(VI.SetConfigIndependent(masterPins));
    }
  }

  subTestHeader("ConnectDZ");
  {
    subTestHeader("Scalar Test", 3);
    const PinML pin1_A("pin1ah+pin1al");
    VERBOSE(VI.ConnectDZ(pin1_A, VI_MODE_LOCAL));
    VERBOSE_CHECK_EQUAL(pin1_A, VI_MODE_LOCAL, VI.GetConnectDZMode(pin1_A));
    VERBOSE(VI.ConnectDZ(pin1_A, VI_MODE_REMOTE));
    VERBOSE_CHECK_EQUAL(pin1_A, VI_MODE_REMOTE, VI.GetConnectDZMode(pin1_A));

    subTestHeader("VI.ConnectDZ() by sub-channels", 3);
    {
      struct ConnectModeTest {
        VIConnectModeS from;
        VIConnectModeS to;
      };
      std::vector<ConnectModeTest> const tests {
        {VI_MODE_LOCAL, VI_MODE_REMOTE},
        {VI_MODE_REMOTE, VI_MODE_LOCAL}
      };
      unsigned idx(0);
      unsigned const numCases(tests.size());
      const int numPins(allVi.GetNumPins());
      for (auto const &test : tests) {
        std::ostringstream stm;
        stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", ConnectDZ "<<test.from<<" -> "<<test.to;
        subTestHeader(stm.str(), 3);

        VERBOSE(VI.ConnectDZ(allVi, test.from));
        VERBOSE_CHECK_EQUAL(allVi, test.from, VI.GetConnectDZMode(allVi));

        const VIConnectModeM fromM(test.from);
        const VIConnectModeM toM(test.to);
        VIConnectModeM1D connectModeExpM1D(numPins, fromM);
        const int num = numPins / 2; // upper half paired pins no need to visit
        for (int pdx(0); pdx < num; ++pdx) {
          if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
            const int origBegin = pdx;
            const int origEnd   = origBegin + NUM_RESOURCES_PER_CHANNEL_FPVI - 1;
            const int pairBegin = origBegin + NUM_RESOURCES_PER_CHANNEL_FPVI * 4;
            const int pairEnd   = pairBegin + NUM_RESOURCES_PER_CHANNEL_FPVI - 1;
            connectModeExpM1D.Slice(origBegin, origEnd) = toM;
            connectModeExpM1D.Slice(pairBegin, pairEnd) = toM;
          }
          VERBOSE(VI.ConnectDZ(allVi[pdx], toM));
          if (isAllPinsFPVI(allVi))
            VERBOSE_CHECK_EQUAL(allVi, connectModeExpM1D, VI.GetConnectDZMode(allVi));

          // TODO: confirm with FW/HW correct relays behavior of VI.ConnectDZ(), relay states may differ with FPVIx
          // CHECK_REGISTER(allVi[pdx], RLY, RLY_LLS , RLY_LLS_OFFSET , 0);
          // CHECK_REGISTER(allVi[pdx], RLY, RLY_RLS1, RLY_RLS1_OFFSET, 1);
        }
      }
    }
  }

  subTestHeader("Restore Defaults");
  {
    // cannot connect/disconnect multiple ports of channel // TODO why?
    VERBOSE(VI.Connect(viah, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Connect(vibh, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Connect(vich, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Connect(vidh, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Connect(viAh, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Connect(viBh, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.ConnectDZ(viah, VI_MODE_REMOTE));
    VERBOSE(VI.ConnectDZ(vibh, VI_MODE_REMOTE));
    VERBOSE(VI.ConnectDZ(vich, VI_MODE_REMOTE));
    VERBOSE(VI.ConnectDZ(vidh, VI_MODE_REMOTE));
    VERBOSE(VI.ConnectDZ(viAh, VI_MODE_REMOTE));
    VERBOSE(VI.ConnectDZ(viBh, VI_MODE_REMOTE));
    VERBOSE(VI.Disconnect(viah));
    VERBOSE(VI.Disconnect(vibh));
    VERBOSE(VI.Disconnect(vich));
    VERBOSE(VI.Disconnect(vidh));
    VERBOSE(VI.Disconnect(viAh));
    VERBOSE(VI.Disconnect(viBh));
  }
}

TEST(TestConnectionSEQ)
{
  PrintTestName(IsTestConnectionSEQ);
  const int numPins = allVi.GetNumPins();

  subTestHeader("Connections");
  VERBOSE(SEQ.BeginRecording("Connections"));{
    VERBOSE(VI.Gate(allVi, VI_GATE_ON));
    VERBOSE(VI.Gate(allVi, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Gate(allVi, VI_GATE_OFF_HIZ));
    VERBOSE(VI.Gate(allVi, VIGateStateM1D(numPins, VI_GATE_ON)));

    VERBOSE_CHECK_EQUAL(pin1ah, VI_MODE_REMOTE, VI.GetConnectDZMode(pin1ah));
    VERBOSE_CHECK_EQUAL(allVi, VI_MODE_REMOTE, VI.GetConnectDZMode(allVi));

    VERBOSE_CHECK_EQUAL(pin1ah, VI_MODE_LOCAL, VI.GetConnectMode(pin1ah));
    VERBOSE_CHECK_EQUAL(allVi, VI_MODE_LOCAL, VI.GetConnectMode(allVi));

    VERBOSE_CHECK_EQUAL(pin1ah, VI_DISCONNECTED, VI.GetConnectPath(pin1ah));
    VERBOSE_CHECK_EQUAL(allVi, VI_DISCONNECTED, VI.GetConnectPath(allVi));

    VERBOSE_CHECK_EQUAL(pin1ah, VI_GATE_NO_AUTO_OFF, VI.GetGateMode(pin1ah));
    VERBOSE_CHECK_EQUAL(allVi, VI_GATE_NO_AUTO_OFF, VI.GetGateMode(allVi));

    VERBOSE_CHECK_EQUAL(pin1ah, VI_GATE_ON, VI.GetGateState(pin1ah));
    VERBOSE_CHECK_EQUAL(allVi, VI_GATE_ON, VI.GetGateState(allVi));

    VERBOSE_CHECK_CLOSE(pin1ah, 0.0, VI.GetGateTime(pin1ah), 0.01);
    VERBOSE_CHECK_CLOSE(allVi, 0.0, VI.GetGateTime(allVi), 0.01);

    VERBOSE_CHECK_EQUAL(pin1ah, VI_SWITCH_AUTO, VI.GetSwitchMode(pin1ah));
    VERBOSE_CHECK_EQUAL(allVi, VI_SWITCH_AUTO, VI.GetSwitchMode(allVi));

    VERBOSE(VI.SetGateMode(allVi, VI_GATE_NO_AUTO_OFF));
    VERBOSE(VI.SetGateMode(allVi, VI_GATE_TRIGGERED));
    VERBOSE(VI.SetGateMode(allVi, VIGateModeM1D(numPins, VI_GATE_NO_AUTO_OFF)));

    VERBOSE(VI.SetGateTime(allVi, 0.01));
    VERBOSE(VI.SetGateTime(allVi, FloatM1D(numPins, 0.01)));

    VERBOSE(VI.SetSwitchMode(allVi, VI_SWITCH_AUTO));
    VERBOSE(VI.SetSwitchMode(allVi, VISwitchModeM1D(numPins, VI_SWITCH_AUTO)));
  }
  VERBOSE(SEQ.EndRecording());

  VERBOSE(SEQ.Start("Connections"));
  bool isTimout(false);
  VERBOSE(isTimout = SEQ.Wait()); // stops further program execution until after the sequence finishes execution or a timeout
  if (isTimout)
    VERBOSE(SEQ.Stop()); // aborts the currently executing sequence
}

TEST(TestTriggers)
{
  PrintTestName(IsTestTriggers);

  UnitTestSetupObjects setupObjects("SyncTableBasic");
  VERBOSE_CHECK(setupObjects.Valid());

  const unsigned numPins(allVi.GetNumPins());
  ConnectStateM1D prevSourceTrigStateStartM1D;
  ConnectStateM1D prevSourceTrigStateStepM1D;
  ConnectStateM1D prevSourceTrigStateGateM1D;
  StringS1D prevSourceTrigSyncRefStartS1D;
  StringS1D prevSourceTrigSyncRefStepS1D;
  StringS1D prevSourceTrigSyncRefGateS1D;

  subTestHeader("ConnectMeasureTrigger");
  subTestHeader("Test ConnectMeasureTrigger(VI_TRIGGER_START)", 3);
  prevSourceTrigStateStartM1D = VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_START);
  prevSourceTrigStateStepM1D = VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_STEP);
  prevSourceTrigStateGateM1D = VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_GATE);
  prevSourceTrigSyncRefStartS1D = VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_START);
  prevSourceTrigSyncRefStepS1D = VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_STEP);
  prevSourceTrigSyncRefGateS1D = VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_GATE);
  // Connect allVi to VI_TRIGGER_START and verify pins connected with correct SyncRef, and not connected to VI_TRIGGER_STEP
  VERBOSE(VI.ConnectMeasureTrigger(allVi, VI_TRIGGER_START, SyncRefTrigOutShared1ToallVi));
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_ON, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_STEP));
  VERBOSE_CHECK_EQUAL(allVi, SyncRefTrigOutShared1ToallVi, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_STEP));
  // make sure VI.ConnectSourceTrigger() does not interact with VI.ConnectMeasureTrigger()
  VERBOSE_CHECK_EQUAL(allVi, prevSourceTrigStateStartM1D, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, prevSourceTrigStateStepM1D, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_STEP));
  VERBOSE_CHECK_EQUAL(allVi, prevSourceTrigStateGateM1D, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_GATE));
  VERBOSE_CHECK_EQUAL(allVi, prevSourceTrigSyncRefStartS1D, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, prevSourceTrigSyncRefStepS1D, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_STEP));
  VERBOSE_CHECK_EQUAL(allVi, prevSourceTrigSyncRefGateS1D, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_GATE));

  subTestHeader("Test ConnectMeasureTrigger(VI_TRIGGER_STEP) modifying subchannels", 3);
  // Go through each subchannel in allVi, connecting from VI_TRIGGER_START to VI_TRIGGER_STEP on the first subchannel of each channel and verify pins connected properly
  ConnectStateM1D measStateStartExpM1D(numPins, CONNECT_ON);
  ConnectStateM1D measStateStepExpM1D(numPins, CONNECT_OFF);
  StringS1D measSyncRefStartExpS1D(numPins, SyncRefTrigOutShared1ToallVi);
  StringS1D measSyncRefStepExpS1D(numPins, emptyString);
  for (int pdx(0); pdx < numPins; ++pdx) {
    if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
      measStateStartExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = CONNECT_OFF;
      measStateStepExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = CONNECT_ON; // 12 ports share 1 channel gate state
      measSyncRefStartExpS1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = emptyString;
      measSyncRefStepExpS1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = SyncRefTrigOutShared1ToallVi; // 12 ports share 1 channel gate state
    }
    VERBOSE(VI.ConnectMeasureTrigger(allVi[pdx], VI_TRIGGER_STEP, SyncRefTrigOutShared1ToallVi));
    VERBOSE_CHECK_EQUAL(allVi, measStateStartExpM1D, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(allVi, measStateStepExpM1D, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_STEP));
    VERBOSE_CHECK_EQUAL(allVi, measSyncRefStartExpS1D, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(allVi, measSyncRefStepExpS1D, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_STEP));
  }
  // Verify allVi now connected to VI_TRIGGER_STEP
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_ON, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_STEP));
  VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, SyncRefTrigOutShared1ToallVi, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_STEP));

  subTestHeader("DisconnectMeasureTrigger");
  subTestHeader("Test DisconnectMeasureTrigger(VI_TRIGGER_STEP) modifying subchannels", 3);
  // Go through each subchannel in allVi, disconnecting VI_TRIGGER_STEP on the first subchannel of each channel and verify pins disconnected properly
  // Can reuse the expected parameters from above as they are populated from the previous subTest
  for (int pdx(0); pdx < numPins; ++pdx) {
    if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
      measStateStartExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = CONNECT_OFF;
      measStateStepExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = CONNECT_OFF;
      measSyncRefStartExpS1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = emptyString;
      measSyncRefStepExpS1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = emptyString;
    }
    VERBOSE(VI.DisconnectMeasureTrigger(allVi[pdx], VI_TRIGGER_STEP));
    VERBOSE_CHECK_EQUAL(allVi, measStateStartExpM1D, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(allVi, measStateStepExpM1D, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_STEP));
    VERBOSE_CHECK_EQUAL(allVi, measSyncRefStartExpS1D, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(allVi, measSyncRefStepExpS1D, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_STEP));
  }
  // Verify allVi now disconnected
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_STEP));
  VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_STEP));

  subTestHeader("Test DisconnectMeasureTrigger(VI_TRIGGER_START)", 3);
  prevSourceTrigStateStartM1D = VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_START);
  prevSourceTrigStateStepM1D = VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_STEP);
  prevSourceTrigStateGateM1D = VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_GATE);
  prevSourceTrigSyncRefStartS1D = VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_START);
  prevSourceTrigSyncRefStepS1D = VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_STEP);
  prevSourceTrigSyncRefGateS1D = VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_GATE);
  // Connect VI_TRIGGER_START, disconnect, and verify pins disconnected
  VERBOSE(VI.ConnectMeasureTrigger(allVi, VI_TRIGGER_START, SyncRefTrigOutShared1ToallVi));
  VERBOSE(VI.DisconnectMeasureTrigger(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_STEP));
  VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_STEP));
  // make sure VI.ConnectSourceTrigger() does not interact with VI.ConnectMeasureTrigger()
  VERBOSE_CHECK_EQUAL(allVi, prevSourceTrigStateStartM1D, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, prevSourceTrigStateStepM1D, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_STEP));
  VERBOSE_CHECK_EQUAL(allVi, prevSourceTrigStateGateM1D, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_GATE));
  VERBOSE_CHECK_EQUAL(allVi, prevSourceTrigSyncRefStartS1D, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, prevSourceTrigSyncRefStepS1D, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_STEP));
  VERBOSE_CHECK_EQUAL(allVi, prevSourceTrigSyncRefGateS1D, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_GATE));

  subTestHeader("ConnectSourceTrigger");
  constexpr unsigned measGateOnModeCpu(0); // CPU register gate on
  constexpr unsigned measGateOnModeTrig(2); // trigger gate on
  constexpr unsigned awgCsrTrgTypeInt(0); // DAC sample generated at freq of AWG_TRG_TIMER
  constexpr unsigned awgCsrTrgTypeExt(1); // DAC sample comes from event trigger of SegBus
  const UnsignedM1D measGateOnModeCpuM1D(numPins, measGateOnModeCpu);
  const UnsignedM1D measGateOnModeTrigM1D(numPins, measGateOnModeTrig);
  const UnsignedM1D awgCsrTrgTypeExtM1D(numPins, awgCsrTrgTypeExt);
  ConnectStateM1D prevMeasureTrigStateStartM1D;
  ConnectStateM1D prevMeasureTrigStateStepM1D;
  StringS1D prevMeasureTrigSyncRefStartS1D;
  StringS1D prevMeasureTrigSyncRefStepS1D;

  subTestHeader("Test ConnectSourceTrigger(VI_TRIGGER_START)", 3);
  prevMeasureTrigStateStartM1D = VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_START);
  prevMeasureTrigStateStepM1D = VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_STEP);
  prevMeasureTrigSyncRefStartS1D = VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_START);
  prevMeasureTrigSyncRefStepS1D = VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_STEP);
  // Connect allVi to VI_TRIGGER_START and verify pins connected with correct SyncRef, and not connected to VI_TRIGGER_STEP
  // Connect allVi with VI_TRIGGER_GATE and verify pins are not impact by VI_TRIGGER_START.
  VERBOSE(VI.ConnectSourceTrigger(allVi, VI_TRIGGER_GATE, SyncRefTrigOutShared1ToallVi));
  VERBOSE(VI.ConnectSourceTrigger(allVi, VI_TRIGGER_START, SyncRefTrigOutShared1ToallVi));
  if (isAllPinsFPVI(allVi)){
    VERBOSE_CHECK_EQUAL(allVi, CONNECT_ON, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_STEP));
    VERBOSE_CHECK_EQUAL(allVi, CONNECT_ON, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_GATE));
    VERBOSE_CHECK_EQUAL(allVi, SyncRefTrigOutShared1ToallVi, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_STEP));
    VERBOSE_CHECK_EQUAL(allVi, SyncRefTrigOutShared1ToallVi, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_GATE));
  }
  
  // make sure VI.ConnectSourceTrigger() does not interact with VI.ConnectMeasureTrigger()
  VERBOSE_CHECK_EQUAL(allVi, prevMeasureTrigStateStartM1D, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, prevMeasureTrigStateStepM1D, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_STEP));
  VERBOSE_CHECK_EQUAL(allVi, prevMeasureTrigSyncRefStartS1D, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, prevMeasureTrigSyncRefStepS1D, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_STEP));

  FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_GATE_ON_MODE, MEAS_GATE_GATE_ON_MODE_OFFSET, measGateOnModeTrigM1D);
  FPVI_CHECK_REGISTER(allVi, AWG_CSR, AWG_CSR_TR_SRC, AWG_CSR_TR_SRC_OFFSET, 0);

  subTestHeader("Test ConnectSourceTrigger(VI_TRIGGER_STEP)", 3);
  // Connect allVi to VI_TRIGGER_STEP and verify pins connected with correct SyncRef, and not connected to VI_TRIGGER_START and verify pins are not impact by VI_TRIGGER_START.
  VERBOSE(VI.ConnectSourceTrigger(allVi, VI_TRIGGER_STEP, SyncRefTrigOutShared1ToallVi));
  if (isAllPinsFPVI(allVi)){
    VERBOSE_CHECK_EQUAL(allVi, CONNECT_ON, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_STEP));
    VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(allVi, CONNECT_ON, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_GATE));
    VERBOSE_CHECK_EQUAL(allVi, SyncRefTrigOutShared1ToallVi, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_STEP));
    VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(allVi, SyncRefTrigOutShared1ToallVi, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_GATE));
  }
  FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_GATE_ON_MODE, MEAS_GATE_GATE_ON_MODE_OFFSET, measGateOnModeTrigM1D);
  FPVI_CHECK_REGISTER(allVi, AWG_CSR, AWG_CSR_TR_SRC, AWG_CSR_TR_SRC_OFFSET, 0);

  subTestHeader("Test ConnectSourceTrigger(VI_TRIGGER_GATE)", 3);
  // Connect allVi to VI_TRIGGER_GATE and verify pins connected with correct SyncRef, and not influence to connection of VI_TRIGGER_START or VI_TRIGGER_STEP
  VERBOSE(VI.ConnectSourceTrigger(allVi, VI_TRIGGER_GATE, SyncRefTrigOutShared1ToallVi));
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_ON, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_GATE));
  VERBOSE_CHECK_EQUAL(allVi, SyncRefTrigOutShared1ToallVi, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_GATE));
  if (isAllPinsFPVI(allVi)){
    VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(allVi, CONNECT_ON, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_STEP));
    VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(allVi, SyncRefTrigOutShared1ToallVi, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_STEP));
  }
  FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_GATE_ON_MODE, MEAS_GATE_GATE_ON_MODE_OFFSET, measGateOnModeTrigM1D);
  FPVI_CHECK_REGISTER(allVi, AWG_CSR, AWG_CSR_TR_SRC, AWG_CSR_TR_SRC_OFFSET, 0);

  subTestHeader("Test ConnectSourceTrigger() with subchannels", 3);
  const std::vector<VITriggerTypeS> types = { VI_TRIGGER_START, VI_TRIGGER_STEP, VI_TRIGGER_GATE };
  SITE activeSite(ActiveSites.Begin().GetValue());

  ConnectStateM1D sourceStateStartExpM1D(numPins, CONNECT_OFF);
  ConnectStateM1D sourceStateStepExpM1D(numPins, CONNECT_OFF);
  ConnectStateM1D sourceStateGateExpM1D(numPins, CONNECT_OFF);
  StringS1D sourceSyncRefStartExpS1D(numPins, emptyString);
  StringS1D sourceSyncRefStepExpS1D(numPins, emptyString);
  StringS1D sourceSyncRefGateExpS1D(numPins, emptyString);
  UnsignedM1D measGateOnModeM1D(measGateOnModeCpuM1D);
  UnsignedM1D awgCsrTrgTypeM1D(awgCsrTrgTypeExtM1D);
  VITriggerTypeM1D typeM1D(numPins, VI_TRIGGER_START); // to keep selected trigger types for ConnectSourceTrigger()

  { // Go through each subchannel in allVi, connecting to one of {VI_TRIGGER_START, VI_TRIGGER_STEP, VI_TRIGGER_GATE} on the first subchannel of each channel and verify pins connected properly
    unsigned tdx(0); // index of types

    VERBOSE(VI.DisconnectSourceTrigger(allVi, VI_TRIGGER_START));
    VERBOSE(VI.DisconnectSourceTrigger(allVi, VI_TRIGGER_STEP));
    VERBOSE(VI.DisconnectSourceTrigger(allVi, VI_TRIGGER_GATE));

    for (const auto& type : types)
      for (int pdx(0); pdx < numPins; ++pdx) {
        if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
          const ConnectStateM connectStart((type == VI_TRIGGER_START) ? CONNECT_ON :
                                           (type == VI_TRIGGER_GATE)  ? VI.GetSourceTriggerConnectState(allVi[pdx], VI_TRIGGER_START) : CONNECT_OFF);
          const ConnectStateM connectStep((type == VI_TRIGGER_STEP) ? CONNECT_ON :
                                          (type == VI_TRIGGER_GATE) ? VI.GetSourceTriggerConnectState(allVi[pdx], VI_TRIGGER_STEP) : CONNECT_OFF);
          const ConnectStateM connectGate((type == VI_TRIGGER_GATE) ? CONNECT_ON : VI.GetSourceTriggerConnectState(allVi[pdx], VI_TRIGGER_GATE));
          const StringS &syncStart((connectStart == CONNECT_ON) ? SyncRefTrigOutShared1ToallVi : emptyString);
          const StringS &syncStep((connectStep == CONNECT_ON) ? SyncRefTrigOutShared1ToallVi : emptyString);
          const StringS &syncGate((type == VI_TRIGGER_GATE) ? SyncRefTrigOutShared1ToallVi : VI.GetSourceTriggerSyncRef(allVi[pdx], VI_TRIGGER_GATE));
          const unsigned measGateRegVal(connectGate == CONNECT_ON ? measGateOnModeTrig : measGateOnModeCpu);
          sourceStateStartExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = connectStart;
          sourceStateStepExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = connectStep;
          sourceStateGateExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = connectGate; // 12 ports share 1 channel gate state
          sourceSyncRefStartExpS1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = syncStart;
          sourceSyncRefStepExpS1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = syncStep;
          sourceSyncRefGateExpS1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = syncGate; // 12 ports share 1 channel gate state
          measGateOnModeM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = measGateRegVal;
          ++tdx;
        }
        typeM1D.SetValue(pdx, type);

        VERBOSE(VI.ConnectSourceTrigger(allVi[pdx], type, SyncRefTrigOutShared1ToallVi));
        if (isAllPinsFPVI(allVi)){
        VERBOSE_CHECK_EQUAL(allVi, sourceStateStartExpM1D, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_START));
        VERBOSE_CHECK_EQUAL(allVi, sourceStateStepExpM1D, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_STEP));
        VERBOSE_CHECK_EQUAL(allVi, sourceStateGateExpM1D, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_GATE));
        VERBOSE_CHECK_EQUAL(allVi, sourceSyncRefStartExpS1D, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_START));
        VERBOSE_CHECK_EQUAL(allVi, sourceSyncRefStepExpS1D, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_STEP));
        VERBOSE_CHECK_EQUAL(allVi, sourceSyncRefGateExpS1D, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_GATE));
        }
        FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_GATE_ON_MODE, MEAS_GATE_GATE_ON_MODE_OFFSET, measGateOnModeM1D);
        FPVI_CHECK_REGISTER(allVi, AWG_CSR, AWG_CSR_TR_SRC, AWG_CSR_TR_SRC_OFFSET, 0);
      }
  }

  subTestHeader("DisconnectSourceTrigger");
  subTestHeader("Test DisconnectSourceTrigger() modifying subchannels", 3);
  { // Go through each subchannel in allVi, disconnecting with proper trigger type on the first subchannel of each channel and verify pins disconnected properly
    VITriggerTypeM type(VI_TRIGGER_START);
    for (int pdx(0); pdx < numPins; ++pdx) {
      if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
        type = typeM1D[pdx];
        if (type == VI_TRIGGER_START) {
          sourceStateStartExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = CONNECT_OFF;
          sourceSyncRefStartExpS1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = emptyString;
        }
        else if (type == VI_TRIGGER_STEP) {
          sourceStateStepExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = CONNECT_OFF;
          sourceSyncRefStepExpS1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = emptyString;
        }
        else if (type == VI_TRIGGER_GATE) {
          sourceStateGateExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = CONNECT_OFF;
          sourceSyncRefGateExpS1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = emptyString;
          measGateOnModeM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = measGateOnModeCpu;
        }
      }
      VERBOSE(VI.DisconnectSourceTrigger(allVi[pdx], type[activeSite]));
      if (isAllPinsFPVI(allVi)){
      VERBOSE_CHECK_EQUAL(allVi, sourceStateStartExpM1D, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_START));
      VERBOSE_CHECK_EQUAL(allVi, sourceStateStepExpM1D, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_STEP));
      VERBOSE_CHECK_EQUAL(allVi, sourceStateGateExpM1D, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_GATE));
      VERBOSE_CHECK_EQUAL(allVi, sourceSyncRefStartExpS1D, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_START));
      VERBOSE_CHECK_EQUAL(allVi, sourceSyncRefStepExpS1D, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_STEP));
      VERBOSE_CHECK_EQUAL(allVi, sourceSyncRefGateExpS1D, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_GATE));
      }
      FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_GATE_ON_MODE, MEAS_GATE_GATE_ON_MODE_OFFSET, measGateOnModeM1D);
    }
  }

  subTestHeader("Test DisconnectSourceTrigger(VI_TRIGGER_START)", 3);
  prevMeasureTrigStateStartM1D = VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_START);
  prevMeasureTrigStateStepM1D = VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_STEP);
  prevMeasureTrigSyncRefStartS1D = VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_START);
  prevMeasureTrigSyncRefStepS1D = VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_STEP);
  // Connect VI_TRIGGER_START, disconnect, and verify pins disconnected
  VERBOSE(VI.ConnectSourceTrigger(allVi, VI_TRIGGER_START, SyncRefTrigOutShared1ToallVi));
  VERBOSE(VI.DisconnectSourceTrigger(allVi, VI_TRIGGER_START));
  if (isAllPinsFPVI(allVi)){
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_STEP));
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_GATE));
  VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_STEP));
  VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_GATE));
  }
  // make sure VI.DisconnectSourceTrigger() does not interact with VI.DisconnectMeasureTrigger()
  VERBOSE_CHECK_EQUAL(allVi, prevMeasureTrigStateStartM1D, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, prevMeasureTrigStateStepM1D, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_STEP));
  VERBOSE_CHECK_EQUAL(allVi, prevMeasureTrigSyncRefStartS1D, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, prevMeasureTrigSyncRefStepS1D, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_STEP));
  FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_GATE_ON_MODE, MEAS_GATE_GATE_ON_MODE_OFFSET, 0);

  subTestHeader("Test DisconnectSourceTrigger(VI_TRIGGER_STEP)", 3);
  // Connect VI_TRIGGER_STEP, disconnect, and verify pins disconnected
  VERBOSE(VI.ConnectSourceTrigger(allVi, VI_TRIGGER_STEP, SyncRefTrigOutShared1ToallVi));
  VERBOSE(VI.DisconnectSourceTrigger(allVi, VI_TRIGGER_STEP));
  if (isAllPinsFPVI(allVi)){
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_STEP));
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_GATE));
  VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_STEP));
  VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_GATE));
  }
  FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_GATE_ON_MODE, MEAS_GATE_GATE_ON_MODE_OFFSET, 0);

  subTestHeader("Test DisconnectSourceTrigger(VI_TRIGGER_GATE)", 3);
  // Connect VI_TRIGGER_GATE, disconnect, and verify pins disconnected
  VERBOSE(VI.ConnectSourceTrigger(allVi, VI_TRIGGER_GATE, SyncRefTrigOutShared1ToallVi));
  VERBOSE(VI.DisconnectSourceTrigger(allVi, VI_TRIGGER_GATE));
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_GATE));
  VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_GATE));
  if (isAllPinsFPVI(allVi)){
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_STEP));
  VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_STEP));
  }
  FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_GATE_ON_MODE, MEAS_GATE_GATE_ON_MODE_OFFSET, 0);
}

TEST(TestTriggersSEQ)
{
  PrintTestName(IsTestTriggersSEQ);
  const int numPins = allVi.GetNumPins();

  subTestHeader("Triggers");
  UnitTestSetupObjects setupObjects("SyncTableBasic");
  VERBOSE_CHECK(setupObjects.Valid());
  VERBOSE(SEQ.BeginRecording("Triggers"));{
    VERBOSE(VI.ConnectMeasureTrigger(allVi, VI_TRIGGER_START, SyncRefTrigOutShared1ToallVi));
    VERBOSE(VI.ConnectMeasureTrigger(allVi, VI_TRIGGER_STEP, SyncRefTrigOutShared1ToallVi));

    VERBOSE(VI.ConnectSourceTrigger(allVi, VI_TRIGGER_GATE, SyncRefTrigOutShared1ToallVi));

    VERBOSE(VI.DisconnectMeasureTrigger(allVi, VI_TRIGGER_START));
    VERBOSE(VI.DisconnectMeasureTrigger(allVi, VI_TRIGGER_STEP));

    VERBOSE(VI.DisconnectSourceTrigger(allVi, VI_TRIGGER_GATE));

    VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_OFF, VI.GetMeasureTriggerConnectState(pin1ah, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_OFF, VI.GetMeasureTriggerConnectState(pin1ah, VI_TRIGGER_STEP));
    VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_STEP));

    VERBOSE_CHECK_EQUAL(pin1ah, emptyString, VI.GetMeasureTriggerSyncRef(pin1ah, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(pin1ah, emptyString, VI.GetMeasureTriggerSyncRef(pin1ah, VI_TRIGGER_STEP));
    VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_STEP));

    VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_OFF, VI.GetSourceTriggerConnectState(pin1ah, VI_TRIGGER_GATE));
    VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_GATE));

    VERBOSE_CHECK_EQUAL(pin1ah, emptyString, VI.GetSourceTriggerSyncRef(pin1ah, VI_TRIGGER_GATE));
    VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_GATE));

    if (isAllPinsFPVI(allVi)){  
      VERBOSE(VI.ConnectSourceTrigger(allVi, VI_TRIGGER_START, SyncRefTrigOutShared1ToallVi));
      VERBOSE(VI.ConnectSourceTrigger(allVi, VI_TRIGGER_STEP, SyncRefTrigOutShared1ToallVi));

      VERBOSE(VI.DisconnectSourceTrigger(allVi, VI_TRIGGER_START));
      VERBOSE(VI.DisconnectSourceTrigger(allVi, VI_TRIGGER_STEP));

      VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_OFF, VI.GetSourceTriggerConnectState(pin1ah, VI_TRIGGER_START));
      VERBOSE_CHECK_EQUAL(pin1ah, CONNECT_OFF, VI.GetSourceTriggerConnectState(pin1ah, VI_TRIGGER_STEP));
      VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_START));
      VERBOSE_CHECK_EQUAL(allVi, CONNECT_OFF, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_STEP));

      VERBOSE_CHECK_EQUAL(pin1ah, emptyString, VI.GetSourceTriggerSyncRef(pin1ah, VI_TRIGGER_START));
      VERBOSE_CHECK_EQUAL(pin1ah, emptyString, VI.GetSourceTriggerSyncRef(pin1ah, VI_TRIGGER_STEP));
      VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_START));
      VERBOSE_CHECK_EQUAL(allVi, emptyString, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_STEP));
    }
  }
  VERBOSE(SEQ.EndRecording());
  VERBOSE(SEQ.Start("Triggers"));
  bool isTimout(false);
  VERBOSE(isTimout = SEQ.Wait()); // stops further program execution until after the sequence finishes execution or a timeout
  if (isTimout)
    VERBOSE(SEQ.Stop()); // aborts the currently executing sequence
}

TEST(TestClamps){
  PrintTestName(IsTestClamps);
  constexpr double FPVI_CURRENT_CONTINUOUS_MODE_MIN(-0.75);// -0.75A

  const double lsb5A = 5.693 / CH_CDAC_C_DATA / 2; // TODO these are NOT LSB, rename properly
  const double lsb500MA = 0.5693/ CH_CDAC_C_DATA / 2;
  const double lsb50MA = 0.05693/ CH_CDAC_C_DATA / 2;
  const double lsb5MA = 0.005693/ CH_CDAC_C_DATA / 2;
  const double lsb500UA = 0.00056364/ CH_CDAC_C_DATA / 2;
  const double lsb50UA = 0.000056364/ CH_CDAC_C_DATA / 2;
  const double lsb5UA = 0.0000056364/ CH_CDAC_C_DATA / 2;
  const double lsb60V = 62.53/ CH_CDAC_C_DATA / 2;

  //Simple Test
  //ClampI
  //set pinM FloatM
  VERBOSE(VI.SetClampsI(pin1ah, FPVI_CURRENT_MAX));
  VERBOSE_CHECK_CLOSE(pin1ah, FPVI_CURRENT_MAX, VI.GetClampImax(pin1ah), lsb5A);
  VERBOSE_CHECK_CLOSE(pin1ah, FPVI_CURRENT_MIN, VI.GetClampImin(pin1ah), lsb5A);
  //set pinML FloatM
  VERBOSE(VI.SetClampsI(viah, FPVI_CURRENT_MAX-lsb5A));
  VERBOSE_CHECK_CLOSE(viah, FPVI_CURRENT_MAX-lsb5A, VI.GetClampImax(viah), lsb5A);
  VERBOSE_CHECK_CLOSE(viah, FPVI_CURRENT_MIN+lsb5A, VI.GetClampImin(viah), lsb5A);
  //set pinML FloatM1D
  VERBOSE(VI.SetClampsI(viah, FloatM1D(8, FPVI_CURRENT_MAX)));
  VERBOSE_CHECK_CLOSE(viah, FPVI_CURRENT_MAX, VI.GetClampImax(viah), lsb5A);
  VERBOSE_CHECK_CLOSE(viah, FPVI_CURRENT_MIN, VI.GetClampImin(viah), lsb5A);
  //set pinM FloatM FloatM
  VERBOSE(VI.SetClampsI(pin1ah, FPVI_CURRENT_MAX-lsb5A, FPVI_CURRENT_MIN));
  VERBOSE_CHECK_CLOSE(pin1ah, FPVI_CURRENT_MAX-lsb5A, VI.GetClampImax(pin1ah), lsb5A);
  VERBOSE_CHECK_CLOSE(pin1ah, FPVI_CURRENT_MIN, VI.GetClampImin(pin1ah), lsb5A);
  //set pinML FloatM FloatM
  VERBOSE(VI.SetClampsI(viah, FPVI_CURRENT_MAX, FPVI_CURRENT_MIN+lsb5A));
  VERBOSE_CHECK_CLOSE(viah, FPVI_CURRENT_MAX, VI.GetClampImax(viah), lsb5A);
  VERBOSE_CHECK_CLOSE(viah, FPVI_CURRENT_MIN+lsb5A, VI.GetClampImin(viah), lsb5A);
  //set pinML FloatM1D FloatM1D
  VERBOSE(VI.SetClampsI(viah, FloatM1D(8, FPVI_CURRENT_MAX-lsb5A), FloatM1D(8, 0)));
  VERBOSE_CHECK_CLOSE(viah, FPVI_CURRENT_MAX-lsb5A, VI.GetClampImax(viah), lsb5A);
  VERBOSE_CHECK_CLOSE(viah, 0, VI.GetClampImin(viah), lsb5A);
  //ClampV
  //set pinM FloatM FloatM
  VERBOSE(VI.SetClampsV(pin1ah, FPVI_CV_MAX_DEF-lsb60V, FPVI_CV_MIN_DEF));
  VERBOSE_CHECK_CLOSE(pin1ah, FPVI_CV_MAX_DEF-lsb60V, VI.GetClampVmax(pin1ah), lsb60V);
  VERBOSE_CHECK_CLOSE(pin1ah, FPVI_CV_MIN_DEF, VI.GetClampVmin(pin1ah), lsb60V);
  //set pinML FloatM FloatM
  VERBOSE(VI.SetClampsV(viah, FPVI_CURRENT_MAX, FPVI_CV_MIN_DEF+lsb60V));
  VERBOSE_CHECK_CLOSE(viah, FPVI_CURRENT_MAX, VI.GetClampVmax(viah), lsb60V);
  VERBOSE_CHECK_CLOSE(viah, FPVI_CV_MIN_DEF+lsb60V, VI.GetClampVmin(viah), lsb60V);
  //set pinML FloatM1D FloatM1D
  VERBOSE(VI.SetClampsV(viah, FloatM1D(8, FPVI_CV_MAX_DEF-lsb60V), FloatM1D(8, 0))); // TODO not hard code numpins
  VERBOSE_CHECK_CLOSE(viah, FPVI_CV_MAX_DEF-lsb60V, VI.GetClampVmax(viah), lsb60V);
  VERBOSE_CHECK_CLOSE(viah, 0, VI.GetClampVmin(viah), lsb60V);

  struct CITest {
    const char* id;
    const char* pins;
    const double clampMin;
    const double clampMax;
    const double measureIRange;
    const double forceV;
    const int gang; // current
    const int stack; // voltage
    const VI_CONFIG_MODE configType; //VI_CONFIG_PULSED VI_CONFIG_CONTINUOUS
  };
  //get max and min with PinM and Pin ML
  std::vector<CITest> const testsI {
    //Testing ranges
    //id                                      pins       clampMin            clampMax            measureIRange  forceV  gang  stack  configType
    {"5A max pulsed limits"                 ,"pin1ah" , -5                 , 5                 , 5            , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"5A max pulsed max-LSB"                ,"pin1ah" , -5                 , 5-lsb5UA          , 5            , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"5A max pulsed min+LSB"                ,"pin1ah" , -5+lsb5UA          , 5                 , 5            , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"5A max 0 pulsed"                      ,"pin1ah" , -5                 , 0                 , 5            , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"5A min 0 pulsed"                      ,"pin1ah" ,  0                 , 5                 , 5            , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"500MA above pulsed"                   ,"pin1ah" , -0.5-lsb500MA      , 0.5+lsb500MA      , 0.5          , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"500MA min limit pulsed"               ,"pin1ah" , -0.5               , 0                 , 0.5          , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"500MA max limit pulsed"               ,"pin1ah" ,  0                 , 0.5               , 0.5          , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"500MA within pulsed"                  ,"pin1ah" , -0.5+lsb500MA      , 0.5-lsb500MA      , 0.5          , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"50MA above pulsed"                    ,"pin1ah" , -0.05-lsb50MA      , 0.05+lsb50MA      , 0.05         , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"50MA min limit pulsed"                ,"pin1ah" , -0.05              , 0                 , 0.05         , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"50MA max limit pulsed"                ,"pin1ah" ,  0                 , 0.05              , 0.05         , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"50MA within pulsed"                   ,"pin1ah" , -0.05+lsb50MA      , 0.05-lsb50MA      , 0.05         , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"5MA above pulsed"                     ,"pin1ah" , -0.005-lsb5MA      , 0.005+lsb5MA      , 0.005        , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"5MA min limit pulsed"                 ,"pin1ah" , -0.005             , 0                 , 0.005        , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"5MA max limit pulsed"                 ,"pin1ah" ,  0                 , 0.005             , 0.005        , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"5MA within pulsed"                    ,"pin1ah" , -0.005+lsb5MA      , 0.005-lsb5MA      , 0.005        , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"500UA above pulsed"                   ,"pin1ah" , -0.0005-lsb500UA   , 0.0005+lsb500UA   , 0.0005       , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"500UA min limit pulsed"               ,"pin1ah" , -0.0005            , 0                 , 0.0005       , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"500UA max limit pulsed"               ,"pin1ah" ,  0                 , 0.0005            , 0.0005       , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"500UA within pulsed"                  ,"pin1ah" , -0.0005+lsb500UA   , 0.0005-lsb500UA   , 0.0005       , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"50UA above pulsed"                    ,"pin1ah" , -0.00005-lsb50UA   , 0.00005+lsb50UA   , 0.00005      , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"50UA min limit pulsed"                ,"pin1ah" , -0.00005           , 0                 , 0.00005      , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"50UA max limit pulsed"                ,"pin1ah" ,  0                 , 0.00005           , 0.00005      , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"50UA within pulsed"                   ,"pin1ah" , -0.00005+lsb50UA   , 0.00005-lsb50UA   , 0.00005      , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"5UA above pulsed"                     ,"pin1ah" , -0.000005-lsb5UA   , 0.000005+lsb5UA   , 0.000005     , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"5UA min limit pulsed"                 ,"pin1ah" , -0.000005          , 0                 , 0.000005     , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"5UA max limit pulsed"                 ,"pin1ah" ,  0                 , 0.000005          , 0.000005     , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"5UA within pulsed"                    ,"pin1ah" , -0.000005+lsb5UA   , 0.000005-lsb5UA   , 0.000005     , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"continuous limits"                    ,"pin1ah" , -0.75              , 2.5               , 2.5          , 60    , 1   , 1    , VI_CONFIG_CONTINUOUS},
    {"continuous max-LSB/2"                 ,"pin1ah" , -0.75              , 2.5-lsb5UA        , 2.5          , 60    , 1   , 1    , VI_CONFIG_CONTINUOUS},
    {"continuous min+LSB/2"                 ,"pin1ah" , -0.75+lsb5UA       , 2.5               , 2.5          , 60    , 1   , 1    , VI_CONFIG_CONTINUOUS},
    //Testing Ganging
    //id                                      pins       clampMin            clampMax            measureIRange  forceV  gang  stack  configType
    {"gang2 stack1 continuous within limits","pin1ah" , -5+lsb5UA          , 5-lsb5UA          , 5            , 60    , 2   , 1    , VI_CONFIG_CONTINUOUS},
    {"gang2 stack1 continuous min limit"    ,"pin1ah" , -5                 , 0                 , 5            , 60    , 2   , 1    , VI_CONFIG_CONTINUOUS},
    {"gang2 stack1 continuous max limit"    ,"pin1ah" ,  0                 , 5                 , 5            , 60    , 2   , 1    , VI_CONFIG_CONTINUOUS},
    {"gang2 stack1 pulsed within limits"    ,"pin1ah" , -10+lsb5UA         , 10-lsb5UA         , 10           , 60    , 2   , 1    , VI_CONFIG_PULSED},
    {"gang2 stack1 pulsed min limit"        ,"pin1ah" , -10                , 0                 , 10           , 60    , 2   , 1    , VI_CONFIG_PULSED},
    {"gang2 stack1 pulsed max limit"        ,"pin1ah" ,  0                 , 10                , 10           , 60    , 2   , 1    , VI_CONFIG_PULSED},
    {"gang2 stack2 continuous within limits","pin1ah" , -5+lsb5UA          , 5-lsb5UA          , 5            , 60    , 2   , 2    , VI_CONFIG_CONTINUOUS},
    {"gang2 stack2 continuous min limit"    ,"pin1ah" , -5                 , 0                 , 5            , 60    , 2   , 2    , VI_CONFIG_CONTINUOUS},
    {"gang2 stack2 continuous max limit"    ,"pin1ah" ,  0                 , 5                 , 5            , 60    , 2   , 2    , VI_CONFIG_CONTINUOUS},
    {"gang2 stack2 pulsed within limits"    ,"pin1ah" , -10+lsb5UA         , 10-lsb5UA         , 10           , 60    , 2   , 2    , VI_CONFIG_PULSED},
    {"gang2 stack2 pulsed min limit"        ,"pin1ah" , -10                , 0                 , 10           , 60    , 2   , 2    , VI_CONFIG_PULSED},
    {"gang2 stack2 pulsed max limit"        ,"pin1ah" ,  0                 , 10                , 10           , 60    , 2   , 2    , VI_CONFIG_PULSED},
    {"gang3 stack1 continuous within limits","pin1ah" , -7.5+lsb5UA        , 7.5-lsb5UA        , 7.5          , 60    , 3   , 1    , VI_CONFIG_CONTINUOUS},
    {"gang3 stack1 continuous min limit"    ,"pin1ah" , -7.5               , 0                 , 7.5          , 60    , 3   , 1    , VI_CONFIG_CONTINUOUS},
    {"gang3 stack1 continuous max limit"    ,"pin1ah" ,  0                 , 7.5               , 7.5          , 60    , 3   , 1    , VI_CONFIG_CONTINUOUS},
    {"gang3 stack1 pulsed within limits"    ,"pin1ah" , -15+lsb5UA         , 15-lsb5UA         , 15           , 60    , 3   , 1    , VI_CONFIG_PULSED},
    {"gang3 stack1 pulsed min limit"        ,"pin1ah" , -15                , 0                 , 15           , 60    , 3   , 1    , VI_CONFIG_PULSED},
    {"gang3 stack1 pulsed max limit"        ,"pin1ah" ,  0                 , 15                , 15           , 60    , 3   , 1    , VI_CONFIG_PULSED},
    {"gang4 stack1 continuous within limits","pin1ah" , -10+lsb5UA         , 10-lsb5UA         , 10           , 60    , 4   , 1    , VI_CONFIG_CONTINUOUS},
    {"gang4 stack1 continuous min limit"    ,"pin1ah" , -10                , 0                 , 10           , 60    , 4   , 1    , VI_CONFIG_CONTINUOUS},
    {"gang4 stack1 continuous max limit"    ,"pin1ah" ,  0                 , 10                , 10           , 60    , 4   , 1    , VI_CONFIG_CONTINUOUS},
    {"gang4 stack1 pulsed within limits"    ,"pin1ah" , -20+lsb5UA         , 20-lsb5UA         , 20           , 60    , 4   , 1    , VI_CONFIG_PULSED},
    {"gang4 stack1 pulsed min limit"        ,"pin1ah" , -20                , 0                 , 20           , 60    , 4   , 1    , VI_CONFIG_PULSED},
    {"gang4 stack1 pulsed max limit"        ,"pin1ah" ,  0                 , 20                , 20           , 60    , 4   , 1    , VI_CONFIG_PULSED},
    {"gang1 stack2 continuous within limits","pin1ah" , -2.5+lsb5UA        , 2.5-lsb5UA        , 2.5          , 60    , 1   , 2    , VI_CONFIG_CONTINUOUS},
    {"gang1 stack2 continuous min limit"    ,"pin1ah" , -2.5               , 0                 , 2.5          , 60    , 1   , 2    , VI_CONFIG_CONTINUOUS},
    {"gang1 stack2 continuous max limit"    ,"pin1ah" ,  0                 , 2.5               , 2.5          , 60    , 1   , 2    , VI_CONFIG_CONTINUOUS},
    {"gang1 stack2 pulsed within limits"    ,"pin1ah" , -5+lsb5UA          , 5-lsb5UA          , 5            , 60    , 1   , 2    , VI_CONFIG_PULSED},
    {"gang1 stack2 pulsed min limit"        ,"pin1ah" , -5                 , 0                 , 5            , 60    , 1   , 2    , VI_CONFIG_PULSED},
    {"gang1 stack2 pulsed max limit"        ,"pin1ah" ,  0                 , 5                 , 5            , 60    , 1   , 2    , VI_CONFIG_PULSED},
    {"gang1 stack3 continuous within limits","pin1ah" , -2.5+lsb5UA        , 2.5-lsb5UA        , 2.5          , 60    , 1   , 3    , VI_CONFIG_CONTINUOUS},
    {"gang1 stack3 continuous min limit"    ,"pin1ah" , -2.5               , 0                 , 2.5          , 60    , 1   , 3    , VI_CONFIG_CONTINUOUS},
    {"gang1 stack3 continuous max limit"    ,"pin1ah" ,  0                 , 2.5               , 2.5          , 60    , 1   , 3    , VI_CONFIG_CONTINUOUS},
    {"gang1 stack3 pulsed within limits"    ,"pin1ah" , -5+lsb5UA          , 5-lsb5UA          , 5            , 60    , 1   , 3    , VI_CONFIG_PULSED},
    {"gang1 stack3 pulsed min limit"        ,"pin1ah" , -5                 , 0                 , 5            , 60    , 1   , 3    , VI_CONFIG_PULSED},
    {"gang1 stack3 pulsed max limit"        ,"pin1ah" ,  0                 , 5                 , 5            , 60    , 1   , 3    , VI_CONFIG_PULSED},
    {"gang1 stack4 continuous within limits","pin1ah" , -2.5+lsb5UA        , 2.5-lsb5UA        , 2.5          , 60    , 1   , 4    , VI_CONFIG_CONTINUOUS},
    {"gang1 stack4 continuous min limit"    ,"pin1ah" , -2.5               , 0                 , 2.5          , 60    , 1   , 4    , VI_CONFIG_CONTINUOUS},
    {"gang1 stack4 continuous max limit"    ,"pin1ah" ,  0                 , 2.5               , 2.5          , 60    , 1   , 4    , VI_CONFIG_CONTINUOUS},
    {"gang1 stack4 pulsed within limits"    ,"pin1ah" , -5+lsb5UA          , 5-lsb5UA          , 5            , 60    , 1   , 4    , VI_CONFIG_PULSED},
    {"gang1 stack4 pulsed min limit"        ,"pin1ah" , -5                 , 0                 , 5            , 60    , 1   , 4    , VI_CONFIG_PULSED},
    {"gang1 stack4 pulsed max limit"        ,"pin1ah" ,  0                 , 5                 , 5            , 60    , 1   , 4    , VI_CONFIG_PULSED},
    //Negitive voltage
    //id                                      pins       clampMin            clampMax            measureIRange  forceV  gang  stack  configType
    {"-60V pulsed"                          ,"pin1ah" , -5                 , 0                 , 5            , -60   , 1   , 1    , VI_CONFIG_PULSED},
    {"-60V pulsed"                          ,"pin1ah" ,  0                 , 5                 , 5            , -60   , 1   , 1    , VI_CONFIG_PULSED},
    {"-30V pulsed"                          ,"pin1ah" , -5                 , 5                 , 5            , -30   , 1   , 1    , VI_CONFIG_PULSED},
    {"-60V continuous trim"                 ,"pin1ah" , -0.75              , 2.5               , 2.5          , -60   , 1   , 1    , VI_CONFIG_CONTINUOUS},
    {"-60V continuous limits"               ,"pin1ah" , -2.5               , 0.75              , 2.5          , -60   , 1   , 1    , VI_CONFIG_CONTINUOUS},
    //Multiple pins
    //id                                      pins       clampMin            clampMax            measureIRange  forceV  gang  stack  configType
    {"500MA above pulsed multi pin"         ,"viah"   , -0.5-lsb500MA      , 0.5+lsb500MA      , 0.5          , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"500MA min limit pulsed multi pin"     ,"viah"   , -0.5               , 0                 , 0.5          , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"500MA max limit pulsed multi pin"     ,"viah"   ,  0                 , 0.5               , 0.5          , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"500MA within pulsed multi pin"        ,"viah"   , -0.5+lsb500MA      , 0.5-lsb500MA      , 0.5          , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"5MA above pulsed multi pin"           ,"viah"   , -0.005-lsb5MA      , 0.005+lsb5MA      , 0.005        , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"5MA min limit pulsed multi pin"       ,"viah"   , -0.005             , 0                 , 0.005        , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"5MA max limit pulsed multi pin"       ,"viah"   ,  0                 , 0.005             , 0.005        , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"5MA within pulsed multi pin"          ,"viah"   , -0.005+lsb5MA      , 0.005-lsb5MA      , 0.005        , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"50UA above pulsed multi pin"          ,"viah"   , -0.00005-lsb50UA   , 0.00005+lsb50UA   , 0.00005      , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"50UA min limit pulsed multi pin"      ,"viah"   , -0.00005           , 0                 , 0.00005      , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"50UA max limit pulsed multi pin"      ,"viah"   ,  0                 , 0.00005           , 0.00005      , 60    , 1   , 1    , VI_CONFIG_PULSED},
    {"50UA within pulsed multi pin"         ,"viah"   , -0.00005+lsb50UA   , 0.00005-lsb50UA   , 0.00005      , 60    , 1   , 1    , VI_CONFIG_PULSED},
  };

  VERBOSE(VI.Gate(allVi, VI_GATE_OFF_LOZ));
  VERBOSE(VI.Disconnect(allVi));

  unsigned idx(0);
  unsigned numCases(testsI.size());
  for (auto const &test : testsI) {
    std::ostringstream stm;
    stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", TestIClamps, "<<test.id;
    subTestHeader(stm.str(), 3);

    const PinML testpins(test.pins);
    VERBOSE(VI.SetConfig(testpins, (60 * test.stack), (((test.configType == VI_CONFIG_PULSED) ? 5 : 2.5) * test.gang),test.configType));

    VERBOSE(VI.SetClampsI(testpins, test.clampMax, test.clampMin));
    const double forceValue(test.forceV * test.stack);
    VERBOSE(VI.ForceV(testpins, forceValue, forceValue)); //make sure that we are in force V

    VERBOSE_CHECK_CLOSE(testpins, test.clampMax, VI.GetClampImax(testpins), lsb5UA);
    VERBOSE_CHECK_CLOSE(testpins, test.clampMin, VI.GetClampImin(testpins), lsb5UA);
    VERBOSE_CHECK_EQUAL(testpins, test.configType, VI.GetConfigMode(testpins));
    VERBOSE(VI.SetConfigIndependent(testpins));
  }

  struct CVTest {
    const char* id;
    const char* pins;
    const double clampMin;
    const double clampMax;
    const int gang; // current
    const int stack; // voltage
  };

  std::vector<CVTest> const testsV {
    //Testing rails
    //id                                       pins     clampMin                      clampMax                      gang  stack
    {"Balanced Rail min & 0"                , "pin1ah", FPVI_RAILSV_BAL_MIN         , 0                           , 1   , 1    },
    {"Balanced Rail max & 0"                , "pin1ah",                 0.0         , FPVI_RAILSV_BAL_MAX         , 1   , 1    },
    {"Balanced Rail max-lsb & 0-lsb"        , "pin1ah",                 0.0 - lsb60V, FPVI_RAILSV_BAL_MAX - lsb60V, 1   , 1    },
    {"Balanced Rail min-lsb & 0-lsb"        , "pin1ah", FPVI_RAILSV_BAL_MIN + lsb60V,                 0.0 + lsb60V, 1   , 1    },
    {"Positive Rail min & 0"                , "pin1ah", FPVI_RAILSV_POS_MIN         ,                 0.0         , 1   , 1    },
    {"Positive Rail max & 0"                , "pin1ah",                 0.0         , FPVI_RAILSV_POS_MAX         , 1   , 1    },
    {"Positive Rail max-lsb & 0-lsb"        , "pin1ah",                 0.0 - lsb60V, FPVI_RAILSV_POS_MAX - lsb60V, 1   , 1    },
    {"Positive Rail min-lsb & 0-lsb"        , "pin1ah", FPVI_RAILSV_POS_MIN + lsb60V,                 0.0 + lsb60V, 1   , 1    },
    {"Negative Rail min & 0"                , "pin1ah", FPVI_RAILSV_NEG_MIN         ,                 0.0         , 1   , 1    },
    {"Negative Rail max & 0"                , "pin1ah",                 0.0         , FPVI_RAILSV_NEG_MAX         , 1   , 1    },
    {"Negative Rail max-lsb & 0-lsb"        , "pin1ah",                 0.0 - lsb60V, FPVI_RAILSV_NEG_MAX - lsb60V, 1   , 1    },
    {"Negative Rail min-lsb & 0-lsb"        , "pin1ah", FPVI_RAILSV_NEG_MIN + lsb60V,                 0.0 + lsb60V, 1   , 1    },
    //Testing Ganging
    //id                                       pins     clampMin                          clampMax                      gang  stack
    {"gang2 stack1 within limits"           , "pin1ah", FPVI_RAILSV_BAL_MIN     + lsb60V, FPVI_RAILSV_BAL_MAX-lsb60V  , 2   , 1    },
    {"gang2 stack1 min limit"               , "pin1ah", FPVI_RAILSV_BAL_MIN             ,                 0.0         , 2   , 1    },
    {"gang2 stack1 max limit"               , "pin1ah",                 0.0             , FPVI_RAILSV_BAL_MAX         , 2   , 1    },
    {"gang2 stack2 within limits"           , "pin1ah", FPVI_RAILSV_BAL_MIN     + lsb60V, FPVI_RAILSV_BAL_MAX-lsb60V  , 2   , 2    },
    {"gang2 stack2 min limit"               , "pin1ah", FPVI_RAILSV_BAL_MIN             ,                 0.0         , 2   , 2    },
    {"gang2 stack2 max limit"               , "pin1ah",                 0.0             , FPVI_RAILSV_BAL_MAX         , 2   , 2    },
    {"gang3 stack1 within limits"           , "pin1ah", FPVI_RAILSV_BAL_MIN     + lsb60V, FPVI_RAILSV_BAL_MAX-lsb60V  , 3   , 1    },
    {"gang3 stack1 min limit"               , "pin1ah", FPVI_RAILSV_BAL_MIN             ,                 0.0         , 3   , 1    },
    {"gang3 stack1 max limit"               , "pin1ah",                 0.0             , FPVI_RAILSV_BAL_MAX         , 3   , 1    },
    {"gang4 stack1 within limits"           , "pin1ah", FPVI_RAILSV_BAL_MIN     + lsb60V, FPVI_RAILSV_BAL_MAX-lsb60V  , 4   , 1    },
    {"gang4 stack1 min limit"               , "pin1ah", FPVI_RAILSV_BAL_MIN             ,                 0.0         , 4   , 1    },
    {"gang4 stack1 max limit"               , "pin1ah",                 0.0             , FPVI_RAILSV_BAL_MAX         , 4   , 1    },
    {"gang1 stack2 within limits"           , "pin1ah", FPVI_RAILSV_BAL_MIN * 2 + lsb60V, FPVI_RAILSV_BAL_MAX*2-lsb60V, 1   , 2    },
    {"gang1 stack2 min limit"               , "pin1ah", FPVI_RAILSV_BAL_MIN * 2         ,                 0.0         , 1   , 2    },
    {"gang1 stack2 max limit"               , "pin1ah",                 0.0             , FPVI_RAILSV_BAL_MAX*2       , 1   , 2    },
    {"gang1 stack3 within limits"           , "pin1ah", FPVI_RAILSV_BAL_MIN * 3 + lsb60V, FPVI_RAILSV_BAL_MAX*3-lsb60V, 1   , 3    },
    {"gang1 stack3 min limit"               , "pin1ah", FPVI_RAILSV_BAL_MIN * 3         ,                 0.0         , 1   , 3    },
    {"gang1 stack3 max limit"               , "pin1ah",                 0.0             , FPVI_RAILSV_BAL_MAX*3       , 1   , 3    },
    {"gang1 stack4 within limits"           , "pin1ah", FPVI_RAILSV_BAL_MIN * 4 + lsb60V, FPVI_RAILSV_BAL_MAX*4-lsb60V, 1   , 4    },
    {"gang1 stack4 min limit"               , "pin1ah", FPVI_RAILSV_BAL_MIN * 4         ,                 0.0         , 1   , 4    },
    {"gang1 stack4 max limit"               , "pin1ah",                 0.0             , FPVI_RAILSV_BAL_MAX*4       , 1   , 4    },
    //Multiple pins
    //id                                         pins   clampMin                      clampMax                      gang  stack
    {"Balanced Rail min & 0 multi pin"        , "viah", FPVI_RAILSV_BAL_MIN         , 0                           , 1   , 1    },
    {"Balanced Rail max & 0 multi pin"        , "viah",                 0.0         , FPVI_RAILSV_BAL_MAX         , 1   , 1    },
    {"Balanced Rail max-lsb & 0-lsb multi pin", "viah",                 0.0 - lsb60V, FPVI_RAILSV_BAL_MAX - lsb60V, 1   , 1    },
    {"Balanced Rail min-lsb & 0-lsb multi pin", "viah", FPVI_RAILSV_BAL_MIN + lsb60V, 0+lsb60V                    , 1   , 1    },
  };

  idx = 0;
  numCases = testsV.size();
  for (auto const &test : testsV) {
    std::ostringstream stm;
    stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", TestVClamps, "<<test.id;
    subTestHeader(stm.str(), 3);

    const PinML testpins(test.pins);
    VERBOSE(VI.SetConfig(testpins, (60 * test.stack), (5 * test.gang), VI_CONFIG_PULSED));

    VERBOSE(VI.SetClampsV(testpins, test.clampMax, test.clampMin));
    const double forceValue(2.5 * test.gang);
    VERBOSE(VI.ForceI(testpins, forceValue, forceValue)); //make sure that we are in force I

    VERBOSE_CHECK_CLOSE(testpins, test.clampMax, VI.GetClampVmax(testpins), lsb5UA);
    VERBOSE_CHECK_CLOSE(testpins, test.clampMin, VI.GetClampVmin(testpins), lsb5UA);
    VERBOSE(VI.SetConfigIndependent(testpins));
  }

  //ClampV Rails test
  VERBOSE_CHECK_EQUAL(allVi, true, VI.GetAutoRailsState(allVi));
  VERBOSE_CHECK_EQUAL(allVi, VI_RAILS_BALANCED, VI.GetRailsMode(allVi));//Returns Balanced in automatic mode
  VERBOSE(VI.SetClampsV(allVi, FPVI_RAILSV_POS_MAX, FPVI_RAILSV_POS_MIN));
  VERBOSE_CHECK_EQUAL(allVi, true, VI.GetAutoRailsState(allVi));
  if (isAllPinsFPVI(allVi))
    VERBOSE_CHECK_EQUAL(allVi, VI_RAILS_POSITIVE, VI.GetRailsMode(allVi));//Clamps does not update the rails cache FPVIx 

  VERBOSE(VI.SetRailsV(allVi, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
  VERBOSE(VI.Wait(allVi));
  VERBOSE_CHECK_EQUAL(allVi, false, VI.GetAutoRailsState(allVi));
  VERBOSE(VI.SetClampsV(allVi, FPVI_RAILSV_POS_MAX, FPVI_RAILSV_POS_MIN));
  VERBOSE_CHECK_EQUAL(allVi, VI_RAILS_BALANCED, VI.GetRailsMode(allVi));//Clamps does not change rails when in manual mode

  //Defaults
  VERBOSE(VI.EnableAutomaticRails(allVi));
  VERBOSE(VI.Force(allVi, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
  VERBOSE(VI.Force(allVi, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
}

TEST(TestClampSEQ)
{
  PrintTestName(IsTestClampsSEQ);
  const int numPins = allVi.GetNumPins();
  const double lsb5A = 5.693/0xFFF;
  const double lsb60V = 62.53/0xFFF;
  
  subTestHeader("Clamps");
  VERBOSE(SEQ.BeginRecording("Clamps"));{
    VERBOSE(VI.SetClampsI(allVi, 5));
    VERBOSE(VI.SetClampsV(allVi, 15, -15));
    VERBOSE_CHECK_CLOSE(pin1ah, 5, VI.GetClampImax(pin1ah), lsb5A);
    VERBOSE_CHECK_CLOSE(allVi, 5, VI.GetClampImax(allVi), lsb5A);

    VERBOSE_CHECK_CLOSE(pin1ah, -5, VI.GetClampImin(pin1ah), lsb5A);
    VERBOSE_CHECK_CLOSE(allVi, -5, VI.GetClampImin(allVi), lsb5A);

    VERBOSE_CHECK_CLOSE(pin1ah, 15, VI.GetClampVmax(pin1ah), lsb60V);
    VERBOSE_CHECK_CLOSE(allVi, 15, VI.GetClampVmax(allVi), lsb60V);

    VERBOSE_CHECK_CLOSE(pin1ah, -15, VI.GetClampVmin(pin1ah), lsb60V);
    VERBOSE_CHECK_CLOSE(allVi, -15, VI.GetClampVmin(allVi), lsb60V);

    VERBOSE(VI.SetClampsI(pin1ah, 2.5));
    VERBOSE(VI.SetClampsI(allVi, 3));
    VERBOSE(VI.SetClampsI(allVi, FloatM1D(numPins, 4)));
    VERBOSE(VI.SetClampsI(pin1ah, 5, -5));
    VERBOSE(VI.SetClampsI(allVi, 2.5, -2.5));
    VERBOSE(VI.SetClampsI(allVi, FloatM1D(numPins, 1), FloatM1D(numPins, -1)));

    VERBOSE(VI.SetClampsV(pin1ah, 20, -20));
    VERBOSE(VI.SetClampsV(allVi, 10, -10));
    VERBOSE(VI.SetClampsV(allVi, FloatM1D(numPins, 1), FloatM1D(numPins, -1)));
  }
  VERBOSE(SEQ.EndRecording());
  VERBOSE(SEQ.Start("Clamps"));
  bool isTimout(false);
  VERBOSE(isTimout = SEQ.Wait()); // stops further program execution until after the sequence finishes execution or a timeout
  if (isTimout)
    VERBOSE(SEQ.Stop()); // aborts the currently executing sequence

  //restore
  VERBOSE(VI.SetClampsI(allVi, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF));
  VERBOSE(VI.SetClampsV(allVi, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
}

TEST(TestForceV)
{
  PrintTestName(IsTestForceV);

  constexpr double lsb60V = 61.44 * 2.0 / CH_FDAC_F_DATA;
  constexpr double lsb25V = 25.60 * 2.0 / CH_FDAC_F_DATA;
  constexpr double lsb10V = 10.502 * 2.0 / CH_FDAC_F_DATA;
  constexpr double lsb5V = 5.2 * 2.0 / CH_FDAC_F_DATA;
  constexpr double lsb2p5V = 2.56 * 2.0 / CH_FDAC_F_DATA;

  struct ForceVTest
  {
    const double forceVRng;  // if autoVRngFlag == true, ignore this value
    const double expForceV;
    const double expForceVRng;
    const double clampMin;
    const double clampMax;
    const uint32_t expRegFVRng;
    const double forceLsb;

    ForceVTest(double forceVRng, double expForceV, double expForceVRng, double clampMin, double clampMax, const uint32_t expRegFVRng, const double forceLsb) :
      forceVRng(forceVRng), expForceV(expForceV), expForceVRng(expForceVRng), clampMin(clampMin), clampMax(clampMax), expRegFVRng(expRegFVRng), forceLsb(forceLsb) {}
  };

  std::vector<ForceVTest> fvTests {
      //  ForceVRng  expForceV  expForceVRng clampMin clampMax expRegFVRng    forceLsb 
    {     2.5,        2.5,        2.5,         -5,          5, regFVRng2p5V,  lsb2p5V},
    {     5.0,        5.0,        5.0,         -5,          5, regFVRng5V  ,  lsb5V  },
    {    10.0,       10.0,       10.0,         -5,          5, regFVRng10V ,  lsb10V },
    {    25.0,       25.0,       25.0,         -5,          5, regFVRng25V ,  lsb25V },
    {    60.0,       60.0,       60.0,         -5,          5, regFVRng60V ,  lsb60V },
    {     2.5,       -2.5,        2.5,         -5,          5, regFVRng2p5V,  lsb2p5V},
    {     5.0,       -5.0,        5.0,         -5,          5, regFVRng5V  ,  lsb5V  },
    {    10.0,      -10.0,       10.0,         -5,          5, regFVRng10V ,  lsb10V },
    {    25.0,      -25.0,       25.0,         -5,          5, regFVRng25V ,  lsb25V },
    {    60.0,      -60.0,       60.0,         -5,          5, regFVRng60V ,  lsb60V },
    {     2.5,        2.4,        2.5,       -1.2,        1.2, regFVRng2p5V,  lsb2p5V},
    {     5.0,        4.9,        5.0,       -1.2,        1.2, regFVRng5V  ,  lsb5V  },
    {    10.0,        9.9,       10.0,       -1.2,        1.2, regFVRng10V ,  lsb10V },
    {    25.0,       24.0,       25.0,       -1.2,        1.2, regFVRng25V ,  lsb25V },
    {    60.0,       49.0,       60.0,       -1.2,        1.2, regFVRng60V ,  lsb60V },
    {     2.5,       -2.4,        2.5,       -1.2,        1.2, regFVRng2p5V,  lsb2p5V},
    {     5.0,       -4.9,        5.0,       -1.2,        1.2, regFVRng5V  ,  lsb5V  },
    {    10.0,       -9.9,       10.0,       -1.2,        1.2, regFVRng10V ,  lsb10V },
    {    25.0,      -24.0,       25.0,       -1.2,        1.2, regFVRng25V ,  lsb25V },
    {    60.0,      -49.0,       60.0,       -1.2,        1.2, regFVRng60V ,  lsb60V },
  };

  PinML const pins(allVi);
  const unsigned CH_FMODE_LD_ENABLE(1);
  unsigned idx(0);
  unsigned const numCases(fvTests.size());

  VERBOSE(VI.EnableAutomaticRails(pins)); // TODO why is this needed?

  subTestHeader("ForceV(PinML, Vforce) Scalar");
  for (auto const &forceVTest : fvTests) {
    std::ostringstream stm;
    stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", ForceV(pins, "<<forceVTest.expForceV<<")";
    subTestHeader(stm.str(), 3);

    VERBOSE(VI.ForceV(pins, forceVTest.expForceV));
    VERBOSE_CHECK_CLOSE(pins, forceVTest.expForceV,      VI.GetForceV(pins),        EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pins, forceVTest.expForceVRng,   VI.GetForceVRange(pins),   EXACT_PRECISION);
    VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType(pins));

    FPVI_CHECK_REGISTER(pins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, calculateFDac(forceVTest.expForceV, forceVTest.forceLsb)); // FDAC
    FPVI_CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_F_RANGE, CH_FMODE_F_RANGE_OFFSET, forceVTest.expRegFVRng); // fv range
    FPVI_CHECK_REGISTER(pins, CH_CSR2, CH_CSR2_PULSE_MODE, CH_CSR2_PULSE_MODE_OFFSET, CH_CSR2_PULSE_MODE_RESET); // configMode
  }

  { subTestHeader("VI.ForceV(PinML, Vforce) by sub-channels");
    const int numPins(pins.GetNumPins());
    double oriForceVal = 2.5, oriForceRng = 2.5;
    double newForceVal = 10.0, newForceRng = 10.0;

    FloatM1D forceVM1D(numPins, oriForceVal);
    FloatM1D forceVRangeM1D(numPins, oriForceRng);
    VERBOSE(VI.ForceV(pins, forceVM1D));

    for (int pdx(0); pdx < numPins; ++pdx) {
      if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
        forceVM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newForceVal;
        forceVRangeM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newForceRng;
      }
      VERBOSE(VI.ForceV(pins[pdx], newForceVal));
      VERBOSE_CHECK_CLOSE(pins, forceVM1D, VI.GetForceV(pins), EXACT_PRECISION);
      VERBOSE_CHECK_CLOSE(pins, forceVRangeM1D, VI.GetForceVRange(pins), EXACT_PRECISION);
      VERBOSE_CHECK_EQUAL(pins[pdx], VI_FORCE_V, VI.GetForceType(pins[pdx]));
    }
  }

  subTestHeader("ForceV(PinML, Vforce, Vrange) Scalar");
  idx = 0;
  for (auto const &forceVTest : fvTests) {
    std::ostringstream stm;
    stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", Force(pins, VI_FORCE_V, "<<forceVTest.expForceV<<", "<<forceVTest.forceVRng<<")";
    subTestHeader(stm.str(), 3);

    VERBOSE(VI.ForceV(pins, forceVTest.expForceV, forceVTest.forceVRng));

    VERBOSE_CHECK_CLOSE(pins, forceVTest.expForceV,      VI.GetForceV(pins),        EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pins, forceVTest.expForceVRng,   VI.GetForceVRange(pins),   EXACT_PRECISION);
    VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType(pins));

    FPVI_CHECK_REGISTER(pins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, calculateFDac(forceVTest.expForceV, forceVTest.forceLsb)); // FDAC
    FPVI_CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_F_RANGE, CH_FMODE_F_RANGE_OFFSET, forceVTest.expRegFVRng); // fv range
    FPVI_CHECK_REGISTER(pins, CH_CSR2, CH_CSR2_PULSE_MODE, CH_CSR2_PULSE_MODE_OFFSET, CH_CSR2_PULSE_MODE_RESET); // configMode
  }

  { subTestHeader("VI.ForceV(PinML, Vforce, Vrange) by sub-channels");
    const int numPins(pins.GetNumPins());
    double oriForceVal = 2.5, oriForceRng = 2.5;
    double newForceVal = 10.0, newForceRng = 10.0;

    FloatM1D forceVM1D(numPins, oriForceVal);
    FloatM1D forceVRangeM1D(numPins, oriForceRng);
    VERBOSE(VI.ForceV(pins, forceVM1D, forceVRangeM1D));

    for (int pdx(0); pdx < numPins; ++pdx) {
      if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
        forceVM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newForceVal;
        forceVRangeM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newForceRng;
      }
      VERBOSE(VI.ForceV(pins[pdx], newForceVal, newForceRng));
      VERBOSE_CHECK_CLOSE(pins, forceVM1D, VI.GetForceV(pins), EXACT_PRECISION);
      VERBOSE_CHECK_CLOSE(pins, forceVRangeM1D, VI.GetForceVRange(pins), EXACT_PRECISION);
      VERBOSE_CHECK_EQUAL(pins[pdx], VI_FORCE_V, VI.GetForceType(pins[pdx]));
    }
  }

  subTestHeader("Force(PinML, forceType, Vforce, Vrange, clamp) Scalar");
  idx = 0;
  for (auto const &forceVTest : fvTests) {
    std::ostringstream stm;
    stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", Force(pins, VI_FORCE_V, "<<forceVTest.expForceV<<", "<<forceVTest.forceVRng<<", "<<FPVI_CURRENT_MAX<<")";
    subTestHeader(stm.str(), 3);

    VERBOSE(VI.Force(pins, VI_FORCE_V, forceVTest.expForceV, forceVTest.forceVRng, FPVI_CURRENT_MAX));

    VERBOSE_CHECK_CLOSE(pins, forceVTest.expForceV,      VI.GetForceV(pins),        EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pins, forceVTest.expForceVRng,   VI.GetForceVRange(pins),   EXACT_PRECISION);
    VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType(pins));
    VERBOSE_CHECK_CLOSE(pins, FPVI_CURRENT_MAX, VI.GetClampImax(pins), EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pins, -FPVI_CURRENT_MAX, VI.GetClampImin(pins), EXACT_PRECISION);

    FPVI_CHECK_REGISTER(pins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, calculateFDac(forceVTest.expForceV, forceVTest.forceLsb)); // FDAC
    FPVI_CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_F_RANGE, CH_FMODE_F_RANGE_OFFSET, forceVTest.expRegFVRng); // fv range
    FPVI_CHECK_REGISTER(pins, CH_CSR2, CH_CSR2_PULSE_MODE, CH_CSR2_PULSE_MODE_OFFSET, CH_CSR2_PULSE_MODE_RESET); // configMode
  }

  { subTestHeader("VI.Force(PinML, forceType, Vforce, Vrange, clamp) by sub-channels");
    const int numPins(pins.GetNumPins());
    double oriForceVal = 2.5, oriForceRng = 2.5, oriClamps = FPVI_CURRENT_MAX;
    double newForceVal = 10.0, newForceRng = 10.0, newClamps = 0.5;

    FloatM1D forceVM1D(numPins, oriForceVal);
    FloatM1D forceVRangeM1D(numPins, oriForceRng);
    FloatM1D clampsM1D(numPins, oriClamps);
    VERBOSE(VI.Force(pins, VI_FORCE_V, forceVM1D, forceVRangeM1D, clampsM1D));

    for (int pdx(0); pdx < numPins; ++pdx) {
      if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
        forceVM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newForceVal;
        forceVRangeM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newForceRng;
        clampsM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newClamps;
      }
      VERBOSE(VI.Force(pins[pdx], VI_FORCE_V, newForceVal, newForceRng, newClamps));

      VERBOSE_CHECK_CLOSE(pins, forceVM1D, VI.GetForceV(pins), EXACT_PRECISION);
      VERBOSE_CHECK_CLOSE(pins, forceVRangeM1D, VI.GetForceVRange(pins), EXACT_PRECISION);
      VERBOSE_CHECK_EQUAL(pins[pdx], VI_FORCE_V, VI.GetForceType(pins[pdx]));
      VERBOSE_CHECK_CLOSE(pins, clampsM1D, VI.GetClampImax(pins), EXACT_PRECISION);
      VERBOSE_CHECK_CLOSE(pins, -clampsM1D, VI.GetClampImin(pins), EXACT_PRECISION);
    }
  }

  subTestHeader("Force(PinML, forceType, Vforce, Vrange, clampMax, clampMin) Scalar");
  idx = 0;
  for (auto const &forceVTest : fvTests) {
    std::ostringstream stm;
    stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", Force(pins, VI_FORCE_V, "<<forceVTest.expForceV<<", "<<forceVTest.forceVRng<<", "<<forceVTest.clampMax<<", "<<forceVTest.clampMin<<")";
    subTestHeader(stm.str(), 3);

    VERBOSE(VI.Force(pins, VI_FORCE_V, forceVTest.expForceV, forceVTest.forceVRng, forceVTest.clampMax, forceVTest.clampMin));

    VERBOSE_CHECK_CLOSE(pins, forceVTest.expForceV,      VI.GetForceV(pins),        EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pins, forceVTest.expForceVRng,   VI.GetForceVRange(pins),   EXACT_PRECISION);
    VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType(pins));
    VERBOSE_CHECK_CLOSE(pins, forceVTest.clampMax, VI.GetClampImax(pins), EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pins, forceVTest.clampMin, VI.GetClampImin(pins), EXACT_PRECISION);

    FPVI_CHECK_REGISTER(pins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, calculateFDac(forceVTest.expForceV, forceVTest.forceLsb)); // FDAC
    FPVI_CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_F_RANGE, CH_FMODE_F_RANGE_OFFSET, forceVTest.expRegFVRng); // fv range
    FPVI_CHECK_REGISTER(pins, CH_CSR2, CH_CSR2_PULSE_MODE, CH_CSR2_PULSE_MODE_OFFSET, CH_CSR2_PULSE_MODE_RESET); // configMode
  }

  { subTestHeader("VI.Force(PinML, forceType, Vforce, Vrange, clampMax, clampMin) by sub-channels");
    const int numPins(pins.GetNumPins());
    double oriForceVal = 2.5, oriForceRng = 2.5, oriClampsMax = FPVI_CURRENT_MAX, oriClampsMin = FPVI_CURRENT_MIN;
    double newForceVal = 10.0, newForceRng = 10.0, newClampsMax = 0.5, newClampsMin = -0.5;

    FloatM1D forceVM1D(numPins, oriForceVal);
    FloatM1D forceVRangeM1D(numPins, oriForceRng);
    FloatM1D clampsMaxM1D(numPins, oriClampsMax);
    FloatM1D clampsMinM1D(numPins, oriClampsMin);
    VERBOSE(VI.Force(pins, VI_FORCE_V, forceVM1D, forceVRangeM1D, clampsMaxM1D, clampsMinM1D));

    for (int pdx(0); pdx < numPins; ++pdx) {
      if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
        forceVM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newForceVal;
        forceVRangeM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newForceRng;
        clampsMaxM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newClampsMax;
        clampsMinM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newClampsMin;
      }
      VERBOSE(VI.Force(pins[pdx], VI_FORCE_V, newForceVal, newForceRng, newClampsMax, newClampsMin));

      VERBOSE_CHECK_CLOSE(pins, forceVM1D, VI.GetForceV(pins), EXACT_PRECISION);
      VERBOSE_CHECK_CLOSE(pins, forceVRangeM1D, VI.GetForceVRange(pins), EXACT_PRECISION);
      VERBOSE_CHECK_EQUAL(pins[pdx], VI_FORCE_V, VI.GetForceType(pins[pdx]));
      VERBOSE_CHECK_CLOSE(pins, clampsMaxM1D, VI.GetClampImax(pins), EXACT_PRECISION);
      VERBOSE_CHECK_CLOSE(pins, clampsMinM1D, VI.GetClampImin(pins), EXACT_PRECISION);
    }
  }

  subTestHeader("ForceV(PinML, Vforce, Vrange) Scalar with Continuous Mode");
  idx = 0;
  for (auto const &forceVTest : fvTests) {
    std::ostringstream stm;
    stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", ForceV(pins, "<<forceVTest.expForceV<<", "<<forceVTest.forceVRng<<")";
    subTestHeader(stm.str(), 3);

    VERBOSE(VI.SetConfig(pins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_CONTINUOUS_MODE_MAX, VI_CONFIG_CONTINUOUS));
    VERBOSE(VI.ForceV(pins, forceVTest.expForceV, forceVTest.forceVRng));

    VERBOSE_CHECK_CLOSE(pins, forceVTest.expForceV,      VI.GetForceV(pins),        EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pins, forceVTest.expForceVRng,   VI.GetForceVRange(pins),   EXACT_PRECISION);
    VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

    FPVI_CHECK_REGISTER(pins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, calculateFDac(forceVTest.expForceV, forceVTest.forceLsb)); // FDAC
    FPVI_CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_F_RANGE, CH_FMODE_F_RANGE_OFFSET, forceVTest.expRegFVRng); // fv range
    unsigned CH_CSR2_PULSE_MODE_CONTINUOUS(0);
    FPVI_CHECK_REGISTER(pins, CH_CSR2, CH_CSR2_PULSE_MODE, CH_CSR2_PULSE_MODE_OFFSET, CH_CSR2_PULSE_MODE_CONTINUOUS); // configMode

    // restore
    VERBOSE(VI.SetConfig(pins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX, VI_CONFIG_PULSED));
  }

  { subTestHeader("ForceV with Rails Mode");
    idx = 0;
    for (auto const &forceVTest : fvTests) {
      std::ostringstream stm;
      stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", ForceV(pins, "<<forceVTest.expForceV<<", "<<forceVTest.forceVRng<<")";
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetRailsV(pins, 0, 0, VI_RAILS_BALANCED));
      VERBOSE(VI.Wait(pins));
      VERBOSE(VI.EnableAutomaticRails(pins));
      VERBOSE_CHECK_EQUAL(pins, true, VI.GetAutoRailsState(pins));
      VERBOSE_CHECK_CLOSE(pins, FPVI_RAILSV_BAL_MAX, VI.GetRailVmax(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, FPVI_RAILSV_BAL_MIN, VI.GetRailVmin(pins), 0.0);

      // forceV would change rails value/mode when the rail mode is in auto mode 
      VERBOSE(VI.ForceV(pins, forceVTest.expForceV, forceVTest.forceVRng));

      // check rails
      if (isAllPinsFPVI(pins)){
        double expRailMax = (forceVTest.expForceV > 0) ? forceVTest.expForceV : 0;
        double expRailMin = (forceVTest.expForceV < 0) ? forceVTest.expForceV : 0;
        VERBOSE_CHECK_CLOSE(pins, expRailMax, VI.GetRailVmax(pins), 0.0);
        VERBOSE_CHECK_CLOSE(pins, expRailMin, VI.GetRailVmin(pins), 0.0);
      }
      else {
        VERBOSE_CHECK_CLOSE(pins, FPVI_RAILSV_BAL_MAX, VI.GetRailVmax(pins), 0.0);
        VERBOSE_CHECK_CLOSE(pins, FPVI_RAILSV_BAL_MIN, VI.GetRailVmin(pins), 0.0);
        VERBOSE_CHECK_EQUAL(pins, VI_RAILS_BALANCED, VI.GetRailsMode(pins));
        VERBOSE_CHECK_EQUAL(pins, true, VI.GetAutoRailsState(pins));
      }

      VERBOSE(VI.SetRailsV(pins, 0, 0, VI_RAILS_POSITIVE));
      VERBOSE(VI.Wait(pins));
      VERBOSE_CHECK_EQUAL(pins, false, VI.GetAutoRailsState(pins));

      // forceV would not change rails value/mode when the rail is in manual mode
      VERBOSE(VI.ForceV(pins, FPVI_FV_DEF));

      // check rails
      if (isAllPinsFPVI(pins)){
        VERBOSE_CHECK_CLOSE(pins, FPVI_RAILSV_POS_MAX, VI.GetRailVmax(pins), 0.0);
        VERBOSE_CHECK_CLOSE(pins, FPVI_RAILSV_POS_MIN, VI.GetRailVmin(pins), 0.0);
        VERBOSE_CHECK_EQUAL(pins, VI_RAILS_POSITIVE, VI.GetRailsMode(pins));
      }
      else {
        VERBOSE_CHECK_CLOSE(pins, FPVI_RAILSV_POS_MAX, VI.GetRailVmax(pins), 0.0);
        VERBOSE_CHECK_CLOSE(pins, FPVI_RAILSV_POS_MIN, VI.GetRailVmin(pins), 0.0);
        VERBOSE_CHECK_EQUAL(pins, VI_RAILS_POSITIVE, VI.GetRailsMode(pins));
      }
    }
    VERBOSE(VI.SetRailsV(pins, 0, 0, VI_RAILS_BALANCED));
    VERBOSE(VI.Wait(pins));
    VERBOSE(VI.EnableAutomaticRails(pins));
  }

  subTestHeader("ForceV with ganging configuration");
  {
    // TODO where are the tests are limits within lsb?
    // TODO where are the register tests?
    // gang only
    PinML const masterPin("pin1ah");
    double forceV(FPVI_VOLTAGE_MAX);
    const double lsb(lsb60V);
    for (int gangMultiplier(1); gangMultiplier <= 4; gangMultiplier++) {
      forceV -= 5;
      std::ostringstream stm;
      stm<<"Subtest gang"<<gangMultiplier<<" of "<<4<<", ForceV(masterPin, "<<forceV<<")";
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetConfig(masterPin, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * gangMultiplier));
      VERBOSE(VI.ForceV(masterPin, forceV));
      VERBOSE_CHECK_CLOSE(masterPin, forceV, VI.GetForceV(masterPin), EXACT_PRECISION);

      PinML affectedPins;
      if (gangMultiplier > 1) {
        if (gangMultiplier == 2) affectedPins = PinML("pin2ah");
        if (gangMultiplier == 3) affectedPins = PinML("pin2ah+pin3ah");
        if (gangMultiplier == 4) affectedPins = PinML("pin2ah+pin3ah+pin4ah");

      }
      affectedPins += masterPin;
      FPVI_CHECK_REGISTER(affectedPins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, calculateFDac(forceV, lsb)); // FDAC

      // restore
      VERBOSE(VI.SetConfigIndependent(masterPin));
    }
  }

  subTestHeader("ForceV with stacking configuration", 3);
  {
    // TODO where are the tests are limits within lsb?
    // TODO where are the register tests?
    //stack only
    PinML const masterPin("pin1ah");
    const double forceV(FPVI_VOLTAGE_MAX);
    const double lsb(lsb60V);
    for (int stackMultiplier(1); stackMultiplier <= 4; stackMultiplier++) {
      std::ostringstream stm;
      stm<<"Subtest stack"<<stackMultiplier<<" of "<<4<<", ForceV(masterPin, "<< (forceV * stackMultiplier)<<")";
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetConfig(masterPin, FPVI_VOLTAGE_MAX * stackMultiplier, FPVI_CURRENT_MAX));
      VERBOSE(VI.ForceV(masterPin, forceV * stackMultiplier));
      VERBOSE_CHECK_CLOSE(masterPin, forceV * stackMultiplier, VI.GetForceV(masterPin), EXACT_PRECISION);

      PinML affectedPins;
      if (stackMultiplier > 1) {
        if (stackMultiplier == 2) affectedPins = PinML("pin2ah");
        if (stackMultiplier == 3) affectedPins = PinML("pin2ah+pin3ah");
        if (stackMultiplier == 4) affectedPins = PinML("pin2ah+pin3ah+pin4ah");

      }
      affectedPins += masterPin;
      FPVI_CHECK_REGISTER(affectedPins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, calculateFDac(forceV, lsb)); // FDAC

      // restore
      VERBOSE(VI.SetConfigIndependent(masterPin));
    }
  }

  subTestHeader("ForceV with gang2stack2 configuration", 3);
  {
    // TODO where are the tests are limits wihtin lsb?
    // TODO where are the register tests?
    // stack & gang
    PinML const masterPin("pin1ah");
    VERBOSE(VI.SetConfig(masterPin, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX * 2));
    VERBOSE(VI.ForceV(masterPin, FPVI_VOLTAGE_MAX * 2));
    VERBOSE_CHECK_CLOSE(masterPin, FPVI_VOLTAGE_MAX * 2, VI.GetForceV(masterPin), EXACT_PRECISION);

    PinML affectedPins("pin1ah + pin2ah");
    FPVI_CHECK_REGISTER(affectedPins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, calculateFDac(FPVI_VOLTAGE_MAX, lsb60V)); // FDAC

    // restore
    VERBOSE(VI.SetConfigIndependent(masterPin));
  }

  subTestHeader("Force(PinML, VI_FORCE_V, Vforce, Vrange, clamps) with Continuous Mode");
  {
    VERBOSE(VI.SetConfig(pins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_CONTINUOUS_MODE_MAX, VI_CONFIG_CONTINUOUS));
    VERBOSE(VI.Force(pins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FV_DEF, FPVI_CURRENT_CONTINUOUS_MODE_MAX));

    VERBOSE_CHECK_CLOSE(pins, FPVI_FV_DEF, VI.GetForceV(pins), EXACT_PRECISION);
    VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

    unsigned CH_CSR2_PULSE_MODE_CONTINUOUS(0);
    FPVI_CHECK_REGISTER(pins, CH_CSR2, CH_CSR2_PULSE_MODE, CH_CSR2_PULSE_MODE_OFFSET, CH_CSR2_PULSE_MODE_CONTINUOUS); // configMode

    // restore
    VERBOSE(VI.SetConfig(pins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX, VI_CONFIG_PULSED));
  }

  subTestHeader("ForceV with force Control");
  {
    VERBOSE(VI.Disconnect(viah));
    VERBOSE(VI.Gate(viah, VI_GATE_OFF_LOZ));

    // force control = VI_FORCE_APPLY
    VERBOSE(VI.Force(viah, VI_FORCE_V, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX, FPVI_CURRENT_MAX, -FPVI_CURRENT_MAX, VI_FORCE_APPLY));
    VERBOSE_CHECK_EQUAL(viah, VI_GATE_ON, VI.GetGateState(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_TO_DUT, VI.GetConnectPath(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_MODE_REMOTE, VI.GetConnectMode(viah));
    VERBOSE_CHECK_CLOSE(viah, FPVI_VOLTAGE_MAX, VI.GetForceV(viah), EXACT_PRECISION);

    // force control = VI_FORCE_REMOVE
    VERBOSE(VI.Force(viah, VI_FORCE_V, FPVI_FV_DEF, FPVI_FV_DEF, FPVI_CURRENT_MAX, FPVI_CURRENT_MAX, -FPVI_CURRENT_MAX, VI_FORCE_REMOVE));
    VERBOSE_CHECK_EQUAL(viah, VI_GATE_OFF_LOZ, VI.GetGateState(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_DISCONNECTED, VI.GetConnectPath(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_MODE_LOCAL, VI.GetConnectMode(viah));
    VERBOSE_CHECK_CLOSE(viah, FPVI_FV_DEF, VI.GetForceV(viah), EXACT_PRECISION);

    // force control = VI_FORCE_CONNECT
    VERBOSE(VI.Force(viah, VI_FORCE_V, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX, FPVI_CURRENT_MAX, -FPVI_CURRENT_MAX, VI_FORCE_CONNECT));
    VERBOSE_CHECK_EQUAL(viah, VI_GATE_OFF_LOZ, VI.GetGateState(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_TO_DUT, VI.GetConnectPath(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_MODE_REMOTE, VI.GetConnectMode(viah));
    VERBOSE_CHECK_CLOSE(viah, FPVI_VOLTAGE_MAX, VI.GetForceV(viah), EXACT_PRECISION);

    // force control = VI_FORCE_ENABLE
    VERBOSE(VI.Force(viah, VI_FORCE_V, FPVI_FV_DEF, FPVI_FV_DEF, FPVI_CURRENT_MAX, FPVI_CURRENT_MAX, -FPVI_CURRENT_MAX, VI_FORCE_ENABLE));
    VERBOSE_CHECK_EQUAL(viah, VI_GATE_ON, VI.GetGateState(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_TO_DUT, VI.GetConnectPath(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_MODE_REMOTE, VI.GetConnectMode(viah));
    VERBOSE_CHECK_CLOSE(viah, FPVI_FV_DEF, VI.GetForceV(viah), EXACT_PRECISION);

    // force control = VI_FORCE_DISABLE
    VERBOSE(VI.Force(viah, VI_FORCE_V, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX, FPVI_CURRENT_MAX, -FPVI_CURRENT_MAX, VI_FORCE_DISABLE));
    VERBOSE_CHECK_EQUAL(viah, VI_GATE_OFF_LOZ, VI.GetGateState(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_TO_DUT, VI.GetConnectPath(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_MODE_REMOTE, VI.GetConnectMode(viah));
    VERBOSE_CHECK_CLOSE(viah, FPVI_VOLTAGE_MAX, VI.GetForceV(viah), EXACT_PRECISION);

    // force control = UTL_VOID
    VERBOSE(VI.Force(viah, VI_FORCE_V, FPVI_FV_DEF, FPVI_FV_DEF, FPVI_CURRENT_MAX, FPVI_CURRENT_MAX, -FPVI_CURRENT_MAX, UTL_VOID));
    VERBOSE_CHECK_EQUAL(viah, VI_GATE_OFF_LOZ, VI.GetGateState(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_TO_DUT, VI.GetConnectPath(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_MODE_REMOTE, VI.GetConnectMode(viah));
    VERBOSE_CHECK_CLOSE(viah, FPVI_FV_DEF, VI.GetForceV(viah), EXACT_PRECISION);
  }

  // Restore to default
  VERBOSE(VI.SetRailsV(pins, 0, 0, VI_RAILS_BALANCED));
  VERBOSE(VI.Wait(pins));
  VERBOSE(VI.EnableAutomaticRails(pins));
  VERBOSE(VI.Disconnect(viah));
  VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
  VERBOSE(VI.SetConfig(pins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX, VI_CONFIG_PULSED));
  VERBOSE(VI.Force(pins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
  VERBOSE(VI.Force(pins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));

  VERBOSE_CHECK_EQUAL(pins, VI_CONFIG_PULSED, VI.GetConfigMode(pins));
}

TEST(TestForceVSEQ)
{
  PrintTestName(IsTestForceVSEQ);
  VERBOSE(VI.ForceV(allVi, FPVI_VOLTAGE_MAX));
  const int numPins = allVi.GetNumPins();

  VERBOSE(SEQ.BeginRecording("ForceV"));

  VERBOSE_CHECK_CLOSE(allVi, FPVI_VOLTAGE_MAX, VI.GetForceV(allVi),      EXACT_PRECISION);
  VERBOSE_CHECK_CLOSE(allVi, FPVI_VOLTAGE_MAX, VI.GetForceVRange(allVi), EXACT_PRECISION);
  VERBOSE_CHECK_EQUAL(allVi, VI_FORCE_V, VI.GetForceType(allVi));
                              
  VERBOSE(SEQ.EndRecording());

  VERBOSE(SEQ.Start("ForceV"));
  bool isTimout(false);
  VERBOSE(isTimout = SEQ.Wait()); // stops further program execution until after the sequence finishes execution or a timeout
  if (isTimout)
    VERBOSE(SEQ.Stop()); // aborts the currently executing sequence
}

TEST(TestForceI)
{
  PrintTestName(IsTestForceI);
  constexpr double lsb5UA = 0.00000563040 * 2.0 / 0xFFFF;
  constexpr double lsb50UA = 0.0000563092 * 2.0 / 0xFFFF;
  constexpr double lsb500UA = 0.000563645 * 2.0 / 0xFFFF;
  constexpr double lsb5MA = 0.00569236 * 2.0 / 0xFFFF; 
  constexpr double lsb50MA = 0.0568779 * 2.0 / 0xFFFF; 
  constexpr double lsb500MA = 0.569287 * 2.0 / 0xFFFF; 
  constexpr double lsb5A = 5.69287 * 2.0 / 0xFFFF;

  struct ForceITest
  {
    const double forceIRng;  // if autoVRngFlag == true, ignore this value
    const double expForceI;
    const double expForceIRng;
    const double clampMin;
    const double clampMax;
    const uint32_t expRegFIRng;
    const double forceLsb;

    ForceITest(double forceIRng, double expForceI, double expForceIRng, double clampMin, double clampMax, const uint32_t expRegFIRng, const double forceLsb) :
      forceIRng(forceIRng), expForceI(expForceI), expForceIRng(expForceIRng), clampMin(clampMin), clampMax(clampMax), expRegFIRng(expRegFIRng), forceLsb(forceLsb) {}
  };

  std::vector<ForceITest> fiTests {
      //  ForceIRng  expForceI  expForceIRng clampMin clampMax   expRegFIRng    lsb
    {    5e-6,        5e-6,        5e-6,        -25,      25,   regFIRng5UA  ,  lsb5UA  },
    {    5e-5,        5e-5,        5e-5,        -25,      25,   regFIRng50UA ,  lsb50UA },
    {    5e-4,        5e-4,        5e-4,        -25,      25,   regFIRng500UA,  lsb500UA},
    {    5e-3,        5e-3,        5e-3,        -25,      25,   regFIRng5MA  ,  lsb5MA  },
    {    5e-2,        5e-2,        5e-2,        -25,      25,   regFIRng50MA ,  lsb50MA },
    {    5e-1,        5e-1,        5e-1,        -25,      25,   regFIRng500MA,  lsb500MA},
    {     5.0,         5.0,         5.0,        -25,      25,   regFIRng5A   ,  lsb5A   },

    {    5e-6,       -5e-6,        5e-6,        -25,      25,   regFIRng5UA  ,  lsb5UA  },
    {    5e-5,       -5e-5,        5e-5,        -25,      25,   regFIRng50UA ,  lsb50UA },
    {    5e-4,       -5e-4,        5e-4,        -25,      25,   regFIRng500UA,  lsb500UA},
    {    5e-3,       -5e-3,        5e-3,        -25,      25,   regFIRng5MA  ,  lsb5MA  },
    {    5e-2,       -5e-2,        5e-2,        -25,      25,   regFIRng50MA ,  lsb50MA },
    {    5e-1,        5e-1,        5e-1,        -25,      25,   regFIRng500MA,  lsb500MA},
    {     5.0,         5.0,         5.0,        -25,      25,   regFIRng5A   ,  lsb5A   },

    {    5e-6,      4.9e-6,        5e-6,          0,      25,   regFIRng5UA  ,  lsb5UA  },
    {    5e-5,      4.9e-5,        5e-5,          0,      25,   regFIRng50UA ,  lsb50UA },
    {    5e-4,      4.9e-4,        5e-4,          0,      25,   regFIRng500UA,  lsb500UA},
    {    5e-3,      4.9e-3,        5e-3,          0,      25,   regFIRng5MA  ,  lsb5MA  },
    {    5e-2,      4.9e-2,        5e-2,          0,      25,   regFIRng50MA ,  lsb50MA },
    {    5e-1,      4.9e-1,        5e-1,          0,      25,   regFIRng500MA,  lsb500MA},
    {     5.0,         4.9,         5.0,          0,      25,   regFIRng5A   ,  lsb5A   },

    {    5e-6,     -4.9e-6,        5e-6,        -25,       0,   regFIRng5UA  ,  lsb5UA  },
    {    5e-5,     -4.9e-5,        5e-5,        -25,       0,   regFIRng50UA ,  lsb50UA },
    {    5e-4,     -4.9e-4,        5e-4,        -25,       0,   regFIRng500UA,  lsb500UA},
    {    5e-3,     -4.9e-3,        5e-3,        -25,       0,   regFIRng5MA  ,  lsb5MA  },
    {    5e-2,     -4.9e-2,        5e-2,        -25,       0,   regFIRng50MA ,  lsb50MA },
    {    5e-1,     -4.9e-1,        5e-1,        -25,       0,   regFIRng500MA,  lsb500MA},
    {     5.0,        -4.9,         5.0,        -25,       0,   regFIRng5A   ,  lsb5A   },
  };

  PinML const pins(allVi);
  const unsigned CH_FMODE_LD_ENABLE(1);
  unsigned idx(0);
  unsigned const numCases(fiTests.size());

  subTestHeader("ForceI(PinML, Iforce) Scalar");
  for (auto const &forceITest : fiTests) {
    std::ostringstream stm;
    stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", ForceI(pins, "<<forceITest.expForceI<<")";
    subTestHeader(stm.str(), 3);

    VERBOSE(VI.ForceI(pins, forceITest.expForceI));

    VERBOSE_CHECK_CLOSE(pins, forceITest.expForceI,      VI.GetForceI(pins),        EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pins, forceITest.expForceIRng,   VI.GetForceIRange(pins),   EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pins, forceITest.expForceIRng,   VI.GetMeasureIRange(pins), EXACT_PRECISION);
    VERBOSE_CHECK_EQUAL(pins, VI_FORCE_I, VI.GetForceType(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_CONFIG_PULSED, VI.GetConfigMode(pins));

    FPVI_CHECK_REGISTER(pins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, calculateFDac(forceITest.expForceI, forceITest.forceLsb)); // FDAC
    FPVI_CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, forceITest.expRegFIRng); // FMODE IRANGE
    FPVI_CHECK_REGISTER(pins, CH_CSR2, CH_CSR2_PULSE_MODE, CH_CSR2_PULSE_MODE_OFFSET, CH_CSR2_PULSE_MODE_RESET); // CH_CSR2_PULSE_MODE = PULSE
  }

  { subTestHeader("VI.ForceI(PinML, Iforce) by sub-channels");
    const int numPins(pins.GetNumPins());
    double oriForceVal = 5e-2, oriForceRng = 5e-2;
    double newForceVal = 0.5, newForceRng = 0.5;

    FloatM1D forceIM1D(numPins, oriForceVal);
    FloatM1D forceIRangeM1D(numPins, oriForceRng);
    VERBOSE(VI.ForceI(pins, forceIM1D));

    for (int pdx(0); pdx < numPins; ++pdx) {
      if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
        forceIM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newForceVal;
        forceIRangeM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newForceRng;
      }
      VERBOSE(VI.ForceI(pins[pdx], newForceVal));
      VERBOSE_CHECK_CLOSE(pins, forceIM1D, VI.GetForceI(pins), EXACT_PRECISION);
      VERBOSE_CHECK_CLOSE(pins, forceIRangeM1D, VI.GetForceIRange(pins), EXACT_PRECISION);
      VERBOSE_CHECK_CLOSE(pins, forceIRangeM1D, VI.GetMeasureIRange(pins), EXACT_PRECISION);
      VERBOSE_CHECK_EQUAL(pins[pdx], VI_FORCE_I, VI.GetForceType(pins[pdx]));
      VERBOSE_CHECK_EQUAL(pins[pdx], VI_CONFIG_PULSED, VI.GetConfigMode(pins[pdx]));
    }
  }

  subTestHeader("ForceI(PinML, Iforce, Irange) Scalar");
  idx = 0;
  for (auto const &forceITest : fiTests) {
    std::ostringstream stm;
    stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", ForceI(pins, "<<forceITest.expForceI<<", "<<forceITest.forceIRng<<")";
    subTestHeader(stm.str(), 3);

    VERBOSE(VI.ForceI(pins, forceITest.expForceI, forceITest.forceIRng));

    VERBOSE_CHECK_CLOSE(pins, forceITest.expForceI,      VI.GetForceI(pins),        EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pins, forceITest.expForceIRng,   VI.GetForceIRange(pins),   EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pins, forceITest.expForceIRng,   VI.GetMeasureIRange(pins), EXACT_PRECISION);
    VERBOSE_CHECK_EQUAL(pins, VI_FORCE_I, VI.GetForceType(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_CONFIG_PULSED, VI.GetConfigMode(pins));

    FPVI_CHECK_REGISTER(pins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, calculateFDac(forceITest.expForceI, forceITest.forceLsb)); // FDAC
    FPVI_CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, forceITest.expRegFIRng); // FMODE IRANGE
    FPVI_CHECK_REGISTER(pins, CH_CSR2, CH_CSR2_PULSE_MODE, CH_CSR2_PULSE_MODE_OFFSET, CH_CSR2_PULSE_MODE_RESET); // CH_CSR2_PULSE_MODE = PULSE
  }

  { subTestHeader("VI.ForceI(PinML, Iforce, Irange) by sub-channels");
    const int numPins(pins.GetNumPins());
    double oriForceVal = 5e-2, oriForceRng = 5.0;
    double newForceVal = 0.5, newForceRng = 0.5;

    FloatM1D forceIM1D(numPins, oriForceVal);
    FloatM1D forceIRangeM1D(numPins, oriForceRng);
    VERBOSE(VI.ForceI(pins, forceIM1D, forceIRangeM1D));

    for (int pdx(0); pdx < numPins; ++pdx) {
      if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
        forceIM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newForceVal;
        forceIRangeM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newForceRng;
      }
      VERBOSE(VI.ForceI(pins[pdx], newForceVal, newForceRng));
      VERBOSE_CHECK_CLOSE(pins, forceIM1D, VI.GetForceI(pins), EXACT_PRECISION);
      VERBOSE_CHECK_CLOSE(pins, forceIRangeM1D, VI.GetForceIRange(pins), EXACT_PRECISION);
      VERBOSE_CHECK_CLOSE(pins, forceIRangeM1D, VI.GetMeasureIRange(pins), EXACT_PRECISION);
      VERBOSE_CHECK_EQUAL(pins[pdx], VI_FORCE_I, VI.GetForceType(pins[pdx]));
      VERBOSE_CHECK_EQUAL(pins[pdx], VI_CONFIG_PULSED, VI.GetConfigMode(pins[pdx]));
    }
  }

  subTestHeader("Force(PinML, forceType, Iforce, Irange, clamp) Scalar");
  idx = 0;
  for (auto const &forceITest : fiTests) {
    std::ostringstream stm;
    stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", Force(pins, VI_FORCE_I, "<<forceITest.expForceI<<", "<<forceITest.forceIRng<<", "<<FPVI_CV_MAX_DEF<<")";
    subTestHeader(stm.str(), 3);

    VERBOSE(VI.Force(pins, VI_FORCE_I, forceITest.expForceI, forceITest.forceIRng, FPVI_CV_MAX_DEF));

    VERBOSE_CHECK_CLOSE(pins, forceITest.expForceI,      VI.GetForceI(pins),        EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pins, forceITest.expForceIRng,   VI.GetForceIRange(pins),   EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pins, forceITest.expForceIRng,   VI.GetMeasureIRange(pins), EXACT_PRECISION);
    VERBOSE_CHECK_EQUAL(pins, VI_FORCE_I, VI.GetForceType(pins));
    VERBOSE_CHECK_CLOSE(pins, FPVI_CV_MAX_DEF, VI.GetClampVmax(pins), EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pins, -FPVI_CV_MAX_DEF, VI.GetClampVmin(pins), EXACT_PRECISION);
    VERBOSE_CHECK_EQUAL(pins, VI_CONFIG_PULSED, VI.GetConfigMode(pins));

    FPVI_CHECK_REGISTER(pins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, calculateFDac(forceITest.expForceI, forceITest.forceLsb)); // FDAC
    FPVI_CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, forceITest.expRegFIRng); // FMODE IRANGE
    FPVI_CHECK_REGISTER(pins, CH_CSR2, CH_CSR2_PULSE_MODE, CH_CSR2_PULSE_MODE_OFFSET, CH_CSR2_PULSE_MODE_RESET); // CH_CSR2_PULSE_MODE = PULSE
  }

  { subTestHeader("VI.Force(PinML, forceType, Iforce, Irange, clamp) by sub-channels");
    const int numPins(pins.GetNumPins());
    double oriForceVal = 5e-2, oriForceRng = 5e-1, oriClamps = FPVI_CV_MAX_DEF;
    double newForceVal = 0.5, newForceRng = 5.0, newClamps = FPVI_CV_MAX_DEF/2;

    FloatM1D forceIM1D(numPins, oriForceVal);
    FloatM1D forceIRangeM1D(numPins, oriForceRng);
    FloatM1D clampsM1D(numPins, oriClamps);
    VERBOSE(VI.Force(pins, VI_FORCE_I, forceIM1D, forceIRangeM1D, clampsM1D));

    for (int pdx(0); pdx < numPins; ++pdx) {
      if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
        forceIM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newForceVal;
        forceIRangeM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newForceRng;
        clampsM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newClamps;
      }
      VERBOSE(VI.Force(pins[pdx], VI_FORCE_I, newForceVal, newForceRng, newClamps));

      VERBOSE_CHECK_CLOSE(pins, forceIM1D, VI.GetForceI(pins), EXACT_PRECISION);
      VERBOSE_CHECK_CLOSE(pins, forceIRangeM1D, VI.GetForceIRange(pins), EXACT_PRECISION);
      VERBOSE_CHECK_CLOSE(pins, forceIRangeM1D, VI.GetMeasureIRange(pins), EXACT_PRECISION);
      VERBOSE_CHECK_EQUAL(pins[pdx], VI_FORCE_I, VI.GetForceType(pins[pdx]));
      VERBOSE_CHECK_CLOSE(pins, clampsM1D, VI.GetClampVmax(pins), EXACT_PRECISION);
      VERBOSE_CHECK_CLOSE(pins, -clampsM1D, VI.GetClampVmin(pins), EXACT_PRECISION);
      VERBOSE_CHECK_EQUAL(pins[pdx], VI_CONFIG_PULSED, VI.GetConfigMode(pins[pdx]));
    }
  }

  subTestHeader("Force(PinML, forceType, Iforce, Irange, clampMax, clampMin) Scalar");
  idx = 0;
  for (auto const &forceITest : fiTests) {
    std::ostringstream stm;
    stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", Force(pins, VI_FORCE_I, "<<forceITest.expForceI<<", "<<forceITest.forceIRng<<", "<<forceITest.clampMax<<", "<<forceITest.clampMin<<")";
    subTestHeader(stm.str(), 3);

    VERBOSE(VI.Force(pins, VI_FORCE_I, forceITest.expForceI, forceITest.forceIRng, forceITest.clampMax, forceITest.clampMin));

    VERBOSE_CHECK_CLOSE(pins, forceITest.expForceI,      VI.GetForceI(pins),        EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pins, forceITest.expForceIRng,   VI.GetForceIRange(pins),   EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pins, forceITest.expForceIRng,   VI.GetMeasureIRange(pins), EXACT_PRECISION);
    VERBOSE_CHECK_EQUAL(pins, VI_FORCE_I, VI.GetForceType(pins));
    VERBOSE_CHECK_CLOSE(pins, forceITest.clampMax, VI.GetClampVmax(pins), EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pins, forceITest.clampMin, VI.GetClampVmin(pins), EXACT_PRECISION);
    VERBOSE_CHECK_EQUAL(pins, VI_CONFIG_PULSED, VI.GetConfigMode(pins));

    FPVI_CHECK_REGISTER(pins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, calculateFDac(forceITest.expForceI, forceITest.forceLsb)); // FDAC
    FPVI_CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, forceITest.expRegFIRng); // FMODE IRANGE
    FPVI_CHECK_REGISTER(pins, CH_CSR2, CH_CSR2_PULSE_MODE, CH_CSR2_PULSE_MODE_OFFSET, CH_CSR2_PULSE_MODE_RESET); // CH_CSR2_PULSE_MODE = PULSE
  }

  { subTestHeader("VI.Force(PinML, forceType, Iforce, Irange, clampMax, clampMin) by sub-channels");
    const int numPins(pins.GetNumPins());
    double oriForceVal = 5e-3, oriForceRng = 5e-1, oriClampsMax = FPVI_CV_MAX_DEF, oriClampsMin = FPVI_CV_MIN_DEF;
    double newForceVal = 0.5, newForceRng = 5.0, newClampsMax = FPVI_CV_MAX_DEF/2, newClampsMin = FPVI_CV_MIN_DEF/2;

    FloatM1D forceIM1D(numPins, oriForceVal);
    FloatM1D forceIRangeM1D(numPins, oriForceRng);
    FloatM1D clampsMaxM1D(numPins, oriClampsMax);
    FloatM1D clampsMinM1D(numPins, oriClampsMin);
    VERBOSE(VI.Force(pins, VI_FORCE_I, forceIM1D, forceIRangeM1D, clampsMaxM1D, clampsMinM1D));

    for (int pdx(0); pdx < numPins; ++pdx) {
      if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
        forceIM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newForceVal;
        forceIRangeM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newForceRng;
        clampsMaxM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newClampsMax;
        clampsMinM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = newClampsMin;
      }
      VERBOSE(VI.Force(pins[pdx], VI_FORCE_I, newForceVal, newForceRng, newClampsMax, newClampsMin));

      VERBOSE_CHECK_CLOSE(pins, forceIM1D, VI.GetForceI(pins), EXACT_PRECISION);
      VERBOSE_CHECK_CLOSE(pins, forceIRangeM1D, VI.GetForceIRange(pins), EXACT_PRECISION);
      VERBOSE_CHECK_CLOSE(pins, forceIRangeM1D, VI.GetMeasureIRange(pins), EXACT_PRECISION);
      VERBOSE_CHECK_EQUAL(pins[pdx], VI_FORCE_I, VI.GetForceType(pins[pdx]));
      VERBOSE_CHECK_CLOSE(pins, clampsMaxM1D, VI.GetClampVmax(pins), EXACT_PRECISION);
      VERBOSE_CHECK_CLOSE(pins, clampsMinM1D, VI.GetClampVmin(pins), EXACT_PRECISION);
      VERBOSE_CHECK_EQUAL(pins[pdx], VI_CONFIG_PULSED, VI.GetConfigMode(pins[pdx]));
    }
  }

  { subTestHeader("ForceI with force Control");
    VERBOSE(VI.Disconnect(viah));
    VERBOSE(VI.Gate(viah, VI_GATE_OFF_LOZ));

    // force control = VI_FORCE_APPLY
    VERBOSE(VI.Force(viah, VI_FORCE_I, FPVI_CURRENT_MAX, FPVI_CURRENT_MAX, FPVI_VOLTAGE_MAX, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF, VI_FORCE_APPLY));
    VERBOSE_CHECK_EQUAL(viah, VI_GATE_ON, VI.GetGateState(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_TO_DUT, VI.GetConnectPath(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_MODE_REMOTE, VI.GetConnectMode(viah));
    VERBOSE_CHECK_CLOSE(viah, FPVI_CURRENT_MAX, VI.GetForceI(viah), EXACT_PRECISION);

    // force control = VI_FORCE_REMOVE
    VERBOSE(VI.Force(viah, VI_FORCE_I, FPVI_FI_DEF, FPVI_FI_DEF, FPVI_VOLTAGE_MAX, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF, VI_FORCE_REMOVE));
    VERBOSE_CHECK_EQUAL(viah, VI_GATE_OFF_LOZ, VI.GetGateState(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_DISCONNECTED, VI.GetConnectPath(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_MODE_LOCAL, VI.GetConnectMode(viah));
    VERBOSE_CHECK_CLOSE(viah, FPVI_FI_DEF, VI.GetForceI(viah), EXACT_PRECISION);

    // force control = VI_FORCE_CONNECT
    VERBOSE(VI.Force(viah, VI_FORCE_I, FPVI_CURRENT_MAX, FPVI_CURRENT_MAX, FPVI_VOLTAGE_MAX, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF, VI_FORCE_CONNECT));
    VERBOSE_CHECK_EQUAL(viah, VI_GATE_OFF_LOZ, VI.GetGateState(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_TO_DUT, VI.GetConnectPath(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_MODE_REMOTE, VI.GetConnectMode(viah));
    VERBOSE_CHECK_CLOSE(viah, FPVI_CURRENT_MAX, VI.GetForceI(viah), EXACT_PRECISION);

    // force control = VI_FORCE_ENABLE
    VERBOSE(VI.Force(viah, VI_FORCE_I, FPVI_FI_DEF, FPVI_FI_DEF, FPVI_VOLTAGE_MAX, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF, VI_FORCE_ENABLE));
    VERBOSE_CHECK_EQUAL(viah, VI_GATE_ON, VI.GetGateState(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_TO_DUT, VI.GetConnectPath(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_MODE_REMOTE, VI.GetConnectMode(viah));
    VERBOSE_CHECK_CLOSE(viah, FPVI_FI_DEF, VI.GetForceI(viah), EXACT_PRECISION);

    // force control = VI_FORCE_DISABLE
    VERBOSE(VI.Force(viah, VI_FORCE_I, FPVI_CURRENT_MAX, FPVI_CURRENT_MAX, FPVI_VOLTAGE_MAX, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF, VI_FORCE_DISABLE));
    VERBOSE_CHECK_EQUAL(viah, VI_GATE_OFF_LOZ, VI.GetGateState(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_TO_DUT, VI.GetConnectPath(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_MODE_REMOTE, VI.GetConnectMode(viah));
    VERBOSE_CHECK_CLOSE(viah, FPVI_CURRENT_MAX, VI.GetForceI(viah), EXACT_PRECISION);

    // force control = UTL_VOID
    VERBOSE(VI.Force(viah, VI_FORCE_I, FPVI_FI_DEF, FPVI_FI_DEF, FPVI_VOLTAGE_MAX, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF, UTL_VOID));
    VERBOSE_CHECK_EQUAL(viah, VI_GATE_OFF_LOZ, VI.GetGateState(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_TO_DUT, VI.GetConnectPath(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_MODE_REMOTE, VI.GetConnectMode(viah));
    VERBOSE_CHECK_CLOSE(viah, FPVI_FI_DEF, VI.GetForceI(viah), EXACT_PRECISION);
  }

  PinML const masterPin("pin1ah");
  { subTestHeader("ForceI with stacking configuration");
    // stack only
    for (int stackMultiplier(1); stackMultiplier <= 4; stackMultiplier++) {
      VERBOSE(VI.SetConfig(masterPin, FPVI_VOLTAGE_MAX * stackMultiplier, FPVI_CURRENT_MAX));
      VERBOSE(VI.ForceI(masterPin, FPVI_CURRENT_MAX));

      VERBOSE_CHECK_CLOSE(masterPin, FPVI_CURRENT_MAX, VI.GetForceI(masterPin), EXACT_PRECISION);
      FPVI_CHECK_REGISTER(masterPin, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, calculateFDac(FPVI_CURRENT_MAX, lsb5A)); // FDAC
      FPVI_CHECK_REGISTER(masterPin, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, regFIRng5A); // FMODE IRANGE

      // restore
      VERBOSE(VI.SetConfig(masterPin, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX, VI_CONFIG_PULSED));
    }
  }

  // QFVI driver (FPVI follows the same behavior) would shows "VClamps don't match any VRails region" if doing ForceI just after setting ganging configuration
  // root cause: SetConfig would set VClamps to +-60V, and forceI would check vClamps
  { subTestHeader("ForceI with ganging configuration");
    // TODO where are the tests are limits wihtin lsb?
    // TODO where are the register tests?
    // gang only
    double forceI(FPVI_CURRENT_MAX);
    for (int gangMultiplier(1); gangMultiplier <= 4; ++gangMultiplier) {
      forceI /= 2; // ForceI would actually be set only when one of the force parameters be updated
      std::ostringstream stm;
      stm<<"Subtest gang"<<gangMultiplier<<" of "<<4<<", ForceI(masterPin, "<<forceI<<")";
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetConfig(masterPin, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * gangMultiplier));
      VERBOSE(VI.SetClampsV(masterPin, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
      VERBOSE(VI.ForceI(masterPin, forceI));

      double chLsb(lsb5A);
      uint32_t regFIRng(regFIRng5A);
      double chForce(forceI/gangMultiplier);
      if (chForce > 5e-1) {chLsb = lsb5A; regFIRng = regFIRng5A;}
      else if (chForce > 5e-2) {chLsb = lsb500MA; regFIRng = regFIRng500MA;}
      else {chLsb = lsb50MA; regFIRng = regFIRng50MA;}

      VERBOSE_CHECK_CLOSE(masterPin, forceI, VI.GetForceI(masterPin), EXACT_PRECISION);
      FPVI_CHECK_REGISTER(masterPin, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, calculateFDac(chForce, chLsb)); // FDAC
      FPVI_CHECK_REGISTER(masterPin, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, regFIRng); // FMODE IRANGE

      PinML affectedPins;
      if (gangMultiplier > 1) {
        if (gangMultiplier == 2) affectedPins = PinML("pin2ah");
        if (gangMultiplier == 3) affectedPins = PinML("pin2ah+pin3ah");
        if (gangMultiplier == 4) affectedPins = PinML("pin2ah+pin3ah+pin4ah");

      }
      affectedPins += masterPin;
      FPVI_CHECK_REGISTER(affectedPins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, calculateFDac(chForce, chLsb)); // FDAC
      FPVI_CHECK_REGISTER(affectedPins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, regFIRng); // FMODE IRANGE

      // restore
      VERBOSE(VI.SetConfigIndependent(masterPin));
    }
  }

  // Restore to default
  VERBOSE(VI.SetRailsV(pins, 0, 0, VI_RAILS_BALANCED));
  VERBOSE(VI.Wait(pins));
  VERBOSE(VI.EnableAutomaticRails(pins));
  VERBOSE(VI.Disconnect(viah));
  VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
  VERBOSE(VI.Force(pins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
  VERBOSE(VI.Force(pins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF)); // Need Force V last as it sets default Force type cache
}

TEST(TestForceISEQ)
{
  PrintTestName(IsTestForceISEQ);
  VERBOSE(VI.ForceI(allVi, FPVI_CURRENT_MAX));

  VERBOSE(SEQ.BeginRecording("ForceI"));

  VERBOSE_CHECK_CLOSE(allVi, FPVI_CURRENT_MAX, VI.GetForceI(allVi), EXACT_PRECISION);
  VERBOSE_CHECK_CLOSE(allVi, FPVI_CURRENT_MAX, VI.GetForceIRange(allVi), EXACT_PRECISION);
  VERBOSE_CHECK_EQUAL(allVi, VI_FORCE_I, VI.GetForceType(allVi));

  VERBOSE(VI.ForceI(allVi, FPVI_CURRENT_MAX / 2));
  VERBOSE_CHECK_CLOSE(allVi, FPVI_CURRENT_MAX / 2, VI.GetForceI(allVi), EXACT_PRECISION);

  VERBOSE(VI.ForceI(allVi,  FPVI_CURRENT_MAX / 3, FPVI_CURRENT_MAX / 3));
  VERBOSE_CHECK_CLOSE(allVi, FPVI_CURRENT_MAX / 3, VI.GetForceI(allVi), EXACT_PRECISION);

  VERBOSE(VI.Force(allVi, VI_FORCE_I, FPVI_CURRENT_MAX / 4, FPVI_CURRENT_MAX / 4, FPVI_CV_MAX_DEF));
  VERBOSE_CHECK_CLOSE(allVi, FPVI_CURRENT_MAX / 4, VI.GetForceI(allVi), EXACT_PRECISION);

  VERBOSE(VI.Force(allVi, VI_FORCE_I, FPVI_CURRENT_MAX / 5, FPVI_CURRENT_MAX / 5, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
  VERBOSE_CHECK_CLOSE(allVi, FPVI_CURRENT_MAX / 5, VI.GetForceI(allVi), EXACT_PRECISION);
                              
  VERBOSE(SEQ.EndRecording());

  VERBOSE(SEQ.Start("ForceI"));
  bool isTimout(false);
  VERBOSE(isTimout = SEQ.Wait()); // stops further program execution until after the sequence finishes execution or a timeout
  if (isTimout)
    VERBOSE(SEQ.Stop()); // aborts the currently executing sequence

  // Restore to default
  VERBOSE(VI.Force(allVi, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
  VERBOSE(VI.Force(allVi, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF)); // Need Force V last as it sets default Force type cache
}

TEST(TestDCTEST)
{
  PrintTestName(IsTestDCTEST);
    
  subTestHeader("DCTEST Measure with Setup");
  {
    struct DCTest {
      VIForceTypeS const forceType;
      double const forceValue;
      double const forceRange;
      VIMeasureTypeS const measType;
      double const measRange;
      double const clampMax;
      double const clampMin;
      double const hiLim;
      double const loLim;
      MeasureMethodS const measMethod;
      OptimizationMethodS const optMethod;
      VIConnectSequenceS const sequence;
      double const settleDly;
      double const measDly;
      unsigned const numAvgSamp;
    };

    std::vector<DCTest> const testsDCTest {
      //forceType, forceValue, forceRange, measType,     measRange, clampMax, clampMin, hiLim, loLim,  measMethod,       optMethod,             sequence,    settleDly, measDly, numAvgSamp
      {VI_FORCE_V, 1.0,        60.0,       VI_MEASURE_V,  5.0,      10e-6,    -10e-6,   10e-6, -10e-6, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,    VI_NO_BREAK,  10e-6,     100e-6,  100}, // FVMV
      {VI_FORCE_V, 1.0,        60.0,       VI_MEASURE_V,  5.0,      10e-6,    -10e-6,   10e-6, -10e-6, MEASURE_SERIAL,   OPTIMIZE_FOR_SPEED,    VI_NO_BREAK,  10e-6,     100e-6,  100},
      {VI_FORCE_V, 1.0,        60.0,       VI_MEASURE_V,  5.0,      10e-6,    -10e-6,   10e-6, -10e-6, MEASURE_PARALLEL, OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK,  10e-6,     100e-6,  100},
      {VI_FORCE_V, 1.0,        60.0,       VI_MEASURE_V,  5.0,      10e-6,    -10e-6,   10e-6, -10e-6, MEASURE_SERIAL,   OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK,  10e-6,     100e-6,  100},
      {VI_FORCE_V, 1.0,        60.0,       VI_MEASURE_I,  5e-6,     10e-6,    -10e-6,   10e-6, -10e-6, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,    VI_NO_BREAK,  10e-6,     100e-6,  100}, // FVMI
      {VI_FORCE_V, 1.0,        60.0,       VI_MEASURE_I,  5e-6,     10e-6,    -10e-6,   10e-6, -10e-6, MEASURE_SERIAL,   OPTIMIZE_FOR_SPEED,    VI_NO_BREAK,  10e-6,     100e-6,  100},
      {VI_FORCE_V, 1.0,        60.0,       VI_MEASURE_I,  5e-6,     10e-6,    -10e-6,   10e-6, -10e-6, MEASURE_PARALLEL, OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK,  10e-6,     100e-6,  100},
      {VI_FORCE_V, 1.0,        60.0,       VI_MEASURE_I,  5e-6,     10e-6,    -10e-6,   10e-6, -10e-6, MEASURE_SERIAL,   OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK,  10e-6,     100e-6,  100},
      {VI_FORCE_I, 1e-6,       10e-6,      VI_MEASURE_I,  5e-6,     10e-6,    -10e-6,   10e-6, -10e-6, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,    VI_NO_BREAK,  10e-6,     100e-6,  100}, // FIMI
      {VI_FORCE_I, 1e-6,       10e-6,      VI_MEASURE_I,  5e-6,     10e-6,    -10e-6,   10e-6, -10e-6, MEASURE_SERIAL,   OPTIMIZE_FOR_SPEED,    VI_NO_BREAK,  10e-6,     100e-6,  100},
      {VI_FORCE_I, 1e-6,       10e-6,      VI_MEASURE_I,  5e-6,     10e-6,    -10e-6,   10e-6, -10e-6, MEASURE_PARALLEL, OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK,  10e-6,     100e-6,  100},
      {VI_FORCE_I, 1e-6,       10e-6,      VI_MEASURE_I,  5e-6,     10e-6,    -10e-6,   10e-6, -10e-6, MEASURE_SERIAL,   OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK,  10e-6,     100e-6,  100},
      {VI_FORCE_I, 1e-6,       10e-6,      VI_MEASURE_V, 60.0,       5.0,      -5.0,     5.0,   -5.0,  MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,    VI_NO_BREAK,  10e-6,     100e-6,  100}, // FIMV
      {VI_FORCE_I, 1e-6,       10e-6,      VI_MEASURE_V, 60.0,       5.0,      -5.0,     5.0,   -5.0,  MEASURE_SERIAL,   OPTIMIZE_FOR_SPEED,    VI_NO_BREAK,  10e-6,     100e-6,  100},
      {VI_FORCE_I, 1e-6,       10e-6,      VI_MEASURE_V, 60.0,       5.0,      -5.0,     5.0,   -5.0,  MEASURE_PARALLEL, OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK,  10e-6,     100e-6,  100},
      {VI_FORCE_I, 1e-6,       10e-6,      VI_MEASURE_V, 60.0,       5.0,      -5.0,     5.0,   -5.0,  MEASURE_SERIAL,   OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK,  10e-6,     100e-6,  100},
    };

    struct GangStack {
      const double gang; // current
      const double stack; // voltage
    };

    std::vector<GangStack> const testGanging {
      {4, 1},
      {3, 1},
      {2, 1},
      {2, 2},
      {1, 2},
      {1, 3},
      {1, 4}
    };

    PinML const pins("pin1ah");
    FloatM1D const simValueM1D(pins.GetNumPins(), 1.0);
    
    std::ostringstream stm;
    unsigned idx(0);
    unsigned const numCases(testsDCTest.size() * testGanging.size());
    for (auto const &testGang : testGanging) {
      for (auto const &test : testsDCTest) {
        stm.str(""); stm.clear();
        stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", DCTEST Measure, gang,"<<testGang.gang<<", stack,"<<testGang.stack<<", forceType,"<<test.forceType<< ", forceValue,"<<test.forceValue<< ", forceRange,"<<test.forceRange
           << ", measType,"<<test.measType<<", measRange,"<<test.measRange<<", clampMax,"<<test.clampMax<<", clampMin,"<<test.clampMin<<", hiLim,"<<test.hiLim<<", loLim,"<<test.loLim
           << ", measMethod,"<<test.measMethod<<", optMethod,"<<test.optMethod<<", sequence,"<<test.sequence<<", settleDly,"<<test.settleDly<<", measDly,"<<test.measDly<<", numAvgSamp,"<<test.numAvgSamp;
        subTestHeader(stm.str(), 3);

        // set config, connect, and gate on
        VERBOSE(VI.SetConfig(pins, (FPVI_VOLTAGE_MAX * testGang.stack), (FPVI_CURRENT_MAX * testGang.gang)));
        VERBOSE(VI.ForceV(pins, 0.0));
        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE(VI.Gate(pins, VI_GATE_ON));

        // setup and start measure
        FloatM1D measAverageM1D;
        VERBOSE(DCTEST.Setup(pins, test.forceType, test.forceValue * ((test.forceType == VI_MEASURE_V) ? testGang.stack : testGang.gang), test.forceRange, test.measType, test.measRange, test.clampMax, test.clampMin, test.hiLim, test.loLim));
        VERBOSE(DCTEST.Measure(pins, test.measMethod, test.optMethod, test.sequence, test.settleDly, test.measDly, test.numAvgSamp, measAverageM1D, simValueM1D));

        // check caches and DCTEST info
        VERBOSE_CHECK_CLOSE(pins, simValueM1D, measAverageM1D, 0.0);

        VERBOSE_CHECK_CLOSE(pins, test.hiLim, DCTEST.GetHighLimits(pins), 0.0);
        VERBOSE_CHECK_CLOSE(pins, test.loLim, DCTEST.GetLowLimits(pins), 0.0);

        DCTESTInfoStruct dctestInfo(DCTEST.GetInfo(pins));
        CHECK_EQUAL(VI_RESOURCE_LOCAL, dctestInfo.ResourceTypes);
        VERBOSE_CHECK_EQUAL(pins, test.forceType, dctestInfo.ForceTypes);
        VERBOSE_CHECK_CLOSE(pins, test.forceValue * ((test.forceType == VI_MEASURE_V) ? testGang.stack : testGang.gang), dctestInfo.ForceValues, 0.0);
        VERBOSE_CHECK_CLOSE(pins, test.forceRange, dctestInfo.ForceRanges, 0.0);
        VERBOSE_CHECK_EQUAL(pins, test.measType, dctestInfo.MeasureTypes);
        VERBOSE_CHECK_CLOSE(pins, test.measRange, dctestInfo.MeasureRanges, 0.0);
        VERBOSE_CHECK_CLOSE(pins, test.clampMin, dctestInfo.ClampMinValues, 0.0);
        VERBOSE_CHECK_CLOSE(pins, test.clampMax, dctestInfo.ClampMaxValues, 0.0);
        VERBOSE_CHECK_CLOSE(pins, test.settleDly, dctestInfo.SettlingDelay, 0.0);
        VERBOSE_CHECK_CLOSE(pins, test.measDly, dctestInfo.MeasureDelays, 0.0);
        CHECK_EQUAL(test.sequence, dctestInfo.Sequence);

        // reset to default
        VERBOSE(VI.SetMeasureDelay(pins, (isAllPinsFPVI(pins)) ? FPVI_SAMPLE_PERIOD_MIN : QFVI_SAMPLE_PERIOD_MINIMUM_R));
        VERBOSE(VI.MeasureVAverage(pins, measAverageM1D, floatM1Dvoid)); // Need to call to reg.write CH_MDLY to default
        if (test.forceType == VI_FORCE_I)
          VERBOSE(VI.ForceI(pins, FPVI_FI_DEF));
        VERBOSE(VI.ForceV(pins, FPVI_FV_DEF));
        VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Disconnect(pins));
        VERBOSE(VI.InitializeMeasure(pins));
        VERBOSE(VI.SetConfigIndependent(pins));
      }
    }
  }

  subTestHeader("DCTEST Measure perform force and measure setup");
  {
    PinML const pins("pin1ah");
    if (!isAllPinsFPVI(pins)) return; // only FPVI suppoorted CFM property

    struct DCTest {
      const VI_FORCE_TYPE forceType;
      const double forceValue;
      const double forceRange;
      const double clampMax;
      const double clampMin;
      const VI_MEASURE_TYPE measType;
      const double measRange;
      const unsigned samples;
      const double settlingDelay;
      const double forceLsb;
      const unsigned expRangeReg;
      const VI_CONNECT_SEQUENCE sequence;
    };

    constexpr double lsb60V = 61.44 * 2.0 / CH_FDAC_F_DATA;
    constexpr double lsb25V = 25.60 * 2.0 / CH_FDAC_F_DATA;
    constexpr double lsb10V = 10.502 * 2.0 / CH_FDAC_F_DATA;
    constexpr double lsb5V = 5.2 * 2.0 / CH_FDAC_F_DATA;
    constexpr double lsb2p5V = 2.56 * 2.0 / CH_FDAC_F_DATA;
    constexpr double lsb5UA = 0.00000563040 * 2.0 / 0xFFFF;
    constexpr double lsb50UA = 0.0000563092 * 2.0 / 0xFFFF;
    constexpr double lsb500UA = 0.000563645 * 2.0 / 0xFFFF;
    constexpr double lsb5MA = 0.00569236 * 2.0 / 0xFFFF; 
    constexpr double lsb50MA = 0.0568779 * 2.0 / 0xFFFF; 
    constexpr double lsb500MA = 0.569287 * 2.0 / 0xFFFF; 
    constexpr double lsb5A = 5.69287 * 2.0 / 0xFFFF;

    std::vector<DCTest> const testsDCTest {
      //forceType, forceValue, forceRange, clampMax, clampMin,  measType,   measRange, samples, settleDly, forceLsb, expRangeReg,   sequence
      {VI_FORCE_V, 1.0,         1.0,       5.0,      -5.0,   VI_MEASURE_V,    1.0,       1,       10e-6,   lsb2p5V,  regFVRng2p5V,  VI_CONNECT_BEFORE}, // FVMV
      {VI_FORCE_V, 2.5,         2.5,       5.0,      -5.0,   VI_MEASURE_V,    2.5,       10,      10e-6,   lsb2p5V,  regFVRng2p5V,  VI_CONNECT_BEFORE},
      {VI_FORCE_V, 5.0,         5.0,       5.0,      -5.0,   VI_MEASURE_V,    5.0,       100,     10e-6,   lsb5V,    regFVRng5V,    VI_CONNECT_BEFORE},
      {VI_FORCE_V, 10.0,       10.0,       5.0,      -5.0,   VI_MEASURE_V,    10.0,      1000,    10e-6,   lsb10V,   regFVRng10V,   VI_CONNECT_BEFORE},
      {VI_FORCE_V, 25.0,       25.0,       5.0,      -5.0,   VI_MEASURE_V,    25.0,      1,       10e-6,   lsb25V,   regFVRng25V,   VI_CONNECT_BEFORE},
      {VI_FORCE_V, 60.0,       60.0,       5.0,      -5.0,   VI_MEASURE_V,    60.0,      10,      10e-6,   lsb60V,   regFVRng60V,   VI_CONNECT_BEFORE},

      {VI_FORCE_V, 1.0,         1.0,       5.0,      -5.0,   VI_MEASURE_I,    5e-6,      1,       10e-6,   lsb2p5V,  regFVRng2p5V,  VI_CONNECT_AND_DISCONNECT}, // FVMI
      {VI_FORCE_V, 2.5,         2.5,       5.0,      -5.0,   VI_MEASURE_I,    5e-6,      10,      10e-6,   lsb2p5V,  regFVRng2p5V,  VI_CONNECT_AND_DISCONNECT},
      {VI_FORCE_V, 5.0,         5.0,       5.0,      -5.0,   VI_MEASURE_I,    5e-6,      100,     10e-6,   lsb5V,    regFVRng5V,    VI_CONNECT_AND_DISCONNECT},
      {VI_FORCE_V, 10.0,       10.0,       5.0,      -5.0,   VI_MEASURE_I,    5e-6,      1000,    10e-6,   lsb10V,   regFVRng10V,   VI_CONNECT_AND_DISCONNECT},
      {VI_FORCE_V, 25.0,       25.0,       5.0,      -5.0,   VI_MEASURE_I,    5e-6,      1,       10e-6,   lsb25V,   regFVRng25V,   VI_CONNECT_AND_DISCONNECT},
      {VI_FORCE_V, 60.0,       60.0,       5.0,      -5.0,   VI_MEASURE_I,    5e-6,      10,      10e-6,   lsb60V,   regFVRng60V,   VI_CONNECT_AND_DISCONNECT},

      {VI_FORCE_I, 5e-6,       5e-6,       60.0,    -60.0,   VI_MEASURE_I,    5e-6,      1,       10e-6,   lsb5UA,   regFIRng5UA,   VI_DISCONNECT_AFTER}, // FIMI
      {VI_FORCE_I, 5e-5,       5e-5,       60.0,    -60.0,   VI_MEASURE_I,    5e-5,      10,      10e-6,   lsb50UA,  regFIRng50UA,  VI_DISCONNECT_AFTER},
      {VI_FORCE_I, 5e-4,       5e-4,       60.0,    -60.0,   VI_MEASURE_I,    5e-4,      100,     10e-6,   lsb500UA, regFIRng500UA, VI_DISCONNECT_AFTER},
      {VI_FORCE_I, 5e-3,       5e-3,       60.0,    -60.0,   VI_MEASURE_I,    5e-3,      1000,    10e-6,   lsb5MA,   regFIRng5MA,   VI_DISCONNECT_AFTER},
      {VI_FORCE_I, 5e-2,       5e-2,       60.0,    -60.0,   VI_MEASURE_I,    5e-2,      1,       10e-6,   lsb50MA,  regFIRng50MA,  VI_DISCONNECT_AFTER},
      {VI_FORCE_I, 5e-1,       5e-1,       60.0,    -60.0,   VI_MEASURE_I,    5e-1,      10,      10e-6,   lsb500MA, regFIRng500MA, VI_DISCONNECT_AFTER},
      {VI_FORCE_I,  5.0,        5.0,       60.0,    -60.0,   VI_MEASURE_I,     5.0,      100,     10e-6,   lsb5A,    regFIRng5A,    VI_DISCONNECT_AFTER},
                                                                                  
      {VI_FORCE_I, 5e-6,       5e-6,       60.0,    -60.0,   VI_MEASURE_V,    60.0,      1,       10e-6,   lsb5UA,   regFIRng5UA,   VI_NO_CONNECT}, // FIMV
      {VI_FORCE_I, 5e-5,       5e-5,       60.0,    -60.0,   VI_MEASURE_V,    60.0,      10,      10e-6,   lsb50UA,  regFIRng50UA,  VI_NO_CONNECT},
      {VI_FORCE_I, 5e-4,       5e-4,       60.0,    -60.0,   VI_MEASURE_V,    60.0,      100,     10e-6,   lsb500UA, regFIRng500UA, VI_NO_CONNECT},
      {VI_FORCE_I, 5e-3,       5e-3,       60.0,    -60.0,   VI_MEASURE_V,    60.0,      1000,    10e-6,   lsb5MA,   regFIRng5MA,   VI_NO_CONNECT},
      {VI_FORCE_I, 5e-2,       5e-2,       60.0,    -60.0,   VI_MEASURE_V,    60.0,      1,       10e-6,   lsb50MA,  regFIRng50MA,  VI_NO_CONNECT},
      {VI_FORCE_I, 5e-1,       5e-1,       60.0,    -60.0,   VI_MEASURE_V,    60.0,      10,      10e-6,   lsb500MA, regFIRng500MA, VI_NO_CONNECT},
      {VI_FORCE_I,  5.0,        5.0,       60.0,    -60.0,   VI_MEASURE_V,    60.0,      100,     10e-6,   lsb5A,    regFIRng5A,    VI_NO_CONNECT},
    };

    std::vector<gangStackMultiplier> const validConfig = {{1, 1}, {1, 2} , {1, 3}, {1, 4}, {2, 1}, {2, 2}, {3, 1}, {4, 1}}; // gangMultiplier, stackMultiplier
    std::ostringstream stm;
    unsigned idx(0);
    unsigned const numCases(testsDCTest.size());
    for (auto const &test : testsDCTest) {
      VIConnectPathM1D oriConnectPath = VI.GetConnectPath(pins);
      VIConnectModeM1D oriConnectMode = VI.GetConnectMode(pins);

      // setup and start measure
      for (auto const &config : validConfig) {
        VERBOSE(VI.SetConfig(pins, FPVI_VOLTAGE_MAX * config.stackMultiplier, FPVI_CURRENT_MAX * config.gangMultiplier));

        double force = test.forceValue * ((test.forceType == VI_FORCE_V) ? config.stackMultiplier : config.gangMultiplier);
        double forceRange = test.forceRange * ((test.forceType == VI_FORCE_V) ? config.stackMultiplier : config.gangMultiplier);
        double measRange = test.measRange * ((test.measType == VI_MEASURE_V) ? config.stackMultiplier : config.gangMultiplier);

        stm.str(""); stm.clear();
        stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", DCTEST Measure, gang,"<<config.gangMultiplier<<", stack,"<<config.stackMultiplier<<", forceType,"<<test.forceType<< ", forceValue,"<<force<< ", forceRange,"<<forceRange
           << ", clampMax,"<<test.clampMax<<", clampMin,"<<test.clampMin<<", measType,"<<test.measType<<", measRange,"<<measRange<<", samples,"<<test.samples<<", settleDly,"<<test.settlingDelay<<", connect sequence,"<<test.sequence;
        subTestHeader(stm.str(), 3);
         
        FloatM1D measAverageM1D;
        FloatM const simValueM(force);
        VERBOSE(DCTEST.Measure(pins, test.forceType, force, forceRange, test.clampMax, test.clampMin, test.measType, measRange, test.samples, test.settlingDelay, test.sequence, measAverageM1D, simValueM));

        PinML affectedPins;
        if (config.gangMultiplier * config.stackMultiplier == 2) affectedPins = pins + PinML("pin2ah");
        if (config.gangMultiplier * config.stackMultiplier == 3) affectedPins = pins + PinML("pin2ah+pin3ah");
        if (config.gangMultiplier * config.stackMultiplier == 4) affectedPins = pins + PinML("pin2ah+pin3ah+pin4ah");

        // check measure result
        VERBOSE_CHECK_CLOSE(pins, force, measAverageM1D, EXACT_PRECISION);
        VERBOSE_CHECK_EQUAL(pins, test.measType, VI.GetMeasureType(pins));
        VERBOSE_CHECK_EQUAL(pins, test.samples, VI.GetMeasureSamples(pins));
        VERBOSE_CHECK_CLOSE(pins, measRange, (test.measType == VI_MEASURE_V) ? VI.GetMeasureVRange(pins) : VI.GetMeasureIRange(pins), EXACT_PRECISION);
  
        // check force 
        VERBOSE_CHECK_EQUAL(pins, test.forceType, VI.GetForceType(pins));
        if (test.forceType == VI_FORCE_V) {
          VERBOSE_CHECK_CLOSE(pins, force, VI.GetForceV(pins), EXACT_PRECISION);
          VERBOSE_CHECK_CLOSE(pins, forceRange, VI.GetForceVRange(pins), EXACT_PRECISION);
          VERBOSE_CHECK_CLOSE(pins, test.clampMax, VI.GetClampImax(pins), EXACT_PRECISION);
          VERBOSE_CHECK_CLOSE(pins, test.clampMin, VI.GetClampImin(pins), EXACT_PRECISION);
          FPVI_CHECK_REGISTER(pins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, calculateFDac(test.forceValue, test.forceLsb)); // FDAC
          FPVI_CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_F_RANGE, CH_FMODE_F_RANGE_OFFSET, test.expRangeReg); // fv range
        }
        else {
          VERBOSE_CHECK_CLOSE(pins, force, VI.GetForceI(pins), EXACT_PRECISION);
          VERBOSE_CHECK_CLOSE(pins, forceRange, VI.GetForceIRange(pins), EXACT_PRECISION);
          VERBOSE_CHECK_CLOSE(pins, test.clampMax, VI.GetClampVmax(pins), EXACT_PRECISION);
          VERBOSE_CHECK_CLOSE(pins, test.clampMin, VI.GetClampVmin(pins), EXACT_PRECISION);
          FPVI_CHECK_REGISTER(pins, CH_FDAC, CH_FDAC_F_DATA, CH_FDAC_F_DATA_OFFSET, calculateFDac(test.forceValue, test.forceLsb)); // FDAC
          FPVI_CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, test.expRangeReg); // FMODE IRANGE
        }
  
        // check gate on
        VERBOSE_CHECK_EQUAL(pins, VI_GATE_ON, VI.GetGateState(pins));
        FPVI_CHECK_REGISTER(pins, GATE_ON, GATE_ON_GATE_ON, GATE_ON_GATE_ON_OFFSET, 1);
  
        // check connect
        if (test.sequence == VI_CONNECT_BEFORE) {
          VERBOSE_CHECK_EQUAL(pins, VI_TO_DUT, VI.GetConnectPath(pins));
          VERBOSE_CHECK_EQUAL(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins));
        }
        else if (test.sequence == VI_CONNECT_AND_DISCONNECT || test.sequence == VI_DISCONNECT_AFTER) {
          VERBOSE_CHECK_EQUAL(pins, VI_DISCONNECTED, VI.GetConnectPath(pins));
          VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins));
        }
        else {
          VERBOSE_CHECK_EQUAL(pins, oriConnectPath, VI.GetConnectPath(pins));
          VERBOSE_CHECK_EQUAL(pins, oriConnectMode, VI.GetConnectMode(pins));
        }
  
        // reset to default
        VERBOSE(VI.SetMeasureDelay(pins, (isAllPinsFPVI(pins)) ? FPVI_SAMPLE_PERIOD_MIN : QFVI_SAMPLE_PERIOD_MINIMUM_R));
        VERBOSE(VI.MeasureVAverage(pins, measAverageM1D, floatM1Dvoid)); // Need to call to reg.write CH_MDLY to default
        VERBOSE(VI.SetRailsV(pins, 0, 0, VI_RAILS_BALANCED));
        VERBOSE(VI.EnableAutomaticRails(pins));
        if (test.forceType == VI_FORCE_I)
          VERBOSE(VI.Force(pins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
        VERBOSE(VI.Force(pins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
        VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Disconnect(pins));
        VERBOSE(VI.InitializeMeasure(pins));
        VERBOSE(VI.SetConfigIndependent(pins));
      }
    }
  }
}

TEST(TestMeasure)
{
  PrintTestName(IsTestMeasure);

  subTestHeader("SetInvalidMeasureValue");
  {
    if (isAllPinsFPVI(viah)) VERBOSE(VI.Gate(viah, VI_GATE_ON));
    subTestHeader("SetInvalidMeasureValue(PinML, FloatM)", 3);
    VERBOSE_CHECK_CLOSE(allVi, UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(allVi), 0.0); // default is UTL_FAIL_VALUE

    VERBOSE(VI.SetInvalidMeasureValue(allVi, FloatM(DBL_MAX))); // set to max
    VERBOSE_CHECK_CLOSE(allVi, DBL_MAX, VI.GetInvalidMeasureValue(allVi), 0.0);

    VERBOSE(VI.SetInvalidMeasureValue(allVi, FloatM(-DBL_MAX))); // set to min
    VERBOSE_CHECK_CLOSE(allVi, -DBL_MAX, VI.GetInvalidMeasureValue(allVi), 0.0);

    VERBOSE(VI.SetInvalidMeasureValue(allVi, FloatM(0)));
    VERBOSE_CHECK_CLOSE(allVi, 0, VI.GetInvalidMeasureValue(allVi), 0.0);

    VERBOSE(VI.InitializeMeasure(allVi));
    VERBOSE_CHECK_CLOSE(allVi, UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(allVi), 0.0);

    subTestHeader("SetInvalidMeasureValue(PinML, FloatM1D)", 3);
    // Test the FloatM1D version on the first four channels
    // leaving the last four channels as the default value
    PinML const pins("pin1ah+pin2ah+pin3ah+pin4ah");
    FloatM1D expInvalidMeasureValueM1D(viah.GetNumPins(), UTL_FAIL_VALUE);
    for(unsigned idx(0); idx < pins.GetNumPins(); ++idx)
      expInvalidMeasureValueM1D.SetValue(idx, idx*100);

    VERBOSE(VI.SetInvalidMeasureValue(viah, expInvalidMeasureValueM1D));
    VERBOSE_CHECK_CLOSE(viah, expInvalidMeasureValueM1D, VI.GetInvalidMeasureValue(viah), 0.0);

    // Restore to default
    VERBOSE(VI.SetInvalidMeasureValue(viah, UTL_FAIL_VALUE));
  }

  subTestHeader("SetMeasureDelay");
  {
    const PinML &pins(allVi);
    const unsigned numPins(pins.GetNumPins());
    const utl_IPinML &iPins(UTL_GetInternalPinML(pins));
    utl_IPinMLIter pinIter;

    const FloatM   minDelayM(2e-6);
    const FloatM1D minDelayM1D(numPins, 2e-6);
    FloatM1D resultM1D;

    // since pins with same slot/channel may be distributed in different locations in iPins,
    // for all pins that have same slot/channel need be assigned to same value
    auto setValueByChannel = [&iPins, &pinIter] (FloatM1D &floatM1D, const IntM &slotM, const IntM &channelM, const FloatM &valueM) {
      for (SiteIter sIter = ActiveSites.Begin(); !sIter.End(); ++sIter) {
        SITE site(sIter.GetValue());
        const int slot(slotM[site]);
        const int channel(channelM[site]);
        const double value(valueM[site]);

        utl_IRWFloatM1DIter floatIter(floatM1D, pinIter);
        for (pinIter = iPins.Begin(); !pinIter.End(); ++pinIter) {
          const utl_PinSRec &pinSRec(*pinIter);
          const int slt(pinSRec.GetBoardSlot());
          const int chn(pinSRec.GetBoardChannel());
          if ((slt == slot) && (chn == channel)) {
            // floatM1D[pinSRec.GetSite()][pinSRec.GetPinIndex()] = value;
            *floatIter = value;
          }
        }
      }
    };

    struct MeasDelayTest {
      const char*  testId;
      const double delayStart;
    };
    std::vector<MeasDelayTest> const testsMeasDelays {
      //testId                                       delayStart
      {"SetMeasureDelay(PinML, FloatM)"            , 10e-6},
      {"SetMeasureDelay(PinML, FloatM, FloatM)"    , 20e-6},
      {"SetMeasureDelay(PinML, FloatM, FloatM1D)"  , 30e-6},
      {"SetMeasureDelay(PinML, FloatM1D)"          , 40e-6},
      {"SetMeasureDelay(PinML, FloatM1D, FloatM)"  , 50e-6},
      {"SetMeasureDelay(PinML, FloatM1D, FloatM1D)", 60e-6},
    };

    int idx(-1);
    unsigned const numCases(testsMeasDelays.size());
    for (auto const &test : testsMeasDelays) {
      std::ostringstream stm;
      stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", "<<test.testId;
      subTestHeader(stm.str(), 3);

      double delay = test.delayStart;
      PinML setPins; // incremental effective pins
      FloatM1D expDelayM1D(numPins, (isAllPinsFPVI(pins)) ? FPVI_SAMPLE_PERIOD_DEF : QFVI_SAMPLE_PERIOD_MINIMUM_R);
      for (unsigned ind(0); ind< numPins; ++ind) {
        const PinM &setPin(pins[ind]);
        setPins += setPin;

        switch(idx) {
          case 0:
            VERBOSE(VI.SetMeasureDelay(setPins, FloatM(delay)));
            break;
          case 1:
            VERBOSE(VI.SetMeasureDelay(setPins, FloatM(delay), minDelayM));
            break;
          case 2:
            VERBOSE(VI.SetMeasureDelay(setPins, FloatM(delay), minDelayM1D));
            break;
          case 3:
            VERBOSE(VI.SetMeasureDelay(setPins, FloatM1D(setPins.GetNumPins(), delay)));
            break;
          case 4:
            VERBOSE(VI.SetMeasureDelay(setPins, FloatM1D(setPins.GetNumPins(), delay), minDelayM));
            break;
          case 5:
            VERBOSE(VI.SetMeasureDelay(setPins, FloatM1D(setPins.GetNumPins(), delay), minDelayM1D));
            break;
        }
          
        // set with incremental pins,
        setValueByChannel(expDelayM1D, setPin.GetSlotNumber(), setPin.GetSlotChannel(), delay);
        VERBOSE_CHECK_CLOSE(pins, expDelayM1D, VI.GetMeasureDelay(pins), FPVI_SAMPLE_PERIOD_LSB);
      }

      // restore
      VERBOSE(VI.SetMeasureDelay(allVi, (isAllPinsFPVI(pins) ? FPVI_SAMPLE_PERIOD_MIN : QFVI_SAMPLE_PERIOD_MINIMUM_R)));
      VERBOSE(VI.SetMeasureSamples(allVi, 2)); // Need to set samples > 1 to update CH_MDLY in VI.MeasureVAverage()
      VERBOSE(VI.MeasureVAverage(allVi, resultM1D, floatM1Dvoid)); // Need to call to reg.write cached value above
    }

    subTestHeader("SetMeasureDelay() Check Register", 3);
    // The delay affects CH_MDLY in measureAvgSamplesSetup()
    // Default: FPVI_SAMPLE_PERIOD_MIN
    constexpr unsigned userSamples(10);
    VERBOSE(VI.SetMeasureSamples(allVi, userSamples)); // Need to set samples > 1 to update CH_MDLY in VI.MeasureVAverage()
    VERBOSE(VI.SetMeasureDelay(allVi, FPVI_SAMPLE_PERIOD_MAX));
    FPVI_CHECK_REGISTER(allVi, CH_MDLY, CH_MDLY_INTERVAL, CH_MDLY_INTERVAL_OFFSET, (isAllPinsFPVI(allVi)) ? FPVI_SAMPLE_PERIOD_MIN : QFVI_SAMPLE_PERIOD_MINIMUM_R);
    if (isAllPinsFPVI(allVi)) {
      VERBOSE(VI.Gate(allVi, VI_GATE_ON));
    }
    VERBOSE(VI.MeasureVAverage(allVi, resultM1D, floatM1Dvoid)); // Need to call to reg.write cached value above
    FPVI_CHECK_REGISTER(allVi, CH_MDLY, CH_MDLY_INTERVAL, CH_MDLY_INTERVAL_OFFSET, CH_MDLY_INTERVAL);

    // restore to default
    VERBOSE(VI.SetMeasureDelay(allVi, (isAllPinsFPVI(allVi)) ? FPVI_SAMPLE_PERIOD_MIN : QFVI_SAMPLE_PERIOD_MINIMUM_R));
    FPVI_CHECK_REGISTER(allVi, CH_MDLY, CH_MDLY_INTERVAL, CH_MDLY_INTERVAL_OFFSET, CH_MDLY_INTERVAL);
    VERBOSE(VI.MeasureVAverage(allVi, resultM1D, floatM1Dvoid)); // Need to call to reg.write cached value above
    FPVI_CHECK_REGISTER(allVi, CH_MDLY, CH_MDLY_INTERVAL, CH_MDLY_INTERVAL_OFFSET, (isAllPinsFPVI(allVi)) ? FPVI_SAMPLE_PERIOD_MIN : QFVI_SAMPLE_PERIOD_MINIMUM_R);

    // Cleanup
    VERBOSE(VI.InitializeMeasure(allVi));
  }

  subTestHeader("SetMeasureFilter");
  {
    subTestHeader("SetMeasureFilter(PinML, VIFilterTypeS, FloatM)", 3);
    // Only the MeasureFilterType is set in this test, as the MeasureFilterFrequency is fixed to 20e3
    // Testing with VI_FILTER_LOW_PASS last to set back to default value
    VERBOSE_CHECK_CLOSE(allVi, FPVI_MEASURE_FILTER_FREQUENCY_DEF, VI.GetMeasureFilterFrequency(allVi), 0.0);
    VERBOSE_CHECK_EQUAL(allVi, VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(allVi));

    VERBOSE(VI.SetMeasureFilter(allVi, VI_FILTER_BYPASS, FloatM(-1000)));
    VERBOSE_CHECK_CLOSE(allVi, FPVI_MEASURE_FILTER_FREQUENCY_DEF, VI.GetMeasureFilterFrequency(allVi), 0.0);
    VERBOSE_CHECK_EQUAL(allVi, VI_FILTER_BYPASS, VI.GetMeasureFilterType(allVi));

    VERBOSE(VI.SetMeasureFilter(allVi, VI_FILTER_LOW_PASS, FloatM(1000)));
    VERBOSE_CHECK_CLOSE(allVi, FPVI_MEASURE_FILTER_FREQUENCY_DEF, VI.GetMeasureFilterFrequency(allVi), 0.0);
    VERBOSE_CHECK_EQUAL(allVi, VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(allVi));
    
    subTestHeader("SetMeasureFilter(PinML, VIFilterTypeS, FloatM1D)", 3);
    // Test the FloatM1D version on the first four channels
    PinML const pins("pin1ah+pin2ah+pin3ah+pin4ah");
    PinML const pinsAndPorts("vi1+vi2+vi3+vi4");
    VERBOSE(VI.SetMeasureFilter(pins, VI_FILTER_BYPASS, FloatM1D(pins.GetNumPins(), 0)));
    VERBOSE_CHECK_CLOSE(allVi, FPVI_MEASURE_FILTER_FREQUENCY_DEF, VI.GetMeasureFilterFrequency(allVi), 0.0);
    VERBOSE_CHECK_EQUAL(pinsAndPorts, VI_FILTER_BYPASS, VI.GetMeasureFilterType(pinsAndPorts));
    VERBOSE_CHECK_EQUAL(allVi-pinsAndPorts, VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(allVi-pinsAndPorts));

    VERBOSE(VI.SetMeasureFilter(allVi, VI_FILTER_LOW_PASS, FloatM1D(allVi.GetNumPins(), 1000)));
    VERBOSE_CHECK_CLOSE(allVi, FPVI_MEASURE_FILTER_FREQUENCY_DEF, VI.GetMeasureFilterFrequency(allVi), 0.0);
    VERBOSE_CHECK_EQUAL(allVi, VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(allVi));

    subTestHeader("SetMeasureFilter() Check Register", 3);
    // The VI_FILTER_TYPE affects CH_MMODE in measureAvgSamplesSetup()
    // Default: VI_FILTER_LOW_PASS
    // VI_FILTER_LOW_PASS == CH_MMODE_FILTER_DIR_RESET(0), VI_FILTER_BYPASS == FILTER_OUT(1)
    constexpr unsigned CH_MMODE_FILTER_DIR_FILTER_OUT(1);
    constexpr unsigned userSamples(10);
    FloatM1D resultM1D;
    VERBOSE(VI.SetMeasureSamples(allVi, userSamples)); // Need to set samples > 1 to update CH_MDLY in VI.MeasureVAverage()
    VERBOSE(VI.SetMeasureFilter(allVi, VI_FILTER_BYPASS, FloatM1D(allVi.GetNumPins(), 0)));
    FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_FILTER_DIR, CH_MMODE_FILTER_DIR_OFFSET, CH_MMODE_FILTER_DIR_RESET);
    VERBOSE(VI.MeasureVAverage(allVi, resultM1D, floatM1Dvoid)); // Need to call to reg.write cached value above
    FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_FILTER_DIR, CH_MMODE_FILTER_DIR_OFFSET, CH_MMODE_FILTER_DIR_FILTER_OUT);

    // restore to default
    VERBOSE(VI.SetMeasureFilter(allVi, VI_FILTER_LOW_PASS, FloatM1D(allVi.GetNumPins(), 0)));
    FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_FILTER_DIR, CH_MMODE_FILTER_DIR_OFFSET, CH_MMODE_FILTER_DIR_FILTER_OUT);
    VERBOSE(VI.SetMeasureSamples(allVi, FPVI_MEASURE_SAMPLES_DEF));
    VERBOSE(VI.MeasureVAverage(allVi, resultM1D, floatM1Dvoid)); // Need to call to reg.write cached value above
    FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_FILTER_DIR, CH_MMODE_FILTER_DIR_OFFSET, CH_MMODE_FILTER_DIR_RESET);
  }

  subTestHeader("SetMeasureIRange");
  {
    struct TestSetMeasureIRange {
      const double setVal;
      const double getVal;
    };

    std::vector<TestSetMeasureIRange> const testIRanges {
      {0.0, 0.000005}, // FPVI_RANGE_5UA
      {0.000005, 0.000005},
      {0.000006, 0.00005}, // FPVI_RANGE_50UA
      {0.00005, 0.00005},
      {0.00006, 0.0005}, // FPVI_RANGE_500UA
      {0.0005, 0.0005},
      {0.0006, 0.005}, // FPVI_RANGE_5MA
      {0.005, 0.005},
      {0.006, 0.05}, // FPVI_RANGE_50MA
      {0.05, 0.05},
      {0.06, 0.5}, // FPVI_RANGE_500MA
      {0.5, 0.5},
      {0.6, 5.0}, // FPVI_RANGE_5UA
      {5.0, 5.0}
    };

    subTestHeader("SetMeasureIRange(PinML, FloatM)", 3);
    VERBOSE(VI.ForceV(allVi, 25)); //TODO: SetMeasureIRange needs to be in forceV or it does nothing 
    for (auto const &testIRange : testIRanges) {
      VERBOSE(VI.SetMeasureIRange(allVi, FloatM(testIRange.setVal)));
      VERBOSE_CHECK_CLOSE(allVi, testIRange.getVal, VI.GetMeasureIRange(allVi), 0.0);
    }

    subTestHeader("SetMeasureIRange(PinML, FloatM1D)", 3);
    int const numPins(allVi.GetNumPins());
    for (auto const &testIRange : testIRanges) {
      VERBOSE(VI.SetMeasureIRange(allVi, FloatM1D(numPins, testIRange.setVal)));
      VERBOSE_CHECK_CLOSE(allVi, testIRange.getVal, VI.GetMeasureIRange(allVi), 0.0);
    }

    // Restore to default
    VERBOSE(VI.SetMeasureIRange(allVi, FPVI_IRANGE_DEF));
  }

  subTestHeader("SetMeasureMethod");
  {
    subTestHeader("SetMeasureMethod(MeasureMethodS)", 3);
    // Testing with MEASURE_PARALLEL last to set back to default value
    VERBOSE(VI.SetMeasureMethod(MEASURE_SERIAL));
    VERBOSE_CHECK_EQUAL(MEASURE_SERIAL, VI.GetMeasureMethod());
    VERBOSE(VI.SetMeasureMethod(MEASURE_PARALLEL));
    VERBOSE_CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
  }

  subTestHeader("GetMeasureMode");
  { /* TODO VI.GetMeasureMode() is only set through VI.StartMeasure() and VI.StartMeasureDiff()
     * and they must be implemented before the cache is set
    PinML const pins1("vi1+vi2+vi3+vi4");
    PinML const pins2("vi5+vi6+vi7+vi8");
    PinML const pins12(pins1+pins2);

    VIMeasureModeM1D expMeasModeM1D(pins12.GetNumPins(), VI_MEASURE_AVERAGE);
    const unsigned numPins1(pins1.GetNumPins());
    for (unsigned idx(0); idx < numPins1; ++idx) {
      VERBOSE(VI.StartMeasure(pins12[idx], VI_MEASURE_V, VI_MEASURE_SAMPLES));
      expMeasModeM1D.SetValue(idx, VI_MEASURE_SAMPLES);
    }
    VERBOSE_CHECK_EQUAL(pins12, expMeasModeM1D, VI.GetMeasureMode(pins12));

    // Restore to default
    VERBOSE(VI.StartMeasure(pins12, VI_MEASURE_V, VI_MEASURE_AVERAGE));
    */
  }

  subTestHeader("SetMeasureSamples");
  { 
    subTestHeader("SetMeasureSamples(PinML, UnsignedM)", 3);
    // only selected pins have measure samples changed
    // pin group here is also channel group, claim that only selected channels have measure sample changed.
    PinML const pins1("vi1+vi2+vi3+vi4");
    PinML const pins2("vi5+vi6+vi7+vi8");
    PinML const pins12(pins1+pins2);
    UnsignedM samplesM(100);

    VERBOSE(VI.SetMeasureSamples(pins1, samplesM));
    VERBOSE_CHECK_EQUAL(pins1, samplesM, VI.GetMeasureSamples(pins1));
    VERBOSE_CHECK_EQUAL(pins2, FPVI_MEASURE_SAMPLES_DEF, VI.GetMeasureSamples(pins2));

    subTestHeader("SetMeasureSamples(PinML, UnsignedM1D)", 3);
    UnsignedM1D expSamplesM1D(pins12.GetNumPins(), FPVI_MEASURE_SAMPLES_DEF);
    const unsigned numPins1(pins1.GetNumPins());
    for (unsigned idx(0); idx < numPins1; ++idx) {
      expSamplesM1D.SetValue(idx, samplesM);
    }
    VERBOSE_CHECK_EQUAL(pins12, expSamplesM1D, VI.GetMeasureSamples(pins12));

    // Restore to default
    VERBOSE(VI.SetMeasureSamples(pins1, FPVI_MEASURE_SAMPLES_DEF));

    subTestHeader("SetMeasureSamples() Check Register", 3);
    // The samples affect CH_MMODE in measureAvgSamplesSetup()
    // Default: 1
    constexpr unsigned userSamples(10);
    FloatM1D resultM1D;
    if (isAllPinsFPVI(allVi)) {
      VERBOSE(VI.Gate(allVi, VI_GATE_ON));
    }
    VERBOSE(VI.SetMeasureSamples(allVi, userSamples));
    FPVI_CHECK_REGISTER(allVi, CH_MSMPL, CH_MSMPL_VAL, CH_MSMPL_VAL_OFFSET, FPVI_MEASURE_SAMPLES_MIN);
    VERBOSE(VI.MeasureVAverage(allVi, resultM1D, floatM1Dvoid)); // Need to call to reg.write cached value above
    FPVI_CHECK_REGISTER(allVi, CH_MSMPL, CH_MSMPL_VAL, CH_MSMPL_VAL_OFFSET, userSamples);

    // restore to default
    VERBOSE(VI.SetMeasureSamples(allVi, FPVI_MEASURE_SAMPLES_MIN));
    FPVI_CHECK_REGISTER(allVi, CH_MSMPL, CH_MSMPL_VAL, CH_MSMPL_VAL_OFFSET, userSamples);
    VERBOSE(VI.MeasureVAverage(allVi, resultM1D, floatM1Dvoid)); // Need to call to reg.write cached value above
    FPVI_CHECK_REGISTER(allVi, CH_MSMPL, CH_MSMPL_VAL, CH_MSMPL_VAL_OFFSET, FPVI_MEASURE_SAMPLES_MIN);
  }

  subTestHeader("SetMeasureVRange");
  {
    struct TestSetMeasureVRange {
      const double   setVal;
      const double   getVal;
      const unsigned expRangeReg;
    };

    std::vector<TestSetMeasureVRange> const testVRanges {
      {0.0, 1.0, 6}, // FPVI_RANGE_1V
      {1.0, 1.0, 6},
      {1.1, 2.5, 7}, // FPVI_RANGE_2P5V
      {2.5, 2.5, 7},
      {2.6, 5.0, 3}, // FPVI_RANGE_5V
      {5.0, 5.0, 3},
      {5.1, 10.0, 2}, // FPVI_RANGE_10V
      {10.0, 10.0, 2},
      {10.1, 25.0, 1}, // FPVI_RANGE_25V
      {25.0, 25.0, 1},
      {25.1, 60.0, 0}, // FPVI_RANGE_60V
      {60.0, 60.0, 0}
    };

    subTestHeader("SetMeasureVRange(PinML, FloatM)", 3);
    for (auto const &testVRange : testVRanges) {
      VERBOSE(VI.SetMeasureVRange(allVi, FloatM(testVRange.setVal)));
      VERBOSE_CHECK_CLOSE(allVi, testVRange.getVal, VI.GetMeasureVRange(allVi), 0.0);
    }

    subTestHeader("SetMeasureVRange(PinML, FloatM1D)", 3);
    int const numPins(allVi.GetNumPins());
    for (auto const &testVRange : testVRanges) {
      VERBOSE(VI.SetMeasureVRange(allVi, FloatM1D(numPins, testVRange.setVal)));
      VERBOSE_CHECK_CLOSE(allVi, testVRange.getVal, VI.GetMeasureVRange(allVi), 0.0);
    }

    subTestHeader("SetMeasureVRange() Check Register", 3);
    // The VRange affects CH_MMODE in measureAvgSamplesSetup()
    // Default: 60V
    constexpr unsigned CH_MMODE_MEAS_GAIN_DEF(0);
    FloatM1D resultM1D;
    for (auto const &testVRange : testVRanges) {
      VERBOSE(VI.SetMeasureVRange(allVi, FloatM(testVRange.setVal)));
      FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, CH_MMODE_MEAS_GAIN_DEF);
      VERBOSE(VI.MeasureVAverage(allVi, resultM1D, floatM1Dvoid)); // Need to call to reg.write cached value above
      FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, testVRange.expRangeReg);

      // restore to default
      VERBOSE(VI.SetMeasureVRange(allVi, FPVI_MVRANGE_DEF));
      FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, testVRange.expRangeReg);
      VERBOSE(VI.MeasureVAverage(allVi, resultM1D, floatM1Dvoid)); // Need to call to reg.write cached value above
      FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, CH_MMODE_MEAS_GAIN_DEF);
    }
  }

  subTestHeader("SetSamplesAverageCount");
  {
    // There is no default set in QFVI, only the CHECK_EQUAL works to check UTL_VOID_VALUE
    subTestHeader("SetSamplesAverageCount(PinML, UnsignedM)", 3);
    CHECK_EQUAL(UTL_VOID_VALUE, VI.GetSamplesAverageCount(allVi));

    VERBOSE(VI.SetSamplesAverageCount(allVi, UnsignedM(1))); // noop
    CHECK_EQUAL(UTL_VOID_VALUE, VI.GetSamplesAverageCount(allVi));

    subTestHeader("SetSamplesAverageCount(PinML, UnsignedM1D)", 3);
    int const numPins(allVi.GetNumPins());
    VERBOSE(VI.SetSamplesAverageCount(allVi, UnsignedM1D(numPins, 1))); // noop
    CHECK_EQUAL(UTL_VOID_VALUE, VI.GetSamplesAverageCount(allVi));
  }

  subTestHeader("InitializeMeasure");
  {
    const PinML &testPins(allVi);
    const PinML partInitPins("vi1+vi3"); // pins for first VI.InitializeMeasure

    const VI_FILTER_TYPE userFilterType(VI_FILTER_BYPASS);
    const VI_MEASURE_TYPE userMeasType(VI_MEASURE_I);
    const VI_MEASURE_MODE userMeasMode(VI_MEASURE_SAMPLES);
    constexpr double userInvalidMeasValue(999.0);
    constexpr double userFrequency(10000.0);
    constexpr double userFVRange(10.0);
    constexpr double userFIRange(50.0e-3);
    constexpr double userMVRange(10.0);
    constexpr double userMIRange(50.0e-3);
    constexpr unsigned userMeasSamples(3);
    constexpr unsigned userNumAvgSamples(1);
    constexpr double userMeasDelay(66.6e-6);

    constexpr unsigned userFmodeIRange(4); // MIRange = 50mA
    constexpr unsigned userGateOffMeasType(1); // VI_MEASURE_I
    constexpr unsigned userMmodeMeasGain(2); // MVRange = 10V
    constexpr unsigned userMmodeFilterDir(1); // VI_FILTER_BYPASS, filter out

    constexpr unsigned initFmodeIRange(6); // MIRange = 5.0A
    constexpr unsigned initGateOffMeasType(CH_GATE_OFF_MEAS_TYPE_SEL_RESET); // VI_MEASURE_V
    constexpr unsigned initMmodeMeasGain(CH_MMODE_MEAS_GAIN_RESET); // MVRange = 60V
    constexpr unsigned initMmodeFilterDir(CH_MMODE_FILTER_DIR_RESET); // VI_FILTER_LOW_PASS, filter in

    auto checkUserValues = [&] (const PinML &pins) {
      IMPORT_UT_CONTEXT();
      // TODO: uncomment if VI.StartMeasure is implemented
      // VERBOSE_CHECK_CLOSE(pins, userMIRange, VI.GetMeasureIRange(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, userInvalidMeasValue, VI.GetInvalidMeasureValue(pins), 0.0);
      VERBOSE_CHECK_EQUAL(pins, userMeasSamples, VI.GetMeasureSamples(pins));
      VERBOSE_CHECK_CLOSE(pins, userMeasDelay, VI.GetMeasureDelay(pins), 0.0);
      // VERBOSE_CHECK_EQUAL(pins, userMeasType, VI.GetMeasureType(pins));
      // VERBOSE_CHECK_EQUAL(pins, userFilterType, VI.GetMeasureFilterType(pins));

      // FPVI_CHECK_REGISTER(pins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, userFmodeIRange);
      // FPVI_CHECK_REGISTER(pins, CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL, CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET, userGateOffMeasType);
      // FPVI_CHECK_REGISTER(pins, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, userMmodeMeasGain); //Will not be set in Measure I mode
      // FPVI_CHECK_REGISTER(pins, CH_MMODE, CH_MMODE_FILTER_DIR, CH_MMODE_FILTER_DIR_OFFSET, userMmodeFilterDir);
    };

    auto checkInitValues = [&] (const PinML &pins, const int stackMultiplier = 1) {
      IMPORT_UT_CONTEXT();
      const int multiplier = isAllPinsFPVI(pins) ? stackMultiplier : 1;
      VERBOSE_CHECK_CLOSE(pins, FPVI_MVRANGE_DEF * multiplier, VI.GetMeasureVRange(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 0.0);
      VERBOSE_CHECK_EQUAL(pins, FPVI_MEASURE_SAMPLES_DEF, VI.GetMeasureSamples(pins));
      VERBOSE_CHECK_CLOSE(pins, (isAllPinsFPVI(pins)) ? FPVI_SAMPLE_PERIOD_DEF : QFVI_SAMPLE_PERIOD_MINIMUM_R, VI.GetMeasureDelay(pins), 0.0);
      VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_V, VI.GetMeasureType(pins));
      VERBOSE_CHECK_EQUAL(pins, VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));

      FPVI_CHECK_REGISTER(pins, CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL, CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET, initGateOffMeasType);
      FPVI_CHECK_REGISTER(pins, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, initMmodeMeasGain);
      FPVI_CHECK_REGISTER(pins, CH_MMODE, CH_MMODE_FILTER_DIR, CH_MMODE_FILTER_DIR_OFFSET, initMmodeFilterDir);
    };

    VERBOSE(VI.SetInvalidMeasureValue(testPins, userInvalidMeasValue));
    VERBOSE(VI.SetClampsV(testPins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF)); // Need to set clamps for ForceI
    VERBOSE(VI.ForceI(testPins, userFIRange)); // VI_FORCE_I, not init FIRange/MIRange
    VERBOSE(VI.SetMeasureFilter(testPins, userFilterType, userFrequency));
    VERBOSE(VI.SetMeasureDelay(testPins, userMeasDelay));
    VERBOSE(VI.SetMeasureSamples(testPins, userMeasSamples));
    if (isAllPinsFPVI(testPins)) {
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    }
    VERBOSE(VI.SetMeasureVRange(testPins, userMVRange));
    VERBOSE(VI.StartMeasure(testPins, userMeasType, userMeasMode, userMIRange, userMeasSamples, userMeasDelay, userNumAvgSamples));
    checkUserValues(testPins);

    subTestHeader("VI.InitializeMeasure() for partial pins/channels", 3);
    const PinML otherPins(testPins - partInitPins);
    VERBOSE(VI.InitializeMeasure(partInitPins));
    checkUserValues(otherPins);
    VERBOSE_CHECK_CLOSE(testPins, userMIRange, VI.GetMeasureIRange(testPins), 0.0);
    FPVI_CHECK_REGISTER(testPins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, userFmodeIRange);
    checkInitValues(partInitPins);

    VERBOSE(VI.ForceV(testPins, userFVRange)); // VI_FORCE_V, init FIRange/MIRange
    subTestHeader("VI.InitializeMeasure() for all pins/channels", 3);
    VERBOSE(VI.InitializeMeasure(testPins));
    checkInitValues(testPins);
    VERBOSE_CHECK_CLOSE(testPins, FPVI_CURRENT_MAX, VI.GetMeasureIRange(testPins), 0.0);
    FPVI_CHECK_REGISTER(testPins, CH_FMODE, CH_FMODE_I_RANGE, CH_FMODE_I_RANGE_OFFSET, initFmodeIRange);

    // pre-condition, 
    // gang/stack master + non-gang channels = {1,5,7,8}
    // gang/stack slave channels = {2,3,4,6}
    const PinML gangstackPins("pin1ah"); // Gang 2 Stack 2
    const PinML gangPins("pin5ah"); // Gang 2
    const PinML masterPins(gangstackPins + gangPins); // gang master pins (port AH)
    const PinML gangStackChanPins("vi1");
    const PinML gangChanPins("vi5");
    const PinML masterChanPins(gangStackChanPins + gangChanPins); // gang master pins (channel ports)
    const PinML slaveChanPins("vi2+vi3+vi4+vi6");
    const PinML otherChanPins("vi7+vi8");
    constexpr double userConfigV(FPVI_VOLTAGE_MAX / 2);
    constexpr double userConfigI(2.5); // source up to 2.5A per channel

    VERBOSE(VI.SetConfig(gangstackPins, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX * 2)); // Gang 2 Stack 2
    VERBOSE(VI.SetConfig(gangPins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 2)); // Gang 2

    VERBOSE(VI.SetInvalidMeasureValue(masterPins, userInvalidMeasValue));
    VERBOSE(VI.SetMeasureFilter(masterPins, userFilterType, userFrequency));
    VERBOSE(VI.SetMeasureDelay(masterPins, userMeasDelay));
    VERBOSE(VI.SetMeasureSamples(masterPins, userMeasSamples));
    VERBOSE(VI.SetMeasureVRange(masterPins, userMVRange));
    if (isAllPinsFPVI(masterPins)) {
      VERBOSE(VI.Gate(masterPins, VI_GATE_ON));
    }
    VERBOSE(VI.StartMeasure(masterPins, userMeasType, userMeasMode, userMIRange, userMeasSamples, userMeasDelay, userNumAvgSamples));
    checkUserValues(masterPins);

    subTestHeader("VI.InitializeMeasure() for ch1, which is gang 2 stack 2", 3);
    {
      VERBOSE(VI.InitializeMeasure(gangstackPins));
      checkInitValues(otherChanPins);
      checkInitValues(gangstackPins, 2);
      VERBOSE_CHECK_CLOSE(gangstackPins, FPVI_CURRENT_MAX * 2, VI.GetMeasureIRange(gangstackPins), 0.0);
      VERBOSE_CHECK_CLOSE(gangstackPins, FPVI_CURRENT_MAX * 2, VI.GetForceIRange(gangstackPins), 0.0);
      checkUserValues(masterPins - gangstackPins);
    }

    subTestHeader("VI.InitializeMeasure() for ch5, which is gang 2", 3);
    {
      VERBOSE(VI.InitializeMeasure(gangPins));
      checkInitValues(otherChanPins);
      checkInitValues(gangstackPins, 2);
      checkInitValues(gangPins);
      checkUserValues(masterPins - gangstackPins - gangPins);
    }

    subTestHeader("VI.InitializeMeasure() for all pins/channels");
    VERBOSE(VI.InitializeMeasure(masterChanPins + otherChanPins));
    checkInitValues(gangChanPins + otherChanPins);
    checkInitValues(gangstackPins, 2);

    // restore
    VERBOSE(VI.SetConfigIndependent(masterPins));
  }

  subTestHeader("Scalar test of VI.MeasureVAverage()");
  VERBOSE(VI.SetInvalidMeasureValue(allVi, INVALID_MEASURE_VALUE));
  VERBOSE(VI.SetMeasureSamples     (allVi, 1));
  VERBOSE(VI.SetMeasureDelay       (allVi, floatM1Dvoid));
  // VERBOSE(VI.SetMeasureVRange      (allVi, 60_V));

  VERBOSE(VI.Gate(allVi, VI_GATE_ON));

  if (isAllPinsFPVI(allVi)){ //TODO: intermittent fails in fpvix when calling VI.MeasureIAverage "Qfvi First Average Measure Tag Error. (Reading empty FIFO ?)"
    FloatM1D resultM1D;
    VERBOSE(VI.MeasureVAverage(allVi, resultM1D, floatM1Dvoid));
    VERBOSE_CHECK_EQUAL(allVi, VI_MEASURE_V, VI.GetMeasureType(allVi));
    VERBOSE_CHECK_EQUAL(allVi, VI_MEASURE_AVERAGE, VI.GetMeasureMode(allVi));
    FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_MEAS_MODE, CH_MMODE_MEAS_MODE_OFFSET, 0);
    FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, 0);
    FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_FILTER_DIR, CH_MMODE_FILTER_DIR_OFFSET, 0);
    FPVI_CHECK_REGISTER(allVi, CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL, CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET, 0);
    FPVI_CHECK_REGISTER(allVi, CH_MSMPL, CH_MSMPL_VAL, CH_MSMPL_VAL_OFFSET, 1);
    FPVI_CHECK_REGISTER(allVi, MSMPL_REQ, MSMPL_REQ_ARM, MSMPL_REQ_ARM_OFFSET, 1);
    // FPVI_CHECK_REGISTER(allVi, CH_MDLY, CH_MDLY_INTERVAL, CH_MDLY_INTERVAL_OFFSET, 0); // This is not set when numsamples = 1
  }

  subTestHeader("VI.MeasureVAverage() by sub-channels");
  if (isAllPinsFPVI(allVi)){ //TODO: intermitent fails in fpvix when calling VI.MeasureIAverage "Qfvi First Average Measure Tag Error. (Reading empty FIFO ?)"
    const int numPins(allVi.GetNumPins());
    VIMeasureTypeM1D measTypeExpM1D(numPins, VI_MEASURE_I);
    VIMeasureModeM1D measModeExpM1D(numPins, VI_MEASURE_SAMPLES);
    FloatM1D resultM1D;
    FloatM2D resultM2D;
    VERBOSE(VI.MeasureISamples(allVi, resultM2D, floatM1Dvoid));
    for (int pdx(0); pdx < numPins; ++pdx) {
      if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
        measTypeExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = VI_MEASURE_V;
        measModeExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = VI_MEASURE_AVERAGE;
      }
      VERBOSE(VI.MeasureVAverage(allVi[pdx], resultM1D, floatM1Dvoid));
      VERBOSE_CHECK_EQUAL(allVi, measTypeExpM1D, VI.GetMeasureType(allVi));
      VERBOSE_CHECK_EQUAL(allVi, measModeExpM1D, VI.GetMeasureMode(allVi));
    }
  }

  subTestHeader("VI.MeasureVAverage() with ganging configuration");
  if (isAllPinsFPVI(allVi)){ //TODO: intermitent fails in fpvix when calling VI.MeasureIAverage "Qfvi First Average Measure Tag Error. (Reading empty FIFO ?)"
    FloatM2D resultM2D;
    VERBOSE(VI.MeasureISamples(viah, resultM2D, floatM1Dvoid));

    FloatM1D resultM1D;
    const PinML affectedStackedPins("pin1ah+pin3ah");
    const PinML otherPins("pin2ah+pin4ah+pin5ah+pin6ah+pin7ah+pin8ah");
    VERBOSE(VI.SetConfig(pin1ah, 120_V, 10_A)); // gang2 stack2
    VERBOSE(VI.Gate(pin1ah, VI_GATE_ON)); // restore gate state
    VERBOSE(VI.MeasureVAverage(pin1ah, resultM1D, floatM1Dvoid));
    VERBOSE_CHECK_EQUAL(affectedStackedPins, VI_MEASURE_V, VI.GetMeasureType(affectedStackedPins));
    VERBOSE_CHECK_EQUAL(viah - affectedStackedPins, VI_MEASURE_I, VI.GetMeasureType(viah - affectedStackedPins));
    VERBOSE_CHECK_EQUAL(affectedStackedPins, VI_MEASURE_AVERAGE, VI.GetMeasureMode(affectedStackedPins));
    VERBOSE_CHECK_EQUAL(viah - affectedStackedPins, VI_MEASURE_SAMPLES, VI.GetMeasureMode(viah - affectedStackedPins)); // TODO enable when implemented
    FPVI_CHECK_REGISTER(affectedStackedPins, CH_MMODE, CH_MMODE_MEAS_MODE, CH_MMODE_MEAS_MODE_OFFSET, 0);
    FPVI_CHECK_REGISTER(affectedStackedPins, CH_MMODE, CH_MMODE_FILTER_DIR, CH_MMODE_FILTER_DIR_OFFSET, 0);
    FPVI_CHECK_REGISTER(affectedStackedPins, CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL, CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET, 0);
    FPVI_CHECK_REGISTER(otherPins, CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL, CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET, 1); // Only measure mode regVal is changed, the rest remains the same.
    FPVI_CHECK_REGISTER(affectedStackedPins, CH_MSMPL, CH_MSMPL_VAL, CH_MSMPL_VAL_OFFSET, 1);
    FPVI_CHECK_REGISTER(affectedStackedPins, MSMPL_REQ, MSMPL_REQ_ARM, MSMPL_REQ_ARM_OFFSET, 1);
    // FPVI_CHECK_REGISTER(affectedStackedPins, CH_MDLY, CH_MDLY_INTERVAL, CH_MDLY_INTERVAL_OFFSET, 0); // This is not set when numsamples = 1
    VERBOSE(VI.SetConfigIndependent(pin1ah));
  }

  subTestHeader("Scalar test of VI.MeasureIAverage()");
  if (isAllPinsFPVI(allVi)){ //TODO: intermitent fails in fpvix when calling VI.MeasureIAverage "Qfvi First Average Measure Tag Error. (Reading empty FIFO ?)"
    FloatM1D resultM1D;
    VERBOSE(VI.Gate(allVi, VI_GATE_ON)); // restore gate state
    VERBOSE(VI.MeasureIAverage(allVi, resultM1D, floatM1Dvoid));
    VERBOSE_CHECK_EQUAL(allVi, VI_MEASURE_I, VI.GetMeasureType(allVi));
    VERBOSE_CHECK_EQUAL(allVi, VI_MEASURE_AVERAGE, VI.GetMeasureMode(allVi));
    FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_MEAS_MODE, CH_MMODE_MEAS_MODE_OFFSET, 0);
    FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_FILTER_DIR, CH_MMODE_FILTER_DIR_OFFSET, 0);
    FPVI_CHECK_REGISTER(allVi, CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL, CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET, 1);
    FPVI_CHECK_REGISTER(allVi, CH_MSMPL, CH_MSMPL_VAL, CH_MSMPL_VAL_OFFSET, 1);
    FPVI_CHECK_REGISTER(allVi, MSMPL_REQ, MSMPL_REQ_ARM, MSMPL_REQ_ARM_OFFSET, 1);
    // FPVI_CHECK_REGISTER(allVi, CH_MDLY, CH_MDLY_INTERVAL, CH_MDLY_INTERVAL_OFFSET, 0); // This is not set when numsamples = 1
  }

  subTestHeader("VI.MeasureIAverage() by sub-channels");
  if (isAllPinsFPVI(allVi)){ //TODO: intermitent fails in fpvix when calling VI.MeasureIAverage "Qfvi First Average Measure Tag Error. (Reading empty FIFO ?)"
    const int numPins(allVi.GetNumPins());
    VIMeasureTypeM1D measTypeExpM1D(numPins, VI_MEASURE_V);
    VIMeasureModeM1D measModeExpM1D(numPins, VI_MEASURE_SAMPLES);
    FloatM1D resultM1D;
    FloatM2D resultM2D;
    VERBOSE(VI.MeasureVSamples(allVi, resultM2D, floatM1Dvoid));
    for (int pdx(0); pdx < numPins; ++pdx) {
      if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
        measTypeExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = VI_MEASURE_I;
        measModeExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = VI_MEASURE_AVERAGE;
      }
      VERBOSE(VI.MeasureIAverage(allVi[pdx], resultM1D, floatM1Dvoid));
      VERBOSE_CHECK_EQUAL(allVi, measTypeExpM1D, VI.GetMeasureType(allVi));
      VERBOSE_CHECK_EQUAL(allVi, measModeExpM1D, VI.GetMeasureMode(allVi));
    }
  }

  subTestHeader("VI.MeasureIAverage() with ganging configuration");
  if (isAllPinsFPVI(allVi)){ //TODO: intermitent fails in fpvix when calling VI.MeasureIAverage "Qfvi First Average Measure Tag Error. (Reading empty FIFO ?)"
    FloatM2D resultM2D;
    VERBOSE(VI.MeasureVSamples(viah, resultM2D, floatM1Dvoid));

    FloatM1D resultM1D;
    const PinML affectedGangedPins("pin1ah+pin2ah");
    const PinML otherPins(viah - affectedGangedPins);
    VERBOSE(VI.SetConfig(pin1ah, 120_V, 10_A)); // gang2 stack2
    VERBOSE(VI.Gate(pin1ah, VI_GATE_ON)); // restore gate state
    VERBOSE(VI.MeasureIAverage(pin1ah, resultM1D, floatM1Dvoid));
    VERBOSE_CHECK_EQUAL(affectedGangedPins, VI_MEASURE_I, VI.GetMeasureType(affectedGangedPins));
    VERBOSE_CHECK_EQUAL(viah - affectedGangedPins, VI_MEASURE_V, VI.GetMeasureType(viah - affectedGangedPins));
    VERBOSE_CHECK_EQUAL(affectedGangedPins, VI_MEASURE_AVERAGE, VI.GetMeasureMode(affectedGangedPins));
    VERBOSE_CHECK_EQUAL(viah - affectedGangedPins, VI_MEASURE_SAMPLES, VI.GetMeasureMode(viah - affectedGangedPins));
    FPVI_CHECK_REGISTER(affectedGangedPins, CH_MMODE, CH_MMODE_MEAS_MODE, CH_MMODE_MEAS_MODE_OFFSET, 0);
    FPVI_CHECK_REGISTER(affectedGangedPins, CH_MMODE, CH_MMODE_FILTER_DIR, CH_MMODE_FILTER_DIR_OFFSET, 0);
    FPVI_CHECK_REGISTER(affectedGangedPins, CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL, CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET, 1);
    FPVI_CHECK_REGISTER(otherPins, CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL, CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET, 0); // Only measure mode regVal is changed, the rest remains the same.
    FPVI_CHECK_REGISTER(affectedGangedPins, CH_MSMPL, CH_MSMPL_VAL, CH_MSMPL_VAL_OFFSET, 1);
    FPVI_CHECK_REGISTER(affectedGangedPins, MSMPL_REQ, MSMPL_REQ_ARM, MSMPL_REQ_ARM_OFFSET, 1);
    // FPVI_CHECK_REGISTER(affectedGangedPins, CH_MDLY, CH_MDLY_INTERVAL, CH_MDLY_INTERVAL_OFFSET, 0); // This is not set when numsamples = 1
    VERBOSE(VI.SetConfigIndependent(pin1ah));
  }
  subTestHeader("startMeasure Test");
  {
    if (isAllPinsFPVI(allVi)) { //TODO: intermitent fails in fpvix when calling VI.MeasureIAverage "Qfvi First Average Measure Tag Error. (Reading empty FIFO ?)"
      const VI_MEASURE_TYPE measTypes[] = {VI_MEASURE_V, VI_MEASURE_I};
      const VI_MEASURE_MODE measModes[] = {VI_MEASURE_SAMPLES, VI_MEASURE_AVERAGE};
      const VI_CONNECT_MODE connModes[] = {VI_MODE_LOCAL, VI_MODE_REMOTE};
      VERBOSE(VI.Gate(allVi, VI_GATE_ON));
      VERBOSE(VI.ClearMeasurements(allVi));
      for (const VI_MEASURE_TYPE &measType :measTypes){
        for (const VI_MEASURE_MODE &measMode :measModes){
          VERBOSE(VI.Connect(viah, VI_TO_DUT, VI_MODE_VM));
          VERBOSE(VI.Gate(allVi, VI_GATE_OFF_LOZ));
          VERBOSE(VI.StartMeasure(allVi, measType, measMode));
          VERBOSE(VI.ClearMeasurements(allVi));

          VERBOSE(VI.Connect(viah, VI_TO_DUT, VI_MODE_VM));
          VERBOSE(VI.Gate(allVi, VI_GATE_OFF_HIZ));
          VERBOSE(VI.StartMeasure(allVi, measType, measMode));
          VERBOSE(VI.ClearMeasurements(allVi));

          // restore from VI_MODE_VM
          VERBOSE(VI.Connect(viah, VI_TO_DUT, VI_MODE_LOCAL));
          VERBOSE(VI.Gate(allVi, VI_GATE_ON));

          for (const VI_CONNECT_MODE &connMode : connModes) {
            VERBOSE(VI.Connect(viah, VI_TO_DUT, connMode));
            VERBOSE(VI.StartMeasure(allVi, measType, measMode));
            VERBOSE(VI.ClearMeasurements(allVi));
          }
        }
      }
    }

    const PinML trigpin("trigOutShared1");
    enum class TRIGGER {
      CPU,
      STEP,
      START
    };
    struct TestStartMeasureStruct{
      const PinML pins;
      const VI_MEASURE_TYPE type;
      const VI_MEASURE_MODE mode;
      const FloatM range;
      const UnsignedM samples;
      const FloatM delay;
      const TRIGGER trig;
    };
    const TestStartMeasureStruct tests[] =
    {
      {allVi, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5_A,    10,  10_usec, TRIGGER::CPU},
      {allVi, VI_MEASURE_I, VI_MEASURE_AVERAGE, 500_mA, 10,  10_usec, TRIGGER::CPU},
      {allVi, VI_MEASURE_I, VI_MEASURE_AVERAGE, 50_mA,  10,  10_usec, TRIGGER::CPU},
      {allVi, VI_MEASURE_I, VI_MEASURE_AVERAGE, 5_mA,   10,  10_usec, TRIGGER::CPU},
      {allVi, VI_MEASURE_I, VI_MEASURE_AVERAGE, 500_uA, 10,  10_usec, TRIGGER::CPU},
      {allVi, VI_MEASURE_I, VI_MEASURE_AVERAGE, 50_uA,  10,  10_usec, TRIGGER::CPU},
      {allVi, VI_MEASURE_I, VI_MEASURE_AVERAGE, 5_uA,   10,  10_usec, TRIGGER::CPU},
      {allVi, VI_MEASURE_V, VI_MEASURE_SAMPLES, 60_V,   10,  10_usec, TRIGGER::CPU},
      {allVi, VI_MEASURE_V, VI_MEASURE_AVERAGE, 60_V,   10,  10_usec, TRIGGER::CPU},
      {allVi, VI_MEASURE_V, VI_MEASURE_AVERAGE, 25_V,   10,  10_usec, TRIGGER::CPU},
      {allVi, VI_MEASURE_V, VI_MEASURE_AVERAGE, 10_V,   10,  10_usec, TRIGGER::CPU},
      {allVi, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5_V,    10,  10_usec, TRIGGER::CPU},
      {allVi, VI_MEASURE_V, VI_MEASURE_AVERAGE, 2.5_V,  10,  10_usec, TRIGGER::CPU},
      {allVi, VI_MEASURE_V, VI_MEASURE_AVERAGE, 1_V,    10,  10_usec, TRIGGER::CPU},
      {allVi, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5_V,    10,  5_usec,  TRIGGER::CPU},
      {allVi, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5_V,    100, 10_usec, TRIGGER::CPU},
      {allVi, VI_MEASURE_V, VI_MEASURE_SAMPLES, 5_V,    10,  10_usec, TRIGGER::STEP},
      {allVi, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5_V,    10,  10_usec, TRIGGER::STEP},
      {allVi, VI_MEASURE_V, VI_MEASURE_SAMPLES, 5_V,    10,  10_usec, TRIGGER::START},
      {allVi, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5_V,    10,  10_usec, TRIGGER::START},
    };

    UnitTestSetupObjects setupObjects("SyncTableBasic");
    VERBOSE_CHECK(setupObjects.Valid());

    for (const TestStartMeasureStruct &test :tests){
      if (test.trig != TRIGGER::CPU){
        VERBOSE(VI.ConnectMeasureTrigger(test.pins, (test.trig == TRIGGER::START) ? VI_TRIGGER_START : VI_TRIGGER_STEP, SyncRefTrigOutShared1ToallVi));
        VERBOSE(VI.ClearMeasurements(test.pins));
      }
      
      VERBOSE(VI.StartMeasure(test.pins, test.type, test.mode, test.range, test.samples, test.delay));

      if (test.trig != TRIGGER::CPU){
        VERBOSE(VI.DisconnectMeasureTrigger(test.pins, (test.trig == TRIGGER::START) ? VI_TRIGGER_START : VI_TRIGGER_STEP));
      }
    }

    //Register test
    VERBOSE(VI.ConnectMeasureTrigger(allVi, VI_TRIGGER_START, SyncRefTrigOutShared1ToallVi));
    VERBOSE(VI.StartMeasure(allVi, VI_MEASURE_V, VI_MEASURE_SAMPLES, 5_V, 100, 10_usec));
    FPVI_CHECK_REGISTER(allVi, CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL, CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET, 0x0);
    FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, 0x3);
    FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_FILTER_DIR, CH_MMODE_FILTER_DIR_OFFSET, 0x0);
    FPVI_CHECK_REGISTER(allVi, CH_MSMPL, CH_MSMPL_VAL, CH_MSMPL_VAL_OFFSET, 100);
    FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_MEAS_MODE, MEAS_GATE_MEAS_MODE_OFFSET, 0x0);
    FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_MEAS_SYNC_TRG_SEL_WE, MEAS_GATE_MEAS_SYNC_TRG_SEL_WE_OFFSET, 0x0);
    FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_MEAS_SYNC_TRG_SEL, MEAS_GATE_MEAS_SYNC_TRG_SEL_OFFSET, 0x0);
    FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_GATE_ON_MODE_WE, MEAS_GATE_GATE_ON_MODE_WE_OFFSET, 0x0);
    FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_GATE_ON_MODE, MEAS_GATE_GATE_ON_MODE_OFFSET, 0x0);
    FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_SYNC_TRG_SEL_WE, MEAS_GATE_SYNC_TRG_SEL_WE_OFFSET, 0x0);
    FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_SYNC_TRG_SEL, MEAS_GATE_SYNC_TRG_SEL_OFFSET, 0x0);
    FPVI_CHECK_REGISTER(allVi, CH_MDLY, CH_MDLY_INTERVAL, CH_MDLY_INTERVAL_OFFSET, 0xdf);
    VERBOSE(VI.Wait(allVi));
    VERBOSE(VI.StartMeasure(allVi, VI_MEASURE_I, VI_MEASURE_SAMPLES, 0.5_A, 50, 10_usec));
    FPVI_CHECK_REGISTER(allVi, CH_GATE_OFF, CH_GATE_OFF_MEAS_TYPE_SEL, CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET, 0x1);
    FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_FILTER_DIR, CH_MMODE_FILTER_DIR_OFFSET, 0x0);
    FPVI_CHECK_REGISTER(allVi, CH_MSMPL, CH_MSMPL_VAL, CH_MSMPL_VAL_OFFSET, 50);
    FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_MEAS_MODE, MEAS_GATE_MEAS_MODE_OFFSET, 0x0);
    FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_MEAS_SYNC_TRG_SEL_WE, MEAS_GATE_MEAS_SYNC_TRG_SEL_WE_OFFSET, 0x0);
    FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_MEAS_SYNC_TRG_SEL, MEAS_GATE_MEAS_SYNC_TRG_SEL_OFFSET, 0x0);
    FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_GATE_ON_MODE_WE, MEAS_GATE_GATE_ON_MODE_WE_OFFSET, 0x0);
    FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_GATE_ON_MODE, MEAS_GATE_GATE_ON_MODE_OFFSET, 0x0);
    FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_SYNC_TRG_SEL_WE, MEAS_GATE_SYNC_TRG_SEL_WE_OFFSET, 0x0);
    FPVI_CHECK_REGISTER(allVi, MEAS_GATE, MEAS_GATE_SYNC_TRG_SEL, MEAS_GATE_SYNC_TRG_SEL_OFFSET, 0x0);
    FPVI_CHECK_REGISTER(allVi, CH_MDLY, CH_MDLY_INTERVAL, CH_MDLY_INTERVAL_OFFSET, 0xdf);
    VERBOSE(VI.Wait(allVi));
    if(isAllPinsFPVI(allVi)){//Fpvix attempts to read from an empty fifo
      FloatM2D resultM2D;
      VERBOSE(VI.ReadMeasureSamples(allVi, resultM2D, static_cast<FloatM>(UTL_VOID)));
      FloatM1D resultM1D;
      VERBOSE(VI.ReadMeasureAverage(allVi, resultM1D, static_cast<FloatM>(UTL_VOID)));
    }
    VERBOSE(VI.DisconnectMeasureTrigger(allVi, VI_TRIGGER_START));
  }

  subTestHeader("RestoreDefault");
  {
    VERBOSE(VI.Gate(allVi, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Initialize(allVi));
  }

  subTestHeader("ClearMeasurements");
  for (int pdx(0); pdx < allVi.GetNumPins(); ++pdx) {
    VERBOSE(VI.ClearMeasurements(allVi[pdx]));
    FPVI_CHECK_REGISTER(allVi[pdx], CH_CSR1, CH_CSR1_SAMPLE_ST, CH_CSR1_SAMPLE_ST_OFFSET, 1);
    FPVI_CHECK_REGISTER(allVi[pdx], CH_CSR1, CH_CSR1_MEAS_ERR, CH_CSR1_MEAS_ERR_OFFSET, 1);
  }
}

TEST(TestMeasureGang)
{
  PrintTestName(IsTestMeasureGang);

  subTestHeader("SetMeasureRange");

  const double lsb500MA = 0.5693/0xFFF/2;
  const double lsb50MA = 0.05693/0xFFF/2;
  const double lsb5MA = 0.005693/0xFFF/2;
  const double lsb500UA = 0.00056364/0xFFF/2;
  const double lsb50UA = 0.000056364/0xFFF/2;
  const double lsb5UA = 0.0000056364/0xFFF/2;
  const double lsb60V(62.53/0xFFF/2);

  struct RangeTest {
    const char*  pins;
    const double iRange;
    const double expIRange;
    const double vRange;
    const double expVRange;
  };

  std::vector<RangeTest> const testsRange {
    //Testing Ganging
    //pins     iRange           expIRange  vRange       expVRange
    {"pin1ah", 0.0,             0.000005,  0.0,         1.0},
    {"pin1ah", 0.000005,        0.000005,  1.0,         1.0},
    {"pin1ah", 0.000005+lsb5UA, 0.00005,   1.0+lsb60V,  2.5},
    {"pin1ah", 0.00005,         0.00005,   2.5,         2.5},
    {"pin1ah", 0.00005+lsb50UA, 0.0005,    2.5+lsb60V,  5.0},
    {"pin1ah", 0.0005,          0.0005,    5.0,         5.0},
    {"pin1ah", 0.0005+lsb5UA,   0.005,     5.0+lsb60V,  10.0},
    {"pin1ah", 0.005,           0.005,     10.0,        10.0},
    {"pin1ah", 0.005+lsb5MA,    0.05,      10.0+lsb60V, 25.0},
    {"pin1ah", 0.05,            0.05,      25.0,        25.0},
    {"pin1ah", 0.05+lsb50MA,    0.5,       25.0+lsb60V, 60.0},
    {"pin1ah", 0.5,             0.5,       60.0,        60.0},
    {"pin1ah", 0.5+lsb5MA,      5.0,       60.0,        60.0},
    {"pin1ah", 5.0,             5.0,       60.0,        60.0}
  };

  struct GangStack {
    const double gang; // current
    const double stack; // voltage
  };

  std::vector<GangStack> const testGangStack {
    {4, 1},
    {3, 1},
    {2, 1},
    {2, 2},
    {1, 2},
    {1, 3},
    {1, 4}
  };

  int idx(0);
  unsigned const numCases(testGangStack.size() * testsRange.size());
  for (auto const &testStackGang : testGangStack) {
    for (auto const &test : testsRange) {
      std::ostringstream stm;
      stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", SetMeasureRange, gang"<<testStackGang.gang<<", stack"<<testStackGang.stack<<", irange,"<<(test.expIRange * testStackGang.gang)<<"A, vrange,"<<(test.expVRange * testStackGang.stack)<<"V";
      subTestHeader(stm.str(), 3);

      const PinML testpins(test.pins);
      VERBOSE(VI.SetConfig(testpins, (FPVI_VOLTAGE_MAX * testStackGang.stack), (FPVI_CURRENT_MAX * testStackGang.gang)));
      VERBOSE(VI.SetMeasureIRange(testpins, test.iRange*testStackGang.gang));
      VERBOSE_CHECK_CLOSE(testpins, test.expIRange*testStackGang.gang, VI.GetMeasureIRange(testpins), 0.0);

      VERBOSE(VI.SetMeasureVRange(testpins, test.vRange*testStackGang.stack));
      VERBOSE_CHECK_CLOSE(testpins, test.expVRange*testStackGang.stack, VI.GetMeasureVRange(testpins), 0.0);
      VERBOSE(VI.SetConfigIndependent(testpins));
    }
  }
  
  subTestHeader("Test Measure Range CHECK_REGISTER");
  constexpr unsigned CH_MMODE_MEAS_GAIN_DEF(0);
  FloatM1D resultM1D;
  const unsigned expRegArray [] = {6, 6, 7, 7, 3, 3, 2, 2, 1, 1, 0, 0, 0, 0, // gang 4, stack 1
                                   6, 6, 7, 7, 3, 3, 2, 2, 1, 1, 0, 0, 0, 0, // gang 3, stack 1
                                   6, 6, 7, 7, 3, 3, 2, 2, 1, 1, 0, 0, 0, 0, // gang 2, stack 1
                                   6, 6, 7, 7, 3, 3, 2, 2, 1, 1, 0, 0, 0, 0, // gang 2, stack 2
                                   6, 6, 7, 7, 3, 3, 2, 2, 1, 1, 0, 0, 0, 0, // gang 1, stack 2
                                   6, 6, 7, 7, 3, 3, 2, 2, 1, 1, 0, 0, 0, 0, // gang 1, stack 3
                                   6, 6, 7, 7, 3, 3, 2, 2, 1, 1, 0, 0, 0, 0}; // gang 1, stack 4
  // TODO why repeat above test with just check regs? x2 EUT test time
  idx = -1;
  for (auto const &testStackGang : testGangStack) {
    for (auto const &test : testsRange) {
      PinML const &testpins(test.pins);

      // Check register before 
      FPVI_CHECK_REGISTER(testpins, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, CH_MMODE_MEAS_GAIN_DEF);
      
      // Call set APIs w/ MeasureVAverage to set registers
      VERBOSE(VI.SetConfig(testpins, (FPVI_VOLTAGE_MAX * testStackGang.stack), (FPVI_CURRENT_MAX * testStackGang.gang)));
      if (isAllPinsFPVI(testpins)) {
        VERBOSE(VI.Gate(testpins, VI_GATE_ON));
      }
      VERBOSE(VI.SetMeasureIRange(testpins, test.iRange*testStackGang.gang));
      VERBOSE(VI.SetMeasureVRange(testpins, test.vRange*testStackGang.stack));
      VERBOSE(VI.MeasureVAverage(testpins, resultM1D, floatM1Dvoid));

      // Check registers after
      FPVI_CHECK_REGISTER(testpins, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, expRegArray[++idx]);

      // Cleanup
      VERBOSE(VI.SetConfigIndependent(testpins));
      VERBOSE(VI.InitializeMeasure(testpins));

      // Check registers default
      FPVI_CHECK_REGISTER(testpins, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, CH_MMODE_MEAS_GAIN_DEF);
    }
  }

  subTestHeader("UnaffectedGangAPIs");
  const PinML masterPinML("pin1ah");
  const PinML affectedPinML("pin2ah");
  VERBOSE(VI.SetConfig(masterPinML, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX * 2)); // Gang by 2 & Stack by 2

  VERBOSE(VI.SetInvalidMeasureValue(affectedPinML, FloatM1D(affectedPinML.GetNumPins(), 987.66e-6)));
  VERBOSE_CHECK_CLOSE(affectedPinML, 987.66e-6, VI.GetInvalidMeasureValue(affectedPinML), 0.0);

  VERBOSE(VI.SetMeasureDelay(affectedPinML, FloatM1D(affectedPinML.GetNumPins(), 100e-6)));
  VERBOSE_CHECK_CLOSE(affectedPinML, 100e-6, VI.GetMeasureDelay(affectedPinML, false), 0.0);

  VERBOSE(VI.SetMeasureFilter(affectedPinML, VI_FILTER_BYPASS, 20e3));
  VERBOSE_CHECK_CLOSE(affectedPinML, 20e3, VI.GetMeasureFilterFrequency(affectedPinML), 0.0);
  VERBOSE_CHECK_EQUAL(affectedPinML, VI_FILTER_BYPASS, VI.GetMeasureFilterType(affectedPinML));

  VERBOSE(VI.SetMeasureMethod(MEASURE_SERIAL));
  VERBOSE_CHECK_EQUAL(MEASURE_SERIAL, VI.GetMeasureMethod());

  if (isAllPinsFPVI(affectedPinML))
    VERBOSE_CHECK_EQUAL(affectedPinML, VI_MEASURE_AVERAGE, VI.GetMeasureMode(affectedPinML));

  VERBOSE(VI.SetMeasureSamples(affectedPinML, UnsignedM1D(affectedPinML.GetNumPins(), 1)));
  VERBOSE_CHECK_CLOSE(affectedPinML, 1, VI.GetMeasureSamples(affectedPinML), 0.0);

  if (isAllPinsFPVI(affectedPinML)) //returns VI_MEASURE_UNDEFINED for FPVIx
    VERBOSE_CHECK_EQUAL(affectedPinML, VI_MEASURE_V, VI.GetMeasureType(affectedPinML));

  VERBOSE(VI.SetConfigIndependent(masterPinML));

  subTestHeader("Test StartMeasure");
  for (auto const &testStackGang : testGangStack) {
    const PinML testpins("pin1ah");
    VERBOSE(VI.SetConfig(testpins, (FPVI_VOLTAGE_MAX * testStackGang.stack), (FPVI_CURRENT_MAX * testStackGang.gang)));
    if (isAllPinsFPVI(testpins)) {
      VERBOSE(VI.Gate(testpins, VI_GATE_ON));
    }
    VERBOSE(VI.StartMeasure(testpins, VI_MEASURE_V, VI_MEASURE_AVERAGE, FPVI_MVRANGE_DEF, FPVI_MEASURE_SAMPLES_DEF, isAllPinsFPVI(affectedPinML) ? FPVI_SAMPLE_PERIOD_DEF : FPVI_SAMPLE_PERIOD_MAX_QFVI));
    VERBOSE(VI.SetConfigIndependent(testpins));
    VERBOSE(VI.InitializeMeasure(testpins));
  }
  VERBOSE(VI.InitializeMeasure(viah));
}

TEST(TestMeasureSeq)
{
  PrintTestName(IsTestMeasureSeq);

  const unsigned numPins(viah.GetNumPins());
  const FloatM delayM(QFVI_SAMPLE_PERIOD_MINIMUM_R);
  const FloatM zeroM(0);
  const VIMeasureModeM modeM(VI_MEASURE_AVERAGE);
  const FloatM rangeM(FPVI_MVRANGE_DEF);
  const UnsignedM samplesM(1);
  const FloatM1D delayM1D(numPins, QFVI_SAMPLE_PERIOD_MINIMUM_R);
  const FloatM1D zeroM1D(numPins, 0);
  const VIMeasureModeM1D modeM1D(numPins, VI_MEASURE_AVERAGE);
  const FloatM1D rangeM1D(numPins, FPVI_MVRANGE_DEF);
  const UnsignedM1D samplesM1D(numPins, 1);

  subTestHeader("Test Measure APIs in Sequence", 3);
  VERBOSE(SEQ.BeginRecording("Measure"));

  VERBOSE(VI.SetInvalidMeasureValue(pin1ah, zeroM));
  VERBOSE(VI.GetInvalidMeasureValue(pin1ah));

  VERBOSE(VI.SetInvalidMeasureValue(viah, zeroM1D));
  VERBOSE(VI.GetInvalidMeasureValue(viah));

  VERBOSE(VI.SetMeasureDelay(pin1ah, delayM));
  VERBOSE(VI.GetMeasureDelay(pin1ah));

  VERBOSE(VI.SetMeasureDelay(viah, delayM1D));
  VERBOSE(VI.GetMeasureDelay(viah));

  VERBOSE(VI.SetMeasureDelay(pin1ah, delayM));
  VERBOSE(VI.GetMeasureDelay(pin1ah, true));

  VERBOSE(VI.SetMeasureDelay(viah, delayM, zeroM));
  VERBOSE(VI.GetMeasureDelay(viah, true));

  VERBOSE(VI.SetMeasureDelay(viah, delayM, zeroM1D));
  VERBOSE(VI.GetMeasureDelay(viah, true));

  VERBOSE(VI.SetMeasureDelay(viah, delayM1D, zeroM));
  VERBOSE(VI.GetMeasureDelay(viah, true));

  VERBOSE(VI.SetMeasureDelay(viah, delayM1D, zeroM1D));
  VERBOSE(VI.GetMeasureDelay(viah, true));

  VERBOSE(VI.SetMeasureFilter(pin1ah, VI_FILTER_LOW_PASS, zeroM));
  VERBOSE(VI.GetMeasureFilterFrequency(pin1ah));
  VERBOSE(VI.GetMeasureFilterType(pin1ah));

  VERBOSE(VI.SetMeasureFilter(viah, VI_FILTER_LOW_PASS, zeroM1D));
  VERBOSE(VI.GetMeasureFilterFrequency(viah));
  VERBOSE(VI.GetMeasureFilterType(viah));

  VERBOSE(VI.SetMeasureIRange(pin1ah, zeroM));
  VERBOSE(VI.GetMeasureIRange(pin1ah));

  VERBOSE(VI.SetMeasureIRange(viah, zeroM1D));
  VERBOSE(VI.GetMeasureIRange(viah));

  VERBOSE(VI.SetMeasureMethod(MEASURE_SERIAL));
  VERBOSE(VI.GetMeasureMethod());

  VERBOSE(VI.SetMeasureMethod(MEASURE_PARALLEL));
  VERBOSE(VI.GetMeasureMethod());

  VERBOSE(VI.GetMeasureMode(pin1ah));
  VERBOSE(VI.GetMeasureMode(viah));

  VERBOSE(VI.GetMeasureRefPins());

  VERBOSE(VI.SetMeasureSamples(pin1ah, UnsignedM(1)));
  VERBOSE(VI.GetMeasureSamples(pin1ah));

  VERBOSE(VI.SetMeasureSamples(viah, UnsignedM1D(viah.GetNumPins(), 1)));
  VERBOSE(VI.GetMeasureSamples(viah));

  VERBOSE(VI.GetMeasureType(pin1ah));
  VERBOSE(VI.GetMeasureType(viah));

  VERBOSE(VI.SetMeasureVRange(pin1ah, zeroM));
  VERBOSE(VI.GetMeasureVRange(pin1ah));

  VERBOSE(VI.SetMeasureVRange(viah, zeroM1D));
  VERBOSE(VI.GetMeasureVRange(viah));

  VERBOSE(VI.SetSamplesAverageCount(pin1ah, UnsignedM(0)));
  VERBOSE(VI.GetSamplesAverageCount(pin1ah));

  VERBOSE(VI.SetSamplesAverageCount(viah, UnsignedM1D(viah.GetNumPins(), 0)));
  VERBOSE(VI.GetSamplesAverageCount(viah));

  VERBOSE(VI.StartMeasure(viah, VI_MEASURE_V, modeM));
  VERBOSE(VI.StartMeasure(viah, VI_MEASURE_V, modeM1D));
  VERBOSE(VI.StartMeasure(viah, VI_MEASURE_V, modeM, rangeM, samplesM, delayM));
  VERBOSE(VI.StartMeasure(viah, VI_MEASURE_V, modeM1D, rangeM1D, samplesM1D, delayM1D));

  VERBOSE(SEQ.EndRecording());

  VERBOSE(SEQ.Start("Measure"));
  bool isTimout(false);
  VERBOSE(isTimout = SEQ.Wait()); // stops further program execution until after the sequence finishes execution or a timeout
  if (isTimout)
    VERBOSE(SEQ.Stop()); // aborts the currently executing sequence

  subTestHeader("Test Measure APIs CHECK_REGISTER after Sequence", 3);
  constexpr unsigned CH_MMODE_FILTER_DIR_FILTER_OUT(1);
  constexpr unsigned MSMPL_REQ_ARM_PARALLEL(1);
  constexpr unsigned userSamples(10);
  constexpr unsigned CH_MMODE_MEAS_GAIN_DEF(0);
  constexpr unsigned CH_MMODE_MEAS_GAIN_10V(2);
  constexpr double userVRange(10.0);
  FloatM1D resultM1D;

  VERBOSE(SEQ.BeginRecording("MeasureCheckRegisters"));
  {
    VERBOSE(VI.SetMeasureFilter(allVi, VI_FILTER_BYPASS, FloatM1D(allVi.GetNumPins(), 0)));
    VERBOSE(VI.SetMeasureSamples(allVi, userSamples)); // Call this before VI.SetMeasureDelay() to update it's cache
    VERBOSE(VI.SetMeasureDelay(allVi, FPVI_SAMPLE_PERIOD_MAX));
    VERBOSE(VI.SetMeasureVRange(allVi, userVRange));
  }
  VERBOSE(SEQ.EndRecording());

  VERBOSE(SEQ.BeginRecording("MeasureCheckRegistersDefaults"));
  {
    VERBOSE(VI.SetMeasureFilter(allVi, VI_FILTER_LOW_PASS, FloatM1D(allVi.GetNumPins(), 0)));
    VERBOSE(VI.SetMeasureDelay(allVi, (isAllPinsFPVI(allVi)) ? FPVI_SAMPLE_PERIOD_MIN : QFVI_SAMPLE_PERIOD_MINIMUM_R));
    VERBOSE(VI.SetMeasureVRange(allVi, FPVI_MVRANGE_DEF));
  }
  VERBOSE(SEQ.EndRecording());

  // Check registers before sequence
  FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_FILTER_DIR, CH_MMODE_FILTER_DIR_OFFSET, CH_MMODE_FILTER_DIR_RESET);
  FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, CH_MMODE_MEAS_GAIN_DEF);
  FPVI_CHECK_REGISTER(allVi, CH_MSMPL, CH_MSMPL_VAL, CH_MSMPL_VAL_OFFSET, FPVI_MEASURE_SAMPLES_MIN);
  FPVI_CHECK_REGISTER(allVi, CH_MDLY, CH_MDLY_INTERVAL, CH_MDLY_INTERVAL_OFFSET, (isAllPinsFPVI(allVi)) ? FPVI_SAMPLE_PERIOD_MIN : QFVI_SAMPLE_PERIOD_MINIMUM_R);

  // Run sequence and Measure
  VERBOSE(SEQ.Start("MeasureCheckRegisters"));
  VERBOSE(isTimout = SEQ.Wait());
  if (isTimout)
    VERBOSE(SEQ.Stop());
  if (isAllPinsFPVI(allVi)) {
    VERBOSE(VI.Gate(allVi, VI_GATE_ON));
  }
  VERBOSE(VI.MeasureVAverage(allVi, resultM1D, floatM1Dvoid)); // Need to call to reg.write cached seq values

  // Check registers after sequence
  FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_FILTER_DIR, CH_MMODE_FILTER_DIR_OFFSET, CH_MMODE_FILTER_DIR_FILTER_OUT);
  FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, CH_MMODE_MEAS_GAIN_10V);
  FPVI_CHECK_REGISTER(allVi, CH_MSMPL, CH_MSMPL_VAL, CH_MSMPL_VAL_OFFSET, userSamples);
  FPVI_CHECK_REGISTER(allVi, CH_MDLY, CH_MDLY_INTERVAL, CH_MDLY_INTERVAL_OFFSET, CH_MDLY_INTERVAL);

  // Run sequence defaults and Measure
  VERBOSE(SEQ.Start("MeasureCheckRegistersDefaults"));
  VERBOSE(isTimout = SEQ.Wait());
  if (isTimout)
    VERBOSE(SEQ.Stop());
  VERBOSE(VI.MeasureVAverage(allVi, resultM1D, floatM1Dvoid));
  VERBOSE(VI.SetMeasureSamples(allVi, FPVI_MEASURE_SAMPLES_MIN)); // Need to set measure delay to default, then measure samples
  VERBOSE(VI.MeasureVAverage(allVi, resultM1D, floatM1Dvoid));

  // Check registers after sequence defaults
  FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_FILTER_DIR, CH_MMODE_FILTER_DIR_OFFSET, CH_MMODE_FILTER_DIR_RESET);
  FPVI_CHECK_REGISTER(allVi, CH_MMODE, CH_MMODE_MEAS_GAIN, CH_MMODE_MEAS_GAIN_OFFSET, CH_MMODE_MEAS_GAIN_DEF);
  FPVI_CHECK_REGISTER(allVi, CH_MDLY, CH_MDLY_INTERVAL, CH_MDLY_INTERVAL_OFFSET, (isAllPinsFPVI(allVi)) ? FPVI_SAMPLE_PERIOD_MIN : QFVI_SAMPLE_PERIOD_MINIMUM_R);
  FPVI_CHECK_REGISTER(allVi, CH_MSMPL, CH_MSMPL_VAL, CH_MSMPL_VAL_OFFSET, FPVI_MEASURE_SAMPLES_MIN);
}

TEST(Ripple)
{
  PrintTestName(IsTestRipple);

  subTestHeader("Scalar test of SetRippleGain()");
  VERBOSE(VI.SetRippleGain(allVi, FPVI_RIPPLE_GAIN_DEF));

  // TODO add the test for ganging and stacking which should verify the cache by slave pin as well.
  VERBOSE(VI.Gate(allVi, VI_GATE_ON));
  subTestHeader("Scalar test of ConnectRipple()");
  VERBOSE(VI.ConnectRipple(allVi, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED));
  VERBOSE_CHECK_EQUAL(allVi, VI_RIPPLE_TO_DUT, VI.GetRippleConnectPath(allVi));
  VERBOSE_CHECK_EQUAL(allVi, VI_RIPPLE_INVERTED, VI.GetRippleMode(allVi));
  FPVI_CHECK_REGISTER(allVi, CH_CSR2, CH_CSR2_MOD_IN_RLY, CH_CSR2_MOD_IN_RLY_OFFSET, 1);

  subTestHeader("Scalar test of DisconnectRipple()");
  VERBOSE(VI.DisconnectRipple(allVi));
  VERBOSE_CHECK_EQUAL(allVi, VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(allVi));
  VERBOSE_CHECK_EQUAL(allVi, VI_RIPPLE_INVERTED, VI.GetRippleMode(allVi));
  FPVI_CHECK_REGISTER(allVi, CH_CSR2, CH_CSR2_MOD_IN_RLY, CH_CSR2_MOD_IN_RLY_OFFSET, 0);

  subTestHeader("ConnectRipple() by sub-channels");
  {
    const int numPins(allVi.GetNumPins());
    VIRippleConnectPathM1D ripplePathExpM1D(numPins, VI_RIPPLE_DISCONNECTED);
    VERBOSE(VI.DisconnectRipple(allVi));
    PinML connectPins;
    for (int pdx(0); pdx < numPins; ++pdx) {
      if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
        ripplePathExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = VI_RIPPLE_TO_DUT;
        for (int i(pdx); i < pdx + NUM_RESOURCES_PER_CHANNEL_FPVI; ++i)
          connectPins += allVi[i];
      }
      VERBOSE(VI.ConnectRipple(allVi[pdx], VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED));
      VERBOSE_CHECK_EQUAL(allVi, ripplePathExpM1D, VI.GetRippleConnectPath(allVi));
      FPVI_CHECK_REGISTER(allVi - connectPins, CH_CSR2, CH_CSR2_MOD_IN_RLY, CH_CSR2_MOD_IN_RLY_OFFSET, 0);
      FPVI_CHECK_REGISTER(connectPins, CH_CSR2, CH_CSR2_MOD_IN_RLY, CH_CSR2_MOD_IN_RLY_OFFSET, 1);
    }
  }

  subTestHeader("DisconnectRipple() by sub-channels");
  {
    const int numPins(allVi.GetNumPins());
    VIRippleConnectPathM1D ripplePathExpM1D(numPins, VI_RIPPLE_TO_DUT);
    VERBOSE(VI.ConnectRipple(allVi, VIRippleConnectPathM1D(numPins, VI_RIPPLE_TO_DUT), VIRippleModeM1D(numPins, VI_RIPPLE_INVERTED)));
    PinML disconnectPins;
    for (int pdx(0); pdx < numPins; ++pdx) {
      if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
        ripplePathExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = VI_RIPPLE_DISCONNECTED;
        for (int i(pdx); i < pdx + NUM_RESOURCES_PER_CHANNEL_FPVI; ++i)
          disconnectPins += allVi[i];
      }
      VERBOSE(VI.DisconnectRipple(allVi[pdx]));
      VERBOSE_CHECK_EQUAL(allVi, ripplePathExpM1D, VI.GetRippleConnectPath(allVi));
      FPVI_CHECK_REGISTER(allVi - disconnectPins, CH_CSR2, CH_CSR2_MOD_IN_RLY, CH_CSR2_MOD_IN_RLY_OFFSET, 1);
      FPVI_CHECK_REGISTER(disconnectPins, CH_CSR2, CH_CSR2_MOD_IN_RLY, CH_CSR2_MOD_IN_RLY_OFFSET, 0);
    }
  }

  subTestHeader("Ripple with ganging configuration");
  {
    const PinML affectedPins("pin1ah+pin2ah+pin3ah+pin4ah");
    VERBOSE(VI.SetConfig(pin1ah, 120.0_V, 10.0_A)); // gang 2 stack 2
    VERBOSE(VI.Gate(pin1ah, VI_GATE_ON));
    VERBOSE(VI.ConnectRipple(pin1ah, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED));
    VERBOSE_CHECK_EQUAL(pin1ah, VI_RIPPLE_TO_DUT, VI.GetRippleConnectPath(pin1ah));
    VERBOSE_CHECK_EQUAL(affectedPins - pin1ah, VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(affectedPins - pin1ah));
    FPVI_CHECK_REGISTER(affectedPins, CH_CSR2, CH_CSR2_MOD_IN_RLY, CH_CSR2_MOD_IN_RLY_OFFSET, 1);
    VERBOSE(VI.DisconnectRipple(pin1ah));
    VERBOSE_CHECK_EQUAL(affectedPins, VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(affectedPins));
    FPVI_CHECK_REGISTER(affectedPins, CH_CSR2, CH_CSR2_MOD_IN_RLY, CH_CSR2_MOD_IN_RLY_OFFSET, 0);
    VERBOSE(VI.Gate(pin1ah, VI_GATE_OFF_LOZ));
    VERBOSE(VI.SetConfigIndependent(pin1ah));
  }
}

TEST(TestRippleSEQ)
{
  PrintTestName(IsTestRippleSEQ);
  const int numPins = allVi.GetNumPins();

  subTestHeader("Ripple");
  VERBOSE(VI.Gate(allVi, VI_GATE_ON));
  VERBOSE(SEQ.BeginRecording("Ripple"));{
    VERBOSE(VI.ConnectRipple(allVi, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED));
    VERBOSE(VI.ConnectRipple(allVi, VIRippleConnectPathM1D(numPins, VI_RIPPLE_TO_DUT), VIRippleModeM1D(numPins, VI_RIPPLE_INVERTED)));

    VERBOSE(VI.DisconnectRipple(allVi));

    VERBOSE_CHECK_EQUAL(pin1ah, VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pin1ah));
    VERBOSE_CHECK_EQUAL(allVi, VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(allVi));

    VERBOSE_CHECK_CLOSE(pin1ah, 1, VI.GetRippleGain(pin1ah), 1);
    VERBOSE_CHECK_CLOSE(allVi, 1, VI.GetRippleGain(allVi), 1);

    VERBOSE_CHECK_EQUAL(pin1ah, VI_RIPPLE_INVERTED, VI.GetRippleMode(pin1ah));
    VERBOSE_CHECK_EQUAL(allVi, VI_RIPPLE_INVERTED, VI.GetRippleMode(allVi));

    VERBOSE(VI.SetRippleGain(allVi, 1));
    VERBOSE(VI.SetRippleGain(allVi, FloatM1D(numPins, 1)));
  }
  VERBOSE(SEQ.EndRecording());
  VERBOSE(SEQ.Start("Ripple"));
  bool isTimout(false);
  VERBOSE(isTimout = SEQ.Wait()); // stops further program execution until after the sequence finishes execution or a timeout
  if (isTimout)
    VERBOSE(SEQ.Stop()); // aborts the currently executing sequence
}

TEST(TestAmmeterAndLoadCompensation)
{
  PrintTestName(IsTestAmmeterAndLoadCompensation);

  subTestHeader("SetAmmeterCompensation");
  {
    const PinML pinGroup1("vi1+vi2+vi3+vi4");
    const PinML pinGroup2("vi5+vi6+vi7+vi8");
    const BoolM stateM(true);

    // Test default state
    VERBOSE_CHECK_EQUAL(allVi, BoolM1D(allVi.GetNumPins(), false), VI.GetAmmeterCompensationState(allVi));

    // Test BoolM
    VERBOSE(VI.SetAmmeterCompensation(pinGroup1, stateM));
    VERBOSE_CHECK_EQUAL(pinGroup1, BoolM1D(pinGroup1.GetNumPins(), stateM), VI.GetAmmeterCompensationState(pinGroup1));
    VERBOSE_CHECK_EQUAL(pinGroup2, BoolM1D(pinGroup2.GetNumPins(), false), VI.GetAmmeterCompensationState(pinGroup2));

    // Test BoolM1D
    BoolM1D expStateM1D(allVi.GetNumPins(), false);
    const unsigned numPins1(pinGroup1.GetNumPins());
    for (unsigned idx(0); idx < numPins1; ++idx) {
      expStateM1D.SetValue(idx, stateM);
    }
    VERBOSE(VI.SetAmmeterCompensation(allVi, expStateM1D));
    VERBOSE_CHECK_EQUAL(allVi, expStateM1D, VI.GetAmmeterCompensationState(allVi));

    // Cleanup
    VERBOSE(VI.SetAmmeterCompensation(allVi, false));

    subTestHeader("SetAmmeterCompensation() Check Register", 3);
    // The ammeter compensation affects CH_FMODE cache, but ForceI/ForceV actually set the register
    const unsigned numPins(allVi.GetNumPins());
    constexpr unsigned CH_FMODE_AC_DEF(0);
    constexpr unsigned CH_FMODE_AC_ON(1);

    // Test that the register doesn't change until ForceV/ForceI/ForceI with range/ForceI with clamps is called
    FPVI_CHECK_REGISTER(allVi, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_DEF);
    VERBOSE(VI.SetAmmeterCompensation(allVi, stateM));
    FPVI_CHECK_REGISTER(allVi, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_DEF);
    VERBOSE(VI.Force(allVi, VI_FORCE_V, 0.01, 0.01, 0.01)); // set to non-default so next call cleans up and isn't skipped
    FPVI_CHECK_REGISTER(allVi, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_ON);

    VERBOSE(VI.SetAmmeterCompensation(allVi, !stateM));
    FPVI_CHECK_REGISTER(allVi, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_ON);
    VERBOSE(VI.Force(allVi, VI_FORCE_I, 0.001, 0.01, 0.01)); // set to non-default so next call isn't skipped
    FPVI_CHECK_REGISTER(allVi, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_DEF);

    VERBOSE(VI.SetAmmeterCompensation(allVi, stateM));
    FPVI_CHECK_REGISTER(allVi, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_DEF);
    VERBOSE(VI.Force(allVi, VI_FORCE_I, 0.002, 0.01, 0.01)); // set to non-default so next call isn't skipped
    FPVI_CHECK_REGISTER(allVi, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_ON);

    VERBOSE(VI.SetAmmeterCompensation(allVi, expStateM1D));
    FPVI_CHECK_REGISTER(allVi, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_ON);
    VERBOSE(VI.Force(allVi, VI_FORCE_I, 0.001, 0.01, 0.01)); // set to non-default so next call isn't skipped
    FPVI_CHECK_REGISTER(pinGroup1, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_ON);
    FPVI_CHECK_REGISTER(pinGroup2, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_DEF);

    // Restore to default
    VERBOSE(VI.SetAmmeterCompensation(allVi, false));
    VERBOSE(VI.Force(allVi, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
    VERBOSE(VI.Force(allVi, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF)); // Need Force V last as it sets default Force type cache
  }

  subTestHeader("SetBandwidth Supported Frequencies, Check Register");
  {
    constexpr unsigned CH_FMODE_BW_MUX_DEF(0);
    const double lsbBandwidth = FPVI_BANDWIDTHI_MAX/0xFFFF/2;

    struct BandwidthTest {
      const char*  pins;
      const double bandwidth;
      const double expBandwidth;
      const unsigned expBandwidthReg;
    };
    std::vector<BandwidthTest> const testsBandwidth {
      //Testing Ganging
      //pins     bandwidth              expBandwidth  expBandwidthReg
      {"pin1ah", 5000.0,                5000.0,       0},
      {"pin1ah", 5000.0+lsbBandwidth,   10000.0,      1},
      {"pin1ah", 10000.0,               10000.0,      1},
      {"pin1ah", 10000.0+lsbBandwidth,  20000.0,      2},
      {"pin1ah", 20000.0,               20000.0,      2},
      {"pin1ah", 20000.0+lsbBandwidth,  40000.0,      3},
      {"pin1ah", 40000.0,               40000.0,      3},
      {"pin1ah", 40000.0+lsbBandwidth,  80000.0,      4},
      {"pin1ah", 80000.0,               80000.0,      4},
      {"pin1ah", 80000.0+lsbBandwidth,  160000.0,     5},
      {"pin1ah", 160000.0,              160000.0,     5},
      {"pin1ah", 160000.0+lsbBandwidth, 320000.0,     6},
      {"pin1ah", 320000.0,              320000.0,     6},
      {"pin1ah", 320000.0+lsbBandwidth, 640000.0,     7},
      {"pin1ah", 640000.0,              640000.0,     7}
    };

    unsigned idx(0);
    unsigned const numCases(testsBandwidth.size());
    for (auto const &test : testsBandwidth) {
      PinML const &testPins(test.pins);
      std::ostringstream stm;
      stm<<"Subtest "<<(++idx)<<" of "<<numCases<<", SetBandwidth Supported Frequencies, set,"<<test.bandwidth<<", exp,"<<test.expBandwidth;
      subTestHeader(stm.str(), 3);

      // Test the maximum frequency in VI_FORCE_I up to 640kHz
      VERBOSE_CHECK_CLOSE(testPins, FPVI_BANDWIDTH_DEF, VI.GetBandwidth(testPins), 0.0);
      FPVI_CHECK_REGISTER(testPins, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, CH_FMODE_BW_MUX_DEF);

      VERBOSE(VI.SetClampsV(testPins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF)); // Need to set clamps for ForceI
      VERBOSE(VI.ForceI(testPins, FPVI_FI_DEF, FPVI_IRANGE_DEF)); // Need in order to change force mode
      VERBOSE(VI.SetBandwidth(testPins, test.bandwidth));

      VERBOSE_CHECK_CLOSE(testPins, test.expBandwidth, VI.GetBandwidth(testPins), 0.0);
      FPVI_CHECK_REGISTER(testPins, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, test.expBandwidthReg);

      // Test the maximum frequency in VI_FORCE_V up to 160kHz
      if (test.bandwidth <= FPVI_BANDWIDTHV_MAX) {
        VERBOSE(VI.SetClampsI(testPins, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF)); // Need to set clamps for ForceV
        VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF, FPVI_FVRANGE_DEF)); // Need in order to change force mode
        VERBOSE(VI.SetBandwidth(testPins, test.bandwidth));

        VERBOSE_CHECK_CLOSE(testPins, test.expBandwidth, VI.GetBandwidth(testPins), 0.0);
        FPVI_CHECK_REGISTER(testPins, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, test.expBandwidthReg);
      }

      // Restore to default
      VERBOSE(VI.SetBandwidth(testPins, FPVI_BANDWIDTH_DEF));
    }

    subTestHeader("SetBandwidth() FloatM and FloatM1D");
    const PinML pins1("vi1+vi2+vi3+vi4");
    const PinML pins2("vi5+vi6+vi7+vi8");
    const PinML pins1_2(pins1+pins2);
    const FloatM freqM(10e3);

    // Setup is still in VI_FORCE_I and default bandwidth from previous test
    // Test FloatM
    VERBOSE(VI.SetBandwidth(pins1, freqM));
    VERBOSE_CHECK_CLOSE(pins1, FloatM1D(pins1.GetNumPins(), freqM), VI.GetBandwidth(pins1), 0.0);
    VERBOSE_CHECK_CLOSE(pins2, FloatM1D(pins1.GetNumPins(), FPVI_BANDWIDTH_DEF), VI.GetBandwidth(pins2), 0.0);

    // Test FloatM1D
    FloatM1D expFreqM1D(pins1_2.GetNumPins(), FPVI_BANDWIDTH_DEF);
    const unsigned numPins1(pins1.GetNumPins());
    for (unsigned idx(0); idx < numPins1; ++idx) {
      expFreqM1D.SetValue(idx, freqM);
    }
    VERBOSE(VI.SetBandwidth(pins1_2, expFreqM1D));
    VERBOSE_CHECK_CLOSE(pins1_2, expFreqM1D, VI.GetBandwidth(pins1_2), 0.0);

    // Cleanup and set back to default VI_FORCE_V
    VERBOSE(VI.SetBandwidth(pins1_2, FPVI_BANDWIDTH_DEF));
    VERBOSE(VI.Force(pins1_2, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
  }

  subTestHeader("SetBandwidthFactors() FloatM and FloatM1D");
  {
    const PinML pins1("vi1+vi2+vi3"); // Channel 4 is not supported for loop gain
    const PinML vi4("vi4");
    const PinML pins2("vi5+vi6+vi7+vi8");
    const PinML pins1_2(pins1+pins2);
    const FloatM loopGainM(2.0);
    FloatM1D resultBulkCapTC;
    FloatM1D resultIntegratorTC;
    FloatM1D resultLoopGain;

    // Test default state
    VERBOSE(VI.GetBandwidthFactors(pins1_2, resultBulkCapTC, resultIntegratorTC, resultLoopGain));
    VERBOSE_CHECK_CLOSE(pins1_2, FloatM1D(pins1_2.GetNumPins(), 0.0), resultBulkCapTC, 0.0);
    VERBOSE_CHECK_CLOSE(pins1_2, FloatM1D(pins1_2.GetNumPins(), 0.0), resultIntegratorTC, 0.0);
    VERBOSE_CHECK_CLOSE(pins1_2, FloatM1D(pins1_2.GetNumPins(), FPVI_BANDWIDTH_GAIN_DEF), resultLoopGain, 0.0);

    // Test FloatM
    VERBOSE(VI.SetBandwidthFactors(pins1, 0.0, 0.0, loopGainM));
    VERBOSE(VI.GetBandwidthFactors(pins1, resultBulkCapTC, resultIntegratorTC, resultLoopGain));
    VERBOSE_CHECK_CLOSE(pins1, FloatM1D(pins1.GetNumPins(), loopGainM), resultLoopGain, 0.0);

    // Test FloatM1D
    FloatM1D result2BulkCapTC;
    FloatM1D result2IntegratorTC;
    FloatM1D result2LoopGain;
    FloatM1D expGainM1D(pins1_2.GetNumPins(), FPVI_BANDWIDTH_GAIN_DEF);
    const unsigned numPins1(pins1.GetNumPins());
    for (unsigned idx(0); idx < numPins1; ++idx) {
      expGainM1D.SetValue(idx, loopGainM);
    }
    VERBOSE(VI.SetBandwidthFactors(pins1_2, FloatM1D(pins1_2.GetNumPins(), 0.0), FloatM1D(pins1_2.GetNumPins(), 0.0), expGainM1D));
    VERBOSE(VI.GetBandwidthFactors(pins1_2, result2BulkCapTC, result2IntegratorTC, result2LoopGain));
    VERBOSE_CHECK_CLOSE(pins1_2, expGainM1D, result2LoopGain, 0.0);

    subTestHeader("SetBandwidthFactors() proportional gain unsupported on ch4", 3);
    // The proportional gain feature is not available for channel 4 of each FPVI, but will not error out
    FloatM1D result3BulkCapTC;
    FloatM1D result3IntegratorTC;
    FloatM1D result3LoopGain;
    VERBOSE(VI.SetBandwidthFactors(vi4, 0.0, 0.0, loopGainM));
    VERBOSE(VI.GetBandwidthFactors(vi4, result3BulkCapTC, result3IntegratorTC, result3LoopGain));
    VERBOSE_CHECK_CLOSE(vi4, FPVI_BANDWIDTH_GAIN_DEF, result3LoopGain, 0.0);

    // Cleanup
    VERBOSE(VI.SetBandwidthFactors(pins1_2+vi4, 0.0, 0.0, FPVI_BANDWIDTH_GAIN_DEF));
  }

  subTestHeader("SetBandwidthV");
  {
    subTestHeader("SetBandwidthV() FloatM and FloatM1D", 3);
    const PinML pins1("vi1+vi2+vi3+vi4");
    const PinML pins2("vi5+vi6+vi7+vi8");
    const PinML pins1_2(pins1+pins2);
    const FloatM vcLoad(100);
    const VICompensationTypeM compTypeM(VI_COMP_MIN_SETTLING_TIME);

    // Check default state
    VERBOSE_CHECK_EQUAL(pins1_2, VICompensationTypeM1D(pins1_2.GetNumPins(), VI_COMP_MIN_OVERSHOOT), VI.GetCompensationVType(pins1_2));
    VERBOSE_CHECK_CLOSE(pins1_2, FloatM1D(pins1_2.GetNumPins(), FPVI_COMP_DEF), VI.GetCompensationVCload(pins1_2), 0.0);

    // Test FloatM
    VERBOSE(VI.SetBandwidthV(pins1, compTypeM, vcLoad));
    VERBOSE_CHECK_EQUAL(pins1, VICompensationTypeM1D(pins1.GetNumPins(), compTypeM), VI.GetCompensationVType(pins1));
    VERBOSE_CHECK_CLOSE(pins1, FloatM1D(pins1.GetNumPins(), vcLoad), VI.GetCompensationVCload(pins1), 0.0);

    // Test VI_COMP_MIN_RISE_TIME converts to VI_COMP_MIN_SETTLING_TIME
    VERBOSE(VI.SetBandwidthV(pins1, VI_COMP_MIN_RISE_TIME, vcLoad));
    VERBOSE_CHECK_EQUAL(pins1, VICompensationTypeM1D(pins1.GetNumPins(), compTypeM), VI.GetCompensationVType(pins1));

    // Test FloatM1D
    FloatM1D expCLoadM1D(pins1_2.GetNumPins(), FPVI_COMP_DEF);
    VICompensationTypeM1D expCompTypeM1D(pins1_2.GetNumPins(), VI_COMP_MIN_OVERSHOOT);
    const unsigned numPins1(pins1.GetNumPins());
    for (unsigned idx(0); idx < numPins1; ++idx) {
      expCLoadM1D.SetValue(idx, vcLoad);
      expCompTypeM1D.SetValue(idx, compTypeM);
    }
    VERBOSE(VI.SetBandwidthV(pins1, expCompTypeM1D, expCLoadM1D));
    VERBOSE_CHECK_EQUAL(pins1_2, expCompTypeM1D, VI.GetCompensationVType(pins1_2));
    VERBOSE_CHECK_CLOSE(pins1_2, expCLoadM1D, VI.GetCompensationVCload(pins1_2), 0.0);

    // Cleanup
    VERBOSE(VI.SetBandwidthV(pins1_2, VI_COMP_MIN_OVERSHOOT, FPVI_COMP_DEF));
  }

  subTestHeader("SetDefaultBandwidth");
  {
    const PinML pins1("vi1+vi2+vi3"); // pin vi4 is not supported by loop gain
    const PinML pins2("vi5+vi6+vi7+vi8");
    const PinML pins1_2(pins1+pins2);
    const FloatM freqM(10e3);
    const FloatM loopGainM(FPVI_BANDWIDTH_GAIN_MAX);
    constexpr unsigned CH_FMODE_BW_MUX_DEF(0);
    constexpr unsigned CH_FMODE_BW_MUX_10KHZ(1);
    FloatM1D resultBulkCapTC;
    FloatM1D resultIntegratorTC;
    FloatM1D resultLoopGain;

    // Test default state
    VERBOSE_CHECK_CLOSE(pins1_2, FPVI_BANDWIDTH_DEF, VI.GetBandwidth(pins1_2), 0.0);
    VERBOSE(VI.GetBandwidthFactors(pins1_2, resultBulkCapTC, resultIntegratorTC, resultLoopGain));
    VERBOSE_CHECK_CLOSE(pins1_2, FPVI_BANDWIDTH_GAIN_DEF, resultLoopGain, 0.0);
    FPVI_CHECK_REGISTER(pins1_2, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, CH_FMODE_BW_MUX_DEF);

    // Set pins to non-default values
    VERBOSE(VI.SetBandwidth(pins1_2, freqM));
    VERBOSE(VI.SetBandwidthFactors(pins1_2, 0.0, 0.0, loopGainM));

    VERBOSE_CHECK_CLOSE(pins1_2, FloatM1D(pins1_2.GetNumPins(), freqM), VI.GetBandwidth(pins1_2), 0.0);
    VERBOSE(VI.GetBandwidthFactors(pins1_2, resultBulkCapTC, resultIntegratorTC, resultLoopGain));
    VERBOSE_CHECK_CLOSE(pins1_2, FloatM1D(pins1_2.GetNumPins(), loopGainM), resultLoopGain, 0.0); // Only need to check supported loop gain
    FPVI_CHECK_REGISTER(pins1_2, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, CH_FMODE_BW_MUX_10KHZ);

    // Return pins2 back to default frequency and gain
    VERBOSE(VI.SetDefaultBandwidth(pins2));

    VERBOSE_CHECK_CLOSE(pins1, FloatM1D(pins1.GetNumPins(), freqM), VI.GetBandwidth(pins1), 0.0);
    VERBOSE_CHECK_CLOSE(pins2, FloatM1D(pins2.GetNumPins(), FPVI_BANDWIDTH_DEF), VI.GetBandwidth(pins2), 0.0);
    VERBOSE(VI.GetBandwidthFactors(pins1, resultBulkCapTC, resultIntegratorTC, resultLoopGain));
    VERBOSE_CHECK_CLOSE(pins1, FloatM1D(pins1.GetNumPins(), loopGainM), resultLoopGain, 0.0);
    VERBOSE(VI.GetBandwidthFactors(pins2, resultBulkCapTC, resultIntegratorTC, resultLoopGain));
    VERBOSE_CHECK_CLOSE(pins2, FloatM1D(pins2.GetNumPins(), FPVI_BANDWIDTH_GAIN_DEF), resultLoopGain, 0.0);
    FPVI_CHECK_REGISTER(pins1, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, CH_FMODE_BW_MUX_10KHZ);
    FPVI_CHECK_REGISTER(pins2, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, CH_FMODE_BW_MUX_DEF);

    // Cleanup
    VERBOSE(VI.SetDefaultBandwidth(pins1_2));
  }

  subTestHeader("Bandwidth SetConfig Update Master + Slave resources");
  {
    // test stacked config and check master and slave pins have updated cache and hw
    // qfvi does not update bandwidth freq slave caches but fpvi does
    PinML const masterPin("pin1ah");
    PinML const slavePinsG2S2("pin2ah+pin3ah+pin4ah");
    PinML const slavePinsG2("pin2ah");
    PinML const untestedSlavePinsS2G2("pin3ah+pin4ah");
    PinML const allPins("pin1ah+pin2ah+pin3ah+pin4ah");
    double const bandwidth(20000);
    double const loopGainM(2.0);
    double const vcLoad(100);
    VICompensationTypeM const compTypeM(VI_COMP_MIN_SETTLING_TIME);
    FloatM1D resultBulkCapTCMaster, resultIntegratorTCMaster, resultLoopGainMaster;
    FloatM1D resultBulkCapTCSlaveG2S2, resultIntegratorTCSlaveG2S2, resultLoopGainSlaveG2S2;
    FloatM1D resultBulkCapTCSlaveG2, resultIntegratorTCSlaveG2, resultLoopGainSlaveG2;
    FloatM1D resultBulkCapTCAll, resultIntegratorTCAll, resultLoopGainAll;

    // set gang by 2 stack by 2
    VERBOSE(VI.SetConfig(masterPin, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX * 2));
    
    // set bandwidth, factors, and bandwidthv with master pin
    VERBOSE(VI.SetBandwidth(masterPin, bandwidth));
    VERBOSE(VI.SetBandwidthFactors(masterPin, 0.0, 0.0, loopGainM));
    VERBOSE(VI.SetBandwidthV(masterPin, compTypeM, vcLoad));
    
    // check caches for all master and slave resources updated
    VERBOSE_CHECK_CLOSE(masterPin, bandwidth, VI.GetBandwidth(masterPin), 0.0);
    VERBOSE_CHECK_CLOSE(slavePinsG2S2, (isAllPinsFPVI(slavePinsG2S2)) ? bandwidth : FPVI_BANDWIDTH_DEF, VI.GetBandwidth(slavePinsG2S2), 0.0);

    VERBOSE(VI.GetBandwidthFactors(masterPin, resultBulkCapTCMaster, resultIntegratorTCMaster, resultLoopGainMaster));
    VERBOSE_CHECK_CLOSE(masterPin, loopGainM, resultLoopGainMaster, 0.0);
    VERBOSE(VI.GetBandwidthFactors(slavePinsG2S2, resultBulkCapTCSlaveG2S2, resultIntegratorTCSlaveG2S2, resultLoopGainSlaveG2S2));
    VERBOSE_CHECK_CLOSE(slavePinsG2S2, (isAllPinsFPVI(slavePinsG2S2)) ? loopGainM : FPVI_BANDWIDTH_GAIN_DEF, resultLoopGainSlaveG2S2, 0.0);

    VERBOSE_CHECK_EQUAL(masterPin, VICompensationTypeM1D(masterPin.GetNumPins(), compTypeM), VI.GetCompensationVType(masterPin));
    VERBOSE_CHECK_CLOSE(masterPin, vcLoad, VI.GetCompensationVCload(masterPin), 0.0);
    VERBOSE_CHECK_EQUAL(slavePinsG2S2, (isAllPinsFPVI(slavePinsG2S2)) ? VICompensationTypeM1D(slavePinsG2S2.GetNumPins(), compTypeM) : VICompensationTypeM1D(slavePinsG2S2.GetNumPins(), VI_COMP_MIN_OVERSHOOT), VI.GetCompensationVType(slavePinsG2S2));
    VERBOSE_CHECK_CLOSE(slavePinsG2S2, (isAllPinsFPVI(slavePinsG2S2)) ? vcLoad : FPVI_COMP_DEF, VI.GetCompensationVCload(slavePinsG2S2), 0.0);

    // check hw for all master and slave resources updated
    FPVI_CHECK_REGISTER(allPins, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, 2);

    // set gang by 2
    VERBOSE(VI.SetConfig(masterPin, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 2));
    
    // set bandwidth with master pin
    VERBOSE(VI.SetBandwidth(masterPin, bandwidth * 2));
    VERBOSE(VI.SetBandwidthFactors(masterPin, 0.0, 0.0, loopGainM * 2));
    VERBOSE(VI.SetBandwidthV(masterPin, compTypeM, vcLoad * 2));
    
    // check caches for all master and slave resources updated except for previous setup
    VERBOSE_CHECK_CLOSE(masterPin, bandwidth * 2, VI.GetBandwidth(masterPin), 0.0);
    VERBOSE_CHECK_CLOSE(slavePinsG2, (isAllPinsFPVI(slavePinsG2)) ? bandwidth * 2 : FPVI_BANDWIDTH_DEF, VI.GetBandwidth(slavePinsG2), 0.0);
    VERBOSE_CHECK_CLOSE(untestedSlavePinsS2G2, (isAllPinsFPVI(untestedSlavePinsS2G2)) ? bandwidth : FPVI_BANDWIDTH_DEF, VI.GetBandwidth(untestedSlavePinsS2G2), 0.0);

    VERBOSE(VI.GetBandwidthFactors(masterPin, resultBulkCapTCMaster, resultIntegratorTCMaster, resultLoopGainMaster));
    VERBOSE_CHECK_CLOSE(masterPin, loopGainM * 2, resultLoopGainMaster, 0.0);
    VERBOSE(VI.GetBandwidthFactors(slavePinsG2, resultBulkCapTCSlaveG2, resultIntegratorTCSlaveG2, resultLoopGainSlaveG2));
    VERBOSE_CHECK_CLOSE(slavePinsG2, (isAllPinsFPVI(slavePinsG2)) ? loopGainM * 2 : FPVI_BANDWIDTH_GAIN_DEF, resultLoopGainSlaveG2, 0.0);
    VERBOSE(VI.GetBandwidthFactors(untestedSlavePinsS2G2, resultBulkCapTCSlaveG2S2, resultIntegratorTCSlaveG2S2, resultLoopGainSlaveG2S2));
    VERBOSE_CHECK_CLOSE(untestedSlavePinsS2G2, (isAllPinsFPVI(untestedSlavePinsS2G2)) ? loopGainM : FPVI_BANDWIDTH_GAIN_DEF, resultLoopGainSlaveG2S2, 0.0);

    VERBOSE_CHECK_EQUAL(masterPin, VICompensationTypeM1D(masterPin.GetNumPins(), compTypeM), VI.GetCompensationVType(masterPin));
    VERBOSE_CHECK_CLOSE(masterPin, vcLoad * 2, VI.GetCompensationVCload(masterPin), 0.0);
    VERBOSE_CHECK_EQUAL(slavePinsG2, (isAllPinsFPVI(slavePinsG2)) ? VICompensationTypeM1D(slavePinsG2.GetNumPins(), compTypeM) : VICompensationTypeM1D(slavePinsG2.GetNumPins(), VI_COMP_MIN_OVERSHOOT), VI.GetCompensationVType(slavePinsG2));
    VERBOSE_CHECK_CLOSE(slavePinsG2, (isAllPinsFPVI(slavePinsG2)) ? vcLoad * 2 : FPVI_COMP_DEF, VI.GetCompensationVCload(slavePinsG2), 0.0);
    VERBOSE_CHECK_EQUAL(untestedSlavePinsS2G2, (isAllPinsFPVI(untestedSlavePinsS2G2)) ? VICompensationTypeM1D(untestedSlavePinsS2G2.GetNumPins(), compTypeM) : VICompensationTypeM1D(untestedSlavePinsS2G2.GetNumPins(), VI_COMP_MIN_OVERSHOOT), VI.GetCompensationVType(untestedSlavePinsS2G2));
    VERBOSE_CHECK_CLOSE(untestedSlavePinsS2G2, (isAllPinsFPVI(untestedSlavePinsS2G2)) ? vcLoad : FPVI_COMP_DEF, VI.GetCompensationVCload(untestedSlavePinsS2G2), 0.0);

    // check hw for all master and slave resources updated
    FPVI_CHECK_REGISTER(masterPin, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, 3);
    FPVI_CHECK_REGISTER(slavePinsG2, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, 3);
    FPVI_CHECK_REGISTER(untestedSlavePinsS2G2, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, 2);

    // set stack by 4
    VERBOSE(VI.SetConfig(masterPin, FPVI_VOLTAGE_MAX * 4, FPVI_CURRENT_MAX));

    // restore to default
    VERBOSE(VI.SetDefaultBandwidth(masterPin));
    VERBOSE(VI.SetBandwidthV(masterPin, VI_COMP_MIN_OVERSHOOT, FPVI_COMP_DEF));
    VERBOSE(VI.SetConfigIndependent(masterPin));

    // check default caches
    VERBOSE_CHECK_CLOSE(allPins, FPVI_BANDWIDTH_DEF, VI.GetBandwidth(viah), 0.0);
    VERBOSE(VI.GetBandwidthFactors(allPins, resultBulkCapTCAll, resultIntegratorTCAll, resultLoopGainAll));
    VERBOSE_CHECK_CLOSE(allPins, FPVI_BANDWIDTH_GAIN_DEF, resultLoopGainAll, 0.0);
    VERBOSE_CHECK_EQUAL(allPins, VICompensationTypeM1D(allPins.GetNumPins(), VI_COMP_MIN_OVERSHOOT), VI.GetCompensationVType(allPins));
    VERBOSE_CHECK_CLOSE(allPins, FPVI_COMP_DEF, VI.GetCompensationVCload(allPins), 0.0);

    // check default hw
    FPVI_CHECK_REGISTER(allPins, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, CH_FMODE_BW_MUX_WE_RESET);
  }
}

TEST(TestAmmeterAndLoadCompensationGang)
{
  PrintTestName(IsTestAmmeterAndLoadCompensationGang);

  subTestHeader("Unaffected Gang APIs");
  const PinML masterPinML("pin1ah");
  const PinML affectedPinML("pin2ah");
  constexpr unsigned CH_FMODE_AC_DEF(0);
  constexpr unsigned CH_FMODE_AC_ON(1);
  constexpr unsigned CH_FMODE_BW_MUX_DEF(0);
  constexpr unsigned CH_FMODE_BW_MUX_20kHz(2);
  constexpr double bandwidthFreq(20000.0);
  constexpr double loopGain(2.0);
  constexpr double vcLoad(100);
  const BoolM stateM(true);
  const VICompensationTypeM compType(VI_COMP_MIN_SETTLING_TIME);
  FloatM1D resultBulkCapTC;
  FloatM1D resultIntegratorTC;
  FloatM1D resultLoopGain;

  VERBOSE(VI.SetConfig(masterPinML, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX * 2)); // Gang by 2 & Stack by 2
  {
    FPVI_CHECK_REGISTER(masterPinML, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_DEF);
    VERBOSE(VI.SetAmmeterCompensation(masterPinML, stateM));
    VERBOSE(VI.ForceV(masterPinML, 0.1));
    FPVI_CHECK_REGISTER(masterPinML, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_ON);
    VERBOSE(VI.SetAmmeterCompensation(masterPinML, false));
    VERBOSE(VI.ForceV(masterPinML, FPVI_FV_DEF));
    FPVI_CHECK_REGISTER(masterPinML, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_DEF);

    FPVI_CHECK_REGISTER(masterPinML, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, CH_FMODE_BW_MUX_DEF);
    VERBOSE(VI.SetBandwidth(masterPinML, bandwidthFreq));
    VERBOSE_CHECK_CLOSE(masterPinML, bandwidthFreq, VI.GetBandwidth(masterPinML), 0.0);
    FPVI_CHECK_REGISTER(masterPinML, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, CH_FMODE_BW_MUX_20kHz);

    VERBOSE(VI.SetBandwidthFactors(masterPinML, 0.0, 0.0, loopGain));
    FPVI_CHECK_REGISTER(masterPinML, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, CH_FMODE_BW_MUX_20kHz); // frequency doesn't change
    VERBOSE(VI.GetBandwidthFactors(masterPinML, resultBulkCapTC, resultIntegratorTC, resultLoopGain));
    VERBOSE_CHECK_CLOSE(masterPinML, 0.0, resultBulkCapTC, 0.0);
    VERBOSE_CHECK_CLOSE(masterPinML, 0.0, resultIntegratorTC, 0.0);
    VERBOSE_CHECK_CLOSE(masterPinML, loopGain, resultLoopGain, 0.0);

    VERBOSE(VI.SetBandwidthV(masterPinML, compType, vcLoad));
    VERBOSE_CHECK_CLOSE(masterPinML, FloatM1D(masterPinML.GetNumPins(), vcLoad), VI.GetCompensationVCload(masterPinML), 0.0);
    VERBOSE_CHECK_EQUAL(masterPinML, VICompensationTypeM1D(masterPinML.GetNumPins(), compType), VI.GetCompensationVType(masterPinML));

    // Restore to default
    VERBOSE(VI.SetDefaultBandwidth(masterPinML));
    VERBOSE_CHECK_CLOSE(masterPinML, FloatM1D(masterPinML.GetNumPins(), FPVI_BANDWIDTH_DEF), VI.GetBandwidth(masterPinML), 0.0);
    FPVI_CHECK_REGISTER(allVi, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, CH_FMODE_BW_MUX_DEF);
  }
  VERBOSE(VI.SetConfigIndependent(masterPinML));
}

TEST(TestAmmeterAndLoadCompensationSeq)
{
  PrintTestName(IsTestAmmeterAndLoadCompensationSeq);

  const unsigned numPins(viah.GetNumPins());
  const FloatM gainM(FPVI_BANDWIDTH_GAIN_DEF);
  const VICompensationTypeM compType(VI_COMP_MIN_OVERSHOOT);

  FloatM1D bulkCapResultM1D;
  FloatM1D integratorResultM1D;
  FloatM1D loopGainResultM1D;

  VERBOSE(SEQ.BeginRecording("AmmeterAndLoadCompensation"));
  {
    VERBOSE(VI.SetAmmeterCompensation(pin1ah, true));
    VERBOSE(VI.GetAmmeterCompensationState(pin1ah));

    VERBOSE(VI.SetAmmeterCompensation(viah, BoolM1D(viah.GetNumPins(), false)));
    VERBOSE(VI.GetAmmeterCompensationState(viah));

    VERBOSE(VI.SetBandwidth(pin1ah, 10000));
    VERBOSE(VI.GetBandwidth(pin1ah));

    VERBOSE(VI.SetBandwidth(viah, 5000));
    VERBOSE(VI.GetBandwidth(viah));

    VERBOSE(VI.SetBandwidthFactors(pin1ah, 1.0, 1.0, 1.0));
    VERBOSE(VI.GetBandwidthFactors(pin1ah, bulkCapResultM1D, integratorResultM1D, loopGainResultM1D));

    VERBOSE(VI.SetBandwidthFactors(viah, 0.0, 0.0, 0.0));
    VERBOSE(VI.GetBandwidthFactors(pin1ah, bulkCapResultM1D, integratorResultM1D, loopGainResultM1D));

    VERBOSE(VI.SetBandwidthV(pin1ah, VICompensationTypeM(VI_COMP_MIN_SETTLING_TIME), FloatM(1.0)));
    VERBOSE(VI.GetCompensationVCload(pin1ah));
    VERBOSE(VI.GetCompensationVType(pin1ah));

    VERBOSE(VI.SetBandwidthV(viah, VICompensationTypeM1D(viah.GetNumPins(), VI_COMP_MIN_OVERSHOOT), FloatM1D(viah.GetNumPins(), 0.0)));
    VERBOSE(VI.GetCompensationVCload(viah));
    VERBOSE(VI.GetCompensationVType(viah));

    VERBOSE(VI.SetDefaultBandwidth(viah));
  }
  VERBOSE(SEQ.EndRecording());

  VERBOSE(SEQ.Start("AmmeterAndLoadCompensation"));
  bool isTimout(false);
  VERBOSE(isTimout = SEQ.Wait()); // stops further program execution until after the sequence finishes execution or a timeout
  if (isTimout)
    VERBOSE(SEQ.Stop()); // aborts the currently executing sequence
}

TEST(TestTransientDetect)
{
  PrintTestName(IsTestTransientDetect);
  std::ostringstream stm;

  subTestHeader("SetTransientLimits and Enable/DisableTransientDetect");
  {
    struct TransientLimitsTest {
      const char* pins;
      const VIMeasureTypeS viMode;
      const VITransientStatusS limMode;
      const double highLim;
      const double lowLim;
      const double expHighLim;
      const double expLowLim;
      const bool expEnable;
    };
    
    std::vector<TransientLimitsTest> const testsTransientLimits {
      //pins     viMode         limMode                   highLim  lowLim  expHighLim  expLowLim  expEnable
      {"pin1ah", VI_MEASURE_V,  VI_TRANSIENT_TRIP_HIGH,    15.0,     -0.5,    15.0,     -60.0,    true}, // Test VI_MEASURE_V TRIP_HIGH/LOW/BOTH/NONE functionality
      {"pin1ah", VI_MEASURE_V,  VI_TRANSIENT_TRIP_LOW,     15.0,     -0.5,    60.0,      -0.5,    true},
      {"pin1ah", VI_MEASURE_V,  VI_TRANSIENT_TRIP_BOTH,    15.0,     -0.5,    15.0,      -0.5,    true},
      {"pin1ah", VI_MEASURE_V,  VI_TRANSIENT_TRIP_NONE,    15.0,     -0.5,    60.0,     -60.0,   false},
      {"pin1ah", VI_MEASURE_V,  VI_TRANSIENT_TRIP_BOTH,   -45.0,    -60.0,   -45.0,     -60.0,    true}, // Test VI_MEASURE_V highLim > lowLim ranges
      {"pin1ah", VI_MEASURE_V,  VI_TRANSIENT_TRIP_BOTH,   -30.0,    -45.0,   -30.0,     -45.0,    true},
      {"pin1ah", VI_MEASURE_V,  VI_TRANSIENT_TRIP_BOTH,   -15.0,    -30.0,   -15.0,     -30.0,    true},
      {"pin1ah", VI_MEASURE_V,  VI_TRANSIENT_TRIP_BOTH,     0.0,    -15.0,     0.0,     -15.0,    true},
      {"pin1ah", VI_MEASURE_V,  VI_TRANSIENT_TRIP_BOTH,    15.0,      0.0,    15.0,       0.0,    true},
      {"pin1ah", VI_MEASURE_V,  VI_TRANSIENT_TRIP_BOTH,    30.0,     15.0,    30.0,      15.0,    true},
      {"pin1ah", VI_MEASURE_V,  VI_TRANSIENT_TRIP_BOTH,    45.0,     30.0,    45.0,      30.0,    true},
      {"pin1ah", VI_MEASURE_V,  VI_TRANSIENT_TRIP_BOTH,    60.0,     45.0,    60.0,      45.0,    true},
      {"pin1ah", VI_MEASURE_V,  VI_TRANSIENT_TRIP_BOTH,    60.0,    -60.0,    60.0,     -60.0,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_HIGH,     1.5,     -2.5,     1.5,      -5.0,    true}, // Test VI_MEASURE_I TRIP_HIGH/LOW/BOTH functionality
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_LOW,      1.5,     -2.5,     5.0,      -2.5,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH,     1.5,     -2.5,     1.5,      -2.5,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH,    -2.5,     -5.0,    -2.5,      -5.0,    true}, // Test VI_MEASURE_I highLim > lowLim ranges
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH, -500e-3,     -2.5, -500e-3,      -2.5,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH,  -50e-3,  -500e-3,  -50e-3,   -500e-3,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH,   -5e-3,   -50e-3,   -5e-3,    -50e-3,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH, -500e-6,    -5e-3, -500e-6,     -5e-3,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH,  -50e-6,  -500e-6,  -50e-6,   -500e-6,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH,   -5e-6,   -50e-6,   -5e-6,    -50e-6,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH,     0.0,    -5e-6,     0.0,     -5e-6,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH,    5e-6,      0.0,    5e-6,       0.0,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH,   50e-6,     5e-6,   50e-6,      5e-6,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH,  500e-6,    50e-6,  500e-6,     50e-6,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH,    5e-3,   500e-6,    5e-3,    500e-6,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH,   50e-3,     5e-3,   50e-3,      5e-3,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH,  500e-3,    50e-3,  500e-3,     50e-3,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH,     2.5,   500e-3,     2.5,    500e-3,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH,     5.0,      2.5,     5.0,       2.5,    true},
      {"pin1ah", VI_MEASURE_I,  VI_TRANSIENT_TRIP_BOTH,     5.0,     -5.0,     5.0,      -5.0,    true}
    };

    struct GangStack {
      const double gang; // current
      const double stack; // voltage
    };

    std::vector<GangStack> const testGangStack {
      {4, 1},
      {3, 1},
      {2, 1},
      {2, 2},
      {1, 2},
      {1, 3},
      {1, 4}
    };

    unsigned idx(0);
    const unsigned numCases(testGangStack.size() * testsTransientLimits.size());
    for (const auto& testStackGang : testGangStack) {
      for (const auto& test : testsTransientLimits) {
        stm.str(""); stm.clear();
        stm << "Subtest " << (++idx) << " of " << numCases << ", gang " << testStackGang.gang << ", stack " << testStackGang.stack 
                          << ", VI.SetTransientLimits(" << test.pins << ", " << test.viMode << ", " << test.limMode << ", " << test.highLim << ", " << test.lowLim << ");";
        subTestHeader(stm.str(), 3);

        // "Out of Range" based on prMeasureIRange, not prConfigI
        if (test.viMode == VI_MEASURE_I && (fabs(test.highLim * testStackGang.gang) > (FPVI_CURRENT_MAX * 1.1) || fabs(test.lowLim * testStackGang.gang) > (FPVI_CURRENT_MAX * 1.1))) {
          subTestHeader("Skipped for ganging out of range", 3);
          continue;
        }

        const PinML& testpins(test.pins);
        VERBOSE(VI.SetConfig(testpins, (FPVI_VOLTAGE_MAX * testStackGang.stack), (FPVI_CURRENT_MAX * testStackGang.gang)));

        VERBOSE_CHECK_EQUAL(testpins, false, VI.GetTransientEnable(testpins));
        VERBOSE_CHECK_EQUAL(testpins, VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(testpins));
        VERBOSE_CHECK_EQUAL(testpins, VI_MEASURE_V, VI.GetTransientType(testpins));
        VERBOSE_CHECK_CLOSE(testpins, FPVI_VOLTAGE_MAX, VI.GetTransientHighLimit(testpins), 0.0);
        VERBOSE_CHECK_CLOSE(testpins, FPVI_VOLTAGE_MIN, VI.GetTransientLowLimit(testpins), 0.0);

        VERBOSE(VI.SetTransientLimits(testpins, test.viMode, test.limMode, test.highLim * ((test.viMode == VI_MEASURE_V) ? testStackGang.stack : testStackGang.gang)
                                                                         , test.lowLim * ((test.viMode == VI_MEASURE_V) ? testStackGang.stack : testStackGang.gang)));

        VERBOSE_CHECK_EQUAL(testpins, test.expEnable, VI.GetTransientEnable(testpins));
        VERBOSE_CHECK_EQUAL(testpins, test.limMode, VI.GetTransientMode(testpins));
        VERBOSE_CHECK_EQUAL(testpins, test.viMode, VI.GetTransientType(testpins));
        VERBOSE_CHECK_CLOSE(testpins, (test.expHighLim * ((test.viMode == VI_MEASURE_V) ? testStackGang.stack : testStackGang.gang)), VI.GetTransientHighLimit(testpins), 0.0);
        VERBOSE_CHECK_CLOSE(testpins, (test.expLowLim * ((test.viMode == VI_MEASURE_V) ? testStackGang.stack : testStackGang.gang)), VI.GetTransientLowLimit(testpins), 0.0);

        // Restore to default
        VERBOSE(VI.SetConfigIndependent(testpins));
        VERBOSE(VI.SetTransientLimits(testpins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
        VERBOSE(VI.DisableTransientDetect(testpins));
      }
    }
  }

  subTestHeader("SetTransientLimits VI_MEASURE_I Ranges");
  {
    struct RangeInfo {
      double const dval; // sw max range [-dval, +dval]
      double const fullScale; // dac fullscale max range [-fullScale, +fullScale]
      double const lsb; // dac lsb
      int const calIdx; // index to StiQfviCalibration methods
      unsigned const awgIdx; // index to FS AWG_{START/END/STEP_SZ}_VAL lsb tables
      unsigned const uval; // range register value
    };

    std::vector<RangeInfo> const testIRanges {
      {  5e-6, 2.425, 2.425 /   5e-6, 12, 0, 0}, // using rangeCI.uval instead
      { 50e-6, 2.425, 2.425 /  50e-6, 11, 0, 0},
      {500e-6, 2.423, 2.423 / 500e-6, 10, 0, 0},
      {  5e-3, 2.399, 2.399 /   5e-3,  9, 0, 0},
      { 50e-3, 2.401, 2.401 /  50e-3,  8, 0, 0},
      {500e-3, 2.399, 2.399 / 500e-3,  7, 0, 0},
      {  5.0 , 2.399, 2.399 /   5.0 ,  6, 0, 0},
    };

    auto d2uTDac = [] (double limit, double dval, double lsb, double fullScale, bool isVRange) {
      unsigned constexpr CH_TDAC_DATA_TH_DATA_DAC_MAX_MASKED(CH_TDAC_DATA_TH_DATA & (0x7FFF << CH_TDAC_DATA_TH_DATA_OFFSET)); // masked max output value in 2s complement of DAC A in the AD5752
      unsigned constexpr CH_TDAC_DATA_TH_DATA_DAC_MIN(0x8000); // min output value in 2s complement of DAC B in the AD5752
      unsigned constexpr CH_TDAC_DATA_TH_DATA_DAC_MIN_MASKED(CH_TDAC_DATA_TH_DATA & (CH_TDAC_DATA_TH_DATA_DAC_MIN << CH_TDAC_DATA_TH_DATA_OFFSET)); // masked min output value in 2s complement of DAC B in the AD5752
      if (!isVRange)
        limit = -limit; // is range I

      // convert limit value to input of comparator for DAC conversion
      limit += dval;
      limit *= lsb; // lsb contains inverse of comparator lsb
      limit -= fullScale; // comparator fullScale

      // convert limit value to DAC input
      static double const CH_TDAC_DATA_TH_DATA_DMAX(4.096);
      static double const CH_TDAC_DATA_TH_DATA_LSB_INV(CH_TDAC_DATA_TH_DATA / (2 * CH_TDAC_DATA_TH_DATA_DMAX));
      limit += CH_TDAC_DATA_TH_DATA_DMAX;
      limit *= CH_TDAC_DATA_TH_DATA_LSB_INV;

      // convert to DAC reg value with over/underflow handling
      int dacRegVal = static_cast<int>(limit);
      return (dacRegVal > static_cast<int>(CH_TDAC_DATA_TH_DATA)) ? CH_TDAC_DATA_TH_DATA_DAC_MAX_MASKED :
            (dacRegVal < 0)                                      ? CH_TDAC_DATA_TH_DATA_DAC_MIN_MASKED :
                                                                    (CH_TDAC_DATA_TH_DATA & (static_cast<unsigned>(dacRegVal + CH_TDAC_DATA_TH_DATA_DAC_MIN)) << CH_TDAC_DATA_TH_DATA_OFFSET);
    };


    unsigned idx(0);
    for (const RangeInfo testIRange : testIRanges) {
      VERBOSE(VI.SetMeasureIRange(pin1ah, testIRange.dval));
      VERBOSE(VI.SetTransientLimits(pin1ah, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, testIRange.dval * 1.1, testIRange.dval * -1.1));

      VERBOSE_CHECK_CLOSE(pin1ah, testIRange.dval * 1.1, VI.GetTransientHighLimit(pin1ah), 0.0);
      VERBOSE_CHECK_CLOSE(pin1ah, testIRange.dval * -1.1, VI.GetTransientLowLimit(pin1ah), 0.0);
      FPVI_CHECK_REGISTER(pin1ah, CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA, CH_TDAC_DATA_TH_DATA_OFFSET, d2uTDac(testIRange.dval * -1.1, testIRange.dval, testIRange.lsb, testIRange.fullScale, false));
    }

    // Restore to default
    VERBOSE(VI.SetMeasureIRange(pin1ah, FPVI_CURRENT_MAX));
    VERBOSE(VI.SetTransientLimits(pin1ah, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
    VERBOSE(VI.DisableTransientDetect(pin1ah));
  }

  subTestHeader("SetTransientLimits SetConfigIndependent & Initialize Behavior");
  {
    PinML const masterPin("pin1ah");
    PinML const slavePin("pin2ah");
    PinML const allPins(masterPin+slavePin);
    double const stackVMax(FPVI_VOLTAGE_MAX * 2); // Stack by 2
    double const stackVMin(FPVI_VOLTAGE_MIN * 2);
    double const gangIMax((FPVI_CURRENT_MAX / 2) * 2); // Transient gang limit is 5.5A, so gang 2.5A by 2
    double const gangIMin((FPVI_CURRENT_MIN / 2) * 2);

    // Test VI_MEASURE_V stacked limits, master updates cache + hw, slave updates hw only
    // TODO dashboard: should not be able to get slave channels in gang/stack config
    VERBOSE(VI.SetConfig(masterPin, stackVMax, gangIMax));
    {
      VERBOSE(VI.SetTransientLimits(masterPin, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, stackVMax, stackVMin));
      VERBOSE_CHECK_CLOSE(masterPin, stackVMax, VI.GetTransientHighLimit(masterPin), 0.0);
      VERBOSE_CHECK_CLOSE(masterPin, stackVMin, VI.GetTransientLowLimit(masterPin), 0.0);
      VERBOSE_CHECK_CLOSE(slavePin, FPVI_VOLTAGE_MAX, VI.GetTransientHighLimit(slavePin), 0.0);
      VERBOSE_CHECK_CLOSE(slavePin, FPVI_VOLTAGE_MIN, VI.GetTransientLowLimit(slavePin), 0.0);
      FPVI_CHECK_REGISTER(allPins, CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA, CH_TDAC_DATA_TH_DATA_OFFSET, 0xaefa);
    }

    // TODO dashboard: transient caches and hw for master + slave channels unaffected after VI.SetConfigIndependent()
    VERBOSE(VI.SetConfigIndependent(masterPin));
    VERBOSE_CHECK_CLOSE(masterPin, stackVMax, VI.GetTransientHighLimit(masterPin), 0.0);
    VERBOSE_CHECK_CLOSE(masterPin, stackVMin, VI.GetTransientLowLimit(masterPin), 0.0);
    VERBOSE_CHECK_CLOSE(slavePin, FPVI_VOLTAGE_MAX, VI.GetTransientHighLimit(slavePin), 0.0);
    VERBOSE_CHECK_CLOSE(slavePin, FPVI_VOLTAGE_MIN, VI.GetTransientLowLimit(slavePin), 0.0);
    FPVI_CHECK_REGISTER(allPins, CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA, CH_TDAC_DATA_TH_DATA_OFFSET, 0xaefa);

    // transient caches and hw for master channel resets to default after VI.Initialize()
    VERBOSE(VI.Initialize(masterPin));
    VERBOSE_CHECK_CLOSE(masterPin, FPVI_VOLTAGE_MAX, VI.GetTransientHighLimit(masterPin), 0.0);
    VERBOSE_CHECK_CLOSE(masterPin, FPVI_VOLTAGE_MIN, VI.GetTransientLowLimit(masterPin), 0.0);
    FPVI_CHECK_REGISTER(masterPin, CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA, CH_TDAC_DATA_TH_DATA_OFFSET, 0x8000);

    // Test VI_MEASURE_I ganged limits, master updates cache + hw, slave updates hw only
    // TODO dashboard: should not be able to get slave channels in gang/stack config
    VERBOSE(VI.SetConfig(masterPin, stackVMax, gangIMax));
    {
      VERBOSE(VI.SetTransientLimits(masterPin, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, gangIMax, gangIMin));
      VERBOSE_CHECK_CLOSE(masterPin, gangIMax, VI.GetTransientHighLimit(masterPin), 0.0);
      VERBOSE_CHECK_CLOSE(masterPin, gangIMin, VI.GetTransientLowLimit(masterPin), 0.0);
      VERBOSE_CHECK_CLOSE(slavePin, FPVI_VOLTAGE_MAX, VI.GetTransientHighLimit(slavePin), 0.0);
      VERBOSE_CHECK_CLOSE(slavePin, FPVI_VOLTAGE_MIN, VI.GetTransientLowLimit(slavePin), 0.0);
      FPVI_CHECK_REGISTER(allPins, CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA, CH_TDAC_DATA_TH_DATA_OFFSET, 0x4af7);
    }

    // TODO dashboard: transient caches and hw for master + slave channels unaffected after VI.SetConfigIndependent()
    VERBOSE(VI.SetConfigIndependent(masterPin));
    VERBOSE_CHECK_CLOSE(masterPin, gangIMax, VI.GetTransientHighLimit(masterPin), 0.0);
    VERBOSE_CHECK_CLOSE(masterPin, gangIMin, VI.GetTransientLowLimit(masterPin), 0.0);
    VERBOSE_CHECK_CLOSE(slavePin, FPVI_VOLTAGE_MAX, VI.GetTransientHighLimit(slavePin), 0.0);
    VERBOSE_CHECK_CLOSE(slavePin, FPVI_VOLTAGE_MIN, VI.GetTransientLowLimit(slavePin), 0.0);
    FPVI_CHECK_REGISTER(allPins, CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA, CH_TDAC_DATA_TH_DATA_OFFSET, 0x4af7);

    // transient caches and hw for master channel resets to default after VI.Initialize()
    VERBOSE(VI.Initialize(masterPin));
    VERBOSE_CHECK_CLOSE(masterPin, FPVI_VOLTAGE_MAX, VI.GetTransientHighLimit(masterPin), 0.0);
    VERBOSE_CHECK_CLOSE(masterPin, FPVI_VOLTAGE_MIN, VI.GetTransientLowLimit(masterPin), 0.0);
    FPVI_CHECK_REGISTER(masterPin, CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA, CH_TDAC_DATA_TH_DATA_OFFSET, 0x8000);

    // Restore to default
    VERBOSE(VI.SetTransientLimits(allPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
    VERBOSE(VI.DisableTransientDetect(allPins));
  }

  subTestHeader("SetTransientLimits Initialize Clears Master & Slaves in SetConfig");
  {
    PinML const masterPin_1("pin1dh");
    PinML const masterPins_1_3("pin1dh+pin3dh");
    double const transientILimMax(FPVI_CURRENT_MAX);
    double const transientILimMin(FPVI_CURRENT_MIN);
    VITransientStatusS const transientMode(VI_TRANSIENT_TRIP_LOW);
    VIMeasureTypeS const transientType(VI_MEASURE_I);

    // set config to stack by 2 for master pins 1 and 3
    // TODO dashboard: should not be able to get slave channels in gang/stack config
    VERBOSE(VI.SetConfig(masterPins_1_3, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX));
    {
      VERBOSE(VI.SetTransientLimits(masterPins_1_3, transientType, transientMode, transientILimMax, transientILimMin));
      VERBOSE_CHECK_CLOSE(masterPins_1_3, transientILimMax, VI.GetTransientHighLimit(masterPins_1_3), 0.0);
      VERBOSE_CHECK_CLOSE(masterPins_1_3, transientILimMin, VI.GetTransientLowLimit(masterPins_1_3), 0.0);
      VERBOSE_CHECK_EQUAL(masterPins_1_3, transientMode, VI.GetTransientMode(masterPins_1_3));
      VERBOSE_CHECK_EQUAL(masterPins_1_3, transientType, VI.GetTransientType(masterPins_1_3));
      VERBOSE_CHECK_EQUAL(masterPins_1_3, true, VI.GetTransientEnable(masterPins_1_3));
      FPVI_CHECK_REGISTER(masterPins_1_3, CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA, CH_TDAC_DATA_TH_DATA_OFFSET, 0x4af7);
    }
    VERBOSE(VI.SetConfigIndependent(masterPins_1_3)); // does not update hw or caches

    // set config to stack by 4 for master pin 1, slave pin 3 still dirty
    VERBOSE(VI.SetConfig(masterPin_1, FPVI_VOLTAGE_MAX * 4, FPVI_CURRENT_MAX));
    {
      // initialize in config cleans caches and hw for master and slave channels
      VERBOSE(VI.Initialize(masterPin_1));
      VERBOSE_CHECK_CLOSE(masterPins_1_3, FPVI_VOLTAGE_MAX, VI.GetTransientHighLimit(masterPins_1_3), 0.0);
      VERBOSE_CHECK_CLOSE(masterPins_1_3, FPVI_VOLTAGE_MIN, VI.GetTransientLowLimit(masterPins_1_3), 0.0);
      VERBOSE_CHECK_EQUAL(masterPins_1_3, VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(masterPins_1_3));
      VERBOSE_CHECK_EQUAL(masterPins_1_3, VI_MEASURE_V, VI.GetTransientType(masterPins_1_3));
      VERBOSE_CHECK_EQUAL(masterPins_1_3, false, VI.GetTransientEnable(masterPins_1_3));
      FPVI_CHECK_REGISTER(masterPins_1_3, CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA, CH_TDAC_DATA_TH_DATA_OFFSET, 0x8000);
    }
    VERBOSE(VI.SetConfigIndependent(masterPin_1));

    // Restore to default
    VERBOSE(VI.SetTransientLimits(masterPins_1_3, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
    VERBOSE(VI.DisableTransientDetect(masterPins_1_3));
  }

  subTestHeader("SetTransientLimits Clear Previously Master Channels");
  {
    PinML const masterPin_1("pin1ah");
    PinML const masterPin_3("pin3ah");
    PinML const masterPins_1_3("pin1ah+pin3ah");
    PinML const slavePins_2_4("pin2ah+pin4ah");
    PinML const allPins(masterPins_1_3 + slavePins_2_4);
    double const transientVLimMax(FPVI_VOLTAGE_MAX);
    double const transientVLimMin(FPVI_VOLTAGE_MIN);

    // set config to stack by 2 for master pins 1 and 3, slave pins 2 and 4 are default hw and cache
    // TODO dashboard: should not be able to get slave channels in gang/stack config
    VERBOSE(VI.SetConfig(masterPins_1_3, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX));
    {
      VERBOSE(VI.SetTransientLimits(masterPins_1_3, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, transientVLimMax, transientVLimMin));

      VERBOSE_CHECK_CLOSE(masterPins_1_3, transientVLimMax, VI.GetTransientHighLimit(masterPins_1_3), 0.0);
      VERBOSE_CHECK_CLOSE(masterPins_1_3, transientVLimMin, VI.GetTransientLowLimit(masterPins_1_3), 0.0);
      VERBOSE_CHECK_EQUAL(masterPins_1_3, true, VI.GetTransientEnable(masterPins_1_3));

      VERBOSE_CHECK_CLOSE(slavePins_2_4, FPVI_VOLTAGE_MAX, VI.GetTransientHighLimit(slavePins_2_4), 0.0);
      VERBOSE_CHECK_CLOSE(slavePins_2_4, FPVI_VOLTAGE_MIN, VI.GetTransientLowLimit(slavePins_2_4), 0.0);
      VERBOSE_CHECK_EQUAL(slavePins_2_4, false, VI.GetTransientEnable(slavePins_2_4));
      
      FPVI_CHECK_REGISTER(allPins, CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA, CH_TDAC_DATA_TH_DATA_OFFSET, 0xd77c);
    }
    VERBOSE(VI.SetConfigIndependent(masterPins_1_3)); // does not update hw or caches

    // set config to stack by 4 for master pin 1, slave pins 2 and 4 still default,
    // set the same limits as last test to see register change with new stacked value
    // TODO dashboard: should not be able to get slave channels in gang/stack config
    VERBOSE(VI.SetConfig(masterPin_1, FPVI_VOLTAGE_MAX * 4, FPVI_CURRENT_MAX));
    {
      VERBOSE(VI.SetTransientLimits(masterPin_1, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, transientVLimMax, transientVLimMin)); // slightly change call to avoid isRedundant
      VERBOSE(VI.SetTransientLimits(masterPin_1, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, transientVLimMax, transientVLimMin));

      VERBOSE_CHECK_CLOSE(masterPins_1_3, transientVLimMax, VI.GetTransientHighLimit(masterPins_1_3), 0.0);
      VERBOSE_CHECK_CLOSE(masterPins_1_3, transientVLimMin, VI.GetTransientLowLimit(masterPins_1_3), 0.0);
      VERBOSE_CHECK_EQUAL(masterPins_1_3, true, VI.GetTransientEnable(masterPins_1_3));

      // TODO dashboard: after changing config slave caches out of sync, previously master (now slave) pin 3 should clear hw and cache on FPVI (not FPVIx), uncomment when fixed
      //VERBOSE_CHECK_CLOSE(masterPin_3, (isAllPinsFPVI(masterPin_3)) ? FPVI_VOLTAGE_MAX : transientVLimMax, VI.GetTransientHighLimit(masterPin_3), 0.0); // FPVIx is out of sync
      //VERBOSE_CHECK_CLOSE(masterPin_3, (isAllPinsFPVI(masterPin_3)) ? FPVI_VOLTAGE_MIN : transientVLimMin, VI.GetTransientLowLimit(masterPin_3), 0.0); // FPVIx is out of sync
      //VERBOSE_CHECK_EQUAL(masterPin_3, (isAllPinsFPVI(masterPin_3)) ? false : true, VI.GetTransientEnable(masterPin_3));

      VERBOSE_CHECK_CLOSE(slavePins_2_4, FPVI_VOLTAGE_MAX, VI.GetTransientHighLimit(slavePins_2_4), 0.0);
      VERBOSE_CHECK_CLOSE(slavePins_2_4, FPVI_VOLTAGE_MIN, VI.GetTransientLowLimit(slavePins_2_4), 0.0);
      VERBOSE_CHECK_EQUAL(slavePins_2_4, false, VI.GetTransientEnable(slavePins_2_4));
      
      FPVI_CHECK_REGISTER(allPins, CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA, CH_TDAC_DATA_TH_DATA_OFFSET, 0xebbe);
    }
    VERBOSE(VI.SetConfigIndependent(masterPin_1));

    // Restore to default
    VERBOSE(VI.SetTransientLimits(allPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
    VERBOSE(VI.DisableTransientDetect(allPins));
  }

  subTestHeader("SetConfig After SetTransientLimits Multiplies Limits");
  {
    PinML const masterPins("pin1ah+pin3ah");
    PinML const masterSlavePin("pin3ah");
    float const measIRange(500e-3);
    float const transientLimI(510e-3);

    // set meas I range and transient for pin1ah and pin3ah
    VERBOSE(VI.SetMeasureIRange(masterPins, measIRange));
    VERBOSE(VI.SetTransientLimits(masterPins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, transientLimI, -transientLimI));
    VERBOSE_CHECK_CLOSE(masterPins, measIRange, VI.GetMeasureIRange(masterPins), 0.0);
    VERBOSE_CHECK_CLOSE(masterPins, transientLimI, VI.GetTransientHighLimit(masterPins), 0.0);
    VERBOSE_CHECK_CLOSE(masterPins, -transientLimI, VI.GetTransientLowLimit(masterPins), 0.0);

    // TODO dashboard: set config gang by 4 will update range on master, but not update transient limits (quadrouples limits for pin1ah)
    // TODO dashboard: should not be able to get slave channels in gang/stack config
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 4));
    {
      VERBOSE_CHECK_CLOSE(pin1ah, (isAllPinsFPVI(pin1ah)) ? measIRange : FPVI_CURRENT_MAX, VI.GetMeasureIRange(pin1ah), 0.0);
      VERBOSE_CHECK_CLOSE(masterSlavePin, measIRange, VI.GetMeasureIRange(masterSlavePin), 0.0);
      VERBOSE_CHECK_CLOSE(masterPins, transientLimI, VI.GetTransientHighLimit(masterPins), 0.0); // should be revalidated
      VERBOSE_CHECK_CLOSE(masterPins, -transientLimI, VI.GetTransientLowLimit(masterPins), 0.0); // should be revalidated
      FPVI_CHECK_REGISTER(masterPins, CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA, CH_TDAC_DATA_TH_DATA_OFFSET, 0x4c77);

      // need to call SetTransientLimits() to update limits to new stacked value (divided by 4)
      if(!isAllPinsFPVI(pin1ah)) VERBOSE(VI.SetMeasureIRange(pin1ah, measIRange)); // TODO need all pins to be same range value
      VERBOSE(VI.SetTransientLimits(pin1ah, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, transientLimI, -transientLimI)); // slightly change call to not hit isRedundant
      VERBOSE(VI.SetTransientLimits(pin1ah, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, transientLimI, -transientLimI));
      FPVI_CHECK_REGISTER(masterPins, CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA, CH_TDAC_DATA_TH_DATA_OFFSET, 0x131d);
    }
    VERBOSE(VI.SetConfigIndependent(pin1ah));

    // Restore to default
    VERBOSE(VI.SetMeasureIRange(masterPins, FPVI_IRANGE_DEF));
    VERBOSE(VI.SetTransientLimits(masterPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
    VERBOSE(VI.DisableTransientDetect(masterPins));
  }

  subTestHeader("Transient Limits Not Updating After SetConfig");
  {
    // TODO dashboard: should not be able to get slave channels in gang/stack config
    VERBOSE(VI.SetConfig(pin1ah, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 4));
    {
      // change meas I range and transient to ganged max
      VERBOSE(VI.SetMeasureIRange(pin1ah, FPVI_CURRENT_MAX * 4));
      VERBOSE(VI.SetTransientLimits(pin1ah, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, FPVI_CURRENT_MAX * 4, -FPVI_CURRENT_MAX * 4));
      VERBOSE_CHECK_CLOSE(pin1ah, FPVI_CURRENT_MAX * 4, VI.GetMeasureIRange(pin1ah), 0.0);
      VERBOSE_CHECK_CLOSE(pin1ah, FPVI_CURRENT_MAX * 4, VI.GetTransientHighLimit(pin1ah), 0.0);
      VERBOSE_CHECK_CLOSE(pin1ah, -FPVI_CURRENT_MAX * 4, VI.GetTransientLowLimit(pin1ah), 0.0);
    }
    VERBOSE(VI.SetConfigIndependent(pin1ah));
    
    // TODO dashboard: config independent updates measure I range back to 5A, but does NOT revalidate transient limits, and does not throw error
    VERBOSE_CHECK_CLOSE(pin1ah, FPVI_CURRENT_MAX, VI.GetMeasureIRange(pin1ah), 0.0);
    VERBOSE_CHECK_CLOSE(pin1ah, FPVI_CURRENT_MAX * 4, VI.GetTransientHighLimit(pin1ah), 0.0); // should be revalidated
    VERBOSE_CHECK_CLOSE(pin1ah, -FPVI_CURRENT_MAX * 4, VI.GetTransientLowLimit(pin1ah), 0.0); // should be revalidated

    // Restore to default
    VERBOSE(VI.SetMeasureIRange(pin1ah, FPVI_IRANGE_DEF));
    VERBOSE(VI.SetTransientLimits(pin1ah, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
    VERBOSE(VI.DisableTransientDetect(pin1ah));
  }

  // Test for SPR192078, the transient DAC should not be changed to MI when FV.
  subTestHeader("SetTransientLimit between FI and FV");
  {
    const VITransientStatusS detectModes[] = {VI_TRANSIENT_TRIP_LOW, VI_TRANSIENT_TRIP_HIGH};
    for (auto mode : detectModes) {
      VERBOSE(VI.SetClampsV(pin1ah, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
      VERBOSE(VI.ForceI(pin1ah, FPVI_FI_DEF, FPVI_IRANGE_DEF));
      VERBOSE(VI.SetTransientLimits(pin1ah, VI_MEASURE_V, mode, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
      const unsigned CH_TDAC_DATA_TH_DATA_DAC_MIN(0x8000);
      const unsigned lowRegVal(0xaefa); // calculate by -60V in 60V range
      const unsigned transientDac((mode == VI_TRANSIENT_TRIP_LOW) ? lowRegVal : CH_TDAC_DATA_TH_DATA & (CH_TDAC_DATA_TH_DATA_DAC_MIN << CH_TDAC_DATA_TH_DATA_OFFSET));
      FPVI_CHECK_REGISTER(pin1ah, CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA, CH_TDAC_DATA_TH_DATA_OFFSET, transientDac);

      VERBOSE(VI.ForceV(pin1ah, FPVI_FV_DEF, FPVI_FVRANGE_DEF));
      FPVI_CHECK_REGISTER(pin1ah, CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA, CH_TDAC_DATA_TH_DATA_OFFSET, transientDac);

      VERBOSE(VI.DisableTransientDetect(pin1ah));
    }
  }
}

TEST(TestTransientDetectSeq)
{
  PrintTestName(IsTestTransientDetectSeq);

  const unsigned numPins(viah.GetNumPins());

  VERBOSE(SEQ.BeginRecording("TransientDetect"));
  {
    VERBOSE(VI.SetTransientLimits(viah, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
    VERBOSE(VI.EnableTransientDetect(viah));
    VERBOSE(VI.DisableTransientDetect(viah));
    VERBOSE(VI.GetTransientEnable(viah));
    VERBOSE(VI.GetTransientMode(viah));
    VERBOSE(VI.GetTransientType(viah));
    VERBOSE(VI.GetTransientHighLimit(viah));
    VERBOSE(VI.GetTransientLowLimit(viah));
  }
  VERBOSE(SEQ.EndRecording());

  VERBOSE(SEQ.Start("TransientDetect"));
  bool isTimout(false);
  VERBOSE(isTimout = SEQ.Wait()); // stops further program execution until after the sequence finishes execution or a timeout
  if (isTimout)
    VERBOSE(SEQ.Stop()); // aborts the currently executing sequence
}

TEST(TestMiscellaneous)
{
  PrintTestName(IsTestMiscellaneous);

  subTestHeader("Timeout");
  VERBOSE(VI.SetTimeout(80_sec));
  VERBOSE_CHECK_CLOSE(80, VI.GetTimeout(), 0.0);
  VERBOSE(VI.SetTimeout(FloatS(120_s)));
  VERBOSE_CHECK_CLOSE(120, VI.GetTimeout(), 0.0);
  VERBOSE(VI.SetTimeout(FloatS(1))); //restore back to defaults
  VERBOSE_CHECK_CLOSE(1, VI.GetTimeout(), 0.0);

  subTestHeader("GetConstraints");
  {
    unsigned constexpr FPVI_WF_LOOP_MIN(0);
    unsigned constexpr FPVI_WF_LOOP_MAX(1+(AWG_NUM_LOOPS_LOOPS>>1));
    unsigned constexpr FPVI_WF_SAMPLES_MIN(2);
    unsigned constexpr FPVI_WF_SAMPLES_MAX(1+(AWG_NUM_POINTS_POINTS>>1));
    double constexpr AWG_TRG_TIMER_VAL_MIN(4e-6);
    double constexpr AWG_TRG_TIMER_VAL_LSB(20e-9);
    double constexpr FPVI_WF_SRATE_MIN(1.0 / (AWG_TRG_TIMER_VAL_MIN + AWG_TRG_TIMER_VAL_LSB * AWG_TRG_TIMER_VAL));
    double constexpr FPVI_WF_SRATE_MAX(1.0 / AWG_TRG_TIMER_VAL_MIN);
    double constexpr QFVI_MAX_SAMPLES(4096); // from QFVIGlobals.h
    double constexpr QFVI_MAX_GATE_TIME(0.25420024); // from QFVIGlobals.h

    FloatS1D fmin, fmax;
    UnsignedS1D umin, umax;

    struct GangStack {
      const char* pins;
      const double gang; // current
      const double stack; // voltage
    };

    std::vector<GangStack> const testGangStack {
      {"allVi",  1, 1},
      {"pin1ah", 4, 1},
      {"pin1ah", 3, 1},
      {"pin1ah", 2, 1},
      {"pin1ah", 2, 2},
      {"pin1ah", 1, 2},
      {"pin1ah", 1, 3},
      {"pin1ah", 1, 4}
    };

    int idx(0);
    unsigned const numCases(testGangStack.size());
    for (auto const &testStackGang : testGangStack) {
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << numCases << ", GetContraints, gang by " << testStackGang.gang << ", stack by " << testStackGang.stack;
      subTestHeader(stm.str(), 3);

      const PinML testPins(testStackGang.pins);
      const double stack(testStackGang.stack);
      const double gang(testStackGang.gang);

      VERBOSE(VI.SetConfig(testPins, FPVI_VOLTAGE_MAX * stack, FPVI_CURRENT_MAX * gang));
      {
        // Initialize - none

        // Config
        subTestHeader("Config", 3);
        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_CONFIG_V, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, FPVI_VOLTAGE_MIN * stack, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, FPVI_VOLTAGE_MAX * stack, fmax, 0.0);

        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_CONFIG_I, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, FPVI_CURRENT_MIN * gang, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, FPVI_CURRENT_MAX * gang, fmax, 0.0);

        // Connect
        subTestHeader("Connect", 3);
        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_GATE_TIME, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, FPVI_GATE_TIME_MIN, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, (isAllPinsFPVI(testPins)) ? FPVI_GATE_TIME_MAX : QFVI_MAX_GATE_TIME, fmax, 0.0);

        // Trigger - none

        // Clamps
        subTestHeader("Clamps", 3);
        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_ICLAMP_MIN, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, FPVI_CURRENT_MIN * gang, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, 0.0, fmax, 0.0);

        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_ICLAMP_MAX, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, 0.0, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, FPVI_CURRENT_MAX * gang, fmax, 0.0);

        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_VCLAMP_MIN, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, FPVI_VOLTAGE_MIN * stack, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, 0.0, fmax, 0.0);

        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_VCLAMP_MAX, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, 0.0, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, FPVI_VOLTAGE_MAX * stack, fmax, 0.0);

        // Force
        subTestHeader("Force", 3);
        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_VFORCE, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, FPVI_VOLTAGE_MIN * stack, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, FPVI_VOLTAGE_MAX * stack, fmax, 0.0);

        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_IFORCE, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, FPVI_CURRENT_MIN * gang, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, FPVI_CURRENT_MAX * gang, fmax, 0.0);

        // Measure
        subTestHeader("Measure", 3);
        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_VMEASURE, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, FPVI_VOLTAGE_MIN * stack, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, FPVI_VOLTAGE_MAX * stack, fmax, 0.0);

        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_IMEASURE, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, FPVI_CURRENT_MIN * gang, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, FPVI_CURRENT_MAX * gang, fmax, 0.0);

        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_MEASURE_SAMPLES, umax, umin));
        VERBOSE_CHECK_EQUAL(testPins, FPVI_MEASURE_SAMPLES_MIN, umin);
        VERBOSE_CHECK_EQUAL(testPins, (isAllPinsFPVI(testPins)) ? FPVI_MEASURE_SAMPLES_MAX : QFVI_MAX_SAMPLES, umax);

        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_MEASURE_DELAY, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, (isAllPinsFPVI(testPins)) ? FPVI_SAMPLE_PERIOD_MIN : QFVI_SAMPLE_PERIOD_MINIMUM_R, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, FPVI_SAMPLE_PERIOD_MAX_QFVI, fmax, 0.0);

        // Ripple
        subTestHeader("Ripple", 3);
        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_RIPPLE_GAIN, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, FPVI_RIPPLE_GAIN_DEF, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, FPVI_RIPPLE_GAIN_DEF, fmax, 0.0);

        // Ammeter and Load Compensation
        subTestHeader("Ammeter and Load Compensation", 3);
        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_BANDWIDTH_FREQUENCY, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, FPVI_BANDWIDTH_MIN, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, FPVI_BANDWIDTHI_MAX, fmax, 0.0);

        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_COMP_GAIN, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, FPVI_BANDWIDTH_GAIN_MIN, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, FPVI_BANDWIDTH_GAIN_MAX, fmax, 0.0);

        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_CLOAD, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, FPVI_COMP_MIN, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, FPVI_COMP_MAX, fmax, 0.0);

        // Waveform
        if(isAllPinsFPVI(testPins)) {
          subTestHeader("Waveform", 3);
          VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_WAVEFORM_LOOP_COUNT, umax, umin));
          VERBOSE_CHECK_EQUAL(testPins, FPVI_WF_LOOP_MIN, umin);
          VERBOSE_CHECK_EQUAL(testPins, FPVI_WF_LOOP_MAX, umax);

          VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_WAVEFORM_SAMPLES, umax, umin));
          VERBOSE_CHECK_EQUAL(testPins, FPVI_WF_SAMPLES_MIN, umin);
          VERBOSE_CHECK_EQUAL(testPins, FPVI_WF_SAMPLES_MAX, umax);

          VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_WAVEFORM_SAMPLE_RATE, fmax, fmin));
          VERBOSE_CHECK_CLOSE(testPins, FPVI_WF_SRATE_MIN, fmin, 0.0);
          VERBOSE_CHECK_CLOSE(testPins, FPVI_WF_SRATE_MAX, fmax, 0.0);
        }

        // Transient Detect
        subTestHeader("Transient Detect", 3);
        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_TRANSIENT_VOLTAGE, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, FPVI_VOLTAGE_MIN * stack - 1.0, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, FPVI_VOLTAGE_MAX * stack + 1.0, fmax, 0.0);

        VERBOSE(VI.GetConstraints(testPins, VI_CONSTR_TRANSIENT_CURRENT, fmax, fmin));
        VERBOSE_CHECK_CLOSE(testPins, FPVI_CURRENT_MIN * gang * 1.1, fmin, 0.0);
        VERBOSE_CHECK_CLOSE(testPins, FPVI_CURRENT_MAX * gang * 1.1, fmax, 0.0);

        // Miscellaneous - none
      }
      VERBOSE(VI.SetConfigIndependent(testPins));
    }
  }

  subTestHeader("ReadAlarms");
  {
    const PinML testPins("pin1ah+pin2ah");
    // Cannot test ReadAlarms in sim because no cache and registers reset value is 0, but hardware reset is 1, so just check that it can be called
    VERBOSE(VI.ReadAlarms(testPins));
  }

  subTestHeader("ReadOutputResistance");
  {
    VERBOSE_CHECK_CLOSE(allVi, 0.0, VI.ReadOutputResistance(pin1ah), 0.0);
    VERBOSE_CHECK_CLOSE(allVi, 0.0, VI.ReadOutputResistance(allVi), 0.0);
  }

  subTestHeader("Rails");
  {
    static constexpr double FPVI_RAILS_VOLTAGE_SHIFT(9.0);
    auto calculateRDac = [] (double value, VI_RAILS_MODE railsMode, int stackMultiplier = 1) -> unsigned int {
      double hwRailsVal(0.0);
      switch (railsMode) {
      case VI_RAILS_BALANCED:
        hwRailsVal = value / stackMultiplier + FPVI_RAILS_VOLTAGE_SHIFT;
        break;
      case VI_RAILS_POSITIVE:
        hwRailsVal = (value / stackMultiplier + FPVI_RAILS_VOLTAGE_SHIFT) / 2;
        break;
      case VI_RAILS_NEGATIVE:
        hwRailsVal = -(value / stackMultiplier - FPVI_RAILS_VOLTAGE_SHIFT) / 2;
        break;
      }

      unsigned int regVal((RDAC_DATA_DATA + 1) * (45.9 - hwRailsVal) / 37.7);
      return (regVal & RDAC_DATA_DATA) == regVal ? regVal : RDAC_DATA_DATA;
    };

    VERBOSE(VI.Initialize(allVi));

    subTestHeader("Rails test of balanced with auto mode", 3);
    VERBOSE(VI.EnableAutomaticRails(allVi));
    VERBOSE(VI.SetRailsV(allVi, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN));
    VERBOSE(VI.Wait(allVi));
    VERBOSE_CHECK_CLOSE(allVi, FPVI_RAILSV_BAL_MAX, VI.GetRailVmax(allVi), 0.0);
    VERBOSE_CHECK_CLOSE(allVi, FPVI_RAILSV_BAL_MIN, VI.GetRailVmin(allVi), 0.0);
    VERBOSE_CHECK_EQUAL(allVi, VI_RAILS_BALANCED, VI.GetRailsMode(allVi));
    if (isAllPinsFPVI(allVi)) {
      VERBOSE_CHECK_EQUAL(allVi, false, VI.GetAutoRailsState(allVi));
    }
    else {
      VERBOSE_CHECK_EQUAL(allVi, true, VI.GetAutoRailsState(allVi));
    }
    FPVI_CHECK_REGISTER(allVi - PinML("vi5+vi6+vi7+vi8"), RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, 0);
    FPVI_CHECK_REGISTER(allVi, RDAC_DATA, RDAC_DATA_R1, RDAC_DATA_R1_OFFSET, 1);
    FPVI_CHECK_REGISTER(allVi, RDAC_DATA, RDAC_DATA_DATA, RDAC_DATA_DATA_OFFSET, calculateRDac(FPVI_RAILSV_BAL_MAX, VI_RAILS_BALANCED));
    FloatM1D max(allVi.GetNumPins(), FPVI_RAILSV_POS_MAX);
    FloatM1D min(allVi.GetNumPins(), FPVI_RAILSV_POS_MIN);
    
    subTestHeader("Rails test of positive with auto mode", 3);
    VERBOSE(VI.EnableAutomaticRails(allVi));
    VERBOSE(VI.SetRailsV(allVi, max, min));
    VERBOSE(VI.Wait(allVi));
    VERBOSE_CHECK_CLOSE(allVi, FPVI_RAILSV_POS_MAX, VI.GetRailVmax(allVi), 0.0);
    VERBOSE_CHECK_CLOSE(allVi, FPVI_RAILSV_POS_MIN, VI.GetRailVmin(allVi), 0.0);
    VERBOSE_CHECK_EQUAL(allVi, VI_RAILS_POSITIVE, VI.GetRailsMode(allVi));
    if (isAllPinsFPVI(allVi)) {
      VERBOSE_CHECK_EQUAL(allVi, false, VI.GetAutoRailsState(allVi));
    }
    else {
      VERBOSE_CHECK_EQUAL(allVi, true, VI.GetAutoRailsState(allVi));
    }
    FPVI_CHECK_REGISTER(allVi - PinML("vi5+vi6+vi7+vi8"), RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, 1);
    FPVI_CHECK_REGISTER(allVi, RDAC_DATA, RDAC_DATA_R1, RDAC_DATA_R1_OFFSET, 1);
    FPVI_CHECK_REGISTER(allVi, RDAC_DATA, RDAC_DATA_DATA, RDAC_DATA_DATA_OFFSET, calculateRDac(FPVI_RAILSV_POS_MAX, VI_RAILS_POSITIVE));
    
    subTestHeader("Rails test of negative with auto mode", 3);
    VERBOSE(VI.EnableAutomaticRails(allVi));
    VERBOSE(VI.SetRailsV(allVi, FPVI_RAILSV_NEG_MAX, FPVI_RAILSV_NEG_MIN));
    VERBOSE(VI.Wait(allVi));
    VERBOSE_CHECK_CLOSE(allVi, FPVI_RAILSV_NEG_MAX, VI.GetRailVmax(allVi), 0.0);
    VERBOSE_CHECK_CLOSE(allVi, FPVI_RAILSV_NEG_MIN, VI.GetRailVmin(allVi), 0.0);
    VERBOSE_CHECK_EQUAL(allVi, VI_RAILS_NEGATIVE, VI.GetRailsMode(allVi));
    if (isAllPinsFPVI(allVi)) {
      VERBOSE_CHECK_EQUAL(allVi, false, VI.GetAutoRailsState(allVi));
    }
    else {
      VERBOSE_CHECK_EQUAL(allVi, true, VI.GetAutoRailsState(allVi));
    }
    FPVI_CHECK_REGISTER(allVi - PinML("vi5+vi6+vi7+vi8"), RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, 2);
    FPVI_CHECK_REGISTER(allVi, RDAC_DATA, RDAC_DATA_R1, RDAC_DATA_R1_OFFSET, 1);
    FPVI_CHECK_REGISTER(allVi, RDAC_DATA, RDAC_DATA_DATA, RDAC_DATA_DATA_OFFSET, calculateRDac(FPVI_RAILSV_NEG_MIN, VI_RAILS_NEGATIVE));

    subTestHeader("Rails test of balanced with manual mode", 3);
    VERBOSE(VI.SetRailsV(allVi, 10, -1, VI_RAILS_BALANCED));
    VERBOSE(VI.Wait(allVi));
    VERBOSE_CHECK_CLOSE(allVi, FPVI_RAILSV_BAL_MAX, VI.GetRailVmax(allVi), 0.0);
    VERBOSE_CHECK_CLOSE(allVi, FPVI_RAILSV_BAL_MIN, VI.GetRailVmin(allVi), 0.0);
    VERBOSE_CHECK_EQUAL(allVi, VI_RAILS_BALANCED, VI.GetRailsMode(allVi));
    VERBOSE_CHECK_EQUAL(allVi, false, VI.GetAutoRailsState(allVi));
    FPVI_CHECK_REGISTER(allVi - PinML("vi5+vi6+vi7+vi8"), RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, 0);
    FPVI_CHECK_REGISTER(allVi, RDAC_DATA, RDAC_DATA_R1, RDAC_DATA_R1_OFFSET, 1);
    FPVI_CHECK_REGISTER(allVi, RDAC_DATA, RDAC_DATA_DATA, RDAC_DATA_DATA_OFFSET, calculateRDac(FPVI_RAILSV_BAL_MAX, VI_RAILS_BALANCED));
    
    subTestHeader("Rails test of negative with manual mode", 3);
    VERBOSE(VI.SetRailsV(allVi, max, min, VIRailsModeM1D(allVi.GetNumPins(), VI_RAILS_NEGATIVE)));
    VERBOSE(VI.Wait(allVi));
    VERBOSE_CHECK_CLOSE(allVi, FPVI_RAILSV_NEG_MAX, VI.GetRailVmax(allVi), 0.0);
    VERBOSE_CHECK_CLOSE(allVi, FPVI_RAILSV_NEG_MIN, VI.GetRailVmin(allVi), 0.0);
    VERBOSE_CHECK_EQUAL(allVi, VI_RAILS_NEGATIVE, VI.GetRailsMode(allVi));
    VERBOSE_CHECK_EQUAL(allVi, false, VI.GetAutoRailsState(allVi));
    FPVI_CHECK_REGISTER(allVi - PinML("vi5+vi6+vi7+vi8"), RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, 2);
    FPVI_CHECK_REGISTER(allVi, RDAC_DATA, RDAC_DATA_R1, RDAC_DATA_R1_OFFSET, 1);
    FPVI_CHECK_REGISTER(allVi, RDAC_DATA, RDAC_DATA_DATA, RDAC_DATA_DATA_OFFSET, calculateRDac(FPVI_RAILSV_NEG_MIN, VI_RAILS_NEGATIVE));
    
    subTestHeader("Rails test of positive with manual mode", 3);
    VERBOSE(VI.SetRailsV(allVi, 100, -100, VI_RAILS_POSITIVE));
    VERBOSE(VI.Wait(allVi));
    VERBOSE_CHECK_CLOSE(allVi, FPVI_RAILSV_POS_MAX, VI.GetRailVmax(allVi), 0.0);
    VERBOSE_CHECK_CLOSE(allVi, FPVI_RAILSV_POS_MIN, VI.GetRailVmin(allVi), 0.0);
    VERBOSE_CHECK_EQUAL(allVi, VI_RAILS_POSITIVE, VI.GetRailsMode(allVi));
    VERBOSE_CHECK_EQUAL(allVi, false, VI.GetAutoRailsState(allVi));
    FPVI_CHECK_REGISTER(allVi - PinML("vi5+vi6+vi7+vi8"), RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, 1);
    FPVI_CHECK_REGISTER(allVi, RDAC_DATA, RDAC_DATA_R1, RDAC_DATA_R1_OFFSET, 1);
    FPVI_CHECK_REGISTER(allVi, RDAC_DATA, RDAC_DATA_DATA, RDAC_DATA_DATA_OFFSET, calculateRDac(FPVI_RAILSV_POS_MAX, VI_RAILS_POSITIVE));

    subTestHeader("Set rails by sub-channels", 3);
    {
      const int numPins(allVi.GetNumPins());
      VIRailsModeM1D railsModeExpM1D(numPins, VI_RAILS_BALANCED);
      VERBOSE(VI.SetRailsV(allVi, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN));
      VERBOSE(VI.Wait(allVi));
      PinML affectedPins;
      PinML duplicatePins("vi5+vi6+vi7+vi8"); // The rails settings are shared between ch 1_5, 2_6, 3_7, and 4_8.
      for (int pdx(0); pdx < numPins; ++pdx) {
        if (pdx % NUM_RESOURCES_PER_CHANNEL_FPVI == 0) {
          railsModeExpM1D.Slice(pdx, pdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = VI_RAILS_NEGATIVE;
          int pairedPdx((pdx / NUM_RESOURCES_PER_CHANNEL_FPVI) < 4 ? pdx + NUM_RESOURCES_PER_CHANNEL_FPVI * 4 : pdx - NUM_RESOURCES_PER_CHANNEL_FPVI * 4);
          railsModeExpM1D.Slice(pairedPdx, pairedPdx + NUM_RESOURCES_PER_CHANNEL_FPVI - 1) = VI_RAILS_NEGATIVE;
          for (int i(pdx); i < pdx + NUM_RESOURCES_PER_CHANNEL_FPVI; ++i)
            affectedPins += allVi[i];
        }
        VERBOSE(VI.SetRailsV(allVi[pdx], FPVI_RAILSV_NEG_MAX, FPVI_RAILSV_NEG_MIN));
        if (isAllPinsFPVI(allVi)) // The FPVIx doesn't update the cache for paired pin
          VERBOSE_CHECK_EQUAL(allVi, railsModeExpM1D, VI.GetRailsMode(allVi));
        FPVI_CHECK_REGISTER(allVi - affectedPins, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, 0);
        FPVI_CHECK_REGISTER(affectedPins - duplicatePins, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, 2);
      }
    }

    subTestHeader("Rails with ganging configuration", 3);
    {
      const PinML affectedPins("pin1ah+pin2ah+pin3ah+pin4ah");
      const int stackMultiplier(2);
      VERBOSE(VI.SetConfig(pin1ah, 120_V, 10_A));
      VERBOSE(VI.SetRailsV(pin1ah, 0, 0, VI_RAILS_NEGATIVE));
      VERBOSE(VI.Wait(pin1ah));
      VERBOSE(VI.SetRailsV(pin1ah, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN));
      VERBOSE(VI.Wait(pin1ah));
      VERBOSE_CHECK_CLOSE(pin1ah, FPVI_RAILSV_BAL_MAX, VI.GetRailVmax(pin1ah), 0.0);
      VERBOSE_CHECK_CLOSE(pin1ah, FPVI_RAILSV_BAL_MIN, VI.GetRailVmin(pin1ah), 0.0);
      VERBOSE_CHECK_EQUAL(pin1ah, VI_RAILS_BALANCED, VI.GetRailsMode(pin1ah));
      if (isAllPinsFPVI(pin1ah)) {
        VERBOSE_CHECK_EQUAL(pin1ah, false, VI.GetAutoRailsState(pin1ah));
      }
      else {
        VERBOSE_CHECK_EQUAL(pin1ah, true, VI.GetAutoRailsState(pin1ah));
      }
      FPVI_CHECK_REGISTER(affectedPins, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, 0);
      FPVI_CHECK_REGISTER(affectedPins, RDAC_DATA, RDAC_DATA_R1, RDAC_DATA_R1_OFFSET, 1);
      FPVI_CHECK_REGISTER(affectedPins, RDAC_DATA, RDAC_DATA_DATA, RDAC_DATA_DATA_OFFSET, calculateRDac(FPVI_RAILSV_BAL_MAX, VI_RAILS_BALANCED, stackMultiplier));
      FloatM1D max(1, FPVI_RAILSV_POS_MAX);
      FloatM1D min(1, FPVI_RAILSV_POS_MIN);
      VERBOSE(VI.SetRailsV(pin1ah, max, min));
      VERBOSE(VI.Wait(pin1ah));
      VERBOSE_CHECK_CLOSE(pin1ah, FPVI_RAILSV_POS_MAX, VI.GetRailVmax(pin1ah), 0.0);
      VERBOSE_CHECK_CLOSE(pin1ah, FPVI_RAILSV_POS_MIN, VI.GetRailVmin(pin1ah), 0.0);
      VERBOSE_CHECK_EQUAL(pin1ah, VI_RAILS_POSITIVE, VI.GetRailsMode(pin1ah));
      if (isAllPinsFPVI(pin1ah)) {
        VERBOSE_CHECK_EQUAL(pin1ah, false, VI.GetAutoRailsState(pin1ah));
      }
      else {
        VERBOSE_CHECK_EQUAL(pin1ah, true, VI.GetAutoRailsState(pin1ah));
      }
      FPVI_CHECK_REGISTER(affectedPins, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, 1);
      FPVI_CHECK_REGISTER(affectedPins, RDAC_DATA, RDAC_DATA_R1, RDAC_DATA_R1_OFFSET, 1);
      FPVI_CHECK_REGISTER(affectedPins, RDAC_DATA, RDAC_DATA_DATA, RDAC_DATA_DATA_OFFSET, calculateRDac(FPVI_RAILSV_POS_MAX, VI_RAILS_POSITIVE, stackMultiplier));
      VERBOSE(VI.SetRailsV(pin1ah, 0, 0, VI_RAILS_NEGATIVE));
      VERBOSE(VI.Wait(pin1ah));
      if (isAllPinsFPVI(pin1ah)) {
        VERBOSE_CHECK_CLOSE(pin1ah, FPVI_RAILSV_NEG_MAX * stackMultiplier, VI.GetRailVmax(pin1ah), 0.0);
        VERBOSE_CHECK_CLOSE(pin1ah, FPVI_RAILSV_NEG_MIN * stackMultiplier, VI.GetRailVmin(pin1ah), 0.0);
      }
      VERBOSE_CHECK_EQUAL(pin1ah, VI_RAILS_NEGATIVE, VI.GetRailsMode(pin1ah));
      VERBOSE_CHECK_EQUAL(pin1ah, false, VI.GetAutoRailsState(pin1ah));
      FPVI_CHECK_REGISTER(affectedPins, RAIL_MISC, RAIL_MISC_RAIL_SW_A, RAIL_MISC_RAIL_SW_A_OFFSET, 2);
      FPVI_CHECK_REGISTER(affectedPins, RDAC_DATA, RDAC_DATA_R1, RDAC_DATA_R1_OFFSET, 1);
      FPVI_CHECK_REGISTER(affectedPins, RDAC_DATA, RDAC_DATA_DATA, RDAC_DATA_DATA_OFFSET, calculateRDac(FPVI_RAILSV_NEG_MIN, VI_RAILS_NEGATIVE));
      VERBOSE(VI.SetConfigIndependent(pin1ah));

      // Restore to default
      VERBOSE(VI.SetRailsV(allVi, 0, 0, VI_RAILS_BALANCED));
      VERBOSE(VI.Wait(allVi));
      VERBOSE(VI.EnableAutomaticRails(allVi));
    }    
  }
}

TEST(TestMiscellaneousSeq)
{
  PrintTestName(IsTestMiscellaneousSeq);

  FloatS1D fmin, fmax;
  UnsignedS1D umin, umax;

  VERBOSE(SEQ.BeginRecording("Miscellaneous"));
  {
    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_CONFIG_V, fmax, fmin));

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_CONFIG_I, fmax, fmin));

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_GATE_TIME, fmax, fmin));

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_ICLAMP_MIN, fmax, fmin));

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_ICLAMP_MAX, fmax, fmin));

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_VCLAMP_MIN, fmax, fmin));

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_VCLAMP_MAX, fmax, fmin));

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_VFORCE, fmax, fmin));

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_IFORCE, fmax, fmin));

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_VMEASURE, fmax, fmin));

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_IMEASURE, fmax, fmin));

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_MEASURE_SAMPLES, umax, umin));

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_MEASURE_DELAY, fmax, fmin));

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_RIPPLE_GAIN, fmax, fmin));

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_BANDWIDTH_FREQUENCY, fmax, fmin));

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_COMP_GAIN, fmax, fmin));

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_CLOAD, fmax, fmin));

    if(isAllPinsFPVI(allVi)) {
      VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_WAVEFORM_LOOP_COUNT, umax, umin));

      VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_WAVEFORM_SAMPLES, umax, umin));

      VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_WAVEFORM_SAMPLE_RATE, fmax, fmin));
    }

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_TRANSIENT_VOLTAGE, fmax, fmin));

    VERBOSE(VI.GetConstraints(allVi, VI_CONSTR_TRANSIENT_CURRENT, fmax, fmin));

    VERBOSE(VI.ReadOutputResistance(pin1ah));

    VERBOSE(VI.ReadOutputResistance(viah));
  }
  VERBOSE(SEQ.EndRecording());

  VERBOSE(SEQ.Start("Miscellaneous"));
  bool isTimout(false);
  VERBOSE(isTimout = SEQ.Wait()); // stops further program execution until after the sequence finishes execution or a timeout
  if (isTimout)
    VERBOSE(SEQ.Stop()); // aborts the currently executing sequence
}

TEST(SPR188025)
{
  PrintTestName(IsTestSPR188025);
  // SPR188025 describes an diodes verheating issue on FPVIx,
  // root cause is found that each rail switching causes extra energy on diodes,
  // if accumulated energy is larger than threshold the diodes will be burned out.
  // To avoid burning dioes issue, we have to perform forced delay to wait for dioes cooling down.
  // 
  // let Enew  = [J]oules, new energy each time rail switching
  //     Ecool = [J]oules, cooling energy between rail switching
  //     Eheat = [J]oules, threshold energy
  // so that we know after N runs, accumulated energy will over threshold:
  //   Enew * N - Ecool * (N - 1) > Eheat
  // we can calculate N by below equation:
  //   N > (Eheat - Ecool) / (Enew - Ecool)
  //
  // Now we have two tests:
  //   1. switch rails more than N times so that forced delay will be triggered expectedly.
  //   2. switch rails less than N time, then perform forced wait manually so that we will not 
  //      overheat and avoid driver forced wait.
  PinML pins("pin1ah");
  const unsigned numPins(pins.GetNumPins());
  const bool isDebug(false); // true: show debugging message, false: not show debugging message (default).

  // enery costs, (B for balanced, P for positive, N for negative)
  //   1. ENERGY_BALANCED
  //      B to P
  //      B to N
  //      P to B
  //      N to B
  //   2. ENERGY_POS_NEG
  //      P to N
  //      N to P
  constexpr double ENERGY_BALANCED(0.128);   // in [J]oules
  constexpr double ENERGY_POS_NEG(0.328);    // in [J]oules
  constexpr double ENERGY_COOLING_RATE(3.0); // in [W]atts or [J]oules/[s]econd
  constexpr double ENERGY_LIMITATION(5.0);   // in J, A maximum amount of energy allowed to be in the Zener(s) at any given time.
  constexpr double US_TIME_RESET(ENERGY_LIMITATION / ENERGY_COOLING_RATE * 1.0e6); // required time (us) to wait for diode cooling down from energy threshold to zero (the longest waiting time)
  constexpr unsigned NUM_AVERAGE_RUNS(5); // to compute average execution time

  struct ExecutionTime { // keep beginning and ending time tags for each stable runs
    Cosmos::CpuTickTime begin;
    Cosmos::CpuTickTime end;

    double diff() const { return end.time(begin); } // return second difference between begin to end
  };

  // execute and save timestamp before/after VI.SetRailsV()
  auto runSetRailsV = [] (const PinML &pins, const FloatM1D &vMax, const FloatM1D &vMin, const VIRailsModeM1D &mode, ExecutionTime &time) {
    time.begin.tag();
    VERBOSE(VI.SetRailsV(pins, vMax, vMin, mode));
    VERBOSE(VI.Wait(pins));
    time.end.tag();
  };

  // prepared variable to avoid copy constructer invocation
  const VIRailsModeM1D modeBalanced(numPins, VI_RAILS_BALANCED);
  const VIRailsModeM1D modePositive(numPins, VI_RAILS_POSITIVE);
  const VIRailsModeM1D modeNegative(numPins, VI_RAILS_NEGATIVE);
  const FloatM1D vBalancedMax2 (numPins,   2.0);
  const FloatM1D vBalancedMin2 (numPins,  -2.0);
  const FloatM1D vBalancedMax1 (numPins,   1.0);
  const FloatM1D vBalancedMin1 (numPins,  -1.0);
  const FloatM1D vBalancedMaxP5(numPins,   0.5);
  const FloatM1D vBalancedMinP5(numPins,  -0.5);
  const FloatM1D vPositiveMax60(numPins,  60.0);
  const FloatM1D vPositiveMax40(numPins,  40.0);
  const FloatM1D vPositiveMin0 (numPins,   0.0);
  const FloatM1D vPositiveMinP5(numPins,  -0.5);
  const FloatM1D vNegativeMax0 (numPins,   0.0);
  const FloatM1D vNegativeMin40(numPins, -40.0);
  const FloatM1D vNegativeMin60(numPins, -60.0);

  // average cooling energy between switching rails could be calculated by:
  //   average cooling energy = (average time between rail switching) * (cooling rate)
  // 
  // Because first several runs may take longer time than expected, the average time calculation not consider
  // first 3 runs.
  double avgSwitchTime(0.0); // average time to switch rails
  double avgCoolingTime(0.0); // average time to cooling (from current end to next iteration start)
  {
    // pre-condition, set to VI_RAILS_BALANCED
    ExecutionTime timeDrop;
    ExecutionTime timeRuns[NUM_AVERAGE_RUNS];
    unsigned runIndex(0);

    constexpr unsigned runDrop(3); // drop first several time values to get stable results
    constexpr unsigned runTotal(runDrop + NUM_AVERAGE_RUNS);

    runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeDrop);
    Cosmos::MicroSecDelay::wait(US_TIME_RESET);

    // switching rail loop is regular, for BALANCED initial rail state:
    //   1. all even iterations (0,2,4,6, ...) switch rails from BALANCED to POS/NEG
    //   2. all odd iterations (1,2,3,5, ...) switch rails from POS/NEG to BALANCED
    for (unsigned idx(0); idx < runTotal; ++idx) {
      if (idx >= runDrop) {
        if (idx % 2) {
          runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeRuns[runIndex]);
        }
        else {
          runSetRailsV(pins, vPositiveMax60, vPositiveMin0, modePositive, timeRuns[runIndex]);
        }
        ++runIndex;
      }
      else { // drop runs
        if (idx % 2) {
          runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeDrop);
        }
        else {
          runSetRailsV(pins, vPositiveMax60, vPositiveMin0, modePositive, timeDrop);
        }
      }
    }

    // calculate average execution time and cooling time
    for (unsigned idx(0); idx < NUM_AVERAGE_RUNS; ++idx) {
      const ExecutionTime &timeRun(timeRuns[idx]);
      avgSwitchTime += timeRun.diff();

      if (idx > 0) {
        const ExecutionTime &timePrev(timeRuns[idx - 1]);
        avgCoolingTime += timeRun.begin.time(timePrev.end);
      }
    }
    avgSwitchTime /= NUM_AVERAGE_RUNS;
    if (NUM_AVERAGE_RUNS > 1) {
      avgCoolingTime /= (NUM_AVERAGE_RUNS - 1);
    }
  }

  const double energyCool(ENERGY_COOLING_RATE * avgCoolingTime); // average cooling energy between switching rails

  subTestHeader("Simple Test with BALANCED new energy value");
  { // frequent rail switching, uses ENERGY_BALANCED as new value only
    constexpr double energyNew(ENERGY_BALANCED);
    if (energyCool >= energyNew) {
      fprintf(stdout, "cooling time too long, diode never burning\n");
      return;
    }

    const unsigned numLimitRuns((ENERGY_LIMITATION - energyCool) / (energyNew - energyCool));
    const unsigned numTotalRuns(numLimitRuns + 2); // 2 more runs to make force wait happen
    ExecutionTime timeDrop;
    std::vector<ExecutionTime> timeRuns(numTotalRuns, ExecutionTime());

    subTestHeader("Overheat Test", 3);
    // pre-condition, set rail to VI_RAILS_BALANCED, wait for a long time to reset energy
    runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeDrop);
    Cosmos::MicroSecDelay::wait(US_TIME_RESET);

    // switching rail loop is regular, for BALANCED initial rail state:
    //   1. all even iterations (0,2,4,6, ...) switch rails from BALANCED to POS/NEG
    //   2. all odd iterations (1,2,3,5, ...) switch rails from POS/NEG to BALANCED
    for (unsigned idx(0); idx < numTotalRuns; ++idx) {
      if (idx % 2) {
        runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeRuns[idx]);
      }
      else {
        runSetRailsV(pins, vPositiveMax60, vPositiveMin0, modePositive, timeRuns[idx]);
      }
    }

    const double timeToleranced(avgSwitchTime * 500); // actual execution time of API may be affected by CPU scheduling, system loading...
    const double timeCoolingWait(avgSwitchTime * 1000); // swithcing rail with forced wait takes much longer than normal switching rail
    bool hasCoolingWait(false);
    for (unsigned idx(1); idx < numTotalRuns; ++idx) { // skip first iteration since it may takes longer than normal time
      const ExecutionTime &timeRun(timeRuns[idx]);
      const double secRun = timeRun.diff();

      if (isDebug) {
        std::cout << "         run," << idx << ", usTime," << secRun * 1.0e6 << "\n";
      }

      if (idx < numLimitRuns) { // before threshold, normal execution time expected
        CHECK_CLOSE(avgSwitchTime, secRun, timeToleranced);
      }
      else { // approaching threshold, may or may not trigger overheat forced wait
        if (hasCoolingWait) { // each iteration after overheat also trigger forced wait
          CHECK(secRun > timeToleranced);
        }
        else {
          if (secRun <= timeCoolingWait) { // closer but not overheat yet
            CHECK_CLOSE(avgSwitchTime, secRun, timeToleranced);
          }
          else { // first time overheat
            hasCoolingWait = true;
          }
        }
      }
    }

    subTestHeader("Not Overheat Test", 3);
    // wait until new rail switching energy dissipated so that we will never overheat
    const double usCoolingDelay(energyNew / ENERGY_COOLING_RATE * 1.0e6);
    std::vector<double> usCoolingDelayArray(numTotalRuns, 0.0);

    // pre-condition, set rail to VI_RAILS_BALANCED, wait for a long time to reset energy
    runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeDrop);
    Cosmos::MicroSecDelay::wait(US_TIME_RESET);

    // switching rail loop is regular, for BALANCED initial rail state:
    //   1. all even iterations (0,2,4,6, ...) switch rails from BALANCED to POS/NEG
    //   2. all odd iterations (1,2,3,5, ...) switch rails from POS/NEG to BALANCED
    for (unsigned idx(0); idx < numTotalRuns; ++idx) {
      if (idx >= numLimitRuns) {
        // Force a wait here to prevent any overheating Zeners
        Cosmos::MicroSecDelay::wait(usCoolingDelay);
        if (isDebug) {
          usCoolingDelayArray[idx] = usCoolingDelay;
        }
      }

      if (idx % 2) {
        runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeRuns[idx]);
      }
      else {
        runSetRailsV(pins, vPositiveMax60, vPositiveMin0, modePositive, timeRuns[idx]);
      }
    }

    for (unsigned idx(1); idx < numTotalRuns; ++idx) { // skip first iteration since it may takes longer than normal time
      const ExecutionTime &timeRun(timeRuns[idx]);
      const double secRun = timeRun.diff();

      CHECK_CLOSE(avgSwitchTime, secRun, timeToleranced);

      if (isDebug) {
        if (usCoolingDelayArray[idx] != 0.0) {
          std::cout << "         usWait," << usCoolingDelayArray[idx] << ", run," << idx << ", usTime," << secRun * 1.0e6 << "\n";
        }
        else {
          std::cout << "         run," << idx << ", usTime," << secRun * 1.0e6 << "\n";
        }
      }
    }
  }

  subTestHeader("Simple Test with POS/NEG new energy value");
  { // frequent rail switching, uses ENERGY_POS_NEG as new value only
    constexpr double energyNew(ENERGY_POS_NEG);
    if (energyCool >= energyNew) {
      fprintf(stdout, "cooling time too long, diode never burning\n");
      return;
    }

    const unsigned numLimitRuns((ENERGY_LIMITATION - ENERGY_POS_NEG) / (energyNew - energyCool) + 1);
    const unsigned numTotalRuns(numLimitRuns + 2); // 2 more runs to make force wait happen
    ExecutionTime timeDrop;
    std::vector<ExecutionTime> timeRuns(numTotalRuns, ExecutionTime());

    subTestHeader("Overheat Test", 3);
    // pre-condition, set rail to VI_RAILS_NEGATIVE, wait for a long time to reset energy
    runSetRailsV(pins, vNegativeMax0, vNegativeMin40, modeNegative, timeDrop);
    Cosmos::MicroSecDelay::wait(US_TIME_RESET);

    // switching rail loop is regular, for NEGATIVE initial rail state:
    //   1. all even iterations (0,2,4,6, ...) switch rails from NEGATIVE to POSITIVE
    //   2. all odd iterations (1,2,3,5, ...) switch rails from POSITIVE to NEGATIVE
    for (unsigned idx(0); idx < numTotalRuns; ++idx) {
      if (idx % 2) {
        runSetRailsV(pins, vNegativeMax0, vNegativeMin60, modeNegative, timeRuns[idx]);
      }
      else {
        runSetRailsV(pins, vPositiveMax60, vPositiveMin0, modePositive, timeRuns[idx]);
      }
    }

    const double timeToleranced(avgSwitchTime * 500); // actual execution time of API may be affected by CPU scheduling, system loading...
    const double timeCoolingWait(avgSwitchTime * 1000); // swithcing rail with forced wait takes much longer than normal switching rail
    bool hasCoolingWait(false);
    for (unsigned idx(1); idx < numTotalRuns; ++idx) { // skip first iteration since it may takes longer than normal time
      const ExecutionTime &timeRun(timeRuns[idx]);
      const double secRun = timeRun.diff();

      if (isDebug) {
        std::cout << "         run," << idx << ", usTime," << secRun * 1.0e6 << "\n";
      }

      if (idx < numLimitRuns) { // before threshold, normal execution time expected
        CHECK_CLOSE(avgSwitchTime, secRun, timeToleranced);
      }
      else { // approaching threshold, may or may not trigger overheat forced wait
        if (hasCoolingWait) { // each iteration after overheat also trigger forced wait
          CHECK(secRun > timeToleranced);
        }
        else {
          if (secRun <= timeCoolingWait) { // closer but not overheat yet
            CHECK_CLOSE(avgSwitchTime, secRun, timeToleranced);
          }
          else { // first time overheat
            hasCoolingWait = true;
          }
        }
      }
    }

    subTestHeader("Not Overheat Test", 3);
    // wait until new rail switching energy dissipated so that we will never overheat
    const double usCoolingDelay(energyNew / ENERGY_COOLING_RATE * 1.0e6);
    std::vector<double> usCoolingDelayArray(numTotalRuns, 0.0);

    // pre-condition, set rail to VI_RAILS_NEGATIVE, wait for a long time to reset energy
    runSetRailsV(pins, vNegativeMax0, vNegativeMin40, modeNegative, timeDrop);
    Cosmos::MicroSecDelay::wait(US_TIME_RESET);

    // switching rail loop is regular, for NEGATIVE initial rail state:
    //   1. all even iterations (0,2,4,6, ...) switch rails from NEGATIVE to POSITIVE
    //   2. all odd iterations (1,2,3,5, ...) switch rails from POSITIVE to NEGATIVE
    for (unsigned idx(0); idx < numTotalRuns; ++idx) {
      if (idx >= numLimitRuns) {
        // Force a wait here to prevent any overheating Zeners
        Cosmos::MicroSecDelay::wait(usCoolingDelay);
        if (isDebug) {
          usCoolingDelayArray[idx] = usCoolingDelay;
        }
      }

      if (idx % 2) {
        runSetRailsV(pins, vNegativeMax0, vNegativeMin60, modeNegative, timeRuns[idx]);
      }
      else {
        runSetRailsV(pins, vPositiveMax60, vPositiveMin0, modePositive, timeRuns[idx]);
      }
    }

    for (unsigned idx(1); idx < numTotalRuns; ++idx) { // skip first iteration since it may takes longer than normal time
      const ExecutionTime &timeRun(timeRuns[idx]);
      const double secRun = timeRun.diff();

      CHECK_CLOSE(avgSwitchTime, secRun, timeToleranced);

      if (isDebug) {
        if (usCoolingDelayArray[idx] != 0.0) {
          std::cout << "         usWait," << usCoolingDelayArray[idx] << ", run," << idx << ", usTime," << secRun * 1.0e6 << "\n";
        }
        else {
          std::cout << "         run," << idx << ", usTime," << secRun * 1.0e6 << "\n";
        }
      }
    }
  }
}

TEST(SPR188025_Complex)
{
  PrintTestName(IsTestSPR188025_Complex);
  // SPR188025 describes an diodes overheating issue on FPVIx,
  // root cause is found that each rail switching causes extra energy on diodes,
  // if accumulated energy is larger than threshold the diodes will be burned out.
  // To avoid burning dioes issue, we have to perform forced delay to wait for dioes cooling down.
  // 
  // let Ebal  = [J]oules, new energy for balanced rail switching
  //     Epos  = [J]oules, new energy for pos/neg rail switching
  //     Ecool = [J]oules, cooling energy between rail switching
  //     Eheat = [J]oules, threshold energy
  // 
  // Consider each run performs 3 rail switching:
  //     1. balanced to positive (new energy for balanced rail switching)
  //     2. positive to negative (new energy for pos/neg rail switching)
  //     3. negative to balanced (new energy for balanced rail switching)
  // and assume that after M runs, accumulated energy will over threshold:
  //    (Ebal - Ecool + Epos - Ecool + Ebal) * M - Ecool * (M - 1) > Eheat
  // we can calculate M by below equation:
  //   M > (Eheat - Ecool) / (2 * Ebal + Epos - 3 * Ecool)
  //
  // Now we have two tests:
  //   1. switch rails more than M times so that forced delay will be triggered expectedly.
  //   2. switch rails less than M time, then perform forced wait manually so that we will not 
  //      overheat and avoid driver forced wait.
  PinML pins("pin1ah");
  const unsigned numPins(pins.GetNumPins());
  const bool isDebug(false); // true: show debugging message, false: not show debugging message (default).

  // enery costs, (B for balanced, P for positive, N for negative)
  //   1. ENERGY_BALANCED
  //      B to P
  //      B to N
  //      P to B
  //      N to B
  //   2. ENERGY_POS_NEG
  //      P to N
  //      N to P
  constexpr double ENERGY_BALANCED(0.128);   // in [J]oules
  constexpr double ENERGY_POS_NEG(0.328);    // in [J]oules
  constexpr double ENERGY_COOLING_RATE(3.0); // in [W]atts or [J]oules/[s]econd
  constexpr double ENERGY_LIMITATION(5.0);   // in J, A maximum amount of energy allowed to be in the Zener(s) at any given time.
  constexpr double US_TIME_RESET(ENERGY_LIMITATION / ENERGY_COOLING_RATE * 1.0e6); // required time (us) to wait for diode cooling down from energy threshold to zero (the longest waiting time)
  constexpr unsigned NUM_AVERAGE_RUNS(2); // to compute average execution time
  constexpr unsigned NUM_CASES(3); // each run contains 3 switching cases

  struct ExecutionTime { // keep beginning and ending time tags for each stable runs
    Cosmos::CpuTickTime begin;
    Cosmos::CpuTickTime end;

    double diff() const { return end.time(begin); } // return second difference between begin to end
  };

  // execute and save timestamp before/after VI.SetRailsV()
  auto runSetRailsV = [] (const PinML &pins, const FloatM1D &vMax, const FloatM1D &vMin, const VIRailsModeM1D &mode, ExecutionTime &time) {
    time.begin.tag();
    VI.SetRailsV(pins, vMax, vMin, mode);
    VERBOSE(VI.Wait(pins));
    time.end.tag();
  };

  // prepared variable to avoid copy constructer invocation
  const VIRailsModeM1D modeBalanced(numPins, VI_RAILS_BALANCED);
  const VIRailsModeM1D modePositive(numPins, VI_RAILS_POSITIVE);
  const VIRailsModeM1D modeNegative(numPins, VI_RAILS_NEGATIVE);
  const FloatM1D vBalancedMax1 (numPins,   1.0);
  const FloatM1D vBalancedMin1 (numPins,  -1.0);
  const FloatM1D vPositiveMax60(numPins,  60.0);
  const FloatM1D vPositiveMin0 (numPins,   0.0);
  const FloatM1D vNegativeMax0 (numPins,   0.0);
  const FloatM1D vNegativeMin60(numPins, -60.0);

  // average cooling energy between switching rails could be calculated by:
  //   average cooling energy = (average time between rail switching) * (cooling rate)
  // 
  // Because first several runs may take longer time than expected, the average time calculation not consider
  // first 3 runs.
  double avgSwitchTime(0.0); // average time to switch rails
  double avgCoolingTime(0.0); // average time to cooling (from current end to next iteration start)
  {
    // pre-condition, set to VI_RAILS_BALANCED
    const unsigned numSwitching(NUM_CASES * NUM_AVERAGE_RUNS);
    ExecutionTime timeDrop;
    ExecutionTime timeRuns[numSwitching];
    unsigned runIndex(0);

    constexpr unsigned runDrop(1); // drop first run to get stable results
    constexpr unsigned runTotal(runDrop + numSwitching);

    runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeDrop);
    Cosmos::MicroSecDelay::wait(US_TIME_RESET);

    // switching rail loop is regular and contains 3 cases, for BALANCED initial rail state:
    //     1. first switching (0,3,6,9,...), balanced to positive rail (BALANCED)
    //     2. second switching (1,4,7,10,...), positive to negative rail (POS/NEG)
    //     3. third switching (2,5,8,11,...), negative to balanced rail (BALANCED)
    for (unsigned idx(0); idx < runTotal; ++idx) {
      const unsigned idxSwitching(idx % NUM_CASES);
      if (idx >= runDrop) {
        if (idxSwitching == 0) {
          runSetRailsV(pins, vPositiveMax60, vPositiveMin0, modePositive, timeRuns[runIndex]);
        }
        else if (idxSwitching == 1) {
          runSetRailsV(pins, vNegativeMax0, vNegativeMin60, modeNegative, timeRuns[runIndex]);
        }
        else if (idxSwitching == 2) {
          runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeRuns[runIndex]);
        }
        ++runIndex;
      }
      else { // drop runs
        if (idxSwitching == 0) {
          runSetRailsV(pins, vPositiveMax60, vPositiveMin0, modePositive, timeDrop);
        }
        else if (idxSwitching == 1) {
          runSetRailsV(pins, vNegativeMax0, vNegativeMin60, modeNegative, timeDrop);
        }
        else if (idxSwitching == 2) {
          runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeDrop);
        }
      }
    }

    // calculate average execution time and cooling time
    for (unsigned idx(0); idx < numSwitching; ++idx) {
      const ExecutionTime &timeRun(timeRuns[idx]);
      avgSwitchTime += timeRun.diff();

      if (idx > 0) {
        const ExecutionTime &timePrev(timeRuns[idx - 1]);
        avgCoolingTime += timeRun.begin.time(timePrev.end);
      }
    }
    avgSwitchTime /= numSwitching;
    if (numSwitching > 1) {
      avgCoolingTime /= (numSwitching - 1);
    }
  }

  const double energyCool(ENERGY_COOLING_RATE * avgCoolingTime); // average cooling energy between switching rails

  subTestHeader("Complex Test with mix of BALANCED and POS/NEG new energy values");
  { // frequent rail switching, uses ENERGY_BALANCED and ENERGY_POS_NEG as new values
    constexpr double energyNewBalanced(ENERGY_BALANCED);
    constexpr double energyNewPosNeg(ENERGY_POS_NEG);
    const double energyNew(energyNewBalanced * 2 + energyNewPosNeg - 2 * energyCool); // for each run, new energy = Ebal + (-Ecool + Epos) + (-Ecool + Ebal), while cooling energy between runs is Ecool

    if ((energyNew < 0) || (energyCool >= energyNew)) {
      fprintf(stdout, "cooling time too long, diode never burning\n");
      return;
    }

    const unsigned numLimitRuns((ENERGY_LIMITATION - energyCool) / (energyNew - energyCool));
    const unsigned numTotalRuns((numLimitRuns + 2)); // 2 more runs to make force wait happen
    const unsigned numSwitching(NUM_CASES * numTotalRuns); // each run contains 3 switchings
    ExecutionTime timeDrop;
    std::vector<ExecutionTime> timeRuns(numSwitching, ExecutionTime());

    subTestHeader("Overheat Test", 3);
    // pre-condition, set rail to VI_RAILS_BALANCED, wait for a long time to reset energy
    runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeDrop);
    Cosmos::MicroSecDelay::wait(US_TIME_RESET);

    // switching rail loop is regular and contains 3 cases, for BALANCED initial rail state:
    //     1. first switching (0,3,6,9,...), balanced to positive rail (BALANCED)
    //     2. second switching (1,4,7,10,...), positive to negative rail (POS/NEG)
    //     3. third switching (2,5,8,11,...), negative to balanced rail (BALANCED)
    for (unsigned idx(0); idx < numSwitching; ++idx) {
      const unsigned idxSwitching(idx % NUM_CASES);
      if (idxSwitching == 0) {
        runSetRailsV(pins, vPositiveMax60, vPositiveMin0, modePositive, timeRuns[idx]);
      }
      else if (idxSwitching == 1) {
        runSetRailsV(pins, vNegativeMax0, vNegativeMin60, modeNegative, timeRuns[idx]);
      }
      else if (idxSwitching == 2) {
        runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeRuns[idx]);
      }
    }

    const double timeToleranced(avgSwitchTime * 50); // actual execution time of API may be affected by CPU scheduling, system loading...
    const double timeCoolingWait(avgSwitchTime * 1000); // swithcing rail with forced wait takes much longer than normal switching rail
    bool hasCoolingWait(false);
    for (unsigned idx(1); idx < numSwitching; ++idx) { // skip first iteration since it may takes longer than normal time
      const ExecutionTime &timeRun(timeRuns[idx]);
      const double secRun = timeRun.diff();
      const unsigned run = idx / 3;

      if (isDebug) {
        const std::string cases[] = {"1st", "2nd", "3rd"};
        std::cout << "         run," << run << ", " << cases[idx % 3] << " case, usTime," << secRun * 1.0e6 << "\n";
      }

      if (run < numLimitRuns) { // before threshold, normal execution time expected
        CHECK_CLOSE(avgSwitchTime, secRun, timeToleranced);
      }
      else { // approaching threshold, may or may not trigger overheat forced wait
        if (hasCoolingWait) { // each iteration after overheat also trigger forced wait
          CHECK(secRun > timeToleranced);
        }
        else {
          if (secRun <= timeCoolingWait) { // closer but not overheat yet
            CHECK_CLOSE(avgSwitchTime, secRun, timeToleranced);
          }
          else { // first time overheat
            hasCoolingWait = true;
          }
        }
      }
    }

    subTestHeader("Not Overheat Test", 3);
    // wait until new rail switching energy dissipated so that we will never overheat
    const double usCoolingDelay(energyNew / ENERGY_COOLING_RATE * 1.0e6);
    std::vector<double> usCoolingDelayArray(numSwitching, 0.0);

    // pre-condition, set rail to VI_RAILS_BALANCED, wait for a long time to reset energy
    runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeDrop);
    Cosmos::MicroSecDelay::wait(US_TIME_RESET);

    // switching rail loop is regular and contains 3 cases, for BALANCED initial rail state:
    //     1. first switching (0,3,6,9,...), balanced to positive rail (BALANCED)
    //     2. second switching (1,4,7,10,...), positive to negative rail (POS/NEG)
    //     3. third switching (2,5,8,11,...), negative to balanced rail (BALANCED)
    for (unsigned idx(0); idx < numSwitching; ++idx) {
      const unsigned idxRun(idx / NUM_CASES);
      const unsigned idxSwitching(idx % NUM_CASES);
      if (idxRun >= numLimitRuns) {
        // Force a wait here to prevent any overheating Zeners
        Cosmos::MicroSecDelay::wait(usCoolingDelay);
        if (isDebug) {
          usCoolingDelayArray[idx] = usCoolingDelay;
        }
      }

      if (idxSwitching == 0) {
        runSetRailsV(pins, vPositiveMax60, vPositiveMin0, modePositive, timeRuns[idx]);
      }
      else if (idxSwitching == 1) {
        runSetRailsV(pins, vNegativeMax0, vNegativeMin60, modeNegative, timeRuns[idx]);
      }
      else if (idxSwitching == 2) {
        runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeRuns[idx]);
      }
    }

    for (unsigned idx(1); idx < numSwitching; ++idx) { // skip first iteration since it may takes longer than normal time
      const ExecutionTime &timeRun(timeRuns[idx]);
      const double secRun = timeRun.diff();

      CHECK_CLOSE(avgSwitchTime, secRun, timeToleranced);

      if (isDebug) {
        if (usCoolingDelayArray[idx] != 0.0) {
          std::cout << "         usWait," << usCoolingDelayArray[idx] << ", switching," << idx << ", usTime," << secRun * 1.0e6 << "\n";
        }
        else {
          std::cout << "         switching," << idx << ", usTime," << secRun * 1.0e6 << "\n";
        }
      }
    }
  }
}

TEST(EotState)
{
  PrintTestName(IsTestEotState);

  UnitTestSetupObjects setupObjects("SyncTableBasic");
  VERBOSE_CHECK(setupObjects.Valid());
  // From condition of VI in non-default state, check EOT doesn't change its state in unexpected way
  // Ganging configuration.
  VERBOSE(VI.Connect(viah, VI_TO_DUT, VI_MODE_REMOTE));
  VERBOSE(VI.Gate(allVi, VI_GATE_ON));
  VERBOSE(VI.ConnectMeasureTrigger(allVi, VI_TRIGGER_START, SyncRefTrigOutShared1ToallVi));
  VERBOSE(VI.ConnectSourceTrigger(allVi, VI_TRIGGER_START, SyncRefTrigOutShared1ToallVi));
  // Clamps
  VERBOSE(VI.SetClampsI(allVi, 2.5, -2.5));
  VERBOSE(VI.SetClampsV(allVi, 15, -15));
  // Force
  // Measure
  VERBOSE(VI.SetInvalidMeasureValue(allVi, 987.66e-6));
  VERBOSE(VI.SetMeasureDelay(allVi, 100e-6));
  VERBOSE(VI.SetMeasureFilter(allVi, VI_FILTER_BYPASS, 20e3));
  VERBOSE(VI.SetMeasureIRange(allVi, 5e-3));
  VERBOSE(VI.SetMeasureMethod(MEASURE_SERIAL));
  VERBOSE(VI.SetMeasureSamples(allVi, 2048));
  VERBOSE(VI.SetMeasureVRange(allVi, 25));
  FloatM1D resultM1D;
  VERBOSE(VI.MeasureIAverage(allVi, resultM1D, 0));
  VERBOSE(VI.ConnectRipple(allVi, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED));
  // Ammeter and Load Compensation
  VERBOSE(VI.SetBandwidth(viah, 10.0e3));
  VERBOSE(VI.SetBandwidthV(viah, VI_COMP_MIN_SETTLING_TIME, 300.0));
  // Waveform
  // Transient Detect
  VERBOSE(VI.SetTransientLimits(viah, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, 0.005, -2.5));
  VERBOSE(VI.EnableTransientDetect(viah));
  // Miscellaneous Instructions
  VERBOSE(VI.SetTimeout(3.0));
  VERBOSE(VI.SetRailsV(allVi, 9, -9));
  VERBOSE(VI.Wait(allVi));

  subTestHeader("Process event UTL_DRIVER_EVENT_END_OF_TEST test");
  setExtendedValidation(true);
  VERBOSE(drvMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST));
  setExtendedValidation(false);

  ////////////////////////////////////////////////////////////////////////////
  // Ganging Configuration

  ////////////////////////////////////////////////////////////////////////////
  // Connection
  VERBOSE_CHECK_EQUAL(allVi, VI_GATE_ON, VI.GetGateState(allVi));
  VERBOSE_CHECK_EQUAL(viah, VI_TO_DUT, VI.GetConnectPath(viah));

  ////////////////////////////////////////////////////////////////////////////
  // Triggers
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_ON, VI.GetMeasureTriggerConnectState(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, SyncRefTrigOutShared1ToallVi, VI.GetMeasureTriggerSyncRef(allVi, VI_TRIGGER_START));

  if (isAllPinsFPVI(allVi)){
  VERBOSE_CHECK_EQUAL(allVi, CONNECT_ON, VI.GetSourceTriggerConnectState(allVi, VI_TRIGGER_START));
  VERBOSE_CHECK_EQUAL(allVi, SyncRefTrigOutShared1ToallVi, VI.GetSourceTriggerSyncRef(allVi, VI_TRIGGER_START));
  }

  ////////////////////////////////////////////////////////////////////////////
  // Clamps
  VERBOSE_CHECK_CLOSE(allVi, 2.5, VI.GetClampImax(allVi), 0.0);
  VERBOSE_CHECK_CLOSE(allVi, -2.5, VI.GetClampImin(allVi), 0.0);
  VERBOSE_CHECK_CLOSE(allVi, 15, VI.GetClampVmax(allVi), 0.0);
  VERBOSE_CHECK_CLOSE(allVi, -15, VI.GetClampVmin(allVi), 0.0);

  ////////////////////////////////////////////////////////////////////////////
  // Force

  ////////////////////////////////////////////////////////////////////////////
  // Measure
  VERBOSE_CHECK_CLOSE(allVi, 987.66e-6, VI.GetInvalidMeasureValue(allVi), 0.0);
  VERBOSE_CHECK_CLOSE(allVi, 100e-6, VI.GetMeasureDelay(allVi), 0.0);
  VERBOSE_CHECK_CLOSE(allVi, 20e3, VI.GetMeasureFilterFrequency(allVi), 0.0);
  VERBOSE_CHECK_EQUAL(allVi, VI_FILTER_BYPASS, VI.GetMeasureFilterType(allVi));
  VERBOSE_CHECK_CLOSE(allVi, 5e-3, VI.GetMeasureIRange(allVi), 0.0);
  VERBOSE_CHECK_EQUAL(MEASURE_SERIAL, VI.GetMeasureMethod());
  VERBOSE_CHECK_EQUAL(allVi, VI_MEASURE_AVERAGE, VI.GetMeasureMode(allVi));
  if (isAllPinsFPVI(allVi))
  VERBOSE_CHECK_EQUAL(allVi, 2048, VI.GetMeasureSamples(allVi));
  VERBOSE_CHECK_CLOSE(allVi, 25, VI.GetMeasureVRange(allVi), 0.0);

  ////////////////////////////////////////////////////////////////////////////
  // Ripple (Modulation)
  VERBOSE_CHECK_EQUAL(allVi, VI_RIPPLE_TO_DUT, VI.GetRippleConnectPath(allVi));

  ////////////////////////////////////////////////////////////////////////////
  // Ammeter and Load Compensation
  VERBOSE_CHECK_EQUAL(viah, VI_COMP_MIN_SETTLING_TIME, VI.GetCompensationVType(viah));
  VERBOSE_CHECK_CLOSE(viah, 300.0, VI.GetCompensationVCload(viah), 0.0);
  VERBOSE_CHECK_CLOSE(viah, 10.0e3, VI.GetBandwidth(viah), 0.0);

  ////////////////////////////////////////////////////////////////////////////
  // Waveform

  ////////////////////////////////////////////////////////////////////////////
  // Transient Detect
  VERBOSE_CHECK_EQUAL(allVi, true, VI.GetTransientEnable(allVi));
  VERBOSE_CHECK_EQUAL(allVi, VI_TRANSIENT_TRIP_HIGH, VI.GetTransientMode(allVi));
  VERBOSE_CHECK_EQUAL(allVi, VI_MEASURE_I, VI.GetTransientType(allVi));
  VERBOSE_CHECK_CLOSE(allVi, 0.005, VI.GetTransientHighLimit(allVi), 0.0);
  VERBOSE_CHECK_CLOSE(allVi, -5.0, VI.GetTransientLowLimit(allVi), 0.0);

  ////////////////////////////////////////////////////////////////////////////
  // Sequence Definition

  ////////////////////////////////////////////////////////////////////////////
  // Sequence Control

  ////////////////////////////////////////////////////////////////////////////
  // Miscellaneous Instructions
  VERBOSE_CHECK_CLOSE(3.0, VI.GetTimeout(), 0.0);
  VERBOSE_CHECK_CLOSE(allVi, -9.0, VI.GetRailVmin(allVi), 0.0);
  VERBOSE_CHECK_CLOSE(allVi, 9.0, VI.GetRailVmax(allVi), 0.0);

  if (isAllPinsFPVI(allVi)) {
    subTestHeader("Process event UTL_DRIVER_EVENT_RESET_TEST test");
    VERBOSE(drvMgr->ProcessEvent(UTL_DRIVER_EVENT_RESET_TEST));
  }
  else {
    subTestHeader("Process event UTL_DRIVER_EVENT_POWER_CYCLED test");
    VERBOSE(drvMgr->ProcessEvent(UTL_DRIVER_EVENT_POWER_CYCLED));
  }

  subTestHeader("Check if the caches are restored to default");
  checkDefaults(allVi, true);
}

TEST(CalibrationBusAndAnalogBus)
{
  PrintTestName(IsTestCalibrationBusAndAnalogBus);

  PinML pin1("pin1ah");
  PinML pin2("pin2ah");
  PinML pin3("pin3ah");
  
  subTestHeader("Calibration Bus Connect");
  // connect via cal bus, phx system driver does not support multi-pins and multi-sites.
  Sites saved_sites = ActiveSites;
  for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) {
    SITE site(siter.GetValue());
    RunTime.SetActiveSites(*siter);

    subTestHeader("SYS.Connect(), SITE_" + std::to_string(site), 3);
    VERBOSE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_TO_ABUS, VI.GetConnectPath(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_MODE_LOCAL, VI.GetConnectMode(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, CONNECT_ON, SYS.GetConnectState(pin1 + pin2));
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_HFC, RLY_HFC_OFFSET, 1);
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_LFC, RLY_LFC_OFFSET, 1);
  
    subTestHeader("SYS.Disonnect(), SITE_" + std::to_string(site), 3);
    VERBOSE(SYS.Disconnect(pin1, pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_DISCONNECTED, VI.GetConnectPath(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_MODE_LOCAL, VI.GetConnectMode(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, CONNECT_OFF, SYS.GetConnectState(pin1 + pin2));
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_HFC, RLY_HFC_OFFSET, 0);
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_LFC, RLY_LFC_OFFSET, 0);
  
    subTestHeader("SYS.DisonnectAll(), SITE_" + std::to_string(site), 3);
    VERBOSE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL));
    VERBOSE(SYS.DisconnectAll());
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_DISCONNECTED, VI.GetConnectPath(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_MODE_LOCAL, VI.GetConnectMode(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, CONNECT_OFF, SYS.GetConnectState(pin1 + pin2));
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_HFC, RLY_HFC_OFFSET, 0);
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_LFC, RLY_LFC_OFFSET, 0);

    subTestHeader("VI.Connect one pin before SYS.Connect(), SITE_" + std::to_string(site), 3);
    VERBOSE(VI.Connect(pin1, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE_CHECK_EQUAL(pin1, VI_TO_DUT, VI.GetConnectPath(pin1));
    VERBOSE_CHECK_EQUAL(pin1, VI_MODE_REMOTE, VI.GetConnectMode(pin1));
    VERBOSE_CHECK_EQUAL(pin2, VI_DISCONNECTED, VI.GetConnectPath(pin2));
    VERBOSE_CHECK_EQUAL(pin2, VI_MODE_LOCAL, VI.GetConnectMode(pin2));
    FPVI_CHECK_REGISTER(pin1, RLY, RLY_FH1, RLY_FH1_OFFSET, 1);
    FPVI_CHECK_REGISTER(pin1, RLY, RLY_FL1, RLY_FL1_OFFSET, 1);
    FPVI_CHECK_REGISTER(pin2, RLY, RLY_FH1, RLY_FH1_OFFSET, 0);
    FPVI_CHECK_REGISTER(pin2, RLY, RLY_FL1, RLY_FL1_OFFSET, 0);

    VERBOSE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_TO_ABUS, VI.GetConnectPath(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_MODE_LOCAL, VI.GetConnectMode(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, CONNECT_ON, SYS.GetConnectState(pin1 + pin2));
    FPVI_CHECK_REGISTER(pin1, RLY, RLY_FH1, RLY_FH1_OFFSET, 1);
    FPVI_CHECK_REGISTER(pin1, RLY, RLY_FL1, RLY_FL1_OFFSET, 1);
    FPVI_CHECK_REGISTER(pin2, RLY, RLY_FH1, RLY_FH1_OFFSET, 0);
    FPVI_CHECK_REGISTER(pin2, RLY, RLY_FL1, RLY_FL1_OFFSET, 0);

    subTestHeader("VI.Disconnect one pin before SYS.Connect(), SITE_" + std::to_string(site), 3);
    VERBOSE(VI.Disconnect(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_DISCONNECTED, VI.GetConnectPath(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_MODE_LOCAL, VI.GetConnectMode(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, CONNECT_ON, SYS.GetConnectState(pin1 + pin2));
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_FH1 , RLY_FH1_OFFSET , 0);
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_FL1 , RLY_FL1_OFFSET , 0);

    VERBOSE(SYS.DisconnectAll()); // disconnect before doing connect
    VERBOSE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_TO_ABUS, VI.GetConnectPath(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_MODE_LOCAL, VI.GetConnectMode(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, CONNECT_ON, SYS.GetConnectState(pin1 + pin2));
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_FH1, RLY_FH1_OFFSET, 0);
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_FL1, RLY_FL1_OFFSET, 0);

    subTestHeader("VI.Connect before SYS.Disconnect(), SITE_" + std::to_string(site), 3);
    VERBOSE(VI.Connect(pin1 + pin2, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_TO_DUT, VI.GetConnectPath(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_MODE_REMOTE, VI.GetConnectMode(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, CONNECT_ON, SYS.GetConnectState(pin1 + pin2));
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_FH1, RLY_FH1_OFFSET, 1);
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_FL1, RLY_FL1_OFFSET, 1);

    VERBOSE(SYS.Disconnect(pin1, pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_DISCONNECTED, VI.GetConnectPath(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_MODE_LOCAL, VI.GetConnectMode(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, CONNECT_OFF, SYS.GetConnectState(pin1 + pin2));
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_FH1, RLY_FH1_OFFSET, 0);
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_FL1, RLY_FL1_OFFSET, 0);

    subTestHeader("VI.Disconnect before SYS.Disconnect(), SITE_" + std::to_string(site), 3);
    VERBOSE(VI.Disconnect(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_DISCONNECTED, VI.GetConnectPath(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_MODE_LOCAL, VI.GetConnectMode(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, CONNECT_OFF, SYS.GetConnectState(pin1 + pin2));
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_FH1, RLY_FH1_OFFSET, 0);
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_FL1, RLY_FL1_OFFSET, 0);

    VERBOSE(SYS.Disconnect(pin1, pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_DISCONNECTED, VI.GetConnectPath(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, VI_MODE_LOCAL, VI.GetConnectMode(pin1 + pin2));
    VERBOSE_CHECK_EQUAL(pin1 + pin2, CONNECT_OFF, SYS.GetConnectState(pin1 + pin2));
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_FH1, RLY_FH1_OFFSET, 0);
    FPVI_CHECK_REGISTER(pin1 + pin2, RLY, RLY_FL1, RLY_FL1_OFFSET, 0);

    VERBOSE(SYS.DisconnectAll());
    VERBOSE(VI.Disconnect(pin1 + pin2));
  }

  subTestHeader("Calibration Bus Connect with ganging configuration", 3);
  for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) {
    RunTime.SetActiveSites(*siter);
  
    VERBOSE(VI.SetConfig(pin1, 120.0_V, 5.0_A)); // gang by2 
    VERBOSE(SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, pin3, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL));
    VERBOSE_CHECK_EQUAL(pin1 + pin3, VI_TO_ABUS, VI.GetConnectPath(pin1 + pin3));
    VERBOSE_CHECK_EQUAL(pin1 + pin3, VI_MODE_LOCAL, VI.GetConnectMode(pin1 + pin3));
    VERBOSE_CHECK_EQUAL(pin1 + pin3, CONNECT_ON, SYS.GetConnectState(pin1 + pin3));
    FPVI_CHECK_REGISTER(pin1 + pin2 + pin3, RLY, RLY_HFC, RLY_HFC_OFFSET, 1);
    FPVI_CHECK_REGISTER(pin1 + pin2 + pin3, RLY, RLY_LFC, RLY_LFC_OFFSET, 1);

    VERBOSE(SYS.DisconnectAll());
  }

  //restore
  RunTime.SetActiveSites(saved_sites);
  VERBOSE(VI.SetConfigIndependent(pin1));
  VERBOSE(VI.Disconnect(allVi));
  VERBOSE(SYS.DisconnectAll());
}

TEST(TestWaveformTrigger)
{
  PrintTestName(IsTestWaveformTrigger);
  PinML testPins("allVi");

  if (!isAllPinsFPVI(testPins)) return;

  constexpr double PI(M_PI);

  typedef ArbitraryWaveform::WFData WFData;
  auto genData = [] (double start, double end, unsigned size) -> WFData {
    std::vector<double> vals(1, start);
    const double minVal(std::min(start, end));
    const double maxVal(std::max(start, end));

    const double step = (end - start) / (size - 1);
    double val = start;
    for (unsigned i(1); i < size; ++i) {
      val += step;
      vals.push_back(val);
    }
    return WFData{vals, minVal, maxVal};
  };

  WFData wfDataFV1 = genData(0, 3, 10);
  WFData wfDataFV2 = genData(-2.5, 2.5, 50);
  WFData wfDataFV3 = genData(5, -5, 100);
  WFData wfDataFV4 = genData(-20, 20, 200);
  WFData wfDataFV5 = genData(2, 52, 1000);
  WFData wfDataFI1 = genData(-4e-6, 4e-6, 100);
  WFData wfDataFI2 = genData(0, 25e-6, 50);
  WFData wfDataFI3 = genData(100e-6, 300e-6, 100);
  WFData wfDataFI4 = genData(-20e-3, 20e-3, 200);
  WFData wfDataFI5 = genData(-2, 2, 1000);

  std::vector<std::shared_ptr<Waveform>> const testWaveforms = {
    /* RampWaveform                                              name,     pins,   start,  stop/peak,  samples, loopCount, forceValue,   range, sampleRate,  forceType */
    std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFV1", testPins,     1.0,       -0.5,        2,         0,        2.5,     2.5,     250000,  VI_FORCE_V)),
    std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFV2", testPins,    -5.0,        5.0,    65536,      8191,        5.0,     5.0,       4000,  VI_FORCE_V)),
    std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFV3", testPins,     9.0,        3.0,      100,      2000,       10.0,    10.0,     250000,  VI_FORCE_V)),
    std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFV4", testPins,    25.0,       20.0,    65536,      5000,       25.0,    25.0,     5.9604,  VI_FORCE_V)),
    std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFV5", testPins,    48.0,        2.0,     5000,    262144,       50.0,    50.0,      10000,  VI_FORCE_V)),
    std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFI1", testPins,   -5e-6,       5e-6,    65536,      8191,        0.0,    5e-6,       4000,  VI_FORCE_I)),
    std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFI2", testPins,   40e-6,      10e-6,      100,      2000,        0.0,   50e-6,     250000,  VI_FORCE_I)),
    std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFI3", testPins,  450e-6,    -100e-6,     2500,      5000,        0.0,  500e-6,     5.9604,  VI_FORCE_I)),
    std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFI4", testPins,    1e-3,      -1e-3,    65536,    262144,        0.0,    5e-3,      10000,  VI_FORCE_I)),
    std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFI5", testPins,   20e-3,      40e-3,    10000,     13500,        0.0,   50e-3,      40000,  VI_FORCE_I)),
    std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFI6", testPins,  450e-3,    -250e-3,     1000,         0,        0.0,  500e-3,       2500,  VI_FORCE_I)),
    std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFI7", testPins,    -3.0,        2.0,        2,         0,        0.0,     5.0,          0,  VI_FORCE_I)),

    /* TriangleWaveform                                                      name,     pins,   start, stop/peak, samples, loopCount, forceValue,   range, sampleRate, forceType */
    std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFV1", testPins,     1.0,      -0.5,       2,         0,        2.5,     2.5,     250000, VI_FORCE_V)),
    std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFV2", testPins,    -5.0,       5.0,   65536,      8191,        5.0,     5.0,       4000, VI_FORCE_V)),
    std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFV3", testPins,     9.0,       3.0,     100,      2000,       10.0,    10.0,     250000, VI_FORCE_V)),
    std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFV4", testPins,    25.0,      20.0,   65536,      5000,       25.0,    25.0,     5.9604, VI_FORCE_V)),
    std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFV5", testPins,    48.0,       2.0,    5000,    262144,       50.0,    50.0,      10000, VI_FORCE_V)),
    std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFI1", testPins,   -5e-6,      5e-6,   65536,      8191,        0.0,    5e-6,       4000, VI_FORCE_I)),
    std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFI2", testPins,   40e-6,     10e-6,     100,      2000,        0.0,   50e-6,     250000, VI_FORCE_I)),
    std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFI3", testPins,  450e-6,   -100e-6,    2500,      5000,        0.0,  500e-6,     5.9604, VI_FORCE_I)),
    std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFI4", testPins,    1e-3,     -1e-3,   65536,    262144,        0.0,    5e-3,      10000, VI_FORCE_I)),
    std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFI5", testPins,   20e-3,     40e-3,   10000,     13500,        0.0,   50e-3,      40000, VI_FORCE_I)),
    std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFI6", testPins,  450e-3,   -250e-3,    1000,         0,        0.0,  500e-3,       2500, VI_FORCE_I)),
    std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFI7", testPins,    -3.0,       2.0,       2,         0,        0.0,     5.0,          0, VI_FORCE_I)),

    /* ArbitraryWaveform                                                        name,     pins,      data,  samples, loopCount, forceValue,   range, sampleRate,  forceType */
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFV1", testPins, wfDataFV1,       10,         0,          0,    10.0,         10,  VI_FORCE_V)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFV2", testPins, wfDataFV2,       50,         5,         -1,     2.5,        100,  VI_FORCE_V)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFV3", testPins, wfDataFV3,      100,        10,          0,     5.0,       1000,  VI_FORCE_V)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFV4", testPins, wfDataFV4,      200,       100,          0,    25.0,        100,  VI_FORCE_V)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFV5", testPins, wfDataFV5,     1000,      1000,          0,    60.0,        500,  VI_FORCE_V)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFI1", testPins, wfDataFI1,      100,     10000,          0,    5e-6,         10,  VI_FORCE_I)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFI2", testPins, wfDataFI2,       50,    200000,          0,   25e-6,        100,  VI_FORCE_I)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFI3", testPins, wfDataFI3,      100,       100,          0,  500e-6,       1000,  VI_FORCE_I)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFI4", testPins, wfDataFI4,      200,      1000,          0,   50e-3,      10000,  VI_FORCE_I)),
    std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFI5", testPins, wfDataFI5,     1000,     10000,          0,     5.0,     100000,  VI_FORCE_I)),

    /* SineWaveform                                              name,     pins, amplitude,  offset, frequency, phase, samples, loopCount, forceValue,   range,  forceType */
    std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFV1", testPins,       1.5,       0,         2,     0,       4,         0,          0,     2.5,  VI_FORCE_V)),
    std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFV2", testPins,       1.5,       1,         2,     0,     256,         0,          0,     2.5,  VI_FORCE_V)),
    std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFV3", testPins,       3.5,       0,         7,    PI,     512,         0,          0,     5.0,  VI_FORCE_V)),
    std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFV4", testPins,      15.0,       0,         2,  PI/2,    1024,         3,          0,    25.0,  VI_FORCE_V)),
    std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFV5", testPins,      15.0,       0,         2,  PI/2,     700,         3,          0,    25.0,  VI_FORCE_V)),
    std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFV6", testPins,      40.0,       0,      1950,  PI/2,     128,         3,          0,    60.0,  VI_FORCE_V)),
    std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFI1", testPins,    2.5e-6,       0,         2,     0,       4,         0,          0,    5e-6,  VI_FORCE_I)),
    std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFI2", testPins,     20e-6,   10e-6,         2,     0,     256,         0,          0,   50e-6,  VI_FORCE_I)),
    std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFI3", testPins,    300e-6,       0,         7,    PI,     512,         0,          0,  500e-6,  VI_FORCE_I)),
    std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFI4", testPins,      1e-3,       0,         2,  PI/2,    1024,         3,          0,    5e-3,  VI_FORCE_I)),
    std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFI5", testPins,     10e-3,       0,         2,  PI/2,     700,         3,          0,   50e-3,  VI_FORCE_I)),
    std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFI6", testPins,       0.4,       0,      1950,  PI/2,     128,         3,          0,  500e-3,  VI_FORCE_I)),
  };

  subTestHeader("WaveformTrigger");
  {
    for (auto const &waveform : testWaveforms) {
      std::ostringstream stm;
      stm << "Subtest of WaveformTrigger : " << waveform->getName();
      subTestHeader(stm.str(), 3);

      waveform->setup();
      waveform->checkCache();
      waveform->select();
      VERBOSE(VI.PrepareWaveform());
      waveform->checkRegisterAfterPrepare();
      waveform->start();
      waveform->checkRegisterAfterStart();
      waveform->stop();
      waveform->checkRegisterAfterStop();
      waveform->deleteWf();
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    }
    VERBOSE(VI.Force(testPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
  }

  subTestHeader("WaveformTrigger with gang & stack");
  {
    const PinML masterPin("pin1ah");
    std::vector<gangStackMultiplier> const validConfig = {{1, 2} , {1, 3}, {1, 4}, {2, 1}, {2, 2}, {3, 1}, {4, 1}}; // gangMultiplier, stackMultiplier
    for (auto const &config : validConfig) {
      VERBOSE(VI.SetConfig(masterPin, FPVI_VOLTAGE_MAX * config.stackMultiplier, FPVI_CURRENT_MAX * config.gangMultiplier));

      std::vector<std::shared_ptr<Waveform>> const testWaveforms = {
        /* RampWaveform                                              name,     pins,   start,  stop/peak,  samples, loopCount, forceValue,   range, sampleRate,  forceType   gang&stack*/
        std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFV1", masterPin,     1.0,       -0.5,        2,         0,        2.5,     2.5,     250000,  VI_FORCE_V,  config)),
        std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFV2", masterPin,    -5.0,        5.0,    65536,      8191,        5.0,     5.0,       4000,  VI_FORCE_V,  config)),
        std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFV3", masterPin,     9.0,        3.0,      100,      2000,       10.0,    10.0,     250000,  VI_FORCE_V,  config)),
        std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFV4", masterPin,    25.0,       20.0,    65536,      5000,       25.0,    25.0,     5.9604,  VI_FORCE_V,  config)),
        std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFV5", masterPin,    48.0,        2.0,     5000,    262144,       50.0,    50.0,      10000,  VI_FORCE_V,  config)),
        std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFI1", masterPin,   -5e-6,       5e-6,    65536,      8191,        0.0,    5e-6,       4000,  VI_FORCE_I,  config)),
        std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFI2", masterPin,   40e-6,      10e-6,      100,      2000,        0.0,   50e-6,     250000,  VI_FORCE_I,  config)),
        std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFI3", masterPin,  450e-6,    -100e-6,     2500,      5000,        0.0,  500e-6,     5.9604,  VI_FORCE_I,  config)),
        std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFI4", masterPin,    1e-3,      -1e-3,    65536,    262144,        0.0,    5e-3,      10000,  VI_FORCE_I,  config)),
        std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFI5", masterPin,   20e-3,      40e-3,    10000,     13500,        0.0,   50e-3,      40000,  VI_FORCE_I,  config)),
        std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFI6", masterPin,  450e-3,    -250e-3,     1000,         0,        0.0,  500e-3,       2500,  VI_FORCE_I,  config)),
        std::make_shared<RampWaveform>(RampWaveform("testRampWaveformFI7", masterPin,    -3.0,        2.0,        2,         0,        0.0,     5.0,          0,  VI_FORCE_I,  config)),

        /* TriangleWaveform                                                      name,     pins,   start, stop/peak, samples, loopCount, forceValue,   range, sampleRate, forceType   gang&stack*/
        std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFV1", masterPin,     1.0,      -0.5,       2,         0,        2.5,     2.5,     250000, VI_FORCE_V,  config)),
        std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFV2", masterPin,    -5.0,       5.0,   65536,      8191,        5.0,     5.0,       4000, VI_FORCE_V,  config)),
        std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFV3", masterPin,     9.0,       3.0,     100,      2000,       10.0,    10.0,     250000, VI_FORCE_V,  config)),
        std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFV4", masterPin,    25.0,      20.0,   65536,      5000,       25.0,    25.0,     5.9604, VI_FORCE_V,  config)),
        std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFV5", masterPin,    48.0,       2.0,    5000,    262144,       50.0,    50.0,      10000, VI_FORCE_V,  config)),
        std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFI1", masterPin,   -5e-6,      5e-6,   65536,      8191,        0.0,    5e-6,       4000, VI_FORCE_I,  config)),
        std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFI2", masterPin,   40e-6,     10e-6,     100,      2000,        0.0,   50e-6,     250000, VI_FORCE_I,  config)),
        std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFI3", masterPin,  450e-6,   -100e-6,    2500,      5000,        0.0,  500e-6,     5.9604, VI_FORCE_I,  config)),
        std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFI4", masterPin,    1e-3,     -1e-3,   65536,    262144,        0.0,    5e-3,      10000, VI_FORCE_I,  config)),
        std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFI5", masterPin,   20e-3,     40e-3,   10000,     13500,        0.0,   50e-3,      40000, VI_FORCE_I,  config)),
        std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFI6", masterPin,  450e-3,   -250e-3,    1000,         0,        0.0,  500e-3,       2500, VI_FORCE_I,  config)),
        std::make_shared<TriangleWaveform>(TriangleWaveform("testTriangleWaveformFI7", masterPin,    -3.0,       2.0,       2,         0,        0.0,     5.0,          0, VI_FORCE_I,  config)),

        /* ArbitraryWaveform                                                        name,      pins,      data,  samples, loopCount, forceValue,   range, sampleRate,   forceType   gang&stack */
        std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFV1", masterPin, wfDataFV1,       10,         0,          0,    10.0,         10,  VI_FORCE_V,  config)),
        std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFV2", masterPin, wfDataFV2,       50,         5,         -1,     2.5,        100,  VI_FORCE_V,  config)),
        std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFV3", masterPin, wfDataFV3,      100,        10,          0,     5.0,       1000,  VI_FORCE_V,  config)),
        std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFV4", masterPin, wfDataFV4,      200,       100,          0,    25.0,        100,  VI_FORCE_V,  config)),
        std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFV5", masterPin, wfDataFV5,     1000,      1000,          0,    60.0,        500,  VI_FORCE_V,  config)),
        std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFI1", masterPin, wfDataFI1,      100,     10000,          0,    5e-6,         10,  VI_FORCE_I,  config)),
        std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFI2", masterPin, wfDataFI2,       50,    200000,          0,   25e-6,        100,  VI_FORCE_I,  config)),
        std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFI3", masterPin, wfDataFI3,      100,       100,          0,  500e-6,       1000,  VI_FORCE_I,  config)),
        std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFI4", masterPin, wfDataFI4,      200,      1000,          0,   50e-3,      10000,  VI_FORCE_I,  config)),
        std::make_shared<ArbitraryWaveform>(ArbitraryWaveform("testArbitraryWaveformFI5", masterPin, wfDataFI5,     1000,     10000,          0,     5.0,     100000,  VI_FORCE_I,  config)),

        /* SineWaveform                                              name,      pins, amplitude,  offset, frequency, phase, samples, loopCount, forceValue,   range,  forceType   gang&stack */
        std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFV1", masterPin,       1.5,       0,         2,     0,       4,         0,          0,     2.5,  VI_FORCE_V, config)),
        std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFV2", masterPin,       1.5,       1,         2,     0,     256,         0,          0,     2.5,  VI_FORCE_V, config)),
        std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFV3", masterPin,       3.5,       0,         7,    PI,     512,         0,          0,     5.0,  VI_FORCE_V, config)),
        std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFV4", masterPin,      15.0,       0,         2,  PI/2,    1024,         3,          0,    25.0,  VI_FORCE_V, config)),
        std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFV5", masterPin,      15.0,       0,         2,  PI/2,     700,         3,          0,    25.0,  VI_FORCE_V, config)),
        std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFV6", masterPin,      40.0,       0,      1950,  PI/2,     128,         3,          0,    60.0,  VI_FORCE_V, config)),
        std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFI1", masterPin,    2.5e-6,       0,         2,     0,       4,         0,          0,    5e-6,  VI_FORCE_I, config)),
        std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFI2", masterPin,     20e-6,   10e-6,         2,     0,     256,         0,          0,   50e-6,  VI_FORCE_I, config)),
        std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFI3", masterPin,    300e-6,       0,         7,    PI,     512,         0,          0,  500e-6,  VI_FORCE_I, config)),
        std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFI4", masterPin,      1e-3,       0,         2,  PI/2,    1024,         3,          0,    5e-3,  VI_FORCE_I, config)),
        std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFI5", masterPin,     10e-3,       0,         2,  PI/2,     700,         3,          0,   50e-3,  VI_FORCE_I, config)),
        std::make_shared<SineWaveform>(SineWaveform("testSineWaveformFI6", masterPin,       0.4,       0,      1950,  PI/2,     128,         3,          0,  500e-3,  VI_FORCE_I, config)),
      };

      for (auto const &waveform : testWaveforms) {
        std::ostringstream stm;
        stm << "gang," << config.gangMultiplier <<
          ", stack," << config.stackMultiplier <<
          ", waveform," << waveform->getName();
        subTestHeader(stm.str(), 3);

        waveform->setup();
        waveform->checkCache();
        waveform->select();
        VERBOSE(VI.PrepareWaveform());
        waveform->checkRegisterAfterPrepare();
        waveform->start();
        waveform->checkRegisterAfterStart();
        waveform->stop();
        waveform->checkRegisterAfterStop();
        waveform->deleteWf();
        VERBOSE(VI.Gate(masterPin, VI_GATE_OFF_LOZ));
      }

      VERBOSE(VI.SetConfigIndependent(masterPin));
    }
    VERBOSE(VI.Force(masterPin, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
  }

  subTestHeader("WaveformTrigger, start differnet waveforms on different pins at the same time");
  {
    PinML pin1("pin1ah");
    PinML pin2("pin2ah");
    StringS wf1("testRampWaveformPin1");
    StringS wf2("testTriangleWaveformPin2");
    const double range(5.0);
    
    VERBOSE(VI.DefineRampWaveform(wf1, pin1, 1.0, 3.0, 10));
    VERBOSE(VI.DefineTriangleWaveform(wf2, pin2, -3.0, 3.0, 4));
    VERBOSE(VI.ForceV(pin1+pin2, range));
    VERBOSE(VI.SetWaveformRange(wf1, range));
    VERBOSE(VI.SetWaveformRange(wf2, range));

    VERBOSE(VI.LoadWaveform(wf1));
    VERBOSE(VI.LoadWaveform(wf2));
    VERBOSE_CHECK_CLOSE(pin1, 1.0, VI.GetRampWaveformStartLevel(wf1), EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pin1, 3.0, VI.GetRampWaveformStopLevel(wf1),  EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pin2, -3.0, VI.GetTriangleWaveformStartLevel(wf2), EXACT_PRECISION);
    VERBOSE_CHECK_CLOSE(pin2, 3.0, VI.GetTriangleWaveformPeakLevel(wf2),  EXACT_PRECISION);

    VERBOSE(VI.SelectWaveform(wf1, pin1));
    VERBOSE(VI.SelectWaveform(wf2, pin2));
    //VERBOSE(VI.SelectWaveform(wf2, pin2));
    VERBOSE(VI.PrepareWaveform());
    FPVI_CHECK_REGISTER(pin1, AWG_START, AWG_START_VAL, AWG_START_VAL_OFFSET, static_cast<unsigned>(round(1.0/AWG_START_VAL_LSB_arr[getHWRangeIndex(range, VI_FORCE_V)])) & AWG_START_VAL);
    FPVI_CHECK_REGISTER(pin1, AWG_END, AWG_END_VAL, AWG_END_VAL_OFFSET, static_cast<unsigned>(round(3.0/AWG_END_VAL_LSB_arr[getHWRangeIndex(range, VI_FORCE_V)])) & AWG_END_VAL);
    FPVI_CHECK_REGISTER(pin2, AWG_START, AWG_START_VAL, AWG_START_VAL_OFFSET, static_cast<unsigned>(round(-3.0/AWG_START_VAL_LSB_arr[getHWRangeIndex(range, VI_FORCE_V)])) & AWG_START_VAL);
    FPVI_CHECK_REGISTER(pin2, AWG_END, AWG_END_VAL, AWG_END_VAL_OFFSET, static_cast<unsigned>(round(3.0/AWG_END_VAL_LSB_arr[getHWRangeIndex(range, VI_FORCE_V)])) & AWG_END_VAL);

    FPVI_CHECK_REGISTER(pin2, AWG_STEP_SZ, AWG_STEP_SZ_VAL, AWG_STEP_SZ_VAL_OFFSET, static_cast<unsigned>(round(((3.0-(-3.0))/(4/2))/AWG_STEP_SZ_VAL_LSB_arr[getHWRangeIndex(range, VI_FORCE_V)])));

    FPVI_CHECK_REGISTER(pin1, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS, AWG_NUM_POINTS_POINTS_OFFSET, 10);
    FPVI_CHECK_REGISTER(pin2, AWG_NUM_POINTS, AWG_NUM_POINTS_POINTS, AWG_NUM_POINTS_POINTS_OFFSET, 4/2);
    FPVI_CHECK_REGISTER(pin1, AWG_CSR, AWG_CSR_TYPE, AWG_CSR_TYPE_OFFSET, 0); //VI_WAVEFORM_RAMP : 00
    FPVI_CHECK_REGISTER(pin2, AWG_CSR, AWG_CSR_TYPE, AWG_CSR_TYPE_OFFSET, 3); //VI_WAVEFORM_TRIANGLE: 11
    FPVI_CHECK_REGISTER(pin1+pin2, AWG_CSR, AWG_CSR_TR_SRC, AWG_CSR_TR_SRC_OFFSET, 0); // 0:cpu trigger

    VERBOSE(VI.Gate(pin1+pin2, VI_GATE_ON));
    VERBOSE(VI.StartWaveform(pin1+pin2));
    FPVI_CHECK_REGISTER(pin1+pin2, AWG_CSR, AWG_CSR_ARM, AWG_CSR_ARM_OFFSET, 1); // 1: ready to start
    FPVI_CHECK_REGISTER(pin1+pin2, AWG_CSR, AWG_CSR_RUN, AWG_CSR_RUN_OFFSET, 1); // 1: AWG has been started

    VERBOSE(VI.StopWaveform(pin1+pin2));
    VERBOSE(VI.Gate(pin1+pin2, VI_GATE_OFF_LOZ));
  }
}

TEST(TestWaveformTriggerSEQ)
{
  PrintTestName(IsTestWaveformTriggerSEQ);
  PinML testPins("allVi");
  if (!isAllPinsFPVI(testPins)) return;

  const PinML &pins("pin2ah");
  const StringS seqName("WaveformSEQ");
  const StringS wfname("MyWaveform");

  subTestHeader("WaveformSEQ");
  VERBOSE(VI.DefineRampWaveform(wfname, pins, 1.0, -0.5, 2, VI_FORCE_V));
  VERBOSE(VI.LoadWaveform(wfname));
  VERBOSE(VI.SelectWaveform(wfname, pins));
  VERBOSE(VI.PrepareWaveform());

  VERBOSE(SEQ.BeginRecording(seqName));
  {
    // NOTE: No corresponding properties:
    //   VI.DefineWaveform
    //   VI.SelectWaveform
    //   VI.SetWaveformLoopCount
    //   VI.SetWaveformRange
    //   VI.SetWaveformSampleRate
    VERBOSE(VI.Gate(pins, VI_GATE_ON));
    VERBOSE(VI.StartWaveform(pins));
    VERBOSE(VI.StopWaveform(pins));
  }
  VERBOSE(SEQ.EndRecording());
  VERBOSE(SEQ.Start(seqName));
  bool isTimout(true);
  VERBOSE(isTimout = SEQ.Wait()); // stops further program execution until after the sequence finishes execution or a timeout
  if (isTimout)
    VERBOSE(SEQ.Stop()); // aborts the currently executing sequence

  VERBOSE(SEQ.DeleteAll());
  VERBOSE(VI.DeleteWaveform(wfname));
  VERBOSE(VI.DeleteAllWaveforms());
}

TEST(IsTestForceComplex)
{
  PrintTestName(IsTestForceComplex);
  subTestHeader("Test Force with Ganging to verify RLY_I_SHARE", 3);
  {
    PinML masterPin(pin1ah);
    double forceI(FPVI_CURRENT_MAX);
    const bool disableCurrentSharingReg(0);
    const bool enableCurrentSharingReg(1); //masterChan = 1

    for (int gangMultiplier(2); gangMultiplier <= 4; ++gangMultiplier) {
      subTestHeader("test ForceV from ForceI in Gang");

      VERBOSE(VI.SetConfig(masterPin, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * gangMultiplier));
      VERBOSE(VI.SetClampsV(masterPin, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
      VERBOSE(VI.ForceI(masterPin, forceI));
      VERBOSE(VI.ForceV(masterPin, FPVI_VOLTAGE_MAX/2));

      if (gangMultiplier == 2) {
        FPVI_CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH2MSTR, RLY_I_SHARE_CH2MSTR_OFFSET, enableCurrentSharingReg);
      } else if (gangMultiplier == 3) {
        FPVI_CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH2MSTR, RLY_I_SHARE_CH2MSTR_OFFSET, enableCurrentSharingReg);
        FPVI_CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH3MSTR, RLY_I_SHARE_CH3MSTR_OFFSET, enableCurrentSharingReg);
      } else if (gangMultiplier == 4) {
        FPVI_CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH2MSTR, RLY_I_SHARE_CH2MSTR_OFFSET, enableCurrentSharingReg);
        FPVI_CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH3MSTR, RLY_I_SHARE_CH3MSTR_OFFSET, enableCurrentSharingReg);
        FPVI_CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH4MSTR, RLY_I_SHARE_CH4MSTR_OFFSET, enableCurrentSharingReg);
      }

      subTestHeader("test ForceI from ForceV in Gang");
      VERBOSE(VI.SetClampsV(masterPin, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
      VERBOSE(VI.ForceI(masterPin, forceI));
      if (gangMultiplier == 2) {
        FPVI_CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH2MSTR, RLY_I_SHARE_CH2MSTR_OFFSET, disableCurrentSharingReg);
      } else if (gangMultiplier == 3) {
        FPVI_CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH2MSTR, RLY_I_SHARE_CH2MSTR_OFFSET, disableCurrentSharingReg);
        FPVI_CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH3MSTR, RLY_I_SHARE_CH3MSTR_OFFSET, disableCurrentSharingReg);
      } else if (gangMultiplier == 4) {
        FPVI_CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH2MSTR, RLY_I_SHARE_CH2MSTR_OFFSET, disableCurrentSharingReg);
        FPVI_CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH3MSTR, RLY_I_SHARE_CH3MSTR_OFFSET, disableCurrentSharingReg);
        FPVI_CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH4MSTR, RLY_I_SHARE_CH4MSTR_OFFSET, disableCurrentSharingReg);
      }

      if (gangMultiplier == 2) {
        subTestHeader("test ForceI in Gang&Stack");
        VERBOSE(VI.SetConfig(masterPin, FPVI_VOLTAGE_MAX * 2, FPVI_CURRENT_MAX * gangMultiplier));
        VERBOSE(VI.SetClampsV(masterPin, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
        VERBOSE(VI.ForceI(masterPin, forceI/2)); //force different value to avoid redundant

        FPVI_CHECK_REGISTER(masterPin, RLY_I_SHARE, RLY_I_SHARE_CH2MSTR, RLY_I_SHARE_CH2MSTR_OFFSET, enableCurrentSharingReg);
      }

      // restore
      VERBOSE(VI.Force(masterPin, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
      VERBOSE(VI.Force(masterPin, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF)); // Need Force V last as it sets default Force type cache
      VERBOSE(VI.SetConfigIndependent(masterPin));
    }
  }
}

// Because this test will activate one another adapterboard definitions, it needs to be the last second test right before TEST(NegativeStaticGanging)
TEST(IsTestSPR)
{
  PrintTestName(IsTestSPR);

  // Because this test will activate one another adapterboard definitions, it needs to be the last subtest of this test case
  // SPR 191784
  subTestHeader("SetConfig multiple times between gang and stack");
  {
    // Use the specific adapterboard which not define the first rsrc of channels to test gang/stack being config correctly by getting VI_CONSTR_TRANSIENT_VOLTAGE/CURRENT constraints
    VERBOSE(SetActiveAdapterboard("AdapterBoardNonFirstRsrcOfChannel"));
    PinML pin("pin5b");
    FloatS1D fmin, fmax;
    std::vector<gangStackMultiplier> const multiplier {
      {4, 1},
      {1, 4},
      {1, 3},
      {2, 2},
      {2, 1},
    };
    
    for (gangStackMultiplier const &multi : multiplier) {
      std::ostringstream stm;
      stm << "Subtest SetConfig() with stack = " <<multi.stackMultiplier<< ", gang = " << multi.gangMultiplier;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetConfig(pin, FPVI_VOLTAGE_MAX * multi.stackMultiplier, FPVI_CURRENT_MAX * multi.gangMultiplier));
      VERBOSE(VI.Force(pin, VI_FORCE_V, 0, 60, 5e-3, 5e-3, -5e-3, UTL_VOID));
      VERBOSE(TIME.Wait(5_ms));

      VERBOSE(VI.GetConstraints(pin, VI_CONSTR_TRANSIENT_VOLTAGE, fmax, fmin));
      VERBOSE_CHECK_CLOSE(pin, FPVI_VOLTAGE_MIN * multi.stackMultiplier - 1.0, fmin, 0.0);
      VERBOSE_CHECK_CLOSE(pin, FPVI_VOLTAGE_MAX * multi.stackMultiplier + 1.0, fmax, 0.0);

      VERBOSE(VI.GetConstraints(pin, VI_CONSTR_TRANSIENT_CURRENT, fmax, fmin));
      VERBOSE_CHECK_CLOSE(pin, FPVI_CURRENT_MIN * multi.gangMultiplier  * 1.1, fmin, 0.0);
      VERBOSE_CHECK_CLOSE(pin, FPVI_CURRENT_MAX * multi.gangMultiplier * 1.1, fmax, 0.0);

      VERBOSE(VI.ForceV(pin, FPVI_FV_DEF));
    }

    // restore
    VERBOSE(VI.SetConfigIndependent(pin));
    VERBOSE(SetActiveAdapterboard("adapterBoardFpvi"));
  }
}

// Because this test will activate invalid adapterboard definitions, it needs
// to be the last EUT test that is executed since Unison recovery from
// activation of invalid adapterboards in unit tests is flawed.
TEST(NegativeStaticGanging)
{
  PrintTestName(IsTestNegativeStaticGanging);

  VERBOSE(SetActiveAdapterboard("AdapterBoardNegativeIllegalMaster"));
  VERBOSE(SetActiveAdapterboard("AdapterBoardNegativeIllegalConstraint"));
  VERBOSE(SetActiveAdapterboard("AdapterBoardNegativeIllegalUsage"));
  VERBOSE(SetActiveAdapterboard("AdapterBoardNegativeSameChannelDifferentPortUsage"));
}
