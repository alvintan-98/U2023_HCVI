/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit tests all the ganged functionality of the MATRIX VI1 driver.

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "XDB/Phoenix/derived/registers/PHX_VI1.h"
#include <iomanip>

#define TEST_LoadBoardCheck
#define TEST_DEFAULTS
#define TEST_VI_CONNECT_MATRIX_GANG

using namespace LTXC;

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  double gangMultiplier(1.0);
  double const ACC_LS(0.25); // 25%
  double const ACC_RS(0.15); // 15%
  double const DELAY_GATE_OFF(0.5 msec);

  bool isEut() {
    static bool isEut(SYS.GetProgramFileName().Length() == 0);
    return isEut;
  }
  const bool isVTAP(Core::TesterBusIf().getSystemTypeName() == "VTAP");  // VTAP is the internal name for DxV systems
  const bool isPHX(!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix

  int isDebug() {
    static int debug(0);
    static bool first(true);
    if ( first ) {
      first = false;
      char *tmp = getenv("VI1_DEBUG");
      if ( NULL != tmp ) {
        debug = ('\0' == *tmp) ? 1 : strtol(tmp, 0, 10);
      }
    }
    return debug;
  }

  void Breakpoint(const char* BPName, std::string const &udata = "") {
    if (RunTime.BreakpointActive(BPName)) {
      StringS UserStr = "At Breakpoint: ";
      UserStr += BPName;
      if (!udata.empty()) {
        UserStr += " - ";
        UserStr += udata.c_str();
      }
      RunTime.Breakpoint(BPName, UserStr);
    }
  }

  void testHeader(std::string const &str, bool isSkip = false) {
    static char const padding[] = "********************";
    // : "----------");
    std::cout << "\n" << padding << " ";
    if (isSkip)
      std::cout << "Skipping ";
    std::cout << str << " " << padding << std::endl;
  }

#define TestHeader(str, isSkip) \
  if (isSkip) {                 \
    testHeader(str, true);      \
    return;                     \
  }                             \
  testHeader(str);

  void subTestHeader(std::string const &str) {
    static char const padding[] = "----------";
    std::cout << padding << " " << str << " " << padding << std::endl;
  }

  void printDebugMeas(FloatM const &result, FloatS const &vForce, double rExpected, double rResolution) {
    std::cout<<"\t Current="<<std::setw(8)<<result<<" \t expected="<<vForce / rExpected
             <<"A\n\t Load   ="<<std::setw(8)<<vForce / result<<"ohm\t expected="<<rExpected<<"ohm +/-"<<rResolution<<std::endl;
  }

  void processEvent(UTL_DRIVER_EVENT event) {
    static UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
    dvrMgr->GetDriver("system_phx")->ProcessEvent(event);
    dvrMgr->GetDriver("vi1_mtx")   ->ProcessEvent(event);
    dvrMgr->GetDriver("vi1_tmu")   ->ProcessEvent(event);
    dvrMgr->GetDriver("vi1")       ->ProcessEvent(event);
  }

  bool findSubStr(char const *s1, char const *s2) {
    char c, match(*s2++);
    while ((c = *s1++) && (c != match));
    if (c != 0)
      while ((c = *s1++) && (match = *s2++) && (match == c));      
    return (match == 0) && (c != 0);
  }

  std::string const &findMtxRlyName(Core::Resource const &rsrc) {
    std::vector<const Core::ResourceId*> rIds;
    Core::ResourceManager::Reference().findIntersectingResources(rsrc, rIds);
    for(int i(0); i< rIds.size(); ++i)
      if (findSubStr(rIds[i]->getName().c_str(), ".MtxHw_C"))
        return rIds[i]->getName();
    return rsrc.getName();
  }

  void printMtxSetting(Core::HWContext &hwc, PinML const &pins, std::string const &what) {
    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    Core::Resource const &ipinRsrc(ipins.GetFilteredTesterBusResource());
    std::cout<<"    MtxSetup for: "<<what<<" : "<<ipinRsrc;
    Core::Register &reg(hwc.getRegister());
    int  slotNum( -1 );
    for (Core::SlotRsrcIter sItr(ipinRsrc); !sItr.atEnd(); ++sItr) {
      Core::RegisterBus *rbus(sItr.getInstrument().getBus().findRegisterBus("MatrixBus"));
      if (!rbus) {
        std::cout<<" No Matrix for slot:"<<sItr.getSlotId()<<std::endl;
        continue;
      }
      if (sItr.getSlotId() != slotNum)
        std::cout << std::endl;

      slotNum = sItr.getSlotId();
      Core::SitelessHwResource mtxRsrcs(rbus->getRsrcId());
      unsigned int aval(0);
      for (Core::RsrcItemIter rItr(mtxRsrcs); !rItr.atEnd(); ++rItr) {
        reg.setResource(*rItr);
        unsigned int rval(reg.read(PHX_VI1x::SPIBUS::SMTX::RLY));
        aval |= rval;
        if (rval != 0) {
          std::cout << "\t  " << std::setfill(' ') << std::left << std::setw(20)<<findMtxRlyName(*rItr) << "\t RLY=0x" << std::hex 
                    << std::setfill('0') << std::setw(2) << rval << std::setfill(' ')<<std::setw(0) << std::right <<std::dec << "=";
          if (MATRIX_PATH_ALTB_HF & rval) std::cout << 'B';
          if (MATRIX_PATH_ALTA_HF & rval) std::cout << 'A';
          if (MATRIX_PATH_D_HF & rval) std::cout << 'd';
          if (MATRIX_PATH_C_HF & rval) std::cout << 'c';
          if (MATRIX_PATH_B_HF & rval) std::cout << 'b';
          if (MATRIX_PATH_A_HF & rval) std::cout << 'a';
          std::cout << std::endl;
        }
      }
      if (!aval)
        std::cout << "\t  ==>> No Matrix programming for slot: " << sItr.getSlotId() << " <<== " << std::endl;
    }
    std::cout<<std::endl;
  }
}

#ifdef TEST_LoadBoardCheck
//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
  if ( isVTAP )
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1706, 0, 100))); // SQA DxV fixture
  else if ( isPHX )
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1505, 0, 100))); // CCTest load board
  else
    UT_LoadBoardInfo();  // print installed load board
}
#endif

//--------------------------------------------------------------------------------------
TEST(Setup)
{
  // run both on simulator and tester
  Expression expr(Expression::Find("GangMultiplier"));
  if (!expr.Valid()) {
    std::cout << "\nTesting in non-ganged mode." << std::endl;
  }
  else {
    // retrieve gangMultiplier
    gangMultiplier = expr.GetFloatValue().GetScalarValue();
    std::cout << "\nTesting in ";
    if (gangMultiplier < 2)
      std::cout << "non-ganged";
    else
      std::cout << "gang by " << static_cast<int>(gangMultiplier);
    std::cout << " mode." << std::endl;
  }
  Breakpoint("SetupGang");
}

// Test the default property values
#ifdef TEST_DEFAULTS
TEST(Defaults)
{
  // run both on simulator and tester
  // run on tester to exercise init/sot/eot code accessing hw
  testHeader("Defaults");

  PinML allPins("allPinsGang");
  for (int cnt(0); cnt < 3; ++cnt) {
    switch (cnt) {
    case 0: processEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD); break;
    case 1: processEvent(UTL_DRIVER_EVENT_PROGRAM_START); break;
    case 2: processEvent(UTL_DRIVER_EVENT_END_OF_TEST); break;
    default: break;
    }
    CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(allPins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(allPins, MATRIX_MODE_SENSE_ONLY));
  }
  // perform all tests in sot state 
  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);
}
#endif

#ifdef TEST_VI_CONNECT_MATRIX_GANG
namespace {
  struct Setup { // compiler in C6 (pre c++0x) does not support local type as template param
    std::string sense;
    VIConnectModeM viMode;
    MatrixConnectModeM mtxMode;
    double accuracy;
  };
}

TEST(TestViConnectMatrixGang)
{
  // run with ganged and on HUT only
  TestHeader("TestViConnectMatrixGang", isEut() || gangMultiplier != 2.0);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  PinML allpins("allPinsGang");
  PinM pinGang1a("pinGang1a");
  PinM pinGang1b("pinGang1b");
  PinM pinGang1c("pinGang1c");
  PinM pinGang1d("pinGang1d");

  // test all different mux permutations of abcd ports
  // warning: sharkfin fb connect 1_alt port to 2_alt thus cannot test alt ports in ganged mode

  subTestHeader("Disconnect all");
  VI.Gate(allpins, VI_GATE_OFF_LOZ);
  MATRIX.Disconnect(allpins, true); // Open all.
  VI.Disconnect(allpins);
  if (isDebug())
    printMtxSetting(hwc, allpins, "AllDisconnect");
  CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
  CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
  FloatS vForceM(1.0);
  FloatS vRangeM(2.0);
  enum {p1a = 0, p1b, p1c, p1d};
  FloatS1D iLoadS1D(allpins.GetNumPins(), 50.0); // p1a,p1c,p1d
  iLoadS1D[p1b] = 100.0; // p1b
  // expected current for all mux permutations tests are between 20mA to 70mA,
  // thus use a single ci/mi/mirange for all tests
  FloatM iClampsM(0.07 * 1.3); // ci = mi +30%
  FloatM result;
  if (isDebug())
    std::cout << "\t Loads  : " << iLoadS1D << std::endl;

  VI.SetClampsI(pinGang1a, iClampsM);
  VI.SetMeasureSamples(pinGang1a, 20);
  VI.SetMeasureDelay(pinGang1a, 100e-6);
  VI.SetMeasureFilter(pinGang1a, VI_FILTER_LOW_PASS, 5000.0);
  VI.SetMeasureIRange(pinGang1a, iClampsM); // use ci as mi to ensure same irange
  VI.ForceV(pinGang1a, vForceM, vRangeM);

  ConnectStateM1D connectM1DOff(allpins.GetNumPins(), CONNECT_OFF);
  std::vector<Setup> const setup = {{"Remote Sense", VI_MODE_REMOTE, MATRIX_MODE_TRACKING  , ACC_RS},
                                    {" Local Sense", VI_MODE_LOCAL , MATRIX_MODE_FORCE_ONLY, ACC_LS}};
  for (auto itr(setup.begin()), iEnd(setup.end()); itr != iEnd; ++itr) {
    auto const &setup(*itr);
    std::string hdr("1a " + setup.sense);
    subTestHeader(hdr);
    VI.Connect(pinGang1a, VI_TO_DUT, setup.viMode);
    VI.Gate(pinGang1a, VI_GATE_ON);
    ConnectStateM1D connectM1Dexp(allpins.GetNumPins(), CONNECT_OFF);
    ConnectStateM1D &connectSM1Dexp((setup.viMode == VI_MODE_REMOTE) ? connectM1Dexp : connectM1DOff);
    connectM1Dexp.SetValue(p1a, CONNECT_ON);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(connectM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectSM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
    double rExpected(iLoadS1D[p1a]);
    double rResolution(rExpected * setup.accuracy);
    TIME.Wait(1 msec);
    VI.MeasureIAverage(pinGang1a, result, vForceM / rExpected); // SPR172261. HACK: bad 1st sample (per pin) at first run (after load), not time dependent
    VI.MeasureIAverage(pinGang1a, result, vForceM / rExpected);
    printDebugMeas(result, vForceM, rExpected, rResolution);
    CHECK_CLOSE(rExpected, vForceM / result, rResolution);

    hdr = "1ab " + setup.sense;
    subTestHeader(hdr);
    VI.Gate(pinGang1a, VI_GATE_OFF_LOZ);
    TIME.Wait(DELAY_GATE_OFF);
    MATRIX.Connect(pinGang1b, pinGang1a, true, setup.mtxMode);
    VI.Gate(pinGang1a, VI_GATE_ON);
    connectM1Dexp.SetValue(p1b, CONNECT_ON);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(connectM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectSM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
    rExpected = 1.0 / ((1.0 / iLoadS1D[p1a]) + (1.0 / iLoadS1D[p1b]));
    rResolution = rExpected * setup.accuracy;
    TIME.Wait(1 msec);
    VI.MeasureIAverage(pinGang1a, result, vForceM / rExpected);
    printDebugMeas(result, vForceM, rExpected, rResolution);
    CHECK_CLOSE(rExpected, vForceM / result, rResolution);

    hdr = "1abc " + setup.sense;
    subTestHeader(hdr);
    VI.Gate(pinGang1a, VI_GATE_OFF_LOZ);
    TIME.Wait(DELAY_GATE_OFF);
    MATRIX.Connect(pinGang1a, pinGang1c, true, setup.mtxMode);
    VI.Gate(pinGang1a, VI_GATE_ON);
    connectM1Dexp.SetValue(p1c, CONNECT_ON);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(connectM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectSM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
    rExpected = 1.0 / ((1.0 / iLoadS1D[p1a]) + (1.0 / iLoadS1D[p1b]) + (1.0 / iLoadS1D[p1c]));
    rResolution= rExpected * setup.accuracy;
    TIME.Wait(1 msec);
    VI.MeasureIAverage( pinGang1a, result, vForceM / rExpected);
    printDebugMeas(result, vForceM, rExpected, rResolution);
    CHECK_CLOSE(rExpected, vForceM / result, rResolution);

    hdr = "1bc " + setup.sense;
    subTestHeader(hdr);
    VI.Gate(pinGang1a, VI_GATE_OFF_LOZ);
    TIME.Wait(DELAY_GATE_OFF);
    MATRIX.Disconnect(pinGang1a, false, setup.mtxMode); // Open pinGang1a (pinGang1c still overlayed on pinGang1b)
    VI.Gate(pinGang1a, VI_GATE_ON);
    connectM1Dexp.SetValue(p1a, CONNECT_OFF);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(connectM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectSM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
    rExpected = 1.0 / ((1.0 / iLoadS1D[p1b]) + (1.0 / iLoadS1D[p1c]));
    rResolution= rExpected * setup.accuracy;
    TIME.Wait(1 msec);
    VI.MeasureIAverage( pinGang1a, result, vForceM / rExpected);
    printDebugMeas(result, vForceM, rExpected, rResolution);
    CHECK_CLOSE(rExpected, vForceM / result, rResolution);

    hdr = "1ac " + setup.sense;
    subTestHeader(hdr);
    VI.Gate(pinGang1a, VI_GATE_OFF_LOZ);
    TIME.Wait(DELAY_GATE_OFF);
    MATRIX.Connect(pinGang1c, pinGang1a, false, setup.mtxMode); // overlay pinGang1a and pinGang1c; Open pinGang1b
    VI.Gate(pinGang1a, VI_GATE_ON);
    connectM1Dexp.SetValue(p1a, CONNECT_ON);
    connectM1Dexp.SetValue(p1b, CONNECT_OFF);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(connectM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectSM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
    rExpected = 1.0 / ((1.0 / iLoadS1D[p1a]) + (1.0 / iLoadS1D[p1c]));
    rResolution= rExpected * setup.accuracy;
    TIME.Wait(1 msec);
    VI.MeasureIAverage(pinGang1a, result, vForceM / rExpected);
    printDebugMeas(result, vForceM, rExpected, rResolution);
    CHECK_CLOSE(rExpected, vForceM / result, rResolution);

    hdr = "1acd " + setup.sense;
    subTestHeader(hdr);
    VI.Gate(pinGang1a, VI_GATE_OFF_LOZ);
    TIME.Wait(DELAY_GATE_OFF);
    MATRIX.Connect(pinGang1c, pinGang1d, true, setup.mtxMode); // overlay pinGang1a, pinGang1c and pinGang1d
    VI.Gate(pinGang1a, VI_GATE_ON);
    connectM1Dexp.SetValue(p1d, CONNECT_ON);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(connectM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectSM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
    rExpected = 1.0 / ((1.0 / iLoadS1D[p1a]) + (1.0 / iLoadS1D[p1c]) + (1.0 / iLoadS1D[p1d]));
    rResolution= rExpected * setup.accuracy;
    TIME.Wait(1 msec);
    VI.MeasureIAverage(pinGang1a, result, vForceM / rExpected);
    printDebugMeas(result, vForceM, rExpected, rResolution);
    CHECK_CLOSE(rExpected, vForceM / result, rResolution);

    hdr = "1cd " + setup.sense;
    subTestHeader(hdr);
    VI.Gate(pinGang1a, VI_GATE_OFF_LOZ);
    TIME.Wait(DELAY_GATE_OFF);
    MATRIX.Disconnect(pinGang1a, false, setup.mtxMode); // Open pinGang1a (pinGang1c still overlayed on pinGang1d)
    VI.Gate(pinGang1a, VI_GATE_ON);
    connectM1Dexp.SetValue(p1a, CONNECT_OFF);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(connectM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectSM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
    rExpected = 1.0 / ((1.0 / iLoadS1D[p1c]) + (1.0 / iLoadS1D[p1d]));
    rResolution= rExpected * setup.accuracy;
    TIME.Wait(1 msec);
    VI.MeasureIAverage(pinGang1a, result, vForceM / rExpected);
    printDebugMeas(result, vForceM, rExpected, rResolution);
    CHECK_CLOSE(rExpected, vForceM / result, rResolution);

    hdr = "1bcd " + setup.sense;
    subTestHeader(hdr);
    VI.Gate(pinGang1a, VI_GATE_OFF_LOZ);
    TIME.Wait(DELAY_GATE_OFF);
    MATRIX.Connect(pinGang1b, setup.mtxMode); // overlay pinGang1b, pinGang1c and pinGang1d
    VI.Gate(pinGang1a, VI_GATE_ON);
    connectM1Dexp.SetValue(p1b, CONNECT_ON);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(connectM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectSM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
    rExpected = 1.0 / ((1.0 / iLoadS1D[p1b]) + (1.0 / iLoadS1D[p1c]) + (1.0 / iLoadS1D[p1d]));
    rResolution= rExpected * setup.accuracy;
    TIME.Wait(1 msec);
    VI.MeasureIAverage(pinGang1a, result, vForceM / rExpected);
    printDebugMeas(result, vForceM, rExpected, rResolution);
    CHECK_CLOSE(rExpected, vForceM / result, rResolution);

    hdr = "1abcd " + setup.sense;
    subTestHeader(hdr);
    VI.Gate(pinGang1a, VI_GATE_OFF_LOZ);
    TIME.Wait(DELAY_GATE_OFF);
    MATRIX.Connect(pinGang1a, setup.mtxMode); // overlay pinGang1a, pinGang1b, pinGang1c and pinGang1d
    VI.Gate(pinGang1a, VI_GATE_ON);
    connectM1Dexp.SetValue(p1a, CONNECT_ON);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(connectM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectSM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
    rExpected = 1.0 / ((1.0 / iLoadS1D[p1a]) + (1.0 / iLoadS1D[p1b]) + (1.0 / iLoadS1D[p1c]) + (1.0 / iLoadS1D[p1d]));
    rResolution= rExpected * setup.accuracy;
    TIME.Wait(1 msec);
    VI.MeasureIAverage(pinGang1a, result, vForceM / rExpected);
    printDebugMeas(result, vForceM, rExpected, rResolution);
    CHECK_CLOSE(rExpected, vForceM / result, rResolution);

    hdr = "1bd " + setup.sense;
    subTestHeader(hdr);
    VI.Gate(pinGang1a, VI_GATE_OFF_LOZ);
    TIME.Wait(DELAY_GATE_OFF);
    MATRIX.Connect(pinGang1b, pinGang1d, false, setup.mtxMode); // overlay pinGang1b and pinGang1d; Open pinGang1a and pinGang1c
    VI.Gate(pinGang1a, VI_GATE_ON);
    connectM1Dexp.SetValue(p1a, CONNECT_OFF);
    connectM1Dexp.SetValue(p1c, CONNECT_OFF);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(connectM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectSM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
    rExpected = 1.0 / ((1.0 / iLoadS1D[p1b]) + (1.0 / iLoadS1D[p1d]));
    rResolution= rExpected * setup.accuracy;
    TIME.Wait(1 msec);
    VI.MeasureIAverage(pinGang1a, result, vForceM / rExpected);
    printDebugMeas(result, vForceM, rExpected, rResolution);
    CHECK_CLOSE(rExpected, vForceM / result, rResolution);

    hdr = "1abd " + setup.sense;
    subTestHeader(hdr);
    VI.Gate(pinGang1a, VI_GATE_OFF_LOZ);
    TIME.Wait(DELAY_GATE_OFF);
    MATRIX.Connect(pinGang1a, setup.mtxMode); // overlay pinGang1a, pinGang1b and pinGang1d
    VI.Gate(pinGang1a, VI_GATE_ON);
    connectM1Dexp.SetValue(p1a, CONNECT_ON);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(connectM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectSM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
    rExpected = 1.0 / ((1.0 / iLoadS1D[p1a]) + (1.0 / iLoadS1D[p1b]) + (1.0 / iLoadS1D[p1d]));
    rResolution= rExpected * setup.accuracy;
    TIME.Wait(1 msec);
    VI.MeasureIAverage(pinGang1a, result, vForceM / rExpected);
    printDebugMeas(result, vForceM, rExpected, rResolution);
    CHECK_CLOSE(rExpected, vForceM / result, rResolution);

    hdr = "1ad " + setup.sense;
    subTestHeader(hdr);
    VI.Gate(pinGang1a, VI_GATE_OFF_LOZ);
    TIME.Wait(DELAY_GATE_OFF);
    MATRIX.Disconnect(pinGang1b, false, setup.mtxMode); // Open pinGang1b (pinGang1d still overlayed on pinGang1a)
    VI.Gate(pinGang1a, VI_GATE_ON);
    connectM1Dexp.SetValue(p1b, CONNECT_OFF);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(connectM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(connectSM1Dexp, MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
    rExpected = 1.0 / ((1.0 / iLoadS1D[p1a]) + (1.0 / iLoadS1D[p1d]));
    rResolution= rExpected * setup.accuracy;
    TIME.Wait(1 msec);
    VI.MeasureIAverage( pinGang1a, result, vForceM / rExpected);
    printDebugMeas(result, vForceM, rExpected, rResolution);
    CHECK_CLOSE(rExpected, vForceM / result, rResolution);

    hdr = "Disconnect " + setup.sense;
    subTestHeader(hdr);
    VI.Gate(pinGang1a, VI_GATE_OFF_LOZ);
    TIME.Wait(DELAY_GATE_OFF);
    MATRIX.Disconnect(allpins, true);
    if (isDebug())
      printMtxSetting(hwc, allpins, hdr);
    CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(allpins, MATRIX_MODE_FORCE_ONLY));
    CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(allpins, MATRIX_MODE_SENSE_ONLY));
    Breakpoint("ViConnectMatrix", hdr);
  }

  VI.ForceV(allpins, 0.0);
  VI.Disconnect(allpins);
}
#endif

