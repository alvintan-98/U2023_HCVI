/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------
// viHcviSharkfinHUTLib.cpp
// The HUT is supposed to pass without calibration. All HUT Tests are intentionally bypassing cal.
//-----------------------------------------------------------------------------

#include "../viHcviUT.h"
#include "vi/support/hcvi/idriver/calConnect.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include "XDB/Phoenix/derived/registers/SDU.h"
#include <sys/utsname.h>

using namespace LTXC;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;
using namespace HCVI_VI_UT;

namespace {
  // configuration
  constexpr unsigned PHX_HCVI_PN(2046);

  double measPrecision(0.0);
  int loopNo(0); // shall be modified by the non-skippable test

  const PinM pin1a("pin1a");
  const PinM pin1b("pin1b");
  const PinM pin2a("pin2a");
  const PinM pin2b("pin2b");
  const PinM pin1ab("pin1ab");
  const PinM pin2ab("pin2ab");
  const PinML pinsA("allViA");
  const PinML pinsB("allViB");

  // TODO: need implementation
  // HCVISharkfin sharkfinObj(false);

  bool isDMDx()
  {
    static bool isDMDxMode(false);
    static bool done(false);
    if (!done) {
      done = true;
      std::string const& tester_type(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
      if (tester_type == "PHX")
        isDMDxMode = true;
    }
    return isDMDxMode;
  }

  bool isDxV()
  {
    static bool isDxVMode(false);
    static bool done(false);
    if (!done) {
      done = true;
      isDxVMode =  (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP");
    }
    return isDxVMode;
  }

  Core::Resource getAllHCVIResources()
  {
    return Core::Resource(PHX_HCVI::UTL_HWTYPE_HCVI);
  }

  void disableCalBypass()
  {
    using namespace LTXC::Core;
    Core::HWContext &hwc(HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource hcviRsrc(getAllHCVIResources());
    for (Core::SegmentRsrcIter segItr(hcviRsrc); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      reg.write(DIG_CSR, DIG_CSR_CAL_BYPASS_WE /*| (0 << DIG_CSR_CAL_BYPASS_OFFSET)*/);
    }
  }

  // Display a subset of /proc/meminfo entries
  // To see the description of each entry: > man proc
  void PrintMemInfo(bool isPrintAll = false)
  {
    IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

    // The set of /proc/meminfo entries that are normally displayed
    std::set<std::string> meminfoDisplay = { "MemTotal", "MemFree", "MemAvailable", "SwapCached", "SwapTotal", "SwapFree", "Shmem" };

    std::string line;
    const char *filename("/proc/meminfo");
    std::ifstream myfile(filename);
    if (myfile.is_open()) {
      VERBOSE_TEXT(std::cout << std::endl);
      VERBOSE_TEXT(std::cout << "Parsing file \"" << filename << "\"" << std::endl);
      while (getline(myfile, line)) {
        const std::size_t endOfName = line.find(":");
        const std::string name = line.substr(0, endOfName);
        if (isPrintAll) {
          VERBOSE_TEXT(std::cout << line << std::endl);
        }
        else {
          if(meminfoDisplay.find(name) != meminfoDisplay.end()) {
            VERBOSE_TEXT(std::cout << line << std::endl);
          }
        }
      }
      myfile.close();
    } else {
      CHECK(false);
      VERBOSE_TEXT(std::cout << std::endl);
      VERBOSE_TEXT(std::cout << "PrintMemInfo was unable to open file \"" << filename << "\"" << std::endl);
    }
    VERBOSE_TEXT(std::cout << std::endl);
  }
}

//------------------------------------------------------------------------------
// Must be first test and cannot be by-passed.
//------------------------------------------------------------------------------
TEST(InitializeAdapterBoard)
{
  PrintTestName(true);
  UT_LoadBoardInfo(); // display load board info; no pass/fail needed

  static int verboseLvl(-1);
  if (verboseLvl != verboseLevel()) {
    verboseLvl = verboseLevel();
    std::cout << "Verbose Level = " << verboseLvl << std::endl;
  }
  // TODO: enable if sharkinObj works
  // bool enableSharkfinTrace(false);
  // if (verboseLvl >= 5) {
  //   enableSharkfinTrace = true;
  // }

  loopNo += 1;
  std::cout << "\n###################### Loop " << std::setw(3) << loopNo << " ################################" << std::endl;
  if (1 == loopNo) {
    time_t tm(time(NULL));
    struct utsname uts;
    uname(&uts);
    char hostName[HOST_NAME_MAX] = "Unknown";
    char userName[LOGIN_NAME_MAX] = "Unknown";
    gethostname(hostName, HOST_NAME_MAX);
    getlogin_r(userName, LOGIN_NAME_MAX);
    std::cout <<   "Date          = " << asctime(localtime(&tm))
              <<   "Build         = " << getenv("TARGET_NAME")
              << "\nSystem        = " << uts.sysname << " " << uts.release
              << "\nHost          = " << hostName
              << "\nUser          = " << userName
              << "\nSimulator     = " << (isSim() ? "true" : "false") << std::endl;

    const int minSlot(0);
    int maxSlot(0);
    BoolS slot62Valid(false);
    SYS.TesterBoardInfo(TESTHEAD_CRATE, 62, slot62Valid);
    maxSlot = slot62Valid ? 61 : 29; // 1 bucket or 2 bucket max slots

    int hcviCount(0);
    for (int slot(minSlot); slot <= maxSlot; ++slot ) {
      BoolS slotValid(false);
      const BoardInfoStruct brdInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, slotValid);
      if (slotValid) {
        if (isDMDx() || isDxV()) {
          if (brdInfo.PartNumber == PHX_HCVI_PN) {
            ++hcviCount;
          }
        }
      }
    }
    std::cout << "Number of HCVI boards: " << hcviCount << std::endl;

    StringS adapterBoardS;
    if (isDxV()) {
      adapterBoardS = "AdapterBoard_hcvi_Sharkfin_onDxV";
    } else {
      adapterBoardS = "AdapterBoard_hcvi_Sharkfin_onDmdx";
    }

    Adapterboard adapterBoard(adapterBoardS);
    if (adapterBoard.Valid()) {
      BaseSymbol *symb = TR_FindSymbol((const char *)adapterBoardS);
      if (symb != NULL) {
          EV_CURTP -> SetActiveLoadboard(symb);
          std::cout << "Adapterboard set to " << adapterBoardS << std::endl;
      } else {
          std::cout << "ERROR: Did not set Adapterboard to " << adapterBoardS << std::endl;
          CHECK(symb != NULL);
      }
    } else {
      std::cout << "ERROR: Did not set Adapterboard to " << adapterBoardS << std::endl;
      CHECK(adapterBoard.Valid());
    }
  } // NOTE: the block above only performs in first testing loop

  // int sharkfinDutPwrDly = isSim() ? 1 : 1e+6;
  // const PinM& i2cPin("SDUI2C1");
  // const PinML& i2cPwrPins("powerPins");
  // sharkfinObj.SharkfinI2CConfig(enableSharkfinTrace, i2cPin);
  // sharkfinObj.SharkfinDutPowerEnable(i2cPwrPins);
  // Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);

  // if (verboseLvl >= 5) {
  //   std::cout << "ReadDUTPower i2cPwrPins" << SYS.ReadDUTPowerStatus(i2cPwrPins) << std::endl;
  // }

  // if (1 == loopNo) {
  //   if (!isSim()) {
  //     sharkfinObj.SharkfinReset();
  //     std::string sharkfinID = sharkfinObj.SharkfinIDNumberRead();
  //     if ( sharkfinID.find("1856") != std::string::npos ) {
  //       std::cout << "Allowed Sharkfin matches" << std::endl << std::endl;
  //     } else {
  //       std::cout << "Allowed Sharkfin does not match" << std::endl << std::endl;
  //       CHECK_ABORT_FAIL_UT(false);
  //     }
  //   }
  // }

  // TODO: Initialize Global variables from opvars.

  PrintMemInfo(verboseLvl >= 5);
  measPrecision = floatVar("Measure_Precision");

  // TODO: need implementation
  // subTestHeader("Clear alarms and check no alarm persists");
  // if (!isSim()) {
  //   const PinML& pins (allPinsGroup);
  //   const int numPins(pins.GetNumPins());
  //   // unmask all maskable alarms and try to clear them
  //   UnsignedM1D alarmMask  (numPins, VI_ALARM_NONE);
  //   UnsignedM1D alarmUnmask(numPins, VI100_DEF_ALARM_UNMASK);
  //   VERBOSE(VI.ManageAlarms(pins, VI_ALARM_ACTION_ALTER_MASKING, alarmMask, alarmUnmask));
  //   VERBOSE(VI.ReadAlarms(pins));

  //   // no alarm persists
  //   if (!isSim()) VERBOSE_CHECK(checkEqual(pins, VI_ALARM_NONE, VI.ReadAlarms(pins, VI_ALARM_NONE)));
  // }
}

//------------------------------------------------------------------------------
// Display Cage/Slot/FPGA info
//------------------------------------------------------------------------------
TEST(InstrumentBoardInfo)
{
  PrintTestName(true);

  // perform at first loop only
  if (1 < loopNo) {
    return;
  }

  // TODO: need implementation
}

TEST(TestConnect)
{
  PrintTestName(true);

  subTestHeader("VI.ForceI(Pins, Iforce, Irange)");
  {
    struct TestStructFI {
      std::string id;
      PinML testPins;
      VI_CONNECT_MODE connectMode;
      double forceValue;
      double forceRange;
    };
    std::vector<TestStructFI> const tests {
      // id                             | testPins | connectMode   | forceValue | forceRange |
      {  "Test VI_MODE_REMOTE"          , pin1a    , VI_MODE_REMOTE, 2.0e-3     , 5.0e-3     },
      {  "Test VI_MODE_REMOTE"          , pin1b    , VI_MODE_REMOTE, 2.0e-3     , 5.0e-3     },
      {  "Test VI_MODE_REMOTE"          , pin2ab   , VI_MODE_REMOTE, 2.0e-3     , 5.0e-3     },
      // TODO: need review testPins after loadboard ganging configuration is available
      // {  "Gang x2	VI_MODE_REMOTE"       , pin1a    , VI_MODE_REMOTE, 4.0e-3     , 10.0e-3    },
      // {  "Gang x3	VI_MODE_REMOTE"       , pin1a    , VI_MODE_REMOTE, 6.0e-3     , 15.0e-3    },
      // {  "Gang x4	VI_MODE_REMOTE"       , pin1a    , VI_MODE_REMOTE, 8.0e-3     , 20.0e-3    },
    };

    unsigned idx(0);
    for (auto const &test: tests) {
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << tests.size() << ", " << test.id
          << ", testPins: " << test.testPins
          << ", connectMode: " << VIConnectModeS(test.connectMode)
          << ", forceValue: " << test.forceValue
          << ", forceRange: " << test.forceRange;
      subTestHeader(stm.str(), 3);

      PinML const &testPins(test.testPins);
      PinML const &measPins(testPins);
      unsigned const samples(100);

      VERBOSE(VI.EnableAutomaticRails(testPins));
      VERBOSE(VI.SetMeasureSamples(measPins, samples));
      VERBOSE(VI.Connect(testPins, VI_TO_DUT, test.connectMode));
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));
      VERBOSE(VI.ForceI(testPins, test.forceValue, test.forceRange));
      FloatM2D measSamplesM2D;
      VERBOSE(VI.MeasureISamples(measPins, measSamplesM2D, test.forceValue));
      VERBOSE_CHECK_CLOSE(measPins, test.forceValue, measSamplesM2D, test.forceValue * (isSim() ? PRECISION : measPrecision));
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ)); // gate off before disconnect to prevent hot switching
      // disconnect, measured results should be zeros
      VERBOSE(VI.Disconnect(testPins));
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));
      VERBOSE(VI.MeasureVSamples(measPins, measSamplesM2D, 0.0));
      VERBOSE_CHECK_CLOSE(measPins, 0.0, measSamplesM2D, (isSim() ? PRECISION : measPrecision));
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    }
  }

  subTestHeader("VI.ForceI(Pins, Iforce, Irange) with AB connection");
  {
    const double resistorVal(1); // 1 ohm
    struct TestStructFI {
      std::string id;
      PinML testPins;
      VI_REMOTE_SENSE_MODE remoteSenseModeA;
      VI_REMOTE_SENSE_MODE remoteSenseModeB;
      double forceValue;
      double forceRange;
      double expectedMi;
      double expectedMv;
    };
    std::vector<TestStructFI> const tests {
      // id                            | pins  | remoteSenseModeA    | remoteSenseModeB    | fi | iRange | expectedMi | expectedMv
      {  "Test VI.Connect(AB)"        , pin1ab, VI_REMOTE_SENSE_BOTH, VI_REMOTE_SENSE_BOTH, 1.0,  30.0,   1.0,         1.0 * resistorVal},
      // {  "Test VI.Connect(AB) Gang x2", pin1ab, VI_REMOTE_SENSE_NONE, VI_REMOTE_SENSE_BOTH, 1.0,  60.0, 1.0, 1.0 * resistorVal},
      // {  "Test VI.Connect(AB) Gang x3", pin1ab, VI_REMOTE_SENSE_HS  , VI_REMOTE_SENSE_LS  , 1.0,  90.0, 1.0, 1.0 * resistorVal},
      // {  "Test VI.Connect(AB) Gang x4", pin1ab, VI_REMOTE_SENSE_LS  , VI_REMOTE_SENSE_HS  , 1.0, 120.0, 1.0, 1.0 * resistorVal},
    };

    unsigned idx(0);
    for (auto const &test: tests) {
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << tests.size() << ", " << test.id
          << ", testPins: " << test.testPins
          << ", remoteSenseModeA: " << VIRemoteSenseModeS(test.remoteSenseModeA)
          << ", remoteSenseModeB: " << VIRemoteSenseModeS(test.remoteSenseModeB)
          << ", forceValue: " << test.forceValue
          << ", forceRange: " << test.forceRange
          << ", expectedMi: " << test.expectedMi
          << ", expectedMv: " << test.expectedMv;
      subTestHeader(stm.str(), 3);

      PinML const &testPins(test.testPins);

      VERBOSE(VI.SetRailsV(testPins, 0.0, 0.0, VI_RAILS_HIGH_CURRENT));
      VERBOSE(VI.SetRemoteSenseMode(pin1a, test.remoteSenseModeA));
      VERBOSE(VI.SetRemoteSenseMode(pin1b, test.remoteSenseModeB));
      VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));
      VERBOSE(VI.Force(testPins, VI_FORCE_I, test.forceValue, test.forceRange, HCVI_RAILSV_HC_MAX));
      VERBOSE(VI.SetMeasureSamples(testPins, 10));
      FloatM1D measIM1D;
      VERBOSE(VI.MeasureIAverage(testPins, measIM1D, test.expectedMi));
      VERBOSE_CHECK_CLOSE(testPins, test.expectedMi, measIM1D, test.expectedMi * (isSim() ? PRECISION : measPrecision));
      FloatM1D measVM1D;
      VERBOSE(VI.MeasureVAverage(testPins, measVM1D, test.expectedMv));
      VERBOSE_CHECK_CLOSE(testPins, test.expectedMv, measVM1D, test.expectedMv * (isSim() ? PRECISION : measPrecision));
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ)); // gate off before disconnect to prevent hot switching
      VERBOSE(VI.Disconnect(testPins));
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));
      VERBOSE(VI.MeasureIAverage(testPins, measIM1D, 0.0));
      VERBOSE_CHECK_CLOSE(testPins, 0.0, measIM1D, (isSim() ? PRECISION : measPrecision));
      
      // restore to default
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      VERBOSE(VI.EnableAutomaticRails(testPins));
      VERBOSE(VI.ForceI(testPins, HCVI_FI_DEF));
      VERBOSE(VI.ForceV(testPins, HCVI_FV_DEF));
      VERBOSE(VI.SetClampsV(testPins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN));
    }
  }
}

