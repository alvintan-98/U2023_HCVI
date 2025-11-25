//-----------------------------------------------------------------------------
// viHSI2xPpmuEUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the hsi2x_ppmu driver.
// 
// This is a 9 site program.
//
// Pins       Unison Channels
//            site1    site2    site3    site4    site5    site6    site7    site8    site9
//   --------------------------------------------------------------------------------
// port1_T1p  TX_1_P,  TX_11_P, TX_23_P, TX_1_P,  TX_11_P, TX_23_P, TX_1_P,  TX_11_P, TX_23_P
// port1_T1n  TX_1_N,  TX_11_N, TX_23_N, TX_1_N,  TX_11_N, TX_23_N, TX_1_N,  TX_11_N, TX_23_N
// port1_R1p  RX_1_P,  RX_11_P, RX_23_P, RX_1_P,  RX_11_P, RX_23_P, RX_1_P,  RX_11_P, RX_23_P
// port1_R1n  RX_1_N,  RX_11_N, RX_23_N, RX_1_N,  RX_11_N, RX_23_N, RX_1_N,  RX_11_N, RX_23_N
//
// port1_T2p  TX_2_P,  TX_12_P, TX_24_P, TX_2_P,  TX_12_P, TX_24_P, TX_2_P,  TX_12_P, TX_24_P
// port1_T2n  TX_2_N,  TX_12_N, TX_24_N, TX_2_N,  TX_12_N, TX_24_N, TX_2_N,  TX_12_N, TX_24_N
// port1_R2p  RX_2_P,  RX_12_P, RX_24_P, RX_2_P,  RX_12_P, RX_24_P, RX_2_P,  RX_12_P, RX_24_P
// port1_R2n  RX_2_N,  RX_12_N, RX_24_N, RX_2_N,  RX_12_N, RX_24_N, RX_2_N,  RX_12_N, RX_24_N
//
// port1_T3p  TX_3_P,  TX_14_P, TX_25_P, TX_3_P,  TX_14_P, TX_25_P, TX_3_P,  TX_14_P, TX_25_P
// port1_T3n  TX_3_N,  TX_14_N, TX_25_N, TX_3_N,  TX_14_N, TX_25_N, TX_3_N,  TX_14_N, TX_25_N
// port1_R3p  RX_3_P,  RX_14_P, RX_25_P, RX_3_P,  RX_14_P, RX_25_P, RX_3_P,  RX_14_P, RX_25_P
// port1_R3n  RX_3_N,  RX_14_N, RX_25_N, RX_3_N,  RX_14_N, RX_25_N, RX_3_N,  RX_14_N, RX_25_N
//
// port1_T4p  TX_6_P,  TX_15_P, TX_26_P, TX_6_P,  TX_15_P, TX_26_P, TX_6_P,  TX_15_P, TX_26_P
// port1_T4n  TX_6_N,  TX_15_N, TX_26_N, TX_6_N,  TX_15_N, TX_26_N, TX_6_N,  TX_15_N, TX_26_N
// port1_R4p  RX_6_P,  RX_15_P, RX_26_P, RX_6_P,  RX_15_P, RX_26_P, RX_6_P,  RX_15_P, RX_26_P
// port1_R4n  RX_6_N,  RX_15_N, RX_26_N, RX_6_N,  RX_15_N, RX_26_N, RX_6_N,  RX_15_N, RX_26_N
//
// port2_T1p  TX_7_P,  TX_17_P, TX_27_P, TX_7_P,  TX_17_P, TX_27_P, TX_7_P,  TX_17_P, TX_27_P
// port2_T1n  TX_7_N,  TX_17_N, TX_27_N, TX_7_N,  TX_17_N, TX_27_N, TX_7_N,  TX_17_N, TX_27_N
// port2_R1p  RX_7_P,  RX_17_P, RX_27_P, RX_7_P,  RX_17_P, RX_27_P, RX_7_P,  RX_17_P, RX_27_P
// port2_R1n  RX_7_N,  RX_17_N, RX_27_N, RX_7_N,  RX_17_N, RX_27_N, RX_7_N,  RX_17_N, RX_27_N
//
// port2_T2p  TX_8_P,  TX_18_P, TX_28_P, TX_8_P,  TX_18_P, TX_28_P, TX_8_P,  TX_18_P, TX_28_P
// port2_T2n  TX_8_N,  TX_18_N, TX_28_N, TX_8_N,  TX_18_N, TX_28_N, TX_8_N,  TX_18_N, TX_28_N
// port2_R2p  RX_8_P,  RX_18_P, RX_28_P, RX_8_P,  RX_18_P, RX_28_P, RX_8_P,  RX_18_P, RX_28_P
// port2_R2n  RX_8_N,  RX_18_N, RX_28_N, RX_8_N,  RX_18_N, RX_28_N, RX_8_N,  RX_18_N, RX_28_N
//
// port2_T3p  TX_9_P,  TX_20_P, TX_29_P, TX_9_P,  TX_20_P, TX_29_P, TX_9_P,  TX_20_P, TX_29_P
// port2_T3n  TX_9_N,  TX_20_N, TX_29_N, TX_9_N,  TX_20_N, TX_29_N, TX_9_N,  TX_20_N, TX_29_N
// port2_R3p  RX_9_P,  RX_20_P, RX_29_P, RX_9_P,  RX_20_P, RX_29_P, RX_9_P,  RX_20_P, RX_29_P
// port2_R3n  RX_9_N,  RX_20_N, RX_29_N, RX_9_N,  RX_20_N, RX_29_N, RX_9_N,  RX_20_N, RX_29_N
//
// port2_T4p  TX_10_P, TX_21_P, TX_31_P, TX_10_P, TX_21_P, TX_31_P, TX_10_P, TX_21_P, TX_31_P
// port2_T4n  TX_10_N, TX_21_N, TX_31_N, TX_10_N, TX_21_N, TX_31_N, TX_10_N, TX_21_N, TX_31_N
// port2_R4p  RX_10_P, RX_21_P, RX_31_P, RX_10_P, RX_21_P, RX_31_P, RX_10_P, RX_21_P, RX_31_P
// port2_R4n  RX_10_N, RX_21_N, RX_31_N, RX_10_N, RX_21_N, RX_31_N, RX_10_N, RX_21_N, RX_31_N

//
//   PinGroups         Pins
//   --------------------------------------------------------------------------------
//   pgAll             "port1_T1p+port1_T1n+port1_R1p+port1_R1n+port1_T2p+port1_T2n+port1_R2p+
//                      port1_R2n+port1_T3p+port1_T3n+port1_R3p+port1_R3n+port1_T4p+port1_T4n+
//                      port1_R4p+port1_R4n+port2_T1p+port2_T1n+port2_R1p+port2_R1n+port2_T2p+
//                      port2_T2n+port2_R2p+port2_R2n+port2_T3p+port2_T3n+port2_R3p+port2_R3n+
//                      port2_T4p+port2_T4n+port2_R4p+port2_R4n"
//   pgAllPos          "port1_T1p+port1_R1p+port1_T2p+port1_R2p+port1_T3p+port1_R3p+port1_T4p+
//                      port1_R4p+port2_T1p+port2_R1p+port2_T2p+port2_R2p+port2_T3p+port2_R3p+
//                      port2_T4p+port2_R4p"
//   pgAllNeg          "port1_T1n+port1_R1n+port1_T2n+port1_R2n+port1_T3n+port1_R3n+port1_T4n+
//                      port1_R4n+port2_T1n+port2_R1n+port2_T2n+port2_R2n+port2_T3n+port2_R3n+
//                      port2_T4n+port2_R4n"
//   pgOdd             "port1_T1p+port1_T1n+port1_R1p+port1_R1n"
//   pgEven            "port1_T2p+port1_T2n+port1_R2p+port1_R2n"
//   pgRange40mA       "port1_T1p+port1_T1n+port1_R1p+port1_R1n+port1_T2p+port1_T2n+port1_R2p+
//                      port1_R2n+port1_T3p+port1_T3n+port1_R3p+port1_R3n+port1_T4p+port1_T4n+
//                      port1_R4p+port1_R4n+port2_T1p+port2_T1n+port2_R1p+port2_R1n+port2_T2p+
//                      port2_T2n+port2_R2p+port2_R2n+port2_T3p+port2_T3n+port2_R3p+port2_R3n+
//                      port2_T4p+port2_T4n+port2_R4p+port2_R4n"
//   pgRange4mA        "port1_T1p+port1_T1n+port1_R1p+port1_R1n+port1_T2p+port1_T2n+port1_R2p+
//                      port1_R2n+port1_T3p+port1_T3n+port1_R3p+port1_R3n+port1_T4p+port1_T4n+
//                      port1_R4p+port1_R4n+port2_T1p+port2_T1n+port2_R1p+port2_R1n+port2_T2p+
//                      port2_T2n+port2_R2p+port2_R2n+port2_T3p+port2_T3n+port2_R3p+port2_R3n+
//                      port2_T4p+port2_T4n+port2_R4p+port2_R4n"
//   pgRange400uA      "port1_T1p+port1_T1n+port1_R1p+port1_R1n+port1_T2p+port1_T2n+port1_R2p+
//                      port1_R2n+port1_T3p+port1_T3n+port1_R3p+port1_R3n+port1_T4p+port1_T4n+
//                      port1_R4p+port1_R4n+port2_T1p+port2_T1n+port2_R1p+port2_R1n+port2_T2p+
//                      port2_T2n+port2_R2p+port2_R2n+port2_T3p+port2_T3n+port2_R3p+port2_R3n+
//                      port2_T4p+port2_T4n+port2_R4p+port2_R4n"
//   pgRange40uA       "port1_T1p+port1_T1n+port1_R1p+port1_R1n+port1_T2p+port1_T2n+port1_R2p+
//                      port1_R2n+port1_T3p+port1_T3n+port1_R3p+port1_R3n+port1_T4p+port1_T4n+
//                      port1_R4p+port1_R4n+port2_T1p+port2_T1n+port2_R1p+port2_R1n+port2_T2p+
//                      port2_T2n+port2_R2p+port2_R2n+port2_T3p+port2_T3n+port2_R3p+port2_R3n+
//                      port2_T4p+port2_T4n+port2_R4p+port2_R4n"
//   pgRange4uA        "port1_T1p+port1_T1n+port1_R1p+port1_R1n+port1_T2p+port1_T2n+port1_R2p+
//                      port1_R2n+port1_T3p+port1_T3n+port1_R3p+port1_R3n+port1_T4p+port1_T4n+
//                      port1_R4p+port1_R4n+port2_T1p+port2_T1n+port2_R1p+port2_R1n+port2_T2p+
//                      port2_T2n+port2_R2p+port2_R2n+port2_T3p+port2_T3n+port2_R3p+port2_R3n+
//                      port2_T4p+port2_T4n+port2_R4p+port2_R4n"
//   pgRange40mAPos    "port1_T1p+port1_R1p+port1_T2p+port1_R2p+port1_T3p+port1_R3p+port1_T4p+
//                      port1_R4p+port2_T1p+port2_R1p+port2_T2p+port2_R2p+port2_T3p+port2_R3p+
//                      port2_T4p+port2_R4p"
//   pgRange40mANeg    "port1_T1n+port1_R1n+port1_T2n+port1_R2n+port1_T3n+port1_R3n+port1_T4n+
//                      port1_R4n+port2_T1n+port2_R1n+port2_T2n+port2_R2n+port2_T3n+port2_R3n+
//                      port2_T4n+port2_R4n"
//   pgRange4mAPos     "port1_T1p+port1_R1p+port1_T2p+port1_R2p+port1_T3p+port1_R3p+port1_T4p+
//                      port1_R4p+port2_T1p+port2_R1p+port2_T2p+port2_R2p+port2_T3p+port2_R3p+
//                      port2_T4p+port2_R4p"
//   pgRange4mANeg     "port1_T1n+port1_R1n+port1_T2n+port1_R2n+port1_T3n+port1_R3n+port1_T4n+
//                      port1_R4n+port2_T1n+port2_R1n+port2_T2n+port2_R2n+port2_T3n+port2_R3n+
//                      port2_T4n+port2_R4n"
//   pgRange400uAPos   "port1_T1p+port1_R1p+port1_T2p+port1_R2p+port1_T3p+port1_R3p+port1_T4p+
//                      port1_R4p+port2_T1p+port2_R1p+port2_T2p+port2_R2p+port2_T3p+port2_R3p+
//                      port2_T4p+port2_R4p"
//   pgRange400uANeg   "port1_T1n+port1_R1n+port1_T2n+port1_R2n+port1_T3n+port1_R3n+port1_T4n+
//                      port1_R4n+port2_T1n+port2_R1n+port2_T2n+port2_R2n+port2_T3n+port2_R3n+
//                      port2_T4n+port2_R4n"
//   pgRange40uAPos    "port1_T1p+port1_R1p+port1_T2p+port1_R2p+port1_T3p+port1_R3p+port1_T4p+
//                      port1_R4p+port2_T1p+port2_R1p+port2_T2p+port2_R2p+port2_T3p+port2_R3p+
//                      port2_T4p+port2_R4p"
//   pgRange40uANeg    "port1_T1n+port1_R1n+port1_T2n+port1_R2n+port1_T3n+port1_R3n+port1_T4n+
//                      port1_R4n+port2_T1n+port2_R1n+port2_T2n+port2_R2n+port2_T3n+port2_R3n+
//                      port2_T4n+port2_R4n"
//   pgRange4uAPos     "port1_T1p+port1_R1p+port1_T2p+port1_R2p+port1_T3p+port1_R3p+port1_T4p+
//                      port1_R4p+port2_T1p+port2_R1p+port2_T2p+port2_R2p+port2_T3p+port2_R3p+p
//                      ort2_T4p+port2_R4p"
//   pgRange4uANeg     "port1_T1n+port1_R1n+port1_T2n+port1_R2n+port1_T3n+port1_R3n+port1_T4n+
//                      port1_R4n+port2_T1n+port2_R1n+port2_T2n+port2_R2n+port2_T3n+port2_R3n+
//                      port2_T4n+port2_R4n"
// 
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>
#include <dev/UTLDigitalSupport.h>
#include "include/dev/UTLDelayManager.h"

// Legacy Diamond includes
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class

#include <EVO_SyncReference.hxx>
#include <unit_test/LtxUtso.h>

#include "../hsi2x_ppmu.h"

