//-----------------------------------------------------------------------------
// viHSI2xPpmuDaigEUTLIB.cpp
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
#include "UnisonDriver.h"
#include <dev/UTLDigitalSupport.h>

// Legacy Diamond includes
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class

#include <EVO_SyncReference.hxx>
#include <unit_test/LtxUtso.h>

#include "../hsi2x_ppmu.h"
#include "vi/diag/VIDiag.h"

#define ENABLE_Connect                          1
#define ENABLE_Force                            1 
#define ENABLE_VFVMTest                         1
#define ENABLE_MSITE_FIMV                       1
#define ENABLE_MSITE_FVMI                       1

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
    DBG_VFVM      = 0x0001, // dec = 1
    DBG_MSITE_FIMV= 0x0002, // dec = 2
    DBG_MSITE_FVMI= 0x0004, // dec = 4
  } DBG_FIELDS;

  int getDebugBits() {
    static char * debugStr(::getenv("DEBUG_BITS"));
    static int debug(debugStr == NULL ? 0 : atoi(debugStr));
    return debug;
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
      // test VIDIAG.ConnectDCV(PinML, path, mode)
      Breakpoint("Before_Connect");
      VIDIAG.ConnectDCV(pins, paths[pdx], modes[mdx]);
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
  VIDIAG.DisconnectDCV(pins);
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

  // test VIDIAG.ConnectDCV(PinM, path, mode) for multiple site values
  VIDIAG.ConnectDCV(pins, pathM1D, modeM1D);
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

  // test VIDIAG.ConnectDCV(PinM, path, mode) for multiple site values
  VIDIAG.ConnectDCV(pins, pathM1D, modeM1D);
  CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
  CHECK_EQUAL(expModeM1D, VI.GetConnectMode(pins));

  // test Disconnect to restore the pin's setup to default
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VIDIAG.DisconnectDCV(pins);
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
      VIDIAG.ForceVDCV(pins, force);
      CHECK_EQUAL(force, VI.GetForceV(pins));
      CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      CHECK_EQUAL(iclamps[0], VI.GetClampImax(pins));
      CHECK_EQUAL(-iclamps[0], VI.GetClampImin(pins));

      if (force > 0 && force <= 1.5) {
        VIDIAG.ForceVDCV(pins, -force);
        CHECK_EQUAL(-force, VI.GetForceV(pins));
        CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      }

      // Test ForceV(PinML, FloatM1D, FloatM1D)
      VI.SetClampsI (pins, iclamps[1], -iclamps[1]);
      VIDIAG.ForceVDCV(pins, force, range);
      CHECK_EQUAL(force, VI.GetForceV(pins));
      CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      CHECK_EQUAL(iclamps[1], VI.GetClampImax(pins));
      CHECK_EQUAL(-iclamps[1], VI.GetClampImin(pins));

      // since the force range is not symetrical, we only can test a negative
      // force if the force is bigger than 0 and less than or equal to 4.4.
      if (force > 0 && force <= 1.5) {
        VIDIAG.ForceVDCV(pins, -force, -force - 0.4);
        CHECK_EQUAL(-force, VI.GetForceV(pins));
        CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      }

      for (int idx = 0; idx < iclampLen; ++idx) {
	
        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
        VIDIAG.ForceDCV(pins, VI_FORCE_V, force, range, iclamps[idx]);
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_EQUAL(force, VI.GetForceV(pins));
        CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
        CHECK_EQUAL(iclamps[idx], VI.GetClampImax(pins));
        CHECK_EQUAL(-iclamps[idx], VI.GetClampImin(pins));

        for (int jdx = 0; jdx < iclampLen; ++jdx) {
          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
          VIDIAG.ForceDCV(pins, VI_FORCE_V, force, range, iclamps[jdx], -iclamps[jdx]);
          CHECK_EQUAL(force, VI.GetForceV(pins));
          CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
          CHECK_EQUAL(iclamps[jdx], VI.GetClampImax(pins));
          CHECK_EQUAL(-iclamps[jdx], VI.GetClampImin(pins));

          for (int kdx = 0; kdx < forceControlLen; ++kdx) {
            // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
            VIDIAG.ForceDCV(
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
          VIDIAG.ForceDCV(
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
    VIDIAG.ForceDCV(pins, VI_FORCE_V, 0.0, 3.5, iClamp);
    CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
    iClamp = 25e-3;
    VIDIAG.ForceDCV(pins, VI_FORCE_V, 0.0, 3.5, iClamp, -iClamp);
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
    VIDIAG.ForceVDCV(pins, vforceM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
    CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));
    VIDIAG.ForceVDCV(pins, DEFAULT_VOLTAGE); 

    // Test ForceV(PinML, FloatM1D, FloatM1D)
    VIDIAG.ForceVDCV(pins, vforceM1D, vrangeM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
    CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));
    VIDIAG.ForceVDCV(pins, DEFAULT_VOLTAGE, DEFAULT_VFORCE_RANGE);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
    VIDIAG.ForceDCV(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
    CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));
    VIDIAG.ForceDCV(pins, VI_FORCE_V, DEFAULT_VOLTAGE, DEFAULT_VFORCE_RANGE, DEFAULT_ICLAMP);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
    VIDIAG.ForceDCV(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D, -iclampM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(iclampM1D, VI.GetClampImax(pins));
    CHECK_EQUAL(-iclampM1D, VI.GetClampImin(pins));
    VIDIAG.ForceDCV(pins, VI_FORCE_V, DEFAULT_VOLTAGE, DEFAULT_VFORCE_RANGE, DEFAULT_ICLAMP);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
    VIDIAG.ForceDCV(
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
    int const irangeLen = 11;
    double iforces[irangeLen] =      
      {50e-9,       -50e-9,       2e-6,    0.8e-6,      -0.8e-6,      22e-6,   9e-6,        -9e-6,        240e-6,  3e-3,    24e-3};
    double irangeshw[irangeLen] =
      {4.096e-6,    -4.096e-6,    4.096e-6,40.96e-6,    -40.96e-6,    40.96e-6,409.6e-6,    -409.6e-6,    409.6e-6,4.096e-3,MAX_IRANGE};
    double expectForces[irangeLen] =
      {IMIN_4p096uA,-IMIN_4p096uA,2e-6,    IMIN_40p96uA,-IMIN_40p96uA,22e-6,   IMIN_409p6uA,-IMIN_409p6uA,240e-6,  3e-3,    24e-3};
    double expectRanges[irangeLen] =
      {4.096e-6,     4.096e-6,    4.096e-6,40.96e-6,     40.96e-6,    40.96e-6,409.6e-6,     409.6e-6,    409.6e-6,4.096e-3,MAX_IRANGE};
    for (int idx = 0; idx < irangeLen; ++idx) {
      double force = iforces[idx];
      double rangehw = irangeshw[idx];
      double expectForce = expectForces[idx];
      double expectRange = expectRanges[idx];
#if 0
      std::cout << "EUT: iforce=" << force
        << ", rangehw=" << rangehw
        << ", expectForce=" << expectForce
        << ", expectRange=" << expectRange
        << std::endl;
#endif

      // Test SetClampsV and ForceI(PinML, FloatM1D)
      VI.SetClampsV(pins, DEFAULT_MAX_VCLAMP, DEFAULT_MIN_VCLAMP);
      VIDIAG.ForceIDCV(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(DEFAULT_MAX_VCLAMP, VI.GetClampVmax(pins));
      CHECK_EQUAL(DEFAULT_MIN_VCLAMP, VI.GetClampVmin(pins));

      // Test SetClampsV and ForceI (PinML, FloatM1D)
      VI.SetClampsV(pins, 2.5, UTL_VOID);
      VIDIAG.ForceIDCV(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(2.5, VI.GetClampVmax(pins));
      CHECK_EQUAL(DEFAULT_MIN_VCLAMP, VI.GetClampVmin(pins));

      // Test SetClampsV and ForceI (PinML, FloatM1D)
      VI.SetClampsV(pins, UTL_VOID, -1.1);
      VIDIAG.ForceIDCV(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(2.5, VI.GetClampVmax(pins));
      CHECK_EQUAL(-1.1, VI.GetClampVmin(pins));

      // Test SetClampsV and ForceI (PinML, FloatM1D)
      VI.SetClampsV(pins, utlVoidM1D, utlVoidM1D);
      VIDIAG.ForceIDCV(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(2.5, VI.GetClampVmax(pins));
      CHECK_EQUAL(-1.1, VI.GetClampVmin(pins));

      if (force) { // no need to test -0, it is the same as 0
        VIDIAG.ForceIDCV(pins, -force, rangehw);
        CHECK_EQUAL(-expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      }
      for (int vdx = 1; --vdx >= 0;) { // inverse: no clampV restore
        int jdx = (vdx == 0 && idx == irangeLen - 2) ? irangeLen - 1 : idx;
        force = iforces[jdx];
        double const frange(force >= 0.0 ? (force + 10e-9) : (force - 10e-9));
        rangehw = irangeshw[jdx];
        double expectForce = expectForces[jdx];
        double expectRange = expectRanges[jdx];

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
        VIDIAG.ForceDCV(pins, VI_FORCE_I, force, rangehw, 1.0);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(1.0, VI.GetClampVmax(pins));
        CHECK_EQUAL(-1.0, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VIDIAG.ForceDCV(pins, VI_FORCE_I, force, rangehw, 0.9, -0.9);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.9, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.9, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VIDIAG.ForceDCV(pins, VI_FORCE_I, force, rangehw, 0.5, UTL_VOID);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.5, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.9, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VIDIAG.ForceDCV(pins, VI_FORCE_I, force, rangehw, UTL_VOID, -0.6);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.5, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.6, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VIDIAG.ForceDCV(pins, VI_FORCE_I, force, rangehw, UTL_VOID, UTL_VOID);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.5, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.6, VI.GetClampVmin(pins));

        for (int kdx = 0; kdx < forceControlLen; ++kdx) {
          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
          VIDIAG.ForceDCV(
            pins,
            VI_FORCE_I,
            force,
            rangehw, // current force range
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
    iExpectForceM1D[SITE_1] = 2.2e-6;
    iExpectForceM1D[SITE_2] = 25e-3;
    iExpectForceM1D[SITE_3] = 2.2e-6;
    iExpectForceM1D[SITE_4] = 25e-3;
    iExpectForceM1D[SITE_5] = 2.2e-6;
    iExpectForceM1D[SITE_6] = 25e-3;
    iExpectForceM1D[SITE_7] = 2.2e-6;
    iExpectForceM1D[SITE_8] = 25e-3;
    iExpectForceM1D[SITE_9] = 2.2e-6;

    iExpectRangeM1D[SITE_1] = 4.096e-6;
    iExpectRangeM1D[SITE_2] = MAX_IRANGE;
    iExpectRangeM1D[SITE_3] = 4.096e-6;
    iExpectRangeM1D[SITE_4] = MAX_IRANGE;
    iExpectRangeM1D[SITE_5] = 4.096e-6;
    iExpectRangeM1D[SITE_6] = MAX_IRANGE;
    iExpectRangeM1D[SITE_7] = 4.096e-6;
    iExpectRangeM1D[SITE_8] = MAX_IRANGE;
    iExpectRangeM1D[SITE_9] = 4.096e-6;
    VIForceControlS forceControl(VI_FORCE_APPLY);

    // Test ForceI(PinML, FloatM1D, FloatM1D)
    VI.SetClampsV(pins, vclampM1D, -vclampM1D);
    VIDIAG.ForceIDCV(pins, iforceM1D);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));
    VIDIAG.ForceIDCV(pins, DEFAULT_CURRENT);
    VI.SetClampsV(pins, vclampM1D, -vclampM1D);

    // Test ForceI(PinML, FloatM1D, FloatM1D)
    VIDIAG.ForceIDCV(pins, iforceM1D, irangeM1D);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
    VIDIAG.ForceIDCV(pins, DEFAULT_CURRENT, DEFAULT_IRANGE);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
    // Cannot test this VI statement since the vclamp is not symetrical
    //VIDIAG.ForceDCV(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampM1D);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
    VIDIAG.ForceDCV(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampM1D, -vclampM1D);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
    VIDIAG.ForceDCV(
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

  VIDIAG.ForceDCV(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VIDIAG.DisconnectDCV(pins);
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
  VIDIAG.ConnectDCV(pins, VI_TO_DUT, VI_MODE_LOCAL);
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
        VIDIAG.ForceDCV(measPins, VI_FORCE_V, vForce, vfRanges[forceIdx], MAX_ICLAMP);
        delayMgr.Wait(0.001);
        double const expectedVal(isSim() ? 0.0 : vForce);
        double const resolutionVal(fabs(expectedVal) * percent);
        VI.InitializeMeasure(measPins);

        for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
          for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
            // start measure
            VIDIAG.StartMeasureDCV(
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

            // start measure
            VIDIAG.StartMeasureDCV(
              measPins,
              VI_MEASURE_V,
              measModes[modeIdx],
              vmRanges[forceIdx],
              measSamples[sampleIdx],
              10e-6);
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
        VIDIAG.ForceDCV(measPins, VI_FORCE_V, 0.0, vfRanges[forceIdx], MAX_ICLAMP);
      }
    }
  }

  VIDIAG.DisconnectDCV(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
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
    
  VIDIAG.ConnectDCV(bothPins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(bothPins, VI_GATE_ON);
    
  TIME.Wait(1e-3);

  VI.SetMeasureMethod(MEASURE_PARALLEL);
  FloatM1D resultM1D;
  FloatM1D expectM1D(VI.GetForceV(forcePins));
  VI.MeasureVAverage(measPins, resultM1D, expectM1D);
  dbgPrintResults(measPins, resultM1D, VI_MEASURE_V, expectM1D, hwReadPct * expectM1D, DBG_MSITE_FIMV); 
  CHECK_CLOSE(expectM1D, resultM1D, hwReadPct * expectM1D);

  VIDIAG.StartMeasureDCV(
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
  VIDIAG.DisconnectDCV(bothPins);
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
  unsigned int samples[numSites] = { 10, 5, 15, 10, 5, 15, 10, 5, 15 };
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
    
    
  VIDIAG.ConnectDCV(bothPins, VI_TO_DUT, VI_MODE_LOCAL);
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

  VI.SetMeasureIRange(measPins, 25e-3);

  VIDIAG.StartMeasureDCV(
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
  VIDIAG.DisconnectDCV(bothPins);
}
#endif