TEST(TestMeasure)
{
  PrintTestName(true);

  constexpr double invalidValue(123.4); // invalid value for measured samples

  auto fillMVIResultsM2D = [](FloatM2D &resultM2D, int startPins, int endPins, const std::pair<double, double> &values) {
    const double &mvValue(values.first);
    const double &miValue(values.second);
    const unsigned samples(resultM2D.GetSize(1));
    FloatM1D valuesM1D(samples, miValue);
    for (int idxSamples(0); idxSamples < samples; idxSamples += 2) {
      valuesM1D.SetValue(idxSamples, mvValue); // fill MV/MI values alternatively
    }

    for (int idxPins(startPins); idxPins < endPins; ++idxPins) {
      resultM2D.SetValue(idxPins, valuesM1D);
    }
  };

  subTestHeader("StartMeasure with VI_MEASURE_V, Non-Scalar");
  {
    // TODO: need review all loadboard information after loadboard is available
    const PinML loadPins(pin1a); // loadboard pin for cal resistor
    const PinML calPins(pin2a); // cal pin for cal resistor
    const PinML testPins(loadPins + calPins);
    constexpr double loadResistor(1.0e3); // 1kOhm loadboard resistor
    constexpr double calResistor(1.0e3); // 1kOhm cal resistor
    // force values, ranges and expected results for loadPins
    constexpr double loadForceValue(1.0);
    constexpr double loadForceRange(1.0);
    constexpr double loadIRange(5.0e-3); // 1.0V / 1K = 1.0e-3A, IRange = 5.0mA
    constexpr double loadExpResult(loadForceValue);
    // force values, ranges and expected results for calPins
    constexpr double calForceValue(2.0);
    constexpr double calForceRange(2.5);
    constexpr double calIRange(5.0e-3); // 2.0V / 1K = 2.0e-3A, IRange = 5.0mA
    constexpr double calExpResult(calForceValue);

    constexpr unsigned samples(100);
    constexpr double delay(10.0e-6);
    const int numLoadPins(loadPins.GetNumPins());
    const int numCalPins(calPins.GetNumPins());
    const int numPins(numLoadPins + numCalPins);
    const utl_IPinML iPins = UTL_GetInternalPinML(calPins);

    VERBOSE(VI.Initialize(testPins));
    VERBOSE(VI.SetMeasureSamples(testPins, samples));
    VERBOSE(VI.SetTimeout(delay * samples)); // timeout = delay * samples
    { // connect the cal relays
      CalConnect::connectBoardGndCalRelay(iPins);
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::GND_COMM);
      CalConnect::connectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS); // Disconnect Local Kelvin relays for B
    }

    VERBOSE(PHX_HCVI::CalConnect::connectBoardCalResistor(iPins, calResistor));
    VERBOSE(VI.Connect(loadPins, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE(VI.Gate(loadPins, VI_GATE_ON));
    VERBOSE(VI.Gate(calPins, VI_GATE_ON));

    FloatM1D forceValueM1D(numPins, loadForceValue);
    FloatM1D forceRangeM1D(numPins, loadForceRange);
    FloatM1D iRangeM1D(numPins, loadIRange);
    FloatM2D expResultM2D(numPins, samples, loadExpResult);
    for (int idx(numLoadPins); idx < numPins; ++idx) {
      forceValueM1D.SetValue(idx, calForceValue);
      forceRangeM1D.SetValue(idx, calForceRange);
      iRangeM1D.SetValue(idx, calIRange);
      expResultM2D.SetValue(idx, FloatM1D(samples, calExpResult));
    }

    VERBOSE(VI.SetMeasureVRange(testPins, forceRangeM1D));
    VERBOSE(VI.Force(testPins, VI_FORCE_V, forceValueM1D, forceRangeM1D, iRangeM1D, iRangeM1D, -iRangeM1D, UTL_VOID));
    // VI_MEASURE_V
    const VIMeasureModeM1D measModeM1D(numPins, VI_MEASURE_SAMPLES);
    const FloatM1D samplesM1D(numPins, samples);
    const FloatM1D delayM1D(numPins, delay);
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, measModeM1D, forceRangeM1D, samplesM1D, delayM1D));
    VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));
    FloatM2D measResultM2D(numPins, samples, invalidValue);
    VERBOSE(VI.ReadMeasureSamples(testPins, measResultM2D, expResultM2D));
    const FloatM2D toleranceM2D(expResultM2D * (isSim() ? PRECISION : measPrecision));
    VERBOSE_CHECK_CLOSE(testPins, expResultM2D, measResultM2D, toleranceM2D);

    VERBOSE(VI.Force(testPins, VI_FORCE_I, HCVI_FI_DEF, HCVI_IRANGE_DEF, HCVI_MEASURE_VRANGE_DEF, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF, VI_FORCE_REMOVE));
    CalConnect::disconnectBoardCalResistor(iPins, calResistor);

    { // disconnect the cal relays
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS);
      CalConnect::disconnectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
    }
  }

  subTestHeader("StartMeasure with VI_MEASURE_V and VI_MEASURE_I, Non-Scalar");
  {
    // TODO: need review all loadboard information after loadboard is available
    const PinML loadPins(pin1a); // loadboard pin for cal resistor
    const PinML calPins(pin2a); // cal pin for cal resistor
    const PinML testPins(loadPins + calPins);
    constexpr double loadResistor(1.0e3); // 1kOhm loadboard resistor
    constexpr double calResistor(1.0e3); // 1kOhm cal resistor
    // force values, ranges and expected results for loadPins
    constexpr double loadForceValue(5.0e-3);
    constexpr double loadForceRange(5.0e-3);
    constexpr double loadMVRange(5.0); // 5.0e-3 * 1.0e3 = 5.0V, MVrange = 5.0V
    constexpr double loadMIRange(loadForceRange);
    constexpr double loadExpMV(loadForceValue * loadResistor);
    constexpr double loadExpMI(loadForceValue);
    // force values, ranges and expected results for calPins
    constexpr double calForceValue(2.0e-3);
    constexpr double calForceRange(5.0e-3);
    constexpr double calMVRange(5.0); // 2.0e-3 * 1.0e3 = 2.0V, MVrange = 5.0V
    constexpr double calMIRange(calForceRange);
    constexpr double calExpMV(calForceValue * calResistor);
    constexpr double calExpMI(calForceValue);

    constexpr unsigned samples(1);
    constexpr double delay(10.0e-6);
    constexpr unsigned avgCount(10);
    const int numLoadPins(loadPins.GetNumPins());
    const int numCalPins(calPins.GetNumPins());
    const int numPins(numLoadPins + numCalPins);
    const utl_IPinML iPins = UTL_GetInternalPinML(calPins);

    VERBOSE(VI.Initialize(testPins));
    VERBOSE(VI.SetMeasureSamples(testPins, samples));
    VERBOSE(VI.SetTimeout(delay * samples)); // timeout = delay * samples
    { // connect the cal relays
      CalConnect::connectBoardGndCalRelay(iPins);
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::GND_COMM);
      CalConnect::connectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS); // Disconnect Local Kelvin relays for B
    }

    VERBOSE(PHX_HCVI::CalConnect::connectBoardCalResistor(iPins, calResistor));
    VERBOSE(VI.Connect(loadPins, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE(VI.Gate(loadPins, VI_GATE_ON));
    VERBOSE(VI.Gate(calPins, VI_GATE_ON));

    FloatM1D forceValueM1D(numPins, loadForceValue);
    FloatM1D forceRangeM1D(numPins, loadForceRange);
    FloatM1D miRangeM1D(numPins, loadMIRange);
    FloatM1D mvRangeM1D(numPins, loadMVRange);
    FloatM1D expMIM1D(numPins, loadExpMI);
    FloatM1D expMVM1D(numPins, loadExpMV);
    for (int idx(numLoadPins); idx < numPins; ++idx) {
      forceValueM1D.SetValue(idx, calForceValue);
      forceRangeM1D.SetValue(idx, calForceRange);
      miRangeM1D.SetValue(idx, calMIRange);
      mvRangeM1D.SetValue(idx, calMVRange);
      expMIM1D.SetValue(idx, calExpMI);
      expMVM1D.SetValue(idx, calExpMV);
    }
    VERBOSE(VI.SetMeasureIRange(testPins, mvRangeM1D));
    VERBOSE(VI.SetClampsI(testPins, forceRangeM1D));
    VERBOSE(VI.ForceI(testPins, forceValueM1D));

    const VIMeasureModeM1D measModeM1D(numPins, VI_MEASURE_AVERAGE);
    const FloatM1D samplesM1D(numPins, samples);
    const FloatM1D delayM1D(numPins, delay);
    const FloatM1D avgCountM1D(numPins, avgCount);
    // VI_MEASURE_I
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_I, measModeM1D, miRangeM1D, samplesM1D, delayM1D, avgCountM1D));
    VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));
    FloatM1D miResultM1D(numPins);
    VERBOSE(VI.ReadMeasureAverage(testPins, miResultM1D, expMIM1D));
    const FloatM1D tolMIM1D(expMIM1D * (isSim() ? PRECISION : measPrecision));
    VERBOSE_CHECK_CLOSE(testPins, expMIM1D, miResultM1D, tolMIM1D);
    // VI_MEASURE_V
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.SetClampsV(testPins, mvRangeM1D, -mvRangeM1D));
    VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, measModeM1D, mvRangeM1D, samplesM1D, delayM1D));
    VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));
    FloatM1D mvResultM1D(numPins);
    VERBOSE(VI.ReadMeasureAverage(testPins, mvResultM1D, expMVM1D));
    const FloatM1D tolMVM1D(expMVM1D * (isSim() ? PRECISION : measPrecision));
    VERBOSE_CHECK_CLOSE(testPins, expMVM1D, mvResultM1D, tolMVM1D);

    // FV=0V, gate off loz, disconnected
    VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, VI_FORCE_REMOVE));
    CalConnect::disconnectBoardCalResistor(iPins, calResistor);

    { // disconnect the cal relays
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS);
      CalConnect::disconnectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
    }
  }

  subTestHeader("StartMeasure with VI_MEASURE_V_I, Non-Scalar");
  {
    // TODO: need review all loadboard information after loadboard is available
    const PinML loadPins(pin1a); // loadboard pin for cal resistor
    const PinML calPins(pin2a); // cal pin for cal resistor
    const PinML testPins(loadPins + calPins);
    constexpr double loadResistor(1.0e3); // 1kOhm loadboard resistor
    constexpr double calResistor(1.0e3); // 1kOhm cal resistor
    // force values, ranges and expected results for loadPins
    constexpr double loadForceValue(2.0e-3);
    constexpr double loadForceRange(5.0e-3);
    constexpr double loadMVRange(2.5); // 2.0e-3 * 1.0e3 = 2.0V, MVrange = 2.5V
    constexpr double loadMIRange(loadForceRange);
    constexpr double loadExpMV(loadForceValue * loadResistor);
    constexpr double loadExpMI(loadForceValue);
    constexpr double loadExpResult(loadExpMV * loadExpMI);
    // force values, ranges and expected results for calPins
    constexpr double calForceValue(1.0e-3);
    constexpr double calForceRange(5.0e-3);
    constexpr double calMVRange(1.0); // 1.0e-3 * 1.0e3 = 1.0V, MVrange = 1.0V
    constexpr double calMIRange(calForceRange);
    constexpr double calExpMV(calForceValue * calResistor);
    constexpr double calExpMI(calForceValue);
    constexpr double calExpResult(calExpMV * calExpMI);

    constexpr unsigned samples(10);
    constexpr unsigned avgCount(10);
    constexpr double delay(10.0e-6);  // 500.0e-9 * avgCount * 2, where 2 for (MV + MI)
    const int numLoadPins(loadPins.GetNumPins());
    const int numCalPins(calPins.GetNumPins());
    const int numPins(numLoadPins + numCalPins);
    const utl_IPinML iPins = UTL_GetInternalPinML(calPins);

    VERBOSE(VI.Initialize(testPins));
    VERBOSE(VI.SetMeasureSamples(testPins, samples));
    VERBOSE(VI.SetTimeout(delay * samples)); // timeout = delay * samples, where samples includes (MV + MI)
    { // connect the cal relays
      CalConnect::connectBoardGndCalRelay(iPins);
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::GND_COMM);
      CalConnect::connectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS); // Disconnect Local Kelvin relays for B
    }

    VERBOSE(PHX_HCVI::CalConnect::connectBoardCalResistor(iPins, calResistor));
    VERBOSE(VI.Connect(loadPins, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE(VI.Gate(loadPins, VI_GATE_ON));
    VERBOSE(VI.Gate(calPins, VI_GATE_ON));

    FloatM1D forceValueM1D(numPins, loadForceValue);
    FloatM1D forceRangeM1D(numPins, loadForceRange);
    FloatM1D miRangeM1D(numPins, loadMIRange);
    FloatM1D expResultM1D(numPins, loadExpResult);
    for (int idx(numLoadPins); idx < numPins; ++idx) {
      forceValueM1D.SetValue(idx, calForceValue);
      forceRangeM1D.SetValue(idx, calForceRange);
      miRangeM1D.SetValue(idx, calMIRange);
      expResultM1D.SetValue(idx, calExpResult);
    }
    VERBOSE(VI.SetClampsI(testPins, forceRangeM1D));
    VERBOSE(VI.ForceI(testPins, forceValueM1D));

    const VIMeasureModeM1D measModeM1D(numPins, VI_MEASURE_AVERAGE);
    const FloatM1D samplesM1D(numPins, samples);
    const FloatM1D delayM1D(numPins, delay);
    const UnsignedM1D avgCountM1D(numPins, avgCount);
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V_I, measModeM1D, forceRangeM1D, samplesM1D, delayM1D, avgCountM1D));
    VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));
    // verify measured MVI results with tolerances
    FloatM1D measResultM1D(numPins);
    VERBOSE(VI.ReadMeasureAverage(testPins, measResultM1D, expResultM1D));
    VERBOSE_CHECK_CLOSE(testPins, expResultM1D, measResultM1D, expResultM1D * (isSim() ? PRECISION : measPrecision));
    VERBOSE(VI.ClearMeasurements(testPins));

    { // disconnect the cal relays
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS);
      CalConnect::disconnectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
    }
    VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, VI_FORCE_REMOVE));
  }

  subTestHeader("StartMeasure with VI_MEASURE_V_I, Non-Scalar");
  {
    // Test	Pins	Force
    // Value	Force
    // Range	Resistor (ohm)	MV Range
    // (V)	Expected Measured Current	Expected Measured Voltage (V)
    // Test loadboard 
    // + cal resistor	pinxA	2.0e-3A	5.0e-3A	Rx	2.0e-3 * Rx	2.0e-3A	2.0e-3 * Rx
    // 	pinyA	1.0e-3A	5.0e-3A	1K	5.0	1.0e-3A	5.0

    // TODO: need review all loadboard information after loadboard is available
    const PinML loadPins(pin1a); // loadboard pin for cal resistor
    const PinML calPins(pin2a); // cal pin for cal resistor
    const PinML testPins(loadPins + calPins);
    constexpr double loadResistor(1.0e3); // 1kOhm loadboard resistor
    constexpr double calResistor(1.0e3); // 1kOhm cal resistor
    // force values, ranges and expected results for loadPins
    constexpr double loadForceValue(2.0e-3);
    constexpr double loadForceRange(5.0e-3);
    constexpr double loadMIRange(loadForceRange);
    constexpr double loadMVRange(2.5); // 2.0e-3A * 1K = 2.0V, MVRange = 2.5V
    constexpr double loadExpMI(loadForceValue);
    constexpr double loadExpMV(loadForceValue * loadResistor); // 2.0e-3A * 1K = 2.0V
    // force values, ranges and expected results for calPins
    constexpr double calForceValue(1.0e-3);
    constexpr double calForceRange(5.0e-3);
    constexpr double calMIRange(loadForceRange);
    constexpr double calMVRange(1.0); // 1.0e-3A * 1K = 1.0V, MVRange = 1.0V
    constexpr double calExpMI(calForceValue);
    constexpr double calExpMV(calForceValue * calResistor); // 1.0e-3A * 1K = 1.0V

    constexpr unsigned samples(100);
    constexpr double delay(10.0e-6);
    const int numLoadPins(loadPins.GetNumPins());
    const int numCalPins(calPins.GetNumPins());
    const int numPins(numLoadPins + numCalPins);
    const utl_IPinML iPins = UTL_GetInternalPinML(calPins);

    VERBOSE(VI.Initialize(testPins));
    VERBOSE(VI.SetMeasureSamples(testPins, samples));
    VERBOSE(VI.SetTimeout(delay * samples)); // timeout = delay * samples
    { // connect the cal relays
      CalConnect::connectBoardGndCalRelay(iPins);
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::GND_COMM);
      CalConnect::connectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS); // Disconnect Local Kelvin relays for B
    }

    VERBOSE(PHX_HCVI::CalConnect::connectBoardCalResistor(iPins, calResistor));
    VERBOSE(VI.Connect(loadPins, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE(VI.Gate(loadPins, VI_GATE_ON));
    VERBOSE(VI.Gate(calPins, VI_GATE_ON));

    FloatM1D forceValueM1D(numPins, loadForceValue);
    FloatM1D forceRangeM1D(numPins, loadForceRange);
    FloatM1D mvRangeM1D(numPins, loadMVRange);
    FloatM1D iRangeM1D(numPins, loadMIRange);
    for (int idx(numLoadPins); idx < numPins; ++idx) {
      forceValueM1D.SetValue(idx, calForceValue);
      forceRangeM1D.SetValue(idx, calForceRange);
      mvRangeM1D.SetValue(idx, calMVRange);
      iRangeM1D.SetValue(idx, calMIRange);
    }

    VERBOSE(VI.SetMeasureVRange(testPins, forceRangeM1D));
    VERBOSE(VI.Force(testPins, VI_FORCE_V, forceValueM1D, forceRangeM1D, iRangeM1D, iRangeM1D, -iRangeM1D, UTL_VOID));
    // VI_MEASURE_V
    const VIMeasureModeM1D measModeM1D(numPins, VI_MEASURE_SAMPLES);
    const FloatM1D samplesM1D(numPins, samples);
    const FloatM1D delayM1D(numPins, delay);
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, measModeM1D, forceRangeM1D, samplesM1D, delayM1D));
    VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

    FloatM2D expResultM2D(numPins, samples, invalidValue);
    fillMVIResultsM2D(expResultM2D, 0, numLoadPins, {loadExpMV, loadExpMI});
    fillMVIResultsM2D(expResultM2D, numLoadPins, numPins, {calExpMV, calExpMI});
    const double precision(isSim() ? PRECISION : measPrecision);
    const double loadExpMVTolerance((loadExpMV != 0.0) ? loadExpMV * precision : precision);
    const double loadExpMITolerance((loadExpMI != 0.0) ? loadExpMI * precision : precision);
    const double calExpMVTolerance((calExpMV != 0.0) ? calExpMV * precision : precision);
    const double calExpMITolerance((calExpMI != 0.0) ? calExpMI * precision : precision);
    FloatM2D toleranceM2D(numPins, samples, 0.0); // if expResult is zero, use precision as tolerance
    fillMVIResultsM2D(toleranceM2D, 0, numLoadPins, {loadExpMVTolerance, loadExpMITolerance});
    fillMVIResultsM2D(toleranceM2D, numLoadPins, numPins, {calExpMVTolerance, calExpMITolerance});
    // verify measured MVI results with tolerances
    FloatM2D measResultM2D(numPins, samples, invalidValue);
    VERBOSE(VI.ReadMeasureSamples(testPins, measResultM2D, expResultM2D));
    VERBOSE_CHECK_CLOSE(testPins, expResultM2D, measResultM2D, toleranceM2D);
    VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, VI_FORCE_REMOVE));
    CalConnect::disconnectBoardCalResistor(iPins, calResistor);

    { // disconnect the cal relays
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS);
      CalConnect::disconnectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
    }
  }
}