#define ENABLE_NegativeTests                    1
#define ENABLE_Connect                          1
#define ENABLE_Force                            1 
#define ENABLE_ForceNearZeroAmp                 1
#define ENABLE_VMTest                           1
#define ENABLE_IFRangeIMRangeIClampDependency   1
#define ENABLE_CurrentClamps                    1
#define ENABLE_VoltageClamps                    1
#define ENABLE_VFVMTest                         1
#define ENABLE_IFVMTest                         1
#define ENABLE_VFIMTest                         1
#define ENABLE_IFIMTest                         1
#define ENABLE_Miscellaneous                    1
#define ENABLE_MSITE_FIMV                       1
#define ENABLE_MSITE_FVMI                       1
#define ENABLE_VFVMDCTest                       1

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

  double const hwReadPct(0.15);

  // setenv DEBUG_BITS <dec>
  typedef enum {
    DBG_VM        = 0x0001, // dec = 1
    DBG_ICLAMP    = 0x0002, // dec = 2
    DBG_VCLAMP    = 0x0004, // dec = 4
    DBG_VFVM      = 0x0008, // dec = 8
    DBG_IFVM      = 0x0010, // dec = 16
    DBG_VFIM      = 0x0020, // dec = 32
    DBG_IFIM      = 0x0040, // dec = 64
    DBG_DC        = 0x0080, // dec = 128
    DBG_IFR_IMR_IC= 0x0100, // dec = 256
    DBG_MSITE_FIMV= 0x0200, // dec = 512
    DBG_MSITE_FVMI= 0x0400, // dec = 1024
    DBG_ALL       = DBG_VM     | // dec = 2047
                    DBG_ICLAMP |
                    DBG_VCLAMP |
                    DBG_VFVM   |
                    DBG_IFVM   |
                    DBG_VFIM   |
                    DBG_IFIM   |
                    DBG_DC     |
                    DBG_IFR_IMR_IC |
                    DBG_MSITE_FIMV |
                    DBG_MSITE_FVMI
  } DBG_FIELDS;

  int getDebugBits() {
    static char * debugStr(::getenv("DEBUG_BITS"));
    static int debug(debugStr == NULL ? 0 : atoi(debugStr));
    return debug;
  }

  bool isSkipNegTest() {
    static bool skipNegTest = !!::getenv("SKIP_NEGATIVE_TEST");
    return skipNegTest;
  }

  void Breakpoint (const char* BPName)
  {
    if (RunTime.BreakpointActive(BPName)) 
    {
      StringS UserStr = "At Breakpoint: ";
      UserStr += BPName;
      RunTime.Breakpoint(BPName, UserStr);
    }
  }

  const int SOURCE_SIZE(2);
  const int RANGE_SIZE(5);

  const double percent(0.15); // 15% of expected value

  bool dbgPrintResults(
    PinML const & pins,
    FloatM1D const & results,
    UTL::VI_MEASURE_TYPE measType,
    FloatM1D expects,
    FloatM1D resolutions,
    int dbgBits)
  {
    bool anyFail(false);
    if (getDebugBits() & dbgBits) {
      std::string const unitStr(measType == VI_MEASURE_V ? " V" : " A");
      utl_IPinML ipins = UTL_GetInternalPinML(pins);
      utl_IPinMLIter pinItr;
      utl_IRFloatM1DIter resultItr(results, pinItr);
      utl_IRFloatM1DIter expectItr(expects, pinItr);
      utl_IRFloatM1DIter resoluItr(resolutions, pinItr);
      for (pinItr = ipins.Begin(); !pinItr.End(); pinItr++) {
        double const meas(*resultItr);
        double const expect(*expectItr);
        double const res(*resoluItr);
        double const loLimit(expect - res);
        double const hiLimit(expect + res);
        bool const failStatus(meas > hiLimit || meas < loLimit);
        if (failStatus)
          anyFail = true;
        std::string const statusStr(failStatus ? " Fail" : " Pass");
        int const inst((*pinItr).GetInstance());
        std::cout << "inst=" << inst
          << " pin=" << (*pinItr).GetResourceName()
          << " site=" << (*pinItr).GetSite()
          << " expect=" << expect
          << " reso=" << res
          << " loLimit=" << loLimit
          << " meas=" << (*resultItr)
          << " hiLimit=" << hiLimit
          << unitStr 
          << statusStr
          << std::endl;
        if (failStatus)
          Breakpoint("FailMeasure");
      }
    }
    return anyFail;
  }
}

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-test
TEST(Defaults)
{
  // run on simulator only
  if (!isSim())
    return;

  // test using pinlist
  PinML pins("pgAll");
  CHECK(pins.Valid());

  // loop twice: first loop for POST_LOAD and second loop for PROGRAM_START
  for (int cnt = 0; cnt < 3; ++cnt) {
    // Config
    CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
    CHECK_CLOSE(MAX_CURRENT, VI.GetConfigI(pins), 1e-10);
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

    // Connect
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
    CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));

    // Clamp/Force
    CHECK_CLOSE(DEFAULT_ICLAMP, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-DEFAULT_ICLAMP, VI.GetClampImin(pins), 1e-10);
    CHECK_EQUAL(DEFAULT_MAX_VCLAMP, VI.GetClampVmax(pins));
    CHECK_EQUAL(DEFAULT_MIN_VCLAMP, VI.GetClampVmin(pins));
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(DEFAULT_VOLTAGE, VI.GetForceV(pins));
    CHECK_EQUAL(DEFAULT_CURRENT, VI.GetForceI(pins));
    CHECK_EQUAL(DEFAULT_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(pins), 1e-10);

    // Measure
    CHECK_CLOSE(DEFAULT_INVALID_MEASURE_VALUE, VI.GetInvalidMeasureValue(pins), 1e-10);
    CHECK_EQUAL(DEFAULT_VMEAS_RANGE, VI.GetMeasureVRange(pins));
    CHECK_CLOSE(DEFAULT_IRANGE, VI.GetMeasureIRange(pins), 1e-10);
    CHECK_EQUAL(MIN_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
    CHECK_CLOSE(MEASURE_DELAY, VI.GetMeasureDelay(pins), 1e-10);
    CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
    CHECK_EQUAL(DEFAULT_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins));
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));

    // Misc
    CHECK_EQUAL(DEFAULT_TIMEOUT, VI.GetTimeout());
    CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));
    CHECK_EQUAL(DEFAULT_DUTY_CYCLE_CREDIT, VI.ReadDutyCycleCredit(pins));
    CHECK_EQUAL(MAX_VOLTAGE, VI.GetRailVmax(pins));
    CHECK_EQUAL(MIN_VOLTAGE, VI.GetRailVmin(pins));
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));

    // test again after sot
    if (cnt == 0) {
      dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
      dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
      dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START); 
    } else {
      dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
    }
  }
}

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
  // run on simulator only
  if (!isSim())
    return;

  PinML pins("pgAll");

  // Config

  VI.SetConfig(pins, 0.0, 0.0);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(MAX_CURRENT, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  VI.SetConfig(pins, 3.0, 0.01, VI_CONFIG_PULSED);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(MAX_IRANGE, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  VI.SetConfigIndependent(pins);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(MAX_IRANGE, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

  // Connect

  // not support a remote connection; the connection made is the same as
  // VI_MODE_LOCAL
  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  VI.ConnectDZ(pins, VI_MODE_REMOTE); 
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
  VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
  CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
  VI.Gate(pins, VI_GATE_ON);
  CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));

  // Force/Clamps - none

  // Measure

  VI.SetSamplesAverageCount(pins, 10);
  CHECK_EQUAL(DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT, VI.GetSamplesAverageCount(pins));
  VI.SetMeasureDelay(pins, 1.0);
  CHECK_CLOSE(MEASURE_DELAY, VI.GetMeasureDelay(pins), 1e-10);

  VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 1.0);
  CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
  CHECK_EQUAL(DEFAULT_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins));

  VI.ClearMeasurements(pins);

  // Ripple - none

  // Waveform - none

  // Compensation

  VI.SetDefaultBandwidth(pins);

  // Miscellaneous

  VI.SetRailsV(pins, 1.0, -1.0);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetRailVmax(pins));
  CHECK_EQUAL(MIN_VOLTAGE, VI.GetRailVmin(pins));
  VI.SetRailsV(pins, 1.0, -1.0, VI_RAILS_POSITIVE);
  VI.SetRailsV(pins, 1.0, -1.0, VI_RAILS_NEGATIVE);
  VI.SetRailsV(pins, 1.0, -1.0, VI_RAILS_BALANCED);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetRailVmax(pins));
  CHECK_EQUAL(MIN_VOLTAGE, VI.GetRailVmin(pins));
  VI.SetAccuracy(pins, VI_ACCURACY_LOW);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
  CHECK_EQUAL(false, VI.WaitForCharge(pins));
  CHECK_EQUAL(1, VI.ReadDutyCycleCredit(pins));
  VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
}


// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
TEST(Constraints)
{
  // run on simulator only
  if (!isSim())
    return;

  // test using pinlist
  PinML pins("pgAll");

  FloatS1D fmin, fmax;
  UnsignedS1D umin, umax;

  // Config/Connect

  VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, fmax, fmin);
  CHECK_EQUAL(MAX_VOLTAGE, fmax);
  CHECK_EQUAL(MIN_VOLTAGE, fmin);

  VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, fmax, fmin);
  CHECK_EQUAL(MAX_IRANGE, fmax);
  CHECK_EQUAL(MIN_IRANGE, fmin);

  // Clamp/Force

  VI.GetConstraints(pins, VI_CONSTR_VFORCE, fmax, fmin);
  CHECK_EQUAL(MAX_VCLAMP/*MAX_VFORCE_RANGE*/, fmax);
  CHECK_EQUAL(MIN_VCLAMP/*MIN_VFORCE_RANGE*/, fmin);

  VI.GetConstraints(pins, VI_CONSTR_IFORCE, fmax, fmin);
  CHECK_EQUAL(MAX_IRANGE, fmax);
  CHECK_EQUAL(MIN_IRANGE, fmin);

  VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
  CHECK_EQUAL(MAX_ICLAMP, fmax);
  CHECK_EQUAL(DEFAULT_CURRENT, fmin);

  VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
  CHECK_EQUAL(-DEFAULT_CURRENT, fmax);
  CHECK_EQUAL(MIN_ICLAMP, fmin);

  VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, fmax, fmin);
  CHECK_EQUAL(MAX_VCLAMP, fmax);
  CHECK_EQUAL(0.0, fmin);

  VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
  CHECK_EQUAL(0.0, fmax);
  CHECK_EQUAL(MIN_VCLAMP, fmin);

  // Measure

  VI.GetConstraints(pins, VI_CONSTR_VMEASURE, fmax, fmin);
  CHECK_EQUAL(MAX_VMEAS_RANGE, fmax);
  CHECK_EQUAL(MIN_VMEAS_RANGE, fmin);

  VI.GetConstraints(pins, VI_CONSTR_IMEASURE, fmax, fmin);
  CHECK_EQUAL(MAX_IRANGE, fmax);
  CHECK_EQUAL(MIN_IRANGE, fmin);

  VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, umax, umin);
  CHECK_EQUAL(MAX_MEASURE_SAMPLES, umax);
  CHECK_EQUAL(MIN_MEASURE_SAMPLES, umin);

  VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
  CHECK_EQUAL(MEASURE_DELAY, fmax);
  CHECK_EQUAL(MEASURE_DELAY, fmin);

  // Ripple - none
  // Waveform - none
  // Compensation - none
  // Miscellaneous - none
}

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate viTHSI2xPpmuEUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   viHSI2xPpmuEUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
#if ENABLE_NegativeTests
TEST(NegativeTests)
{
  // run on simulator only
  if (!isSim())
    return;

  if (isSkipNegTest())
    return;

  PinML pins("pgAll");
  PinML oddPins("pgOdd");
  PinML evenPins("pgEven");
  PinM  pin("port1_T1p");

  // Config - none

  // Connect

  enum { VIConnectHsModeSize = 2, VIConnectMsModeSize = 3, VIGateModeSize = 3, VITriggerTypeSize = 3, VIGuardModeSize = 2};
  VI_CONNECT_MODE hsModes[VIConnectHsModeSize] = { VI_MODE_REMOTE_HIZ, VI_MODE_THROUGH };
  for (int hdx = 0; hdx < VIConnectHsModeSize; ++hdx)
    VI.Connect(pins, VI_TO_DUT, hsModes[hdx]);
  VI.Connect(pins, VI_LOOPBACK, VI_MODE_LOCAL);

  VI.ConnectMS(pins);
  VI.DisconnectMS(pins);
  ConnectStateM1D csv = VI.GetMSState(pins);
  CHECK(csv == (int)UTL_VOID_VALUE);

  VI_CONNECT_MS_MODE msModes[VIConnectMsModeSize] = { VI_CONNECT_MS_LS, VI_CONNECT_MS_HS, VI_CONNECT_MS_BOTH };
  for (int mdx = 0; mdx < VIConnectMsModeSize; ++mdx) {
    VI.ConnectMS(pins, msModes[mdx]);
    VIConnectMSModeM1D cmsv = VI.GetConnectMSMode(pins);
    CHECK(cmsv == (int)UTL_VOID_VALUE);
  }

  VI.Gate(pins, VI_GATE_OFF_HIZ);
  
  VI_GATE_MODE gateModes[VIGateModeSize] = {VI_GATE_NO_AUTO_OFF, VI_GATE_AUTO_OFF, VI_GATE_TRIGGERED};
  for (int gdx = 0; gdx < VIGateModeSize; ++gdx)
    VI.SetGateMode(pins, gateModes[gdx]);
  VIGateModeM1D gmv = VI.GetGateMode(pins);
  CHECK(gmv == (int)UTL_VOID_VALUE);
  VI.SetGateTime(pins, 1.0);
  FloatM1D fv = VI.GetGateTime(pins);
  CHECK(fv == UTL_VOID_VALUE);

  VI_GUARD_MODE guardModes[VIGuardModeSize] = {VI_GUARD_FLOATING, VI_GUARD_GROUNDED};
  for (int gdx = 0; gdx < VIGuardModeSize; ++gdx)
    VI.SetGuardDisconnectMode(pins, guardModes[gdx]);

#if 0
  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "Sync1");
  VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
  csv = VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START);
  CHECK(csv == (int)UTL_VOID_VALUE);
  StringS1D sv = VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START);
  CHECK(sv == "");
  VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "Sync1");
  VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_STEP);
  csv = VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP);
  CHECK(csv == (int)UTL_VOID_VALUE);
  sv = VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP);
  CHECK(sv == "");

  VI_TRIGGER_TYPE trigTypes[VITriggerTypeSize] = {VI_TRIGGER_START, VI_TRIGGER_STEP, VI_TRIGGER_GATE};
  for (int tdx = 0; tdx < VITriggerTypeSize; ++tdx) {
    VI.ConnectSourceTrigger(pins, trigTypes[tdx], "Sync1");
    csv = VI.GetSourceTriggerConnectState(pins, trigTypes[tdx]);
    CHECK(csv == (int)UTL_VOID_VALUE);
    sv = VI.GetSourceTriggerSyncRef(pins, trigTypes[tdx]);
    CHECK(sv == "");
    VI.DisconnectSourceTrigger(pins, trigTypes[tdx]);
  }

  DIGITAL.DisconnectSyncRef("Sync1");
#endif

  // Clamp/Force

  VI.ForceV(pins, 4.0);
  VI.ForceV(pins, 2.0, -0.9); // must comply with force <= range, imitate user constraints test
  {
    FloatM1D value(pins.GetNumPins(), 1.0);
    value[SITE_1][1] = 2.0;
    VI.ForceV(pins, value, FloatM1D(pins.GetNumPins(), 1.9)); // must comply with force <= range, imitate user constraints test
    CHECK_EQUAL(0.0, VI.GetForceV(pins));
  }
  VI.ForceV(pins, 2.0, 4.5);
  VI.ForceV(pins, 2.0, 3.6);
  VI.ForceV(pins, 4.5, 3.0);
  VI.ForceV(pins, -4.5, 3.0);

  VI.ForceI(pins, 45e-3);
  VI.ForceI(pins, 2e-3, 45e-3);
  VI.ForceI(pins, 5e-3, 4e-3);
  VI.ForceI(pins, -6e-3, 4e-3);

  VI.ForceI(pins, 25.001e-3);
  VI.ForceI(pins, 24.9987e-3, 25.001e-3);

  VI.Force(pins, VI_FORCE_I, IMIN_25mA, 25e-3, -1.5);
  VI.Force(pins, VI_FORCE_I, IMIN_25mA, 25e-3, -2.0, 0.3);
  VI.Force(pins, VI_FORCE_I, IMIN_25mA, 25e-3, 3.90, -1.0);
  VI.Force(pins, VI_FORCE_I, -IMIN_25mA, 25e-3, 1.6, -1.6);
  VI.Force(pins, VI_FORCE_I, IMIN_25mA, 25e-3, 3.0, 2.01);
  VI.Force(pins, VI_FORCE_I, IMIN_25mA, 25e-3, -0.5, -0.2);
  VI.Force(pins, VI_FORCE_I, IMIN_25mA, 45e-3, 3.0, 3.0);
  VI.Force(pins, VI_FORCE_I, 45e-3, 25e-3, 3.0, 3.0);
  VI.Force(pins, VI_FORCE_I, 4.5e-3, 4e-3, 3.0, 3.0);
  VI.Force(pins, VI_FORCE_I, IMIN_25mA, 25e-3, -0.7, UTL_VOID);
  VI.Force(pins, VI_FORCE_I, IMIN_25mA, 25e-3, UTL_VOID, 0.8);

  VI.Force(pins, VI_FORCE_V, 0.0, 4.75,22e-3, -22e-3);
  VI.Force(pins, VI_FORCE_V, 4.7, 3.5, 22e-3, -22e-3);
  VI.Force(pins, VI_FORCE_V, 2.0, 2.5, 34e-3, -34e-3);
  VI.Force(pins, VI_FORCE_V, 1.0, 3.5, 31.91e-3, -31.9e-3);
  VI.Force(pins, VI_FORCE_V, 3.0, 3.2, 31.9e-3, -31.91e-3);

  VI.SetClampsV(pins, -3.3, 1.0);
  VI.SetClampsV(pins, 3.80, -1.0);
  VI.SetClampsV(pins, 3.55, -1.6);
  VI.SetClampsV(pins, 3.0, 2.0);
  VI.SetClampsV(pins, -0.5, -0.2);
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID;
  FloatM1D vClampMaxM1D(pins.GetNumPins());
  vClampMaxM1D = -3.1;
  FloatM1D vClampMinM1D(pins.GetNumPins());
  vClampMinM1D = 1.1;
  VI.SetClampsV(pins, vClampMaxM1D, utlVoidM1D);
  VI.SetClampsV(pins, utlVoidM1D, vClampMinM1D);

  VI.SetClampsI(pins, 35e-3, -35e-3);
  VI.SetClampsI(pins, 40.81e-3, -40.8e-3);
  VI.SetClampsI(pins, 40.8e-3, -40.81e-3);

  FloatM1D vforceM1D(pins.GetNumPins());
  FloatM1D iforceM1D(pins.GetNumPins());
  FloatM1D vrangeM1D(pins.GetNumPins());
  FloatM1D irangeM1D(pins.GetNumPins());
  FloatM1D vclampM1D(pins.GetNumPins());
  FloatM1D iclampM1D(pins.GetNumPins());
  vforceM1D[SITE_1] = 1.5;
  vforceM1D[SITE_2] = 4.5;
  vforceM1D[SITE_3] = 1.5;
  vforceM1D[SITE_4] = 4.5;
  vforceM1D[SITE_5] = 1.5;
  vforceM1D[SITE_6] = 4.5;
  vforceM1D[SITE_7] = 1.5;
  vforceM1D[SITE_8] = 4.5;
  vforceM1D[SITE_9] = 1.5;
  VI.ForceV(pins, vforceM1D);

  vforceM1D[SITE_1] = 2.0;
  vforceM1D[SITE_2] = 2.5;
  vforceM1D[SITE_3] = 2.0;
  vforceM1D[SITE_4] = 2.5;
  vforceM1D[SITE_5] = 2.0;
  vforceM1D[SITE_6] = 2.5;
  vforceM1D[SITE_7] = 2.0;
  vforceM1D[SITE_8] = 2.5;
  vforceM1D[SITE_9] = 2.0;

  vrangeM1D[SITE_1] = 3.0;
  vrangeM1D[SITE_2] = 4.7;
  vrangeM1D[SITE_3] = 3.0;
  vrangeM1D[SITE_4] = 4.7;
  vrangeM1D[SITE_5] = 3.0;
  vrangeM1D[SITE_6] = 4.7;
  vrangeM1D[SITE_7] = 3.0;
  vrangeM1D[SITE_8] = 4.7;
  vrangeM1D[SITE_9] = 3.0;
  VI.ForceV(pins, vforceM1D, vrangeM1D);

  vforceM1D[SITE_1] = 1.0;
  vforceM1D[SITE_2] = 1.5;
  vforceM1D[SITE_3] = 1.0;
  vforceM1D[SITE_4] = 1.5;
  vforceM1D[SITE_5] = 1.0;
  vforceM1D[SITE_6] = 1.5;
  vforceM1D[SITE_7] = 1.0;
  vforceM1D[SITE_8] = 1.5;
  vforceM1D[SITE_9] = 1.0;

  vrangeM1D[SITE_1] = 2.0;
  vrangeM1D[SITE_2] = 3.75;
  vrangeM1D[SITE_3] = 2.0;
  vrangeM1D[SITE_4] = 3.75;
  vrangeM1D[SITE_5] = 2.0;
  vrangeM1D[SITE_6] = 3.75;
  vrangeM1D[SITE_7] = 2.0;
  vrangeM1D[SITE_8] = 3.75;
  vrangeM1D[SITE_9] = 2.0;

  iclampM1D[SITE_1] = 45e-3;
  iclampM1D[SITE_2] = 41e-3;
  iclampM1D[SITE_3] = 45e-3;
  iclampM1D[SITE_4] = 41e-3;
  iclampM1D[SITE_5] = 45e-3;
  iclampM1D[SITE_6] = 41e-3;
  iclampM1D[SITE_7] = 45e-3;
  iclampM1D[SITE_8] = 41e-3;
  iclampM1D[SITE_9] = 45e-3;

  VI.Force(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D);

  iforceM1D[SITE_1] = 25e-3;
  iforceM1D[SITE_2] = 50e-3;
  iforceM1D[SITE_3] = 25e-3;
  iforceM1D[SITE_4] = 50e-3;
  iforceM1D[SITE_5] = 25e-3;
  iforceM1D[SITE_6] = 50e-3;
  iforceM1D[SITE_7] = 25e-3;
  iforceM1D[SITE_8] = 50e-3;
  iforceM1D[SITE_9] = 25e-3;
  VI.ForceI(pins, iforceM1D);

  iforceM1D[SITE_1] = 25e-3;
  iforceM1D[SITE_2] = 18e-3;
  iforceM1D[SITE_3] = 25e-3;
  iforceM1D[SITE_4] = 18e-3;
  iforceM1D[SITE_5] = 25e-3;
  iforceM1D[SITE_6] = 18e-3;
  iforceM1D[SITE_7] = 25e-3;
  iforceM1D[SITE_8] = 18e-3;
  iforceM1D[SITE_9] = 25e-3;

  irangeM1D[SITE_1] = 45e-3;
  irangeM1D[SITE_2] = 25e-3;
  irangeM1D[SITE_3] = 45e-3;
  irangeM1D[SITE_4] = 25e-3;
  irangeM1D[SITE_5] = 45e-3;
  irangeM1D[SITE_6] = 25e-3;
  irangeM1D[SITE_7] = 45e-3;
  irangeM1D[SITE_8] = 25e-3;
  irangeM1D[SITE_9] = 45e-3;
  VI.ForceI(pins, iforceM1D, irangeM1D);

  iforceM1D[SITE_1] = 25e-3;
  iforceM1D[SITE_2] = 18e-3;
  iforceM1D[SITE_3] = 25e-3;
  iforceM1D[SITE_4] = 18e-3;
  iforceM1D[SITE_5] = 25e-3;
  iforceM1D[SITE_6] = 18e-3;
  iforceM1D[SITE_7] = 25e-3;
  iforceM1D[SITE_8] = 18e-3;
  iforceM1D[SITE_9] = 25e-3;

  irangeM1D[SITE_1] = 25e-3;
  irangeM1D[SITE_2] = 25e-3;
  irangeM1D[SITE_3] = 25e-3;
  irangeM1D[SITE_4] = 25e-3;
  irangeM1D[SITE_5] = 25e-3;
  irangeM1D[SITE_6] = 25e-3;
  irangeM1D[SITE_7] = 25e-3;
  irangeM1D[SITE_8] = 25e-3;
  irangeM1D[SITE_9] = 25e-3;

  vclampM1D[SITE_1] = 3.9;
  vclampM1D[SITE_2] = -1.8;
  vclampM1D[SITE_3] = 3.9;
  vclampM1D[SITE_4] = -1.8;
  vclampM1D[SITE_5] = 3.9;
  vclampM1D[SITE_6] = -1.8;
  vclampM1D[SITE_7] = 3.9;
  vclampM1D[SITE_8] = -1.8;
  vclampM1D[SITE_9] = 3.9;
  VI.Force(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampM1D);

  VI.Connect(pins, VI_TO_DUT, VI_MODE_VM); 
  VI.ForceV(pins, 2.0);
  VI.ForceI(pins, 3e-3);
  VI.Disconnect(pins);

  // Measure

  FloatM1D vdiffM1D;
  VI.MeasureVdiffAverage(oddPins, evenPins, vdiffM1D, utlVoidM1D);
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID;
  FloatM2D vsampleM2D;
  VI.MeasureVSamples(pins, vsampleM2D, utlVoidM2D);
  FloatM2D vdiffM2D;
  VI.MeasureVdiffSamples(oddPins, evenPins, vdiffM2D, utlVoidM2D);
  FloatM2D isampleM2D;
  VI.MeasureISamples(pins, isampleM2D, utlVoidM2D);
  FloatM2D sampleM2D;
  VI.MeasureISamples(pins, sampleM2D, utlVoidM2D);
  enum { VIMeasTypeSize = 8 };
  VI_MEASURE_TYPE measTypes[VIMeasTypeSize] = {
    VI_MEASURE_RAIL_MAX,
    VI_MEASURE_RAIL_MIN,
    VI_MEASURE_MS_HS,
    VI_MEASURE_MS_LS,
    VI_MEASURE_MS_DIFF,
    VI_MEASURE_V_I,
    VI_MEASURE_GROUND,
    VI_MEASURE_THEVENIN};
  for (int mdx = 0; mdx < VIMeasTypeSize; ++mdx)
    VI.StartMeasure(pins, measTypes[mdx], VI_MEASURE_AVERAGE, 3.0, 1, 1.0);
  VI.StartMeasureDiff(oddPins, evenPins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
  VI.StartMeasureDiff(oddPins, evenPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.0, 4, 1.0);
  VI.GetMeasureRefPins();
  VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 3.0, 4, 1.0);
  VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 45e-3, 4, 1.0);
  VI.SetMeasureSamples(pins, MAX_MEASURE_SAMPLES + 1); 
  VI.SetMeasureIRange(pins, 24.988e-3); 

  // Ripple

  VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT, VI_RIPPLE_NONINVERTED);
  VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED);
  VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT_DIFF, VI_RIPPLE_INVERTED);
  VI.ConnectRipple(pins, VI_RIPPLE_TO_ABUS, VI_RIPPLE_INVERTED);
  VI.ConnectRipple(pins, VI_RIPPLE_TO_ABUS_DIFF, VI_RIPPLE_INVERTED);
  VI.ConnectRipple(pins, VI_RIPPLE_SOURCE, VI_RIPPLE_INVERTED);
  VI.DisconnectRipple(pins);
  VIRippleConnectPathM1D rcpv = VI.GetRippleConnectPath(pins);
  CHECK(rcpv == (int)UTL_VOID_VALUE);
  VIRippleModeM1D rmv = VI.GetRippleMode(pins);
  CHECK(rmv == (int)UTL_VOID_VALUE);
  VI.SetRippleGain(pins, 1.0);
  fv = VI.GetRippleGain(pins);
  CHECK(fv == UTL_VOID_VALUE);

  // Waveform

  VI.DefineWaveform("ArbitraryWaveform", pins);
  VI.DefineWaveform("ArbitraryWaveform", pins, VI_FORCE_V);
  CHECK_EQUAL(VI_WAVEFORM_ARBITRARY, VI.GetWaveformType("ArbitraryWaveform"));

  VI.DefineSineWaveform("SineWaveform", pins, 1.3 V, 1.4 V, 1 kHz, 0.15, 16);
  VI.DefineSineWaveform("SineWaveform", pins, 1.3 V, 1.4 V, 1 kHz, 0.15, 16, VI_FORCE_V);
  CHECK_EQUAL(VI_WAVEFORM_SINE, VI.GetWaveformType("SineWaveform"));
  CHECK_EQUAL(1.3, VI.GetSineWaveformAmplitude("SineWaveform"));
  CHECK_EQUAL(1.4, VI.GetSineWaveformOffset("SineWaveform"));
  CHECK_EQUAL(0.15, VI.GetSineWaveformPhase("SineWaveform"));
  CHECK_EQUAL(1 kHz, VI.GetSineWaveformFrequency("SineWaveform"));
  VI.LoadWaveform("SineWaveform");
  VI.SelectWaveform("SineWaveform", pins);
  VI.PrepareWaveform();
  VI.StartWaveform(pins);
  VI.StopWaveform(pins);
  VI.DeleteWaveform("SineWaveform");

  VI.DefineRampWaveform("RampWaveform", pins, 0 V, 3.4 V, 16);
  VI.DefineRampWaveform("RampWaveform", pins, 0 V, 3.4 V, 16, VI_FORCE_V);
  CHECK_EQUAL(VI_WAVEFORM_RAMP, VI.GetWaveformType("RampWaveform"));
  CHECK_EQUAL(0, VI.GetRampWaveformStartLevel("RampWaveform"));
  CHECK_EQUAL(3.4, VI.GetRampWaveformStopLevel("RampWaveform"));
  VI.LoadWaveform("RampWaveform");
  VI.SelectWaveform("RampWaveform", pins);
  VI.PrepareWaveform();
  VI.StartWaveform(pins);
  VI.StopWaveform(pins);

  VI.DefineTriangleWaveform("TriangleWaveform", pins, 0.2 V, 2.7 V, 16);
  VI.DefineTriangleWaveform("TriangleWaveform", pins, 0.2 V, 2.7 V, 16, VI_FORCE_V);
  CHECK_EQUAL(VI_WAVEFORM_TRIANGLE, VI.GetWaveformType("TriangleWaveform"));
  CHECK_EQUAL(0.2, VI.GetTriangleWaveformStartLevel("TriangleWaveform"));	
  CHECK_EQUAL(2.7, VI.GetTriangleWaveformPeakLevel("TriangleWaveform"));	
  CHECK_EQUAL(VI_FORCE_V, VI.GetWaveformForceType("TriangleWaveform"));
  CHECK_EQUAL(16, VI.GetWaveformSamples("TriangleWaveform"));	
  VI.SetWaveformSampleRate("TriangleWaveform", 1000);
  VI.GetWaveformSampleRate("TriangleWaveform", pins);
  VI.SetWaveformRange("TriangleWaveform", 3.0);
  VI.GetWaveformRange ("TriangleWaveform", pins);	
  VI.SetWaveformLoopCount("TriangleWaveform", 1);
  CHECK_EQUAL(1, VI.GetWaveformLoopCount("TriangleWaveform"));
  VI.LoadWaveform("TriangleWaveform");
  VI.SelectWaveform("TriangleWaveform", pins);
  VI.PrepareWaveform();
  VI.StartWaveform(pins);
  VI.StopWaveform(pins);
  VI.GetWaveformNames(pin);
  VI.DeleteAllWaveforms();

  // Compensation

  VI.SetBandwidthV(pins, VI_COMP_MIN_RISE_TIME, 1.0e-6);
  VICompensationTypeM1D ctv = VI.GetCompensationVType(pins);
  CHECK(ctv == (int)UTL_VOID_VALUE);
  fv = VI.GetCompensationVCload(pins);
  CHECK(fv == UTL_VOID_VALUE);
  VI.SetBandwidth(pins, 1.0);
  VI.SetAmmeterCompensation(pins, true);
  VI.SetBandwidthFactors(pins, 1.0, 1.0, 1.0);
  fv = VI.GetBandwidth(pins);
  CHECK(fv == UTL_VOID_VALUE);
  BoolM1D bv = VI.GetAmmeterCompensationState(pins);
  CHECK(bv == (int)UTL_VOID_VALUE);
  VI.SetBandwidthV(pins, VI_COMP_MIN_RISE_TIME, 1.0e-9);
  VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, 1.0e-9);
  VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, 1.0e-9);
  int numPins(pins.GetNumPins());
  FloatM1D time1(numPins);
  FloatM1D time2(numPins);
  FloatM1D gain(numPins);
  VI.GetBandwidthFactors(pins, time1, time2, gain);
  CHECK(time1 == UTL_VOID_VALUE);
  CHECK(time2 == UTL_VOID_VALUE);
  CHECK(gain == UTL_VOID_VALUE);

  // Miscellaneous

  VI.SetAccuracy(pins, VI_ACCURACY_LOW);
  VI.EnableAutomaticRails(pins);
  VI.SetSource(pins, VI_SOURCE_VIS);
  VISourceM1D srcv = VI.GetSource(pins);
  CHECK(srcv == (int)UTL_VOID_VALUE);
}
#endif

// Below are test blocks categorized as in the syntax document
// Test the Config routines
TEST(Config)
{
  // run both on simulator and tester
  // test using pinlist
  PinML pins("pgAll");

  VI.SetConfig(pins, MAX_VOLTAGE, MAX_IRANGE, VI_CONFIG_CONTINUOUS);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(MAX_IRANGE, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
}

#if 1
// Serdes pins are one-based
TEST(SerdesPinBase)
{
  int pinIdx(0);
  int adapterChanExpect[2][9] = {
    { 1, 11, 23, 1, 11, 23, 1, 11, 23 },   // pin port1_T1p
    { 2, 12, 24, 2, 12, 24, 2, 12, 24 } }; // pin port1_T2p
  PinM pin("port1_T1p");
  IntM chans(pin.GetSlotChannel());
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][2], chans[SITE_3]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][3], chans[SITE_4]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][4], chans[SITE_5]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][5], chans[SITE_6]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][6], chans[SITE_7]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][7], chans[SITE_8]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][8], chans[SITE_9]);
#if 0
  // keep this code for debugging
  std::cout << "HSI2x GetSlotChannel, PinM: chans"
    << ": " << chans[SITE_1]
    << ", " << chans[SITE_2]
    << ", " << chans[SITE_3]
    << ", " << chans[SITE_4]
    << ", " << chans[SITE_5]
    << ", " << chans[SITE_6]
    << ", " << chans[SITE_7]
    << ", " << chans[SITE_8]
    << ", " << chans[SITE_9]
    << std::endl;
#endif
  PinML pins("port1_T1p+port1_T2p");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][2], chans[SITE_3]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][3], chans[SITE_4]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][4], chans[SITE_5]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][5], chans[SITE_6]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][6], chans[SITE_7]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][7], chans[SITE_8]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][8], chans[SITE_9]);
#if 0
    // keep this code for debugging
    std::cout << "HSI2x GetSlotChannel, PinML: chans"
      << ": " << chans[SITE_1]
      << ", " << chans[SITE_2]
      << ", " << chans[SITE_3]
      << ", " << chans[SITE_4]
      << ", " << chans[SITE_5]
      << ", " << chans[SITE_6]
      << ", " << chans[SITE_7]
      << ", " << chans[SITE_8]
      << ", " << chans[SITE_9]
      << std::endl;
#endif
  }

  int chanExpects[18] = {
    1, 11, 23, 1, 11, 23, 1, 11, 23, // pin port1_T1p
    2, 12, 24, 2, 12, 24, 2, 12, 24  // pin port1_T2p
  };
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  utl_IPinMLIter ipinItr;
  int chanId(0);
  for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
    int chan = (*ipinItr).GetBoardChannel();
    CHECK_EQUAL(chanExpects[chanId], chan);
#if 0
    // keep this code for debugging
    std::cout << "HSI2x GetBoardChannel, IPinML: chan = " << chan << std::endl;
#endif
  }
}
#endif

// Below are test blocks categorized as in the syntax document
// Test the Connect routines
#if ENABLE_Connect
TEST(Connect)
{
  // run both on simulator and tester
  // test using pinlist
  PinML pins("pgAll");

  // have to test connect before disconnect, because of cached defaults
  enum { VIConnectPathSize = 1, VIConnectModeSize = 4 };
  VI_CONNECT_PATH paths[VIConnectPathSize] = { VI_TO_DUT };
  VI_CONNECT_MODE modes[VIConnectModeSize] = { VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_VM, VI_MODE_LOCAL };
  VI_CONNECT_MODE expModes[VIConnectModeSize] = { VI_MODE_LOCAL, VI_MODE_LOCAL, VI_MODE_VM, VI_MODE_LOCAL };

  VI.Initialize(pins);

  for (int pdx = 0; pdx < VIConnectPathSize; ++pdx) {
    for (int mdx = 0; mdx < VIConnectModeSize; ++mdx) {
      // test VI.Connect(PinML, path, mode)
      Breakpoint("Before_Connect");
      VI.Connect(pins, paths[pdx], modes[mdx]);
      Breakpoint("After_Connect");
      CHECK_EQUAL(paths[pdx], VI.GetConnectPath(pins));
      CHECK_EQUAL(expModes[mdx], VI.GetConnectMode(pins));
      // test VI.ConnectDZ(PinML, mode)
      if (modes[mdx] != VI_MODE_VM) {
        VI.ConnectDZ(pins, modes[mdx]);
        CHECK_EQUAL(expModes[mdx], VI.GetConnectDZMode(pins));
      }
    }
  }

  // test Disconnect
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Disconnect(pins);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));

  // Test multiple site values
  VIConnectPathM1D pathM1D(pins.GetNumPins());
  VIConnectModeM1D modeM1D(pins.GetNumPins());
  VIConnectModeM1D expModeM1D(pins.GetNumPins());
  pathM1D[SITE_1] = VI_TO_DUT;
  pathM1D[SITE_2] = VI_TO_DUT;
  pathM1D[SITE_3] = VI_TO_DUT;
  pathM1D[SITE_4] = VI_TO_DUT;
  pathM1D[SITE_5] = VI_TO_DUT;
  pathM1D[SITE_6] = VI_TO_DUT;
  pathM1D[SITE_7] = VI_TO_DUT;
  pathM1D[SITE_8] = VI_TO_DUT;
  pathM1D[SITE_9] = VI_TO_DUT;

  modeM1D[SITE_1] = VI_MODE_LOCAL;
  modeM1D[SITE_2] = VI_MODE_REMOTE;
  modeM1D[SITE_3] = VI_MODE_LOCAL;
  modeM1D[SITE_4] = VI_MODE_REMOTE;
  modeM1D[SITE_5] = VI_MODE_LOCAL;
  modeM1D[SITE_6] = VI_MODE_REMOTE;
  modeM1D[SITE_7] = VI_MODE_LOCAL;
  modeM1D[SITE_8] = VI_MODE_REMOTE;
  modeM1D[SITE_9] = VI_MODE_LOCAL;

  expModeM1D[SITE_1] = VI_MODE_LOCAL;
  expModeM1D[SITE_2] = VI_MODE_LOCAL;
  expModeM1D[SITE_3] = VI_MODE_LOCAL;
  expModeM1D[SITE_4] = VI_MODE_LOCAL;
  expModeM1D[SITE_5] = VI_MODE_LOCAL;
  expModeM1D[SITE_6] = VI_MODE_LOCAL;
  expModeM1D[SITE_7] = VI_MODE_LOCAL;
  expModeM1D[SITE_8] = VI_MODE_LOCAL;
  expModeM1D[SITE_9] = VI_MODE_LOCAL;

  // test VI.Connect(PinM, path, mode) for multiple site values
  VI.Connect(pins, pathM1D, modeM1D);
  // test VI.ConnectDZ(PinM, mode) for multiple site values
  VI.ConnectDZ(pins, modeM1D);
  CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
  CHECK_EQUAL(expModeM1D, VI.GetConnectMode(pins));
  CHECK_EQUAL(expModeM1D, VI.GetConnectDZMode(pins));

  modeM1D[SITE_1] = VI_MODE_LOCAL;
  modeM1D[SITE_2] = VI_MODE_VM;
  modeM1D[SITE_3] = VI_MODE_LOCAL;
  modeM1D[SITE_4] = VI_MODE_VM;
  modeM1D[SITE_5] = VI_MODE_LOCAL;
  modeM1D[SITE_6] = VI_MODE_VM;
  modeM1D[SITE_7] = VI_MODE_LOCAL;
  modeM1D[SITE_8] = VI_MODE_VM;
  modeM1D[SITE_9] = VI_MODE_LOCAL;

  expModeM1D[SITE_1] = VI_MODE_LOCAL;
  expModeM1D[SITE_2] = VI_MODE_VM;
  expModeM1D[SITE_3] = VI_MODE_LOCAL;
  expModeM1D[SITE_4] = VI_MODE_VM;
  expModeM1D[SITE_5] = VI_MODE_LOCAL;
  expModeM1D[SITE_6] = VI_MODE_VM;
  expModeM1D[SITE_7] = VI_MODE_LOCAL;
  expModeM1D[SITE_8] = VI_MODE_VM;
  expModeM1D[SITE_9] = VI_MODE_LOCAL;

  // test VI.Connect(PinM, path, mode) for multiple site values
  VI.Connect(pins, pathM1D, modeM1D);
  CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
  CHECK_EQUAL(expModeM1D, VI.GetConnectMode(pins));

  // test Disconnect to restore the pin's setup to default
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Disconnect(pins);
  Breakpoint("After_Disconnect");
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
}
#endif

// Test the Clamp/Force routines
#if ENABLE_Force
TEST(Force)
{
  // run both on simulator and tester

  // test using pinlist
  PinML pins("pgAll");

  int const forceControlLen(6);
  VIForceControlS forceControls[forceControlLen] = {
    VI_FORCE_APPLY,
    VI_FORCE_CONNECT,
    VI_FORCE_ENABLE,
    VI_FORCE_REMOVE,
    VI_FORCE_DISABLE,
    UTL_VOID};

  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID;

  // Test forcing voltage for scalar values
  {
    int const vrangeLen = 3;
    double vforces[vrangeLen] =   {-1.0, 0.0,  3.0 };
    double vrangeshw[vrangeLen] = { 3.5, 3.5,  3.5 };
    int const iclampLen = 2;
    double iclamps[iclampLen] = {20e-3, 30e-3};

    for (int vdx = 0; vdx < vrangeLen; ++vdx) {
      double force = vforces[vdx];
      double const range(fabs(force) + 0.4);
      double rangehw = vrangeshw[vdx];

      VI.SetClampsI (pins, iclamps[0]);
      VI.ForceV(pins, force);
      CHECK_EQUAL(force, VI.GetForceV(pins));
      CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      CHECK_EQUAL(iclamps[0], VI.GetClampImax(pins));
      CHECK_EQUAL(-iclamps[0], VI.GetClampImin(pins));

      if (force > 0 && force <= 1.5) {
        VI.ForceV(pins, -force);
        CHECK_EQUAL(-force, VI.GetForceV(pins));
        CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      }

      // Test ForceV(PinML, FloatM1D, FloatM1D)
      VI.SetClampsI (pins, iclamps[1], -iclamps[1]);
      VI.ForceV(pins, force, range);
      CHECK_EQUAL(force, VI.GetForceV(pins));
      CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      CHECK_EQUAL(iclamps[1], VI.GetClampImax(pins));
      CHECK_EQUAL(-iclamps[1], VI.GetClampImin(pins));

      // since the force range is not symetrical, we only can test a negative
      // force if the force is bigger than 0 and less than or equal to 4.4.
      if (force > 0 && force <= 1.5) {
        VI.ForceV(pins, -force, -force - 0.4);
        CHECK_EQUAL(-force, VI.GetForceV(pins));
        CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      }

      for (int idx = 0; idx < iclampLen; ++idx) {
	
        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_V, force, range, iclamps[idx]);
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_EQUAL(force, VI.GetForceV(pins));
        CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
        CHECK_EQUAL(iclamps[idx], VI.GetClampImax(pins));
        CHECK_EQUAL(-iclamps[idx], VI.GetClampImin(pins));

        for (int jdx = 0; jdx < iclampLen; ++jdx) {
          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
          VI.Force(pins, VI_FORCE_V, force, range, iclamps[jdx], -iclamps[jdx]);
          CHECK_EQUAL(force, VI.GetForceV(pins));
          CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
          CHECK_EQUAL(iclamps[jdx], VI.GetClampImax(pins));
          CHECK_EQUAL(-iclamps[jdx], VI.GetClampImin(pins));

          for (int kdx = 0; kdx < forceControlLen; ++kdx) {
            // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
            VI.Force(
              pins,
              VI_FORCE_V,
              force,
              range, // voltage force range
              MAX_IRANGE, // current measure range
              iclamps[jdx],
              -iclamps[jdx],
              forceControls[kdx]);
            CHECK_EQUAL(force, VI.GetForceV(pins));
            CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
            CHECK_EQUAL(iclamps[jdx], VI.GetClampImax(pins));
            CHECK_EQUAL(-iclamps[jdx], VI.GetClampImin(pins));
          }
          // restore back the default irange before the next loop
          VI.Force(
            pins,
            VI_FORCE_V,
            force,
            range, // voltage force range
            DEFAULT_IRANGE, // current measure range
            DEFAULT_ICLAMP,
            -DEFAULT_ICLAMP,
            forceControls[0]);
        }
      }
    }
    VI.SetMeasureIRange(pins, MAX_IRANGE);
    double iClamp(30e-3);
    VI.Force(pins, VI_FORCE_V, 0.0, 3.5, iClamp);
    CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
    iClamp = 25e-3;
    VI.Force(pins, VI_FORCE_V, 0.0, 3.5, iClamp, -iClamp);
    CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);

    iClamp = 20e-3;
    VI.SetClampsI(pins, iClamp, -iClamp);
    CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
    iClamp = 26e-3;
    VI.SetClampsI(pins, iClamp, -iClamp);
    CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  }

  // Test forcing voltage for multisite values
  {
    FloatM1D vforceM1D(pins.GetNumPins());
    FloatM1D vrangeM1D(pins.GetNumPins());
    FloatM1D irangeM1D(pins.GetNumPins());
    FloatM1D iclampM1D(pins.GetNumPins());
    vforceM1D[SITE_1] = 1.5;
    vforceM1D[SITE_2] = 3.5;
    vforceM1D[SITE_3] = 1.5;
    vforceM1D[SITE_4] = 3.5;
    vforceM1D[SITE_5] = 1.5;
    vforceM1D[SITE_6] = 3.5;
    vforceM1D[SITE_7] = 1.5;
    vforceM1D[SITE_8] = 3.5;
    vforceM1D[SITE_9] = 1.5;

    vrangeM1D[SITE_1] = 3.4;
    vrangeM1D[SITE_2] = 3.5;
    vrangeM1D[SITE_3] = 3.4;
    vrangeM1D[SITE_4] = 3.5;
    vrangeM1D[SITE_5] = 3.4;
    vrangeM1D[SITE_6] = 3.5;
    vrangeM1D[SITE_7] = 3.4;
    vrangeM1D[SITE_8] = 3.5;
    vrangeM1D[SITE_9] = 3.4;

    irangeM1D[SITE_1] = 0.024;
    irangeM1D[SITE_2] = 0.025;
    irangeM1D[SITE_3] = 0.024;
    irangeM1D[SITE_4] = 0.025;
    irangeM1D[SITE_5] = 0.024;
    irangeM1D[SITE_6] = 0.025;
    irangeM1D[SITE_7] = 0.024;
    irangeM1D[SITE_8] = 0.025;
    irangeM1D[SITE_9] = 0.024;

    iclampM1D[SITE_1] = 0.025;
    iclampM1D[SITE_2] = 0.024;
    iclampM1D[SITE_3] = 0.025;
    iclampM1D[SITE_4] = 0.024;
    iclampM1D[SITE_5] = 0.025;
    iclampM1D[SITE_6] = 0.024;
    iclampM1D[SITE_7] = 0.025;
    iclampM1D[SITE_8] = 0.024;
    iclampM1D[SITE_9] = 0.025;
    VIForceControlS forceControl(VI_FORCE_APPLY);

    // Test ForceV(PinML, FloatM1D)
    VI.SetClampsI(pins, iclampM1D);
    VI.ForceV(pins, vforceM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
    CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));
    VI.ForceV(pins, DEFAULT_VOLTAGE); 

    // Test ForceV(PinML, FloatM1D, FloatM1D)
    VI.ForceV(pins, vforceM1D, vrangeM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
    CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));
    VI.ForceV(pins, DEFAULT_VOLTAGE, DEFAULT_VFORCE_RANGE);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
    VI.Force(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
    CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));
    VI.Force(pins, VI_FORCE_V, DEFAULT_VOLTAGE, DEFAULT_VFORCE_RANGE, DEFAULT_ICLAMP);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
    VI.Force(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D, -iclampM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
    CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));
    VI.Force(pins, VI_FORCE_V, DEFAULT_VOLTAGE, DEFAULT_VFORCE_RANGE, DEFAULT_ICLAMP);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
    VI.Force(
      pins,
      VI_FORCE_V,
      vforceM1D,
      vrangeM1D, // voltage force range
      irangeM1D, // current measure range
      iclampM1D,
      -iclampM1D,
      forceControl);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
    CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));
  }

  // Test forcing current for scalar values
  {
    int const irangeLen = 5;
    double iforces[irangeLen] =   {2e-6,     22e-6,    240e-6,   3e-3,     24e-3};
    double irangeshw[irangeLen] = {4.096e-6, 40.96e-6, 409.6e-6, 4.096e-3, MAX_IRANGE};
    double expectForces[irangeLen] = {IMIN_4p096mA, IMIN_4p096mA, 240e-6,   3e-3,     24e-3};
    double expectRanges[irangeLen] = {4.096e-3,     4.096e-3,     4.096e-3, 4.096e-3, MAX_IRANGE};
    for (int idx = 0; idx < irangeLen; ++idx) {
      double force = iforces[idx];
      double rangehw = irangeshw[idx];
      double expectForce = expectForces[idx];
      double expectRange = expectRanges[idx];

      // Test SetClampsV and ForceI(PinML, FloatM1D)
      VI.SetClampsV(pins, DEFAULT_MAX_VCLAMP, DEFAULT_MIN_VCLAMP);
      VI.ForceI(pins, force, rangehw); // TODO
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(DEFAULT_MAX_VCLAMP, VI.GetClampVmax(pins));
      CHECK_EQUAL(DEFAULT_MIN_VCLAMP, VI.GetClampVmin(pins));

      // Test SetClampsV and ForceI (PinML, FloatM1D)
      VI.SetClampsV(pins, 2.5, UTL_VOID);
      VI.ForceI(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(2.5, VI.GetClampVmax(pins));
      CHECK_EQUAL(DEFAULT_MIN_VCLAMP, VI.GetClampVmin(pins));

      // Test SetClampsV and ForceI (PinML, FloatM1D)
      VI.SetClampsV(pins, UTL_VOID, -1.1);
      VI.ForceI(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(2.5, VI.GetClampVmax(pins));
      CHECK_EQUAL(-1.1, VI.GetClampVmin(pins));

      // Test SetClampsV and ForceI (PinML, FloatM1D)
      VI.SetClampsV(pins, utlVoidM1D, utlVoidM1D);
      VI.ForceI(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(2.5, VI.GetClampVmax(pins));
      CHECK_EQUAL(-1.1, VI.GetClampVmin(pins));

      if (force) { // no need to test -0, it is the same as 0
        VI.ForceI(pins, -force);
        CHECK_EQUAL(-expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      }
      for (int vdx = 1; --vdx >= 0;) { // inverse: no clampV restore
        int jdx = (vdx == 0 && idx == irangeLen - 2) ? irangeLen - 1 : idx;
        force = iforces[jdx];
        rangehw = irangeshw[jdx];
        double expectForce = expectForces[jdx];
        double expectRange = expectRanges[jdx];

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, 1.0);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(1.0, VI.GetClampVmax(pins));
        CHECK_EQUAL(-1.0, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, 0.9, -0.9);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.9, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.9, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, 0.5, UTL_VOID);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.5, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.9, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, UTL_VOID, -0.6);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.5, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.6, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, UTL_VOID, UTL_VOID);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.5, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.6, VI.GetClampVmin(pins));

        for (int kdx = 0; kdx < forceControlLen; ++kdx) {
          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
          VI.Force(
            pins,
            VI_FORCE_I,
            force,
            force + 10e-9, // current force range
            3.5,           // voltage measure range
            3.4,
            UTL_VOID,
            forceControls[kdx]);

          CHECK_EQUAL(expectForce, VI.GetForceI(pins));
          CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
          CHECK_EQUAL(3.4, VI.GetClampVmax(pins));
          CHECK_EQUAL(-0.6, VI.GetClampVmin(pins));
        }
      }
    }
  }

  // Test forcing current for multsite values
  {
    int const numOfPins(pins.GetNumPins());
    FloatM1D iforceM1D(numOfPins);
    FloatM1D irangeM1D(numOfPins);
    FloatM1D vrangeM1D(numOfPins);
    FloatM1D vclampM1D(numOfPins);
    iforceM1D[SITE_1] = 2.2e-6;
    iforceM1D[SITE_2] = 25e-3;
    iforceM1D[SITE_3] = 2.2e-6;
    iforceM1D[SITE_4] = 25e-3;
    iforceM1D[SITE_5] = 2.2e-6;
    iforceM1D[SITE_6] = 25e-3;
    iforceM1D[SITE_7] = 2.2e-6;
    iforceM1D[SITE_8] = 25e-3;
    iforceM1D[SITE_9] = 2.2e-6;

    irangeM1D[SITE_1] = 4.096e-6;
    irangeM1D[SITE_2] = MAX_IRANGE;
    irangeM1D[SITE_3] = 4.096e-6;
    irangeM1D[SITE_4] = MAX_IRANGE;
    irangeM1D[SITE_5] = 4.096e-6;
    irangeM1D[SITE_6] = MAX_IRANGE;
    irangeM1D[SITE_7] = 4.096e-6;
    irangeM1D[SITE_8] = MAX_IRANGE;
    irangeM1D[SITE_9] = 4.096e-6;

    vrangeM1D[SITE_1] = MAX_VFORCE_RANGE;
    vrangeM1D[SITE_2] = MAX_VFORCE_RANGE;
    vrangeM1D[SITE_3] = MAX_VFORCE_RANGE;
    vrangeM1D[SITE_4] = MAX_VFORCE_RANGE;
    vrangeM1D[SITE_5] = MAX_VFORCE_RANGE;
    vrangeM1D[SITE_6] = MAX_VFORCE_RANGE;
    vrangeM1D[SITE_7] = MAX_VFORCE_RANGE;
    vrangeM1D[SITE_8] = MAX_VFORCE_RANGE;
    vrangeM1D[SITE_9] = MAX_VFORCE_RANGE;

    vclampM1D[SITE_1] = 1.06;
    vclampM1D[SITE_2] = 1.09;
    vclampM1D[SITE_3] = 1.06;
    vclampM1D[SITE_4] = 1.09;
    vclampM1D[SITE_5] = 1.06;
    vclampM1D[SITE_6] = 1.09;
    vclampM1D[SITE_7] = 1.06;
    vclampM1D[SITE_8] = 1.09;
    vclampM1D[SITE_9] = 1.06;
    FloatM1D iExpectForceM1D(numOfPins);
    FloatM1D iExpectRangeM1D(numOfPins);
    iExpectForceM1D[SITE_1] = IMIN_4p096mA;
    iExpectForceM1D[SITE_2] = 25e-3;
    iExpectForceM1D[SITE_3] = IMIN_4p096mA;
    iExpectForceM1D[SITE_4] = 25e-3;
    iExpectForceM1D[SITE_5] = IMIN_4p096mA;
    iExpectForceM1D[SITE_6] = 25e-3;
    iExpectForceM1D[SITE_7] = IMIN_4p096mA;
    iExpectForceM1D[SITE_8] = 25e-3;
    iExpectForceM1D[SITE_9] = IMIN_4p096mA;

    iExpectRangeM1D[SITE_1] = IRANGE_4p096mA;
    iExpectRangeM1D[SITE_2] = MAX_IRANGE;
    iExpectRangeM1D[SITE_3] = IRANGE_4p096mA;
    iExpectRangeM1D[SITE_4] = MAX_IRANGE;
    iExpectRangeM1D[SITE_5] = IRANGE_4p096mA;
    iExpectRangeM1D[SITE_6] = MAX_IRANGE;
    iExpectRangeM1D[SITE_7] = IRANGE_4p096mA;
    iExpectRangeM1D[SITE_8] = MAX_IRANGE;
    iExpectRangeM1D[SITE_9] = IRANGE_4p096mA;
    VIForceControlS forceControl(VI_FORCE_APPLY);

    // Test ForceI(PinML, FloatM1D, FloatM1D)
    VI.SetClampsV(pins, vclampM1D, -vclampM1D);
    VI.ForceI(pins, iforceM1D);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));
    VI.ForceI(pins, DEFAULT_CURRENT);
    VI.SetClampsV(pins, vclampM1D, -vclampM1D);

    // Test ForceI(PinML, FloatM1D, FloatM1D)
    VI.ForceI(pins, iforceM1D, irangeM1D);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
    VI.ForceI(pins, DEFAULT_CURRENT, DEFAULT_IRANGE);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
    // Cannot test this VI statement since the vclamp is not symetrical
    //VI.Force(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampM1D);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
    VI.Force(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampM1D, -vclampM1D);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
    VI.Force(
      pins,
      VI_FORCE_I,
      iforceM1D,
      irangeM1D, // voltage force range
      vrangeM1D, // current measure range
      vclampM1D,
      -vclampM1D,
      forceControl);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));
  }

  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

#if ENABLE_ForceNearZeroAmp
TEST(ForceNearZeroAmp)
{
  // test using pinlist
  PinML pins("pgAll");

  int const irangeLen = 5;
  int const iforcePerRangeLen = 7; 
  double irangeshw[irangeLen] = {
     4.096e-6,
     40.96e-6,
     409.6e-6,
     4.096e-3,
     MAX_IRANGE};
  double iExpectRanges[irangeLen] = {
     4.096e-3,
     4.096e-3,
     4.096e-3,
     4.096e-3,
     MAX_IRANGE};
  double iforces[irangeLen][iforcePerRangeLen] = {
    {-2e-6,   -102.4e-9, -10.24e-9,  0.0,      10.24e-9,  102.4e-9, 2e-6  },
    {-22e-6,  -1.024e-6, -0.1024e-6, 0.0,      0.1024e-6, 1.024e-6, 22e-6 },
    {-240e-6, -10.24e-6, -1.024e-6,  0.0,      1.024e-6,  10.24e-6, 240e-6},
    {-3e-3,   -102.4e-6, -10.24e-6,  0.0,      10.24e-6,  102.4e-6, 3e-3  },
    {-24e-3,  -1.024e-3, -0.1024e-3, 0.0,      0.1024e-3, 1.024e-3, 24e-3 }};
  double iexpects[irangeLen][iforcePerRangeLen] = {
    {-102.4e-6, -102.4e-6, -102.4e-6,  102.4e-6, 102.4e-6,  102.4e-6, 102.4e-6 },
    {-102.4e-6, -102.4e-6, -102.4e-6,  102.4e-6, 102.4e-6,  102.4e-6, 102.4e-6 },
    {-240e-6,   -102.4e-6, -102.4e-6,  102.4e-6, 102.4e-6,  102.4e-6, 240e-6   },
    {-3e-3,   -102.4e-6, -102.4e-6,  102.4e-6, 102.4e-6,  102.4e-6, 3e-3  },
    {-24e-3,  -1.024e-3, -1.024e-3,  1.024e-3, 1.024e-3,  1.024e-3, 24e-3 }};

  for (int rangeIdx = 0; rangeIdx < irangeLen; ++rangeIdx) {
    double rangehw = irangeshw[rangeIdx];
    double expectRange = iExpectRanges[rangeIdx];
    for (int forceIdx = 0; forceIdx < iforcePerRangeLen; ++forceIdx) {
      double force = iforces[rangeIdx][forceIdx];
      double expect = iexpects[rangeIdx][forceIdx];

      // Test ForceI(PinML, FloatM1D)
      VI.SetClampsV(pins, MAX_VCLAMP, MIN_VCLAMP);
      VI.ForceI(pins, force, rangehw);
      CHECK_CLOSE(expect, VI.GetForceI(pins), 1e-10);
      CHECK_CLOSE(expectRange, VI.GetForceIRange(pins), 1e-10);
    }
  }
}
#endif

// Test the Measure Rountines: voltage meter with CPU trigger
FloatM1D vmResults[SOURCE_SIZE][RANGE_SIZE];
#if ENABLE_VMTest
TEST(VMTest)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { sourceSize = 2, rangeSize = 5, vforceSize = 1, measModeSize = 1, measSampleSize = 1, measMethodSize = 1 };
  double vExpects[sourceSize][vforceSize] =  {
    { 0.0  },
    { 3.3  } };
  double resistors[rangeSize] = {
     50,
     500,
     5000,
     50000,
     500000 };
  double vmRanges[vforceSize] = 
    { 3.5   };
  const char* measPinGroups[sourceSize][rangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    "pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    "pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"}};
  const bool sources[sourceSize] = { true, false };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE };

  int measSamples[measSampleSize] = { 512 };
  int measSamplesChange[measSampleSize] = { 256 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL };

  PinML const pins("pgAll");

  VI.SetTimeout(1.0); // 1 sec

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID; 
  
  // Initialize Clamp/Force
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  bool isFirst(true);

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < rangeSize; ++rangeIdx) { 
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {

        // use for debugging
        if (getDebugBits() & DBG_VM) {
          std::cout << "\nVMTest: measPins = " << measPins
            << ", source = " << source
            << ", resistor = " << resistors[rangeIdx]
            << std::endl;
        }

        double const expectedVal(isSim() ? 0.0 : vExpects[sourceIdx][forceIdx]);
        double const resolutionVal(fabs(expectedVal) * percent);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
          MEASURE_METHOD const measMethod(measMethods[methodIdx]);
          VI.SetMeasureMethod(measMethod);
          CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

          for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
            for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
              // start measure
              VI.StartMeasure(
                measPins,
                VI_MEASURE_V,
                measModes[modeIdx],
                vmRanges[forceIdx],
                measSamples[sampleIdx],
                10e-6);
              CHECK_EQUAL(false, VI.Wait(measPins));

              FloatM1D & Results(vmResults[sourceIdx][rangeIdx]);     
              FloatM ResultsM;
              UnsignedM1D UnsignedResults;

              // read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, UnsignedResults );
                VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                //VI.ReadMeasureAverage(measPins, vmResults[sourceIdx][rangeIdx], utlVoidM1D);

                // use for debugging
                if (getDebugBits() & DBG_VM) {
                  int numPins(measPins.GetNumPins());
                  for (int i = 0; i < numPins; ++i) {
                    std::cout << "expect = " << expectedVal
                      << ", S1 meas = " <<  Results[SITE_1][i] 
                      << ", S2 meas = " <<  Results[SITE_2][i]
                      << ", S3 meas = " <<  Results[SITE_3][i] 
                      << ", S4 meas = " <<  Results[SITE_4][i]
                      << ", S5 meas = " <<  Results[SITE_5][i] 
                      << ", S6 meas = " <<  Results[SITE_6][i]
                      << ", S7 meas = " <<  Results[SITE_7][i] 
                      << ", S8 meas = " <<  Results[SITE_8][i]
                      << ", S9 meas = " <<  Results[SITE_9][i] 
                      << std::endl;
                  }
                }

                CHECK_CLOSE(expectedVal, Results, resolutionVal);
              } else {
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults );
                FloatM2D ResultsM2D;
                VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
                CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
              }

              if (isFirst) {
                // testing for timeout with 1 uS
                VI.SetTimeout(1e-6);
                VI.StartMeasure(
                  measPins,
                  VI_MEASURE_V,
                  measModes[modeIdx],
                  vmRanges[forceIdx],
                  measSamples[sampleIdx],
                  10e-6);
                BoolM1D waitStatus(VI.Wait(measPins));
                CHECK_EQUAL(isSim() ? false : true, waitStatus);
                VI.SetTimeout(1.0); // set back to 1 sec
                isFirst = false;
              }
            }
          }
        }
      }
    }
  }
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

#if ENABLE_IFRangeIMRangeIClampDependency
TEST(IFRangeIMRangeIClampDependency)
{
  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  PinML const pins("pgRange40mAPos");

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  
  VI.SetTimeout(1.0); // 1 sec
  
  // Initialize Clamp/Force
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(MAX_IRANGE, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(MAX_IRANGE, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(MAX_ICLAMP, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(IMIN_25mA, VI.GetForceI(pins), 1e-10);

  double force = 3e-3;
  double frange = IRANGE_4p096mA;
  double iClamp(MAX_ICLAMP);
  double clamp = 1.85;
  double mrange = 3.5;
  double resistor = 50.0;
  unsigned int samples = 512;
  double expectedVal(isSim() ? 0.0 : force * resistor);
  double resolutionVal(fabs(expectedVal) * percent);
  FloatM1D Results;
  int numPins(pins.GetNumPins());

  // Clamp/Force setup
  VI.Force(
    pins,
    VI_FORCE_I,
    force,
    frange,
    clamp,
    UTL_VOID);
  delayMgr.Wait(0.001);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  VI.StartMeasure(
    pins,
    VI_MEASURE_V,
    VI_MEASURE_AVERAGE,
    mrange,
    samples,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pins));
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFR_IMR_IC) {
    std::cout << "IFRangeIMRangeIClampDependency:" << std::endl;
    for (int i = 0; i < numPins; ++i) {
      std::cout << "  expect = " << expectedVal
        << "V, S1 meas = " <<  Results[SITE_1][i] 
        << "V, S2 meas = " <<  Results[SITE_2][i] 
        << "V, S3 meas = " <<  Results[SITE_3][i] 
        << "V, S4 meas = " <<  Results[SITE_4][i]
        << "V, S5 meas = " <<  Results[SITE_5][i] 
        << "V, S6 meas = " <<  Results[SITE_6][i] 
        << "V, S7 meas = " <<  Results[SITE_7][i] 
        << "V, S8 meas = " <<  Results[SITE_8][i]
        << "V, S9 meas = " <<  Results[SITE_9][i]
        << "V" << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  VI.SetMeasureIRange(pins, IRANGE_4p096uA);
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  mrange = IRANGE_25mA;
  VI.StartMeasure(
    pins,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    mrange,
    samples,
    10e-6);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  VI.SetMeasureIRange(pins, IRANGE_409p6uA);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  force = 1.75;
  frange = 3.0;
  clamp = 25e-3;
  expectedVal = (isSim() ? 0.0 : force / resistor);
  resolutionVal = (fabs(expectedVal) * percent);
  
  VI.Force(
    pins,
    VI_FORCE_V,
    force,
    frange,
    clamp,
    -clamp);
  iClamp = clamp;
  delayMgr.Wait(0.001);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(3e-3, VI.GetForceI(pins), 1e-10);

  mrange = IRANGE_25mA;
  VI.StartMeasure(
    pins,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    mrange,
    samples,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pins));
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(mrange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(3e-3, VI.GetForceI(pins), 1e-10);

  VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFR_IMR_IC) {
    std::cout << "IFRangeIMRangeIClampDependency:" << std::endl;
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal
        << "V, S1 meas = " <<  Results[SITE_1][i] 
        << "V, S2 meas = " <<  Results[SITE_2][i]
        << "V, S3 meas = " <<  Results[SITE_3][i] 
        << "V, S4 meas = " <<  Results[SITE_4][i]
        << "V, S5 meas = " <<  Results[SITE_5][i] 
        << "V, S6 meas = " <<  Results[SITE_6][i]
        << "V, S7 meas = " <<  Results[SITE_7][i] 
        << "V, S8 meas = " <<  Results[SITE_8][i]
        << "V, S9 meas = " <<  Results[SITE_9][i]
        << "V" << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  VI.SetMeasureIRange(pins, IRANGE_409p6uA);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(3e-3, VI.GetForceI(pins), 1e-10);

  VI.Initialize(pins);
  iClamp = DEFAULT_ICLAMP;
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-10);

  VI.Force(
    pins,
    VI_FORCE_V,
    force,
    frange,
    clamp,
    -clamp);
  iClamp = clamp;
  delayMgr.Wait(0.001);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-10);

  VI.SetMeasureIRange(pins, IRANGE_409p6uA);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-10);

  VI.InitializeMeasure(pins);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-10);

  force = 3.5e-3;
  frange = IRANGE_4p096mA;
  mrange = 3.5;
  expectedVal = isSim() ? 0.0 : force * resistor;
  resolutionVal = fabs(expectedVal) * percent;

  VI.Force(
    pins,
    VI_FORCE_I,
    force,
    frange,
    2.0,
    -1.2);
  delayMgr.Wait(0.001);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  VI.StartMeasure(
    pins,
    VI_MEASURE_V,
    VI_MEASURE_AVERAGE,
    mrange,
    samples,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pins));
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFR_IMR_IC) {
    std::cout << "IFRangeIMRangeIClampDependency:" << std::endl;
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal
        << "A, S1 meas = " <<  Results[SITE_1][i] 
        << "A, S2 meas = " <<  Results[SITE_2][i]
        << "A, S3 meas = " <<  Results[SITE_3][i] 
        << "A, S4 meas = " <<  Results[SITE_4][i]
        << "A, S5 meas = " <<  Results[SITE_5][i] 
        << "A, S6 meas = " <<  Results[SITE_6][i]
        << "A, S7 meas = " <<  Results[SITE_7][i] 
        << "A, S8 meas = " <<  Results[SITE_8][i]
        << "A, S9 meas = " <<  Results[SITE_9][i]
        << "A" << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  VI.SetMeasureIRange(pins, IRANGE_25mA);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  VI.ForceV(pins, 0.0);
  VI.SetMeasureIRange(pins, IRANGE_4p096uA);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_4p096uA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);

  VI.SetMeasureIRange(pins, IRANGE_40p96uA);
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);

  VI.SetMeasureIRange(pins, IRANGE_409p6uA);
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);

  VI.SetMeasureIRange(pins, IRANGE_4p096mA);
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);

  VI.SetMeasureIRange(pins, IRANGE_25mA);
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_25mA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);

  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

// Test the Measure Rountines: force voltage and measure current to test current clamps
#if ENABLE_CurrentClamps
TEST(CurrentClamps)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  // test using pinlist
  PinML const pins("pgAll");

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

  enum { sourceSize = 2, rangeSize = 5, vforceSize = 6, measModeSize = 1, measSampleSize = 2, measMethodSize = 2 };
  double vForces[sourceSize][rangeSize][vforceSize]  = {
    {
    { 0.6,     1.0,     1.4,     1.8,    -0.6,    -1.0 },
    { 0.8,     1.0,     1.4,     1.8,    -0.8,    -1.0 },
    { 0.8,     1.0,     1.4,     1.8,    -0.8,    -1.0 },
    { 0.8,     1.0,     1.4,     1.8,    -0.8,    -1.0 },
    { 1.4,     1.5,     1.6,     1.8,    -0.9,    -1.0 }},
    {
    {-0.55,   -0.6,    -0.65,   -0.7,     0.9,     1.0 },
    {-0.55,   -0.6,    -0.65,   -0.7,     0.9,     1.0 },
    {-0.55,   -0.6,    -0.65,   -0.7,     0.9,     1.0 },
    {-0.55,   -0.6,    -0.65,   -0.7,     0.9,     1.0 },
    {-0.55,   -0.6,    -0.65,   -0.7,     0.9,     1.0 }}
    };
  double imRanges[sourceSize][rangeSize][vforceSize] = {
    {
    { 25e-3,   25e-3,   25e-3,   25e-3,   25e-3,   25e-3  },
    { 4e-3,    4e-3,    4e-3,    4e-3,    4e-3,    4e-3   },
    { 400e-6,  400e-6,  400e-6,  400e-6,  400e-6,  400e-6 },
    { 40e-6,   40e-6,   40e-6,   40e-6,   40e-6,   40e-6  },
    { 4e-6,    4e-6,    4e-6,    4e-6,    4e-6,    4e-6   }},
    {
    { 25e-3,   25e-3,   25e-3,   25e-3,   25e-3,   25e-3  },
    { 4e-3,    4e-3,    4e-3,    4e-3,    4e-3,    4e-3   },
    { 400e-6,  400e-6,  400e-6,  400e-6,  400e-6,  400e-6 },
    { 40e-6,   40e-6,   40e-6,   40e-6,   40e-6,   40e-6  },
    { 4e-6,    4e-6,    4e-6,    4e-6,    4e-6,    4e-6   }}
    };
  double iClamps[sourceSize][rangeSize][vforceSize] = {
    {
    { 6e-3,    10e-3,   14e-3,   18e-3,   6e-3,    10e-3  },
    { 8e-4,    10e-4,   14e-4,   18e-4,   8e-4,    10e-4  },
    { 8e-5,    10e-5,   14e-5,   18e-5,   8e-5,    10e-5  },
    { 8e-6,    10e-6,   14e-6,   18e-6,   8e-6,    10e-6  },
    { 14e-7,   15e-7,   16e-7,   18e-7,   9e-7,    10e-7  }},
    {
    { 5.5e-3,  6e-3,    6.5e-3,  7e-3,    9e-3,    10e-3   },
    { 5.5e-4,  6e-4,    6.5e-4,  7e-4,    9e-4,    10e-4   },
    { 5.5e-5,  6e-5,    6.5e-5,  7e-5,    9e-5,    10e-5   },
    { 5.5e-6,  6e-6,    6.5e-6,  7e-6,    9e-6,    10e-6   },
    { 5.5e-7,  6e-7,    6.5e-7,  7e-7,    9e-7,    10e-7   }}
    };
  double expectedVals[sourceSize][rangeSize][vforceSize] = {
    {
    { 6e-3,    10e-3,   14e-3,   18e-3,  -6e-3,   -10e-3  },
    { 8e-4,    10e-4,   14e-4,   18e-4,  -8e-4,   -10e-4  },
    { 8e-5,    10e-5,   14e-5,   18e-5,  -8e-5,   -10e-5  },
    { 8e-6,    10e-6,   14e-6,   18e-6,  -8e-6,   -10e-6  },
    { 14e-7,   15e-7,   16e-7,   18e-7,  -9e-7,   -10e-7  }},
    {
    {-5.5e-3, -6e-3,   -6.5e-3, -7e-3,   -9e-3,   -10e-3  },
    {-5.5e-4, -6e-4,   -6.5e-4, -7e-4,   -9e-4,   -10e-4  },
    {-5.5e-5, -6e-5,   -6.5e-5, -7e-5,   -9e-5,   -10e-5  },
    {-5.5e-6, -6e-6,   -6.5e-6, -7e-6,   -9e-6,   -10e-6  },
    {-5.5e-7, -6e-7,   -6.5e-7, -7e-7,   -9e-7,   -10e-7  }}
    };
  int signs[sourceSize][rangeSize][vforceSize] = {
    {
    { 1,       1,       1,       1,      -1,      -1  },
    { 1,       1,       1,       1,      -1,      -1  },
    { 1,       1,       1,       1,      -1,      -1  },
    { 1,       1,       1,       1,      -1,      -1  },
    { 1,       1,       1,       1,      -1,      -1  }},
    {
    {-1,      -1,      -1,      -1,      -1,      -1  },
    {-1,      -1,      -1,      -1,      -1,      -1  },
    {-1,      -1,      -1,      -1,      -1,      -1  },
    {-1,      -1,      -1,      -1,      -1,      -1  },
    {-1,      -1,      -1,      -1,      -1,      -1  }}
    };
  double resistors[rangeSize] = {
    50,
    500,
    5000,
    50000,
    500000 };
  double vfRanges[vforceSize] =
    { 2.4,     2.4,     2.4,     2.4,     2.4,     2.4  };
  const char* measPinGroups[sourceSize][rangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    "pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    "pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"}};
  const bool sources[sourceSize] = { true, false };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE  };
  int measSamples[measSampleSize] = { 128, 512 };
  int measSamplesChange[measSampleSize] = { 256, 1024 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID;
 
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.SetTimeout(1.0); // 1 sec
  CHECK_EQUAL(1.0, VI.GetTimeout());

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < rangeSize; ++rangeIdx) { 
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);

      for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
        MEASURE_METHOD const measMethod(measMethods[methodIdx]);
        VI.SetMeasureMethod(measMethod);
        CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

        for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
          double const vForce(vForces[sourceIdx][rangeIdx][forceIdx]);
          double const imRange(imRanges[sourceIdx][rangeIdx][forceIdx]);
          double const iClamp(iClamps[sourceIdx][rangeIdx][forceIdx]);
          int sign(signs[sourceIdx][rangeIdx][forceIdx]);
          if (vForce <= -1.0 && imRanges[sourceIdx][rangeIdx][forceIdx] >= 25e-3)
            continue;

          // use for debugging
          if (getDebugBits() & DBG_ICLAMP) {
            std::cout << "CurrentClamps: measPins = " << measPins
              << ", vForce = " << vForce
              << ", imRange = " << imRange
              << ", iClamp = " << iClamp
              << ", source = " << source
              << ", resistor = " << resistors[rangeIdx] << std::endl;
          }

          // Clamp/Force setup
          VI.Force(
            measPins,
            VI_FORCE_V,
            vForce,
            vfRanges[forceIdx],
            iClamp,
            -iClamp);
          delayMgr.Wait(0.001);
          double expectedVal(isSim() ? 0.0 : (expectedVals[sourceIdx][rangeIdx][forceIdx]));
          double resolutionVal(fabs(expectedVal) * percent);

          VI.InitializeMeasure(measPins);

          for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
            for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
              // start measure
              VI.StartMeasure(
                measPins,
                VI_MEASURE_I,
                measModes[modeIdx],
                imRanges[sourceIdx][rangeIdx][forceIdx],
                measSamples[sampleIdx],
                10e-6);
              CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(measPins));
              CHECK_EQUAL(false, VI.Wait(measPins));

              FloatM1D Results;     
              FloatM ResultsM;
              UnsignedM1D ResultsUnsigned;

              // read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(measPins));
                VI.ReadMeasureCount(measPins, ResultsUnsigned, utlVoidM1D);
                CHECK_EQUAL(1, ResultsUnsigned);
                VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);

                // use for debugging
                if (getDebugBits() & DBG_ICLAMP) {
                  int numPins(measPins.GetNumPins());
                  for (int i = 0; i < numPins; ++i) {
                    std::cout << "expect = " << expectedVal
                      << ", S1 meas = " <<  Results[SITE_1][i] 
                      << ", S2 meas = " <<  Results[SITE_2][i]
                      << ", S3 meas = " <<  Results[SITE_3][i] 
                      << ", S4 meas = " <<  Results[SITE_4][i]
                      << ", S5 meas = " <<  Results[SITE_5][i] 
                      << ", S6 meas = " <<  Results[SITE_6][i]
                      << ", S7 meas = " <<  Results[SITE_7][i] 
                      << ", S8 meas = " <<  Results[SITE_8][i]
                      << ", S9 meas = " <<  Results[SITE_9][i]
                      << std::endl;
                  }
                }
                CHECK_CLOSE(
                  fabs(expectedVal),
                  sign * Results,
                  resolutionVal);
              } else {
                CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(measPins));
                VI.ReadMeasureCount(measPins, ResultsUnsigned, utlVoidM1D);
                CHECK_EQUAL(measSamples[sampleIdx], ResultsUnsigned);
                FloatM2D ResultsM2D;
                VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
                CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
              }
            }
          }
        }
      }
    }
  }
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

// Test the Measure Rountines: force current and measure voltage to test voltage clamps
#if ENABLE_VoltageClamps
TEST(VoltageClamps)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { sourceSize = 2, rangeSize = 5, vforceSize = 5, measModeSize = 1, measSampleSize = 1, measMethodSize = 1 };
  double iForces[sourceSize][rangeSize][vforceSize]  = {
    {
    { 22e-3,   20e-3,   10e-3,  -10e-3,  -15e-3  },
    { 3.5e-3,  2e-3,    1e-3,   -1e-3,   -1.5e-3 },
    { 350e-6,  200e-6,  100e-6, -100e-6, -150e-6 },
    { 35e-6,   20e-6,   10e-6,  -10e-6,  -15e-6  },
    { 3.5e-6,  2e-6,    1e-6,   -1e-6,   -1.5e-6 }},
    {
    {-22e-3,  -20e-3,  -10e-3,   2e-4,    4e-4  },
    {-3.5e-3, -2e-3,   -1e-3,    2e-5,    4e-5  },
    {-350e-6, -200e-6, -100e-6,  2e-6,    4e-6  },
    {-35e-6,  -20e-6,  -10e-6,   2e-7,    4e-7  },
    {-3.5e-6, -2e-6,   -1e-6,    2e-8,    4e-8  }}
    };
  double ifRanges[rangeSize][vforceSize] = {
    { 25e-3,   25e-3,   25e-3,   25e-3,   25e-3  },
    { 4e-3,    4e-3,    4e-3,    4e-3,    4e-3   },
    { 400e-6,  400e-6,  400e-6,  400e-6,  400e-6 },
    { 40e-6,   40e-6,   40e-6,   40e-6,   40e-6  },
    { 4e-6,    4e-6,    4e-6,    4e-6,    4e-6   }};
  double maxVClamps[sourceSize][vforceSize] = {
    { 1.0,     0.6,     0.3,     0.3,     0.45   },
    { 2.0,     3.2,     2.8,     3.0,     3.0    }};
  double minVClamps[sourceSize][vforceSize] = {
    {-1.0,    -0.6,    -0.3,    -0.3,    -0.45   },
    {-1.5,    -1.5,    -1.5,    -1.5,    -1.5    }};
  double vExpects[sourceSize][vforceSize] = {
    { 1.0,     0.6,     0.3,    -0.3,    -0.45   },
    { 2.0,     3.2,     2.8,    3.0,     3.0    }};
  double resistors[rangeSize] = {
     50,
     500,
     5000,
     50000,
     500000 };
  double vmRanges[vforceSize] = 
    { 3.5,    3.5,     3.5,     3.5,     3.5    };
  const char* measPinGroups[sourceSize][rangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    "pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    "pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"}};
  const bool sources[sourceSize] = { true, false };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE };
  int measSamples[measSampleSize] = { 51 };
  int measSamplesChange[measSampleSize] = { 256 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL };

  PinML const pins("pgAll");

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID; 
  
  VI.SetTimeout(1.0); // 1 sec
  
  // Initialize Clamp/Force
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < rangeSize; ++rangeIdx) { 
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        double const iForce(iForces[sourceIdx][rangeIdx][forceIdx]);
        double const ifRange(ifRanges[rangeIdx][forceIdx]);
        double const maxVClamp(maxVClamps[sourceIdx][forceIdx]);
        double const minVClamp(minVClamps[sourceIdx][forceIdx]);
        double const vExpect(vExpects[sourceIdx][forceIdx]);

        // use for debugging
        if (getDebugBits() & DBG_VCLAMP) {
          std::cout << "\nVoltageClamps: measPins = " << measPins
            << ", iForce = " << iForce
            << ", ifRange = " << ifRange
            << ", maxVClamp = " << maxVClamp
            << ", minVClamp = " << minVClamp
            << ", source = " << source
            << ", resistor = " << resistors[rangeIdx]
            << std::endl;
        }

        // Clamp/Force setup
        VI.Force(
          measPins,
          VI_FORCE_I,
          iForce,
          ifRange,
          maxVClamp,
          minVClamp);
        delayMgr.Wait(0.01);

        Breakpoint("After_ForceI");

        double const expectedVal(isSim() ? 0.0 : vExpect);
        double const resolutionVal(fabs(expectedVal) * percent);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
          MEASURE_METHOD const measMethod(measMethods[methodIdx]);
          VI.SetMeasureMethod(measMethod);
          CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

          for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
            for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
              // start measure
              //Breakpoint("Before_StartMeasure");

              VI.StartMeasure(
                measPins,
                VI_MEASURE_V,
                measModes[modeIdx],
                vmRanges[forceIdx],
                measSamples[sampleIdx],
                10e-6);
              CHECK_EQUAL(false, VI.Wait(measPins));

              FloatM1D Results;     
              FloatM ResultsM;
              UnsignedM1D UnsignedResults;

              // read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, UnsignedResults );
                VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);

                // use for debugging
                if (getDebugBits() & DBG_VCLAMP) {
                  int numPins(measPins.GetNumPins());
                  for (int i = 0; i < numPins; ++i) {
                    std::cout << "expect = " << expectedVal
                      << ", S1 meas = " <<  Results[SITE_1][i] 
                      << ", S2 meas = " <<  Results[SITE_2][i]
                      << ", S3 meas = " <<  Results[SITE_3][i]
                      << ", S4 meas = " <<  Results[SITE_4][i]
                      << ", S5 meas = " <<  Results[SITE_5][i] 
                      << ", S6 meas = " <<  Results[SITE_6][i]
                      << ", S7 meas = " <<  Results[SITE_7][i]
                      << ", S8 meas = " <<  Results[SITE_8][i]
                      << ", S9 meas = " <<  Results[SITE_9][i]
                      << std::endl;
                  }
                }
                CHECK_CLOSE(fabs(expectedVal), Results, resolutionVal);
              } else {
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults );
                FloatM2D ResultsM2D;
                VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
                CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
              }
            }
          }
        }
      }
    }
  }
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

// Test the Measure Rountines: force voltage and measure voltage with CPU trigger
#if ENABLE_VFVMTest
TEST(VFVMTest)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  // test using pinlist
  PinML const pins("pgAll");

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

  enum { sourceSize = 2, vforceSize = 5, measModeSize = 1, measSampleSize = 2, measMethodSize = 2 };
  double vForces[sourceSize][vforceSize]  = {
    { 1.75, 1.0, 0.5, -0.5, -1.0  },
    { 1.75, 1.0, 0.5, -0.5, -1.0  } };
  double vfRanges[vforceSize] = 
    { 2.4,  2.4, 2.4,  3.4,  3.44 };
  double vmRanges[vforceSize] = 
    { 2.4,  2.4, 2.4,  3.4,  3.5  };
  double vmRangesChange[vforceSize] =
    { 3.4,  3.4, 3.5,  3.5,  3.5  };
  const char* measPinGroups[sourceSize] = {
    "pgAllPos",
    "pgAllNeg"};
  const bool sources[sourceSize] = { true, false };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE };
  int measSamples[measSampleSize] = { 128, 512 };
  int measSamplesChange[measSampleSize] = { 256, 1024 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID;
 
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.SetTimeout(1.0); // 1 sec
  CHECK_EQUAL(1.0, VI.GetTimeout());

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    PinML const measPins(measPinGroups[sourceIdx]);
    for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
      MEASURE_METHOD const measMethod(measMethods[methodIdx]);
      VI.SetMeasureMethod(measMethod);
      CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        const double vForce(vForces[sourceIdx][forceIdx]);

        // use for debugging
        if (getDebugBits() & DBG_VFVM) {
          std::cout << "\nVFVMTest: measPins = " << measPins
            << ", vForce = " << vForce
            << ", vmRange = " << vmRanges[forceIdx] 
            << ", source = " << source
            << std::endl;
        }

        // Clamp/Force setup
        VI.Force(measPins, VI_FORCE_V, vForce, vfRanges[forceIdx], MAX_ICLAMP);
        delayMgr.Wait(0.001);
        double const expectedVal(isSim() ? 0.0 : vForce);
        double const resolutionVal(fabs(expectedVal) * percent);
        VI.InitializeMeasure(measPins);

        for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
          for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
            // start measure
            VI.StartMeasure(
              measPins,
              VI_MEASURE_V,
              measModes[modeIdx],
              vmRanges[forceIdx],
              measSamples[sampleIdx],
              10e-6);
            CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(measPins));
            CHECK_EQUAL(false, VI.Wait(measPins));

            FloatM1D Results;     
            FloatM ResultsM;
            UnsignedM1D ResultsUnsigned;

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(measPins));
              VI.ReadMeasureCount(measPins, ResultsUnsigned, utlVoidM1D);
              CHECK_EQUAL(1, ResultsUnsigned);
              VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
              if (getDebugBits() & DBG_VFVM) {
                int numPins(measPins.GetNumPins());
                for (int i = 0; i < numPins; ++i) {
                  std::cout << "expect = " << expectedVal
                    << ", S1 meas = " <<  Results[SITE_1][i]
                    << ", S2 meas = " <<  Results[SITE_2][i]
                    << ", S3 meas = " <<  Results[SITE_3][i]
                    << ", S4 meas = " <<  Results[SITE_4][i]
                    << ", S5 meas = " <<  Results[SITE_5][i]
                    << ", S6 meas = " <<  Results[SITE_6][i]
                    << ", S7 meas = " <<  Results[SITE_7][i]
                    << ", S8 meas = " <<  Results[SITE_8][i]
                    << ", S9 meas = " <<  Results[SITE_9][i]
                    << std::endl;
                }
              }
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            } else {
              CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(measPins));
              VI.ReadMeasureCount(measPins, ResultsUnsigned, utlVoidM1D);
              CHECK_EQUAL(measSamples[sampleIdx], ResultsUnsigned);
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            // start auto measure
            VI.StartMeasure(measPins, VI_MEASURE_V, measModes[modeIdx]);
            CHECK_EQUAL(false, VI.Wait(measPins));
            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            }
            else {
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            // change measure range 
            VI.SetMeasureVRange(measPins, vmRangesChange[forceIdx]);
            CHECK_EQUAL(MAX_VMEAS_RANGE, VI.GetMeasureVRange(measPins));

            VI.SetMeasureSamples(measPins, measSamplesChange[sampleIdx]);
            CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(measPins));

            UnsignedM1D sampleM1D(measPins.GetNumPins());
            sampleM1D[SITE_1] = measSamplesChange[sampleIdx];
            sampleM1D[SITE_2] = measSamplesChange[sampleIdx] / 2;
            sampleM1D[SITE_3] = measSamplesChange[sampleIdx];
            sampleM1D[SITE_4] = measSamplesChange[sampleIdx] / 2;
            sampleM1D[SITE_5] = measSamplesChange[sampleIdx];
            sampleM1D[SITE_6] = measSamplesChange[sampleIdx] / 2;
            sampleM1D[SITE_7] = measSamplesChange[sampleIdx];
            sampleM1D[SITE_8] = measSamplesChange[sampleIdx] / 2;
            sampleM1D[SITE_9] = measSamplesChange[sampleIdx];
            VI.SetMeasureSamples(measPins, sampleM1D);
            CHECK_EQUAL(sampleM1D, VI.GetMeasureSamples(measPins));
         
            // start and read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.MeasureVAverage(measPins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            }
            else {
              FloatM2D ResultsM2D;
              VI.MeasureVSamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }
          }
        }
        VI.Force(measPins, VI_FORCE_V, 0.0, vfRanges[forceIdx], MAX_ICLAMP);
      }
    }
  }

  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

// Test the Measure Rountines: force current and measure voltage with CPU trigger
#if ENABLE_IFVMTest
TEST(IFVMTest)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { sourceSize = 2, rangeSize = 5, vforceSize = 5, measModeSize = 1, measSampleSize = 2, measMethodSize = 2 };
  double iForces[sourceSize][rangeSize][vforceSize]  = {
    {
    { 22e-3,  20e-3,  10e-3,  -10e-3,  -15e-3 },
    { 3.5e-3, 2e-3,   1e-3,   -1e-3,   -1.5e-3},
    { 350e-6, 200e-6, 100e-6, -100e-6, -150e-6},
    { 35e-6,  20e-6,  10e-6,  -10e-6,  -15e-6 },
    { 3.5e-6, 2e-6,   1e-6,   -1e-6,   -1.5e-6}},
    {
    {-22e-3, -20e-3, -10e-3,   2e-4,    4e-4 },
    {-3.5e-3,-2e-3,  -1e-3,    2e-5,    4e-5},
    {-350e-6,-200e-6,-100e-6,  2e-6,    4e-6},
    {-35e-6, -20e-6, -10e-6,   2e-7,    4e-7 },
    {-3.5e-6,-2e-6,  -1e-6,    2e-8,    4e-8}}
    };
  double ifRanges[rangeSize][vforceSize] = {
    { 25e-3,  25e-3,  25e-3,   25e-3,  25e-3  },
    { 4e-3,   4e-3,   4e-3,    4e-3,   4e-3   },
    { 400e-6, 400e-6, 400e-6,  400e-6, 400e-6 },
    { 40e-6,  40e-6,  40e-6,   40e-6,  40e-6  },
    { 4e-6,   4e-6,   4e-6,    4e-6,   4e-6   }};
  double vExpects[sourceSize][vforceSize] =  {
    { 1.75,   1,      0.5,    -0.5,   -0.75   },
    { 1.55,   2.3,    2.8,     3.31,   3.32    } };
  double resistors[rangeSize] = {
     50,
     500,
     5000,
     50000,
     500000 };
  double vmRanges[vforceSize] = 
    { 3.5,    3.5,    3.5,     3.5,    3.5    };
  const char* measPinGroups[sourceSize][rangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    "pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    "pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"}};
  const bool sources[sourceSize] = { true, false };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE };
  int measSamples[measSampleSize] = { 512, 1024 };
  int measSamplesChange[measSampleSize] = { 256, 128 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  PinML const pins("pgAll");

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID; 
  
  VI.SetTimeout(1.0); // 1 sec
  
  // Initialize Clamp/Force
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < rangeSize; ++rangeIdx) { 
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        double const iForce(iForces[sourceIdx][rangeIdx][forceIdx]);
        double const ifRange(ifRanges[rangeIdx][forceIdx]);

        // use for debugging
        if (getDebugBits() & DBG_IFVM) {
          std::cout << "\nIFVMTest: measPins = " << measPins
            << ", iForce = " << iForce
            << ", ifRange = " << ifRange
            << ", maxVClamp = " << MAX_VCLAMP
            << ", minVClamp = " << MIN_VCLAMP
            << ", source = " << source
            << ", resistor = " << resistors[rangeIdx]
            << std::endl;
        }

        // Clamp/Force setup
        VI.Force(
          measPins,
          VI_FORCE_I,
          iForce,
          ifRange,
          MAX_VCLAMP,
          MIN_VCLAMP);
        delayMgr.Wait(0.001);
        double const expectedVal(isSim() ? 0.0 : vExpects[sourceIdx][forceIdx]);
        double const resolutionVal(fabs(expectedVal) * percent);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
          MEASURE_METHOD const measMethod(measMethods[methodIdx]);
          VI.SetMeasureMethod(measMethod);
          CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

          for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
            for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
              // start measure
              VI.StartMeasure(
                measPins,
                VI_MEASURE_V,
                measModes[modeIdx],
                vmRanges[forceIdx],
                measSamples[sampleIdx],
                10e-6);
              CHECK_EQUAL(false, VI.Wait(measPins));

              FloatM1D Results;     
              FloatM ResultsM;
              UnsignedM1D UnsignedResults;

              // read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, UnsignedResults );
                VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);

                // use for debugging
                if (getDebugBits() & DBG_IFVM) {
                  int numPins(measPins.GetNumPins());
                  for (int i = 0; i < numPins; ++i) {
                    std::cout << "expect = " << expectedVal
                      << ", S1 meas = " <<  Results[SITE_1][i] 
                      << ", S2 meas = " <<  Results[SITE_2][i]
                      << ", S3 meas = " <<  Results[SITE_3][i] 
                      << ", S4 meas = " <<  Results[SITE_4][i]
                      << ", S5 meas = " <<  Results[SITE_5][i] 
                      << ", S6 meas = " <<  Results[SITE_6][i]
                      << ", S7 meas = " <<  Results[SITE_7][i] 
                      << ", S8 meas = " <<  Results[SITE_8][i]
                      << ", S9 meas = " <<  Results[SITE_9][i]
                      << std::endl;
                  }
              }

              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            } else {
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults );
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            // start auto measure
            VI.StartMeasure(measPins, VI_MEASURE_V, measModes[modeIdx]);
            CHECK_EQUAL(false, VI.Wait(measPins));

            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.ReadMeasureAverage(measPins, Results,utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            } else {
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            VI.SetMeasureSamples(measPins, measSamplesChange[sampleIdx]);
            CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(measPins));
         
            // start and read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.MeasureVAverage(measPins, Results ,utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            } else {
              FloatM2D ResultsM2D;
              VI.MeasureVSamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }
          }
        }
      }
      VI.Force(
        measPins,
        VI_FORCE_I,
        0.0,
        ifRanges[rangeIdx][forceIdx],
        MAX_VCLAMP,
        MIN_VCLAMP);
    }
  }
  }
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

// Test the Measure Rountines: force voltage and measure current with CPU trigger
#if ENABLE_VFIMTest
TEST(VFIMTest)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  // test using pinlist
  PinML const pins("pgAll");

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));

  enum { sourceSize = 2, rangeSize = 5, vforceSize = 8, measModeSize = 1, measSampleSize = 2, measMethodSize = 2 };
  double vForces[sourceSize][rangeSize][vforceSize]  = {
    {
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 }},
    {
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 }}
    };
  double imRanges[rangeSize][vforceSize] = {
    { 25e-3,  25e-3,  25e-3,  25e-3,  25e-3,  25e-3,  25e-3,  25e-3  },
    { 4e-3,   4e-3,   4e-3,   4e-3,   4e-3,   4e-3,   4e-3,   4e-3   },
    { 400e-6, 400e-6, 400e-6, 400e-6, 400e-6, 400e-6, 400e-6, 400e-6 },
    { 40e-6,  40e-6,  40e-6,  40e-6,  40e-6,  40e-6,  40e-6,  40e-6  },
    { 4e-6,   4e-6,   4e-6,   4e-6,   4e-6,   4e-6,   4e-6,   4e-6   }};
  double resistors[rangeSize] = {
    50,
    500,
    5000,
    50000,
    500000 };
  double vfRanges[vforceSize] =
    { 2.4,    2.4,    2.4,    2.4,    2.4,    2.4,    2.4,    2.4 };
  const char* measPinGroups[sourceSize][rangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    "pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    "pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"}};
  const bool sources[sourceSize] = { true, false };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE  };
  int measSamples[measSampleSize] = { 128, 512 };
  int measSamplesChange[measSampleSize] = { 256, 1024 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID;
 
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.SetTimeout(1.0); // 1 sec
  CHECK_EQUAL(1.0, VI.GetTimeout());

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < rangeSize; ++rangeIdx) { 
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);

      for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
        MEASURE_METHOD const measMethod(measMethods[methodIdx]);
        VI.SetMeasureMethod(measMethod);
        CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

        for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
          double const vForce(vForces[sourceIdx][rangeIdx][forceIdx]);
          double const imRange(imRanges[rangeIdx][forceIdx]);
          if (vForce <= -1.0 && imRanges[rangeIdx][forceIdx] >= 25e-3)
            continue;

          // use for debugging
          if (getDebugBits() & DBG_VFIM) {
            std::cout << "\nVFIMTest: measPins = " << measPins
              << ", vForce = " << vForce
              << ", imRange = " << imRange
              << ", source = " << source
              << ", resistor = " << resistors[rangeIdx] << std::endl;
          }

          // Clamp/Force setup
          VI.Force(measPins, VI_FORCE_V, vForce, vfRanges[forceIdx], MAX_ICLAMP, MIN_ICLAMP);
          delayMgr.Wait(0.001);
          double const expectedVal(isSim() ? 0.0 : (vForce/resistors[rangeIdx]));
          double const resolutionVal(fabs(expectedVal) * percent);
          VI.InitializeMeasure(measPins);

          for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
            for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
              // start measure
              VI.StartMeasure(
                measPins,
                VI_MEASURE_I,
                measModes[modeIdx],
                imRanges[rangeIdx][forceIdx],
                measSamples[sampleIdx],
                10e-6);
              CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(measPins));
              CHECK_EQUAL(false, VI.Wait(measPins));

              FloatM1D Results;     
              FloatM ResultsM;
              UnsignedM1D ResultsUnsigned;

              // read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(measPins));
                VI.ReadMeasureCount(measPins, ResultsUnsigned, utlVoidM1D);
                CHECK_EQUAL(1, ResultsUnsigned);
                VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);

                // use for debugging
              if (getDebugBits() & DBG_VFIM) {
                int numPins(measPins.GetNumPins());
                for (int i = 0; i < numPins; ++i) {
                  std::cout << "expect = " << expectedVal
                    << ", S1 meas = " <<  Results[SITE_1][i] 
                    << ", S2 meas = " <<  Results[SITE_2][i]
                    << ", S3 meas = " <<  Results[SITE_3][i] 
                    << ", S4 meas = " <<  Results[SITE_4][i]
                    << ", S5 meas = " <<  Results[SITE_5][i] 
                    << ", S6 meas = " <<  Results[SITE_6][i]
                    << ", S7 meas = " <<  Results[SITE_7][i] 
                    << ", S8 meas = " <<  Results[SITE_8][i]
                    << ", S9 meas = " <<  Results[SITE_9][i]
                    << std::endl;
                }
              }
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            } else {
              CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(measPins));
              VI.ReadMeasureCount(measPins, ResultsUnsigned, utlVoidM1D);
              CHECK_EQUAL(measSamples[sampleIdx], ResultsUnsigned);
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            // start auto measure
            VI.StartMeasure(measPins, VI_MEASURE_I, measModes[modeIdx]);
            CHECK_EQUAL(false, VI.Wait(measPins));
            // read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            }
            else {
              FloatM2D ResultsM2D;
              VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }

            // change measure samples
            VI.SetMeasureSamples(measPins, measSamplesChange[sampleIdx]);
            CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(measPins));
         
            // start and read measure
            if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
              VI.MeasureIAverage(measPins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results, resolutionVal);
            }
            else {
              FloatM2D ResultsM2D;
              VI.MeasureISamples(measPins, ResultsM2D, utlVoidM2D);
              CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
            }
          }
        }
        VI.Force(measPins, VI_FORCE_V, 0.0, vfRanges[forceIdx], MAX_ICLAMP);
      }
    }
  }
  }
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

// Test the Measure Rountines: force current and measure current with CPU trigger on P/N sides
#if ENABLE_IFIMTest
TEST(IFIMTest)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { sourceSize = 2, rangeSize = 5, vforceSize = 5, measModeSize = 1, measSampleSize = 2, measMethodSize = 2 };
  double iForces[sourceSize][rangeSize][vforceSize]  = {
    {
    { 22e-3,  20e-3,  10e-3,   -10e-3,  -20e-3  },
    { 3.5e-3, 2e-3,   1e-3,    -1e-3,   -2e-3   },
    { 350e-6, 200e-6, 100e-6,  -100e-6, -200e-6 },
    { 35e-6,  20e-6,  10e-6,   -10e-6,  -20e-6  },
    { 3.5e-6, 2e-6,   1e-6,    -1e-6,   -2e-6   }},
    {
    { 22e-3,  20e-3,  10e-3,   -10e-3,  -20e-3  },
    { 3.5e-3, 2e-3,   1e-3,    -1e-3,   -2e-3   },
    { 350e-6, 200e-6, 100e-6,  -100e-6, -200e-6 },
    { 35e-6,  20e-6,  10e-6,   -10e-6,  -20e-6  },
    { 3.5e-6, 2e-6,   1e-6,    -1e-6,   -2e-6   }}
    };
  double ifRanges[rangeSize][vforceSize] = {
    { 25e-3,  25e-3,  25e-3,   25e-3,  25e-3  },
    { 4e-3,   4e-3,   4e-3,    4e-3,   4e-3   },
    { 400e-6, 400e-6, 400e-6,  400e-6, 400e-6 },
    { 40e-6,  40e-6,  40e-6,   40e-6,  40e-6  },
    { 4e-6,   4e-6,   4e-6,    4e-6,   4e-6   }};
  double imRanges[rangeSize][vforceSize] = {
    { 25e-3,  25e-3,  25e-3,  25e-3,  25e-3  },
    { 4e-3,   4e-3,   4e-3,   4e-3,   4e-3   },
    { 400e-6, 400e-6, 400e-6, 400e-6, 400e-6 },
    { 40e-6,  40e-6,  40e-6,  40e-6,  40e-6  },
    { 4e-6,   4e-6,   4e-6,   4e-6,   4e-6   }};
  double resistors[rangeSize] = {
     50,
     500,
     5000,
     50000,
     500000 };
  const char* measPinGroups[sourceSize][rangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    "pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    "pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"}};
  const bool sources[sourceSize] = { true, false };

  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE };
  int measSamples[measSampleSize] = { 128, 512 };
  int measSamplesChange[measSampleSize] = { 256, 1024 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  PinML const pins("pgAll");

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID; 
	
  VI.SetTimeout(1.0); // 1 sec
	
  // Initialize Clamp/Force
  // Clamp/Force setup
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < rangeSize; ++rangeIdx) { 
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        double const iForce(iForces[sourceIdx][rangeIdx][forceIdx]);
        double const ifRange(ifRanges[rangeIdx][forceIdx]);

        // use for debugging
        if (getDebugBits() & DBG_IFIM) {
          std::cout << "\nIFIMTest: measPins = " << measPins
            << ", iForce = " << iForce
            << ", ifRange = " << ifRange
            << ", maxVClamp = " << MAX_VCLAMP
            << ", minVClamp = " << MIN_VCLAMP
            << ", source = " << source
            << ", resistor = " << resistors[rangeIdx]
            << std::endl;
        }
        // Clamp/Force setup
        VI.Force(
          measPins,
          VI_FORCE_I,
          iForce,
          ifRange,
          MAX_VCLAMP,
          MIN_VCLAMP);
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(measPins));
        delayMgr.Wait(0.001);
        double const expectedVal(isSim() ? 0.0 : iForce);
        double const resolutionVal(fabs(expectedVal) * percent);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
          MEASURE_METHOD const measMethod(measMethods[methodIdx]);
          VI.SetMeasureMethod(measMethod);
          CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

          for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
            for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
              // start measure
              VI.StartMeasure(
                measPins,
                VI_MEASURE_I,
                measModes[modeIdx],
                imRanges[rangeIdx][forceIdx],
                measSamples[sampleIdx],
                10e-6);
              CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(measPins));
              CHECK_EQUAL(false, VI.Wait(measPins));

              FloatM1D Results;     
              FloatM ResultsM;
              UnsignedM1D UnsignedResults;

              // read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(1, UnsignedResults);
                VI.ReadMeasureAverage(measPins, Results,  utlVoidM1D);

                // use for debugging
                if (getDebugBits() & DBG_IFIM) {
                  int numPins(measPins.GetNumPins());
                  for (int i = 0; i < numPins; ++i) {
                    std::cout << "expect = " << expectedVal
                      << ", S1 meas = " <<  Results[SITE_1][i]
                      << ", S2 meas = " <<  Results[SITE_2][i]
                      << ", S3 meas = " <<  Results[SITE_3][i]
                      << ", S4 meas = " <<  Results[SITE_4][i]
                      << ", S5 meas = " <<  Results[SITE_5][i]
                      << ", S6 meas = " <<  Results[SITE_6][i]
                      << ", S7 meas = " <<  Results[SITE_7][i]
                      << ", S8 meas = " <<  Results[SITE_8][i]
                      << ", S9 meas = " <<  Results[SITE_9][i]
                      << std::endl;
                  }
                }
                CHECK_CLOSE(expectedVal, Results, resolutionVal);
              } else {
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults);
                FloatM2D ResultsM2D;
                VI.ReadMeasureSamples(measPins, ResultsM2D, utlVoidM2D);
                CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
              }

              // start auto measure
              VI.StartMeasure(measPins, VI_MEASURE_I, measModes[modeIdx]);
              CHECK_EQUAL(false, VI.Wait(measPins));

              // read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                CHECK_CLOSE(expectedVal, Results, resolutionVal);
              } else {
                FloatM2D ResultsM2D;
                VI.ReadMeasureSamples(measPins, ResultsM2D,utlVoidM2D);
                CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
              }

              VI.SetMeasureSamples(measPins, measSamplesChange[sampleIdx]);
              CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(measPins));
         
              // start and read measure
              if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
                VI.MeasureIAverage(measPins, Results, utlVoidM1D);
                CHECK_CLOSE(expectedVal,Results , resolutionVal);
              } else {
                FloatM2D ResultsM2D;
                VI.MeasureISamples(measPins, ResultsM2D, utlVoidM2D);
                CHECK_CLOSE(expectedVal, ResultsM2D, resolutionVal);
              }
            }
          }
        }
        VI.Force(
          measPins,
          VI_FORCE_I,
          0.0,
          ifRanges[rangeIdx][forceIdx],
          MAX_VCLAMP,
          MIN_VCLAMP);
      }
    }
  }
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

// Test the miscellaneous routines
#if ENABLE_Miscellaneous
TEST(Miscellaneous)
{
  // run both on simulator and tester

  // test using UnsignedM
  PinML pins("pgAll");

  VI.SetTimeout(0.001);
  CHECK_EQUAL(0.001, VI.GetTimeout());
  CHECK_EQUAL(false, VI.Wait(pins));

  VI.SetTimeout(DEFAULT_TIMEOUT);
  CHECK_EQUAL(DEFAULT_TIMEOUT, VI.GetTimeout());
}
#endif

#if ENABLE_MSITE_FIMV
TEST(MSITE_FIMV)
{
  std::cout << "Running MSITE_FIMV ..." << std::endl;

  // smaller pin group is used for debugging
  PinML const forcePins("port1_T1p");
  PinML const measPins ("port1_R1p");
  PinML const bothPins ("port1_T1p + port1_R1p");

  enum { numSites = 9 };
  double forces[numSites] = { 0.5, 1.0, 1.1, 0.5, 1.0, 1.1, 0.5, 1.0, 1.1 };
  FloatM forceM;
  double const ifRange(IRANGE_4p096mA);
 
  double const resolutionVal(hwReadPct * MAX_VMEAS_RANGE); // 15% of voltage range
  Sites SaveSites = ActiveSites;
  int j=0;
  for(SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1, ++j) {
    SITE site = s1.GetValue(); 
    forceM[site] = forces[j];
    if (getDebugBits() & DBG_MSITE_FIMV)
      std::cout << "Site=" << site << " force=" << forceM[site] << std::endl;
  }
    
  VI.InitializeMeasure(bothPins);
  VI.SetMeasureSamples(bothPins, 5);

  VI.SetMeasureIRange(forcePins, MAX_IRANGE);
  VI.SetMeasureVRange(measPins, MAX_VMEAS_RANGE);
  
  VI.SetClampsI(forcePins, MAX_ICLAMP, MIN_ICLAMP);
  VI.SetClampsV(measPins, MAX_VCLAMP, MIN_VCLAMP);

  VI.ForceV(forcePins, forceM, MAX_VFORCE_RANGE);
  VI.ForceI(measPins, 1e-6, ifRange);
    
  VI.Connect(bothPins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(bothPins, VI_GATE_ON);
    
  TIME.Wait(1e-3);

  VI.SetMeasureMethod(MEASURE_PARALLEL);
  FloatM1D resultM1D;
  FloatM1D expectM1D(VI.GetForceV(forcePins));
  VI.MeasureVAverage(measPins, resultM1D, expectM1D);
  dbgPrintResults(measPins, resultM1D, VI_MEASURE_V, expectM1D, hwReadPct * expectM1D, DBG_MSITE_FIMV); 
  CHECK_CLOSE(expectM1D, resultM1D, hwReadPct * expectM1D);

  VI.StartMeasure(
    measPins,
    VI_MEASURE_V,
    VI_MEASURE_AVERAGE,
    MAX_VMEAS_RANGE,
    10,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(measPins));

  VI.ReadMeasureAverage(measPins, resultM1D, expectM1D);
  dbgPrintResults(measPins, resultM1D, VI_MEASURE_V, expectM1D, hwReadPct * expectM1D, DBG_MSITE_FIMV);
  CHECK_CLOSE(expectM1D, resultM1D, hwReadPct * expectM1D);

  VI.ForceV(forcePins, 0.0, MAX_VFORCE_RANGE);
  VI.ForceI(measPins, 0.0, IRANGE_25mA);
  VI.Gate(bothPins, VI_GATE_OFF_LOZ);
  VI.Disconnect(bothPins);
}
#endif

#if ENABLE_MSITE_FVMI
TEST(MSITE_FVMI)
{
  std::cout << "Running MSITE_FVMI ..." << std::endl;

  // smaller pin group is used for debugging
  PinML const forcePins("port1_T1p");
  PinML const measPins ("port1_R1p");
  PinML const bothPins ("port1_T1p + port1_R1p");

  enum { numSites = 9 };
  double forces[numSites] = { 400e-6, 5e-3, 1e-3, 400e-6, 5e-3, 1e-3, 400e-6, 5e-3, 1e-3 };
  double ranges[numSites] = { IRANGE_409p6uA, IRANGE_25mA, IRANGE_4p096mA, IRANGE_409p6uA, IRANGE_25mA, IRANGE_4p096mA, IRANGE_409p6uA, IRANGE_25mA, IRANGE_4p096mA };
  FloatM forceM;
  FloatM rangeM;
    
  unsigned int const numPins(measPins.GetNumPins());
  FloatM1D resolutionM1D(numPins);
  FloatM1D imExpectRangeM1D(numPins);
  Sites SaveSites = ActiveSites;
  int j=0;
  for(SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1, ++j) {
    SITE site = s1.GetValue(); 
    forceM[site] = forces[j];
    rangeM[site] = ranges[j];
    for (int i = 0; i < numPins; ++i) {
      resolutionM1D[site][i] = hwReadPct * rangeM[site]; // 15% of the current range
      imExpectRangeM1D[site][i] = rangeM[site];
    }
    if (getDebugBits() & DBG_MSITE_FVMI)
      cout << "Site=" << site << " force=" << forceM[site]
        << " forceRange=" << rangeM[site] << endl;
  }
    
  VI.InitializeMeasure(bothPins);
  VI.SetMeasureSamples(bothPins, 5);

  VI.SetMeasureVRange(forcePins, MAX_VFORCE_RANGE);
  VI.SetMeasureIRange(measPins, IRANGE_25mA);
  
  VI.SetClampsV(forcePins, MAX_VCLAMP, MIN_VCLAMP);
  VI.SetClampsI(measPins, MAX_ICLAMP, MIN_ICLAMP);

  VI.ForceI(forcePins, forceM, rangeM);
  VI.ForceV(measPins, 1e-6, MAX_VFORCE_RANGE);
    
    
  VI.Connect(bothPins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(bothPins, VI_GATE_ON);

  VI.SetMeasureIRange(measPins, rangeM);

  TIME.Wait(1e-3);

  VI.SetMeasureMethod(MEASURE_PARALLEL);
  FloatM1D resultM1D;
  FloatM1D expectM1D(-1 * VI.GetForceI(forcePins));
  FloatM1D ifExpectM1D(VI.GetForceI(forcePins));
  FloatM1D ifExpectRangeM1D(VI.GetMeasureIRange(forcePins));
  VI.MeasureIAverage(measPins, resultM1D, expectM1D);
  dbgPrintResults(measPins, resultM1D, VI_MEASURE_I, expectM1D, resolutionM1D, DBG_MSITE_FVMI); 
  CHECK_CLOSE(expectM1D, resultM1D, resolutionM1D);

  VI.InitializeMeasure(bothPins);

  VI.StartMeasure(
    measPins,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    rangeM,
    10,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(measPins));

  VI.ReadMeasureAverage(measPins, resultM1D, expectM1D);
  dbgPrintResults(measPins, resultM1D, VI_MEASURE_I, expectM1D, resolutionM1D, DBG_MSITE_FVMI);
  CHECK_CLOSE(expectM1D, resultM1D, resolutionM1D);

  VI.ForceI(forcePins, 0.0, IRANGE_25mA);
  VI.ForceV(measPins, 0.0, MAX_VFORCE_RANGE);
  VI.Gate(bothPins, VI_GATE_OFF_LOZ);
  VI.Disconnect(bothPins);
}
#endif

#if ENABLE_VFVMDCTest
TEST(VFVMDCTest) 
{
  if (getDebugBits() & DBG_DC)
    printf ("\nVFVM DC Test...\n");

  PinML pins("port1_T1p+port1_T1n");
  int   numPins = pins.GetNumPins();
    
  // Setup an initial condition
  VI.SetMeasureIRange (pins, 25e-3);
  VI.ForceV (pins, 0.0);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate (pins, VI_GATE_ON);

  double const vForce(1.75 V);
  double const highLimit(vForce + vForce * percent);
  double const lowLimit(vForce - vForce * percent);

  // Parameters: Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, 
  //             ClampMaxValue, ClampMinValue, HighLimit, LowLimit
  DCTEST.Setup (
    pins,
    VI_FORCE_V, 
    vForce,
    3 V, 
    VI_MEASURE_V,
    3 V,
    30 mA,
    -30 mA, 
    highLimit,
    lowLimit);

  // Test parallel:
  // Parameters: Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, 
  //             MeasureDelay, Average, Results, SimulatedValue
  FloatM1D measurements;
  DCTEST.Measure (
    pins,
    MEASURE_PARALLEL,
    OPTIMIZE_FOR_SPEED,
    VI_NO_BREAK, 
    0 sec,
    UTL_VOID,
    512,
    measurements,
    vForce);                  

  if (getDebugBits() & DBG_DC)
    IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(1.75 V), measurements);
  CHECK(measurements > DCTEST.GetLowLimits(pins) && 
  measurements < DCTEST.GetHighLimits(pins));

  // Test serial: 
  DCTEST.Measure (
    pins,
    MEASURE_SERIAL,
    OPTIMIZE_FOR_ACCURACY,
    VI_NO_BREAK, 
    0 sec,
    UTL_VOID,
    512,
    measurements,
    vForce);                  
	
  if (getDebugBits() & DBG_DC)
    IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(1.75 V), measurements);
  CHECK(measurements > DCTEST.GetLowLimits(pins) && measurements < DCTEST.GetHighLimits(pins));

  VI.Gate (pins, VI_GATE_OFF_LOZ);

  VI.Disconnect (pins);
  // Test the info structure parameters:
  DCTESTInfoStruct info = DCTEST.GetInfo (pins);
  CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
  CHECK(info.ForceTypes == VI_FORCE_V);
  CHECK(info.MeasureTypes == VI_MEASURE_V);
  CHECK(info.Sequence == VI_NO_BREAK);
  CHECK_CLOSE(1.75 V, info.ForceValues, 1 uV);
  CHECK_CLOSE(3 V, info.ForceRanges, 1 uV);
  CHECK_CLOSE(3 V, info.MeasureRanges, 1 uV);
  CHECK_CLOSE(-30 mA, info.ClampMinValues, 1 uA);
  CHECK_CLOSE(30 mA, info.ClampMaxValues, 1 uA);
  CHECK_CLOSE(0 sec, info.SettlingDelay, 1 usec);
  CHECK(info.MeasureDelays >= 0);
}
#endif