// ------------------------------------------------------------------------------
// Note: This must be the last test executed and must not be bypassed.
// ------------------------------------------------------------------------------
TEST(LastTest)
{
  PrintTestName(true);

  subTestHeader("Call VI.Initialize to restore all the values and registers and check no alarm persists");
  {
    const PinML& pins(pinsA);
    VI.Initialize(pins); // NOTE: VIC_STAT_RAIL_OVF_UNF can only be cleared through VI.Initialize

    // no alarm persists
    if (!isSim()) {
      VERBOSE_CHECK(checkEqual(pins, VI_ALARM_NONE, VI.ReadAlarms(pins, VI_ALARM_NONE)));
    }
  }

  // set DIG_CSR.CAL_BYPASS back to 0(default value).
  disableCalBypass();

  // TODO: 
  // // Power off sharkfin at the end of the whole tests
  // int sharkfinDutPwrDly = isSim() ? 1 : 1e+6;
  // const PinML& i2cPwrPins("powerPins");
  // sharkfinObj.SharkfinDutPowerDisable(i2cPwrPins);
  // Cosmos::MicroSecDelay::wait(sharkfinDutPwrDly);

  // TODO: enable if TestKelvin is implemented
  // if (isSim()) {
  //   std::cout << std::endl
  //             << "Warning: In simulation, the output will report a mismatch error at the end because there are two negative test cases in TEST(TestKelvin) that can only be executed on hardware and are skipped in simulation."
  //             << std::endl;
  // }
}