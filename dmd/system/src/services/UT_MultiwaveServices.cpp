/*************************************************************************
 *
 * Revision Information:
 *
 * $Revision: 1 $
 * $Date: $
 * $Author: dlam $
 *
 *************************************************************************
 *
 * $Workfile: UT_MULTIWAVE.cpp $
 *
 *------------------------------------------------------------------------
 *
 * Copyright(c) Credence Systems Inc., 2008
 *
 * Version:       1.0
 *
 * Date:          Feb 25, 2008
 *
 * Author:        David Lam
 *
 * Description:
 *   The Unit Test is to test
 *   CSCMultiWaveType and CSCMultiWaveCard functionalities.
 *   It performs the negative and exception tests and compare with the golden
 *   file, does the measuring voltage test, measuring current test and current
 *   clamping test, and set/get read back test.
 *
 * How to run the test:
 *   UT_MULTIWAVE          run all the tests, report fail only
 *   UT_MULTIWAVE 1000     run all the tests, report pass and fail
 *   UT_MULTIWAVE -h       print help and list of testID
 *   UT_MULTIWAVE #        run testID# and its subtests if applicable, report fail only
 *   UT_MULTIWAVE 1000+#   run testID# and its subtests if applicable, report pass and fail
 *
 *   ex: UT_MULTIWAVE 20   runs testID #20 and its subtests, reports fails only
 *       UT_MULTIWAVE 1020 runs testID #20 and its subtests, reports pass/fail
 *
 *  <unitTestName>UT_MULTIWAVE</unitTestName>
 *  <unitTestFiles>
 *  $DMD/src/multiWaveEight/card
 *  $DMD/src/multiWaveEight/type
 *  </unitTestFiles>
 *
 ************************************************************************/

#include <bitset>
#include <cfloat>
#include <climits>
#include <cmath>
#include <sstream>
#include <vector>
//#include "CInstrumentException.h"
//#include "CInstrumentManager.h"
#include "CSCFileHandler.h"
#include "CSCMessageDriverInterface.h"
//#include "CSCMultiWaveArbitrary.h"
//#include "CSCMultiWaveRamp.h"
//#include "CSCMultiWaveSin.h"
#include "CSCMultiWaveType.h"
#include "CSCMultiWaveTypeClock.h"
#include "CSCMultiWaveTypeDDS.h"
#include "CSCMultiWaveTypeMemory.h"
#include "CSCMultiWaveTypeMux.h"
#include "CSCMultiWaveTypePmu.h"
//#include "CSCRM_ServicesResMapInterfaceImpl.h"
#include "CSCStreamHandler.h"
#include "DspWaveform.h"
#include "UT_ServicesUtil.h"
#include "idTranslations.h"

//#define DEBUG_LOG
#define SITE_COUNT 1
#define LOGFILE "UT_MULTIWAVE.log"
#define GOLDENFILE "$DMD/tools/unitTestSupportFiles/UT_MULTIWAVE.log.golden"

namespace {
enum {
  Multiwave = 0,
   ArbitraryWave,
    ArbitraryWaveCtor,
    ArbitraryWaveDsp,
    ArbitraryWavePath,
    ArbitraryWaveLength,
    ArbitraryWaveIncrement,
    ArbitraryWaveOffset,
    ArbitraryWaveLoop,
    ArbitraryWaveAmplitude,
    ArbitraryWaveRange,
    ArbitraryWaveSegmentCount,
   RampWave,
    RampWaveCtor,
    RampWavePath,
    RampWaveLoop,
    RampWaveMin,
    RampWaveMax,
    RampWaveStartDirection,
    RampWaveSlewRatePositive,
    RampWaveSlewRateNegative,
    RampWaveStartOffset,
   SineWave,
    SineWaveCtor,
    SineWavePath,
    SineWaveOffset,
    SineWaveAmplitude,
    SineWaveIncrement,
    SineWaveLoop,
   ArmCtrl,
    ArmCtrlAwg_Wave,
     ArmCtrlAwg_WaveArbitrary,
     ArmCtrlAwg_WaveRamp,
     ArmCtrlAwg_WaveSine,
    ArmCtrlAwg,
    ArmCtrlDig_Path,
    ArmCtrlDig_Wave,
     ArmCtrlDig_WaveArbitrary,
   DdsCtrl,
    DdsCtrlFrequency,
    DdsCtrlEnable,
    DdsCtrlPowerUp,
   Clock,
    ClockDivider,
    ClockEnable,
    Clock_Divider,
    Clock_SignalPath,
   InputCtrl,
    InputCtrlLfOSRMode,
    InputCtrlStartStop,
    InputCtrlFilter,
    InputCtrlRange,
    InputCtrlSignalMode,
    InputCtrlTermination,
    InputCtrlApply,
    InputCtrlForceEvent,
    InputCtrlTrigger,
    InputCtrlOutputClock,
    InputCtrlStatus,
   Memory,
   ConnectionCtrl,
    ConnectionCtrlDefault,
    ConnectionCtrl_Awg,
    ConnectionCtrl_Dig,
    ConnectionCtrl_All,
   OutputCtrl,
    OutputCtrlStatus,
    OutputCtrlFilter,
    OutputCtrlRange,
    OutputCtrlBaseline,
    OutputCtrlStartStop,
    OutputCtrlApply,
    OutputCtrlForceEvent,
    OutputCtrlTrigger,
   Pmu,
    PmuFMode,
    PmuForce,
    PmuTriggerSamples,
    PmuVClamp,
    PmuKelvin,
    PmuStatus,
    PmuMeas,
    PmuMRange,
  LOGPASS = 1000};

#define to_string(test) test << " = " << #test
void help()
{
  std::cout << "usage: UT_MULTIWAVE [n]\n"
      << "  with n a number such as n = test number + log number.\n"
      << "  If n is ommitted, all tests fail only are logged.\n"
      << "  log number:    " << Multiwave << " to log failing tests only\n"
      << "              " << LOGPASS << " to log pass and fail tests.\n"
      << "  test number: either a test or a subtest number"
      << "\n "    << to_string(Multiwave)
      << "\n  "   << to_string(ArbitraryWave)
      << "\n   "  << to_string(ArbitraryWaveCtor)
      << "\n   "  << to_string(ArbitraryWaveDsp)
      << "\n   "  << to_string(ArbitraryWavePath)
      << "\n   "  << to_string(ArbitraryWaveLength)
      << "\n   "  << to_string(ArbitraryWaveIncrement)
      << "\n   "  << to_string(ArbitraryWaveOffset)
      << "\n   "  << to_string(ArbitraryWaveLoop)
      << "\n   "  << to_string(ArbitraryWaveAmplitude)
      << "\n   "  << to_string(ArbitraryWaveRange)
      << "\n   "  << to_string(ArbitraryWaveSegmentCount)
      << "\n  "   << to_string(RampWave)
      << "\n   "  << to_string(RampWaveCtor)
      << "\n   "  << to_string(RampWavePath)
      << "\n   "  << to_string(RampWaveLoop)
      << "\n   "  << to_string(RampWaveMin)
      << "\n   "  << to_string(RampWaveMax)
      << "\n   "  << to_string(RampWaveStartDirection)
      << "\n   "  << to_string(RampWaveSlewRatePositive)
      << "\n   "  << to_string(RampWaveSlewRateNegative)
      << "\n   "  << to_string(RampWaveStartOffset)
      << "\n  "   << to_string(SineWave)
      << "\n   "  << to_string(SineWaveCtor)
      << "\n   "  << to_string(SineWavePath)
      << "\n   "  << to_string(SineWaveOffset)
      << "\n   "  << to_string(SineWaveAmplitude)
      << "\n   "  << to_string(SineWaveIncrement)
      << "\n   "  << to_string(SineWaveLoop)
      << "\n  "   << to_string(ArmCtrl)
      << "\n   "  << to_string(ArmCtrlAwg_Wave)
      << "\n    " << to_string(ArmCtrlAwg_WaveArbitrary)
      << "\n    " << to_string(ArmCtrlAwg_WaveRamp)
      << "\n    " << to_string(ArmCtrlAwg_WaveSine)
      << "\n   "  << to_string(ArmCtrlAwg)
      << "\n   "  << to_string(ArmCtrlDig_Path)
      << "\n   "  << to_string(ArmCtrlDig_Wave)
      << "\n    " << to_string(ArmCtrlDig_WaveArbitrary)
      << "\n  "   << to_string(DdsCtrl)
      << "\n   "  << to_string(DdsCtrlFrequency)
      << "\n   "  << to_string(DdsCtrlEnable)
      << "\n   "  << to_string(DdsCtrlPowerUp)
      << "\n  "   << to_string(Clock)
      << "\n   "  << to_string(ClockDivider)
      << "\n   "  << to_string(ClockEnable)
      << "\n   "  << to_string(Clock_Divider)
      << "\n   "  << to_string(Clock_SignalPath)
      << "\n  "   << to_string(InputCtrl)
      << "\n   "  << to_string(InputCtrlLfOSRMode)
      << "\n   "  << to_string(InputCtrlStartStop)
      << "\n   "  << to_string(InputCtrlFilter)
      << "\n   "  << to_string(InputCtrlRange)
      << "\n   "  << to_string(InputCtrlSignalMode)
      << "\n   "  << to_string(InputCtrlTermination)
      << "\n   "  << to_string(InputCtrlApply)
      << "\n   "  << to_string(InputCtrlForceEvent)
      << "\n   "  << to_string(InputCtrlTrigger)
      << "\n   "  << to_string(InputCtrlOutputClock)
      << "\n   "  << to_string(InputCtrlStatus)
      << "\n  "   << to_string(Memory)
      << "\n  "   << to_string(ConnectionCtrl)
      << "\n   "  << to_string(ConnectionCtrl_Awg)
      << "\n   "  << to_string(ConnectionCtrl_Dig)
      << "\n   "  << to_string(ConnectionCtrl_All)
      << "\n  "   << to_string(OutputCtrl)
      << "\n   "  << to_string(OutputCtrlStatus)
      << "\n   "  << to_string(OutputCtrlFilter)
      << "\n   "  << to_string(OutputCtrlRange)
      << "\n   "  << to_string(OutputCtrlBaseline)
      << "\n   "  << to_string(OutputCtrlStartStop)
      << "\n   "  << to_string(OutputCtrlApply)
      << "\n   "  << to_string(OutputCtrlForceEvent)
      << "\n   "  << to_string(OutputCtrlTrigger)
      << "\n  "   << to_string(Pmu)
      << "\n   "  << to_string(PmuFMode)
      << "\n   "  << to_string(PmuForce)
      << "\n   "  << to_string(PmuTriggerSamples)
      << "\n   "  << to_string(PmuVClamp)
      << "\n   "  << to_string(PmuKelvin)
      << "\n   "  << to_string(PmuStatus)
      << "\n   "  << to_string(PmuMeas)
      << "\n   "  << to_string(PmuMRange)
      << std::endl;
}

class Logger
{
  CSCOutputImpl *output;
  CSCOutputHandler *stream;
  CSCFileHandler *logfile;
  typedef std::bitset<10> StatusBitset;
  StatusBitset status; // track fail status
  StatusBitset logStatus; // track log status
  int statusIdx;
  int parentStatusIdx;
  enum DoSubTest { Arm, SET, UNSET };
  DoSubTest doSubTest;
  std::string indentStr;
  int testID;
  bool isLogPass;
  std::ostringstream sum;

public:
  Logger(int testnum = 0) :
    output(CSCOutputImpl::getInstance()),
    stream(new CSCStreamHandler),
    logfile(new CSCFileHandler(csc::Message_T/*Error_T*/, LOGFILE)),
    statusIdx(0), parentStatusIdx(-1), doSubTest(UNSET), indentStr(""),
    testID(testnum % LOGPASS), isLogPass(testnum >= LOGPASS) {
    output->addHandler(stream);

    if (!logfile->isOpen()) {
      output->output(csc::Message_T, "File write error\n");
      exit(1);
    }
    else
      output->addHandler(logfile);
    output->setDebugOn(true);
  }

  ~Logger() {
    logfile->close();
    delete output->deleteHandler(logfile);
    delete output->deleteHandler(stream);
  }

  bool isSubTestFail() const { return status.test(statusIdx + 1); }

  void indent(bool isLog = false) {
    if (doSubTest == Arm) {
      parentStatusIdx = statusIdx;
      doSubTest = SET;
    }
    status.reset(++statusIdx);
    logStatus.set(statusIdx, logStatus.test(statusIdx - 1) || isLog);
    indentStr.append(2, ' ');
  }

  void unindent(char const *const msg) {
    int len = indentStr.length() - 2;
    if (len < 0)
      len = 0;
    indentStr.resize(len);
    bool isFail = status.test(statusIdx--);
    if (!logStatus.test(statusIdx))
      logStatus.set(statusIdx, logStatus.test(statusIdx + 1));
    if (isFail)
      status.set(statusIdx);
      log(isFail, msg);
      if (statusIdx == parentStatusIdx) {
        --parentStatusIdx;
        doSubTest = UNSET;
      }
  }

  bool isTest(int test) {
    if (testID == test)
      doSubTest = Arm;
    return parentStatusIdx == -1 || doSubTest != UNSET;
  }

  CSCOutputImpl *out() { return output; }
  void log(bool condition, std::string const &msg, csc::CSCMsgType type = csc::Message_T);
  void logSummary() {
    if (!sum.str().empty())
      output->output(csc::Message_T, "\nSummary:\n%s", sum.str().c_str());
  }
};

//-----------------------------------------------------------------------------
/*! @def UT_CATCH_OR_FAIL
  A convenience macro to run a piece of code, then verify that the result of
  running that code is throwing of a particular exception.

  This macro is especially useful if you need to verify that a class function
  properly handles invalid arguments and other error conditions.  For
  example, to verify that a call to stack's pop() method throws a
  StackUnderflow exception, the following test code could be written:

  @verbatim
  UT_CATCH_OR_FAIL(StackUnderflow, stack.pop())
  @endverbatim

  A pass result is generated if the exception is caught, a
  fail result otherwise.
*/
//-----------------------------------------------------------------------------
#define UT_CATCH_OR_FAIL(exceptionWhichShouldBeThrown, codeWhichShouldThrow)\
  try {\
    codeWhichShouldThrow;\
    std::string msg("Expecting ");\
    msg.append(#exceptionWhichShouldBeThrown).append(" for: ");\
    msg.append(#codeWhichShouldThrow);\
    out.log(true, msg, csc::Error_T);\
  }\
  catch (exceptionWhichShouldBeThrown &exc) {\
    std::string const &errMsg(exc.getMessage());\
    std::string msg("Caught expected ");\
    msg.append(errMsg.c_str());\
    out.log(false, msg, csc::Error_T);\
  }

#define BEGIN_SUBTEST(condition) if (out.isTest(condition)) { out.indent();
#define END_SUBTEST(msg) out.unindent(msg); }
#define SUBTEST(condition, code, msg)\
  BEGIN_SUBTEST(condition)\
  code;\
  END_SUBTEST(msg)

char const *const CSCFilterStr[] = {
  "BYPASS", "NOTCH", "F_1_KHZ", "F_1P4_KHZ", "F_5_KHZ",
  "F_10_KHZ", "F_22_KHZ", "F_25_KHZ",
  "F_100_KHZ", "F_110_KHZ", "F_150_KHZ", "F_250_KHZ",
  "F_1P2_MHZ", "F_12_MHZ", "F_50_MHZ", "F_100_MHZ", ""};
char const *const CSCSignalModeStr[] = {
  "GROUND", "DIFFERENTIAL", "SINGLE_ENDED", "SINGLE_ENDED_PLUS", "SINGLE_ENDED_MINUS", ""};
char const *const CSCHfTerminationStr[] = {
  "DIG_HF_TERMINATION_50", "DIG_HF_TERMINATION_500", "DIG_HF_TERMINATION_HIZ", ""};
char const *const CSCTriggerFEventStr[] = {
  "FE_STEP_TRIGGER", "FE_RAMP_UP", "FE_RAMP_DOWN", "FE_START", ""};
char const *const CSCTriggerStr[] = {
  "TQ_SOFTWARE", "TQ_GATE_LB", "TQ_GATE_BP", "TQ_GATE_INVERTED_LB", "TQ_GATE_INVERTED_BP",
  "TQ_RISING_EDGE_LB", "TQ_RISING_EDGE_BP", "TQ_FALLING_EDGE_LB", "TQ_FALLING_EDGE_BP",
  "TQ_ANY_EDGE_LB", "TQ_ANY_EDGE_BP", "TQ_DISABLE",
  "TQ_DIRECT_LB", "TQ_DIRECT_BP", "TQ_INVERTED_LB", "TQ_INVERTED_BP", ""};

class UT_Multiwave
{
public:
  UT_Multiwave(Logger &out);

  void unitTest();

  void getModSlot();
  //void readConfig();
#ifdef CSC_BENCHMARK_EN
  void benchmarkTest();
#endif

  void waveArbitraryTest();
  void waveRampTest();
  void waveSineTest();
  // alarm eeprom api test ?
  void armCtrlTest();
  void clockTest();
  void ddsCtrlTest();
  void inputCtrlTest();
  void memoryTest();
  void connectionCtrlTest();
  void outputCtrlTest();
  void pmuTest();

private:
  Logger &out;
  csc::UINT32 module;
  csc::UINT32 slot;
  csc::UINT32 boardVersion;
  CSCMultiWaveType *type;
  csc::SignalID sigAwg;
  csc::SignalID sigDig;
  csc::SignalID sigAll;

  typedef void (CSCMultiWaveType:: *FilterFunction)(csc::SignalID, CSC::DMD::CSCFilterSelections);
  template<typename VALTYPE, typename CLASSTYPE>
  void set1enum(std::string const &name, CLASSTYPE *driver, void (CLASSTYPE:: *function)(csc::SignalID, VALTYPE), char const *const values[], csc::SignalID sig, int validValues);
  template<typename VALTYPE>
  void set2enum(std::string const &name, void (CSCMultiWaveType:: *function)(csc::SignalID, double, VALTYPE), char const *const values[], csc::SignalID sig, int validValues, double range);
  void connectionTest(CSCMultiWaveTypeMux *const mux, csc::SignalID sig, int muxes[]);
  template<typename VALTYPE, typename CLASSTYPE>
  void setget1(std::string const &name, CLASSTYPE *const driver, void (CLASSTYPE:: *SET)(csc::SignalID, VALTYPE), void (CLASSTYPE:: *GET)(csc::SignalID, VALTYPE &), csc::SignalID sig, VALTYPE setVal, VALTYPE getVal, VALTYPE lsb = 0);
  template<typename VALTYPE, typename CLASSTYPE>
  void setget2(std::string const &name, CLASSTYPE *const driver, void (CLASSTYPE:: *SET)(csc::SignalID, VALTYPE, VALTYPE), void (CLASSTYPE:: *GET)(csc::SignalID, VALTYPE &), csc::SignalID sig, VALTYPE setVal1, VALTYPE setVal2, VALTYPE getVal, VALTYPE lsb = 0);
  void pmuModeTest(CSCMultiWaveTypePmu *const pmu, csc::SignalID sig, int validValues);
};

csc::teInstrumentType const typeID = csc::keInstrumentType_MULTI_WAVE;

void setupResMap(Logger &out) {
  typedef std::vector<csc::UINT32> UINT32List;
  UINT32List mods;
  UINT32List slots;
  UT_ServicesUtil util;
  if (!util.getTestHeadConfigMapByInstType(typeID, mods, slots)) {
    out.out()->output(csc::Error_T, "Error: UT_ServicesUtil::getTestHeadConfigMapByInstType()\n");
    return;
  }

  int const boardOffset = 0;
  int const numSlots = slots.size();
  std::vector<csc::teInstrumentType> types(numSlots, typeID);
  UINT32List brdOffsets(numSlots, boardOffset);
  if (!util.createDiagonalResMap(mods, slots, types, brdOffsets)) {
    out.out()->output(csc::Error_T, "Error: UT_ServicesUtil::createDiagonalResMap()\n");
    return;
  }
}
}

int main(int argc, char *argv[])
{
  std::string helpOption("-h");
  if((argc > 1) && helpOption == argv[1]) {
    help();
    return 0;
  }

  int const testnum = (argc > 1) ? atoi(argv[1]) : 0;
  Logger out(testnum);
  int result = 0;

  try {
    CSCInstrumentManager *instMgr = CSCInstrumentManager::getIMInstance();
    instMgr->initIM();
    instMgr->initInstruments();
    instMgr->initCleanup();

    setupResMap(out);

    UT_Multiwave ut(out);
    SUBTEST(Multiwave, ut.unitTest(), "UT_MULTIWAVE");
    if (out.isSubTestFail())
      result = 4;
    out.logSummary();
  }
  catch (CSCErrorException &exc) {
    result = 3;
    out.out()->output(csc::Error_T, exc.getMessage().c_str());
  }
  catch (std::domain_error const &exc) {
    result = 2;
    out.out()->output(csc::Message_T, exc.what());
  }

  std::string msg((result) ? "FAIL" : "PASS");
  msg.append(": UT_MULTIWAVE\n");
  out.out()->output(csc::Message_T, msg.c_str());
  return result;
}

// UT_InstCollect.cpp creates the resource map such as: diagonal, all awg, all dig, all sigs
UT_Multiwave::UT_Multiwave(Logger &log) :
  out(log), type(0),
  sigAwg((typeID << 24) | 0x8),
  sigDig((typeID << 24) | 0x9),
  sigAll((typeID << 24) | 0xA)
{}

void Logger::log(bool condition, std::string const &msg, csc::CSCMsgType type)
{
  if (parentStatusIdx == -1)
    return;
  if (condition) {
#ifdef DEBUG_LOG
    std::ostringstream stat;
    stat << statusIdx;// << " " << parentStatusIdx << " " << doSubTest;
    output->output(type, stat.str().c_str());
#endif
    std::string lmsg(1, '*');
    lmsg.append(indentStr).append("FAIL: ").append(msg);
    if ('\n' != lmsg.at(lmsg.length() - 1))
      lmsg.append(1, '\n');
    if (statusIdx == 1)
      sum << lmsg;
    output->output(type, lmsg.c_str());
    status.set(statusIdx);
  }
  else if (!isLogPass)
    return;
  else {
#ifdef DEBUG_LOG
    std::ostringstream stat;
    stat << statusIdx;// << " " << parentStatusIdx << " " << doSubTest;
    output->output(type, stat.str().c_str());
#endif
    std::string lmsg(1, ' ');
    lmsg.append(indentStr).append("PASS: ").append(msg);
    if ('\n' != lmsg.at(lmsg.length() - 1))
      lmsg.append(1, '\n');
    if (statusIdx == 1)
      sum << lmsg;
    output->output(type, lmsg.c_str());
  }
}

void UT_Multiwave::unitTest()
{
  type = static_cast<CSCMultiWaveType *>(CSCRM_ServicesResMapInterfaceImpl::getInterface()->getInstrumentTypePtr(typeID));
  if (!type) {
    std::string msg("No");
    msg.append(getInstrumentTypeName(typeID)).append(" instrument available\n");
    out.log(true, msg);
  }

  getModSlot();
  boardVersion = type->getBoardVersion(sigAll);
  std::ostringstream msg;
  msg << "\nUnit Test Results for Multiwave version " << boardVersion << ":\n";
  out.out()->output(csc::Message_T, msg.str().c_str());

  //readConfig();

  SUBTEST(ArbitraryWave, waveArbitraryTest(), "CSCMultiWaveArbitraryWave");
  SUBTEST(RampWave, waveRampTest(), "CSCMultiWaveRampWave");
  SUBTEST(SineWave, waveSineTest(), "CSCMultiWaveSineWave");
  SUBTEST(ArmCtrl, armCtrlTest(), "ArmCtrl");
  SUBTEST(Clock, clockTest(), "Clock");
  SUBTEST(DdsCtrl, ddsCtrlTest(), "DdsCtrl");
  SUBTEST(InputCtrl, inputCtrlTest(), "InputCtrl");
  SUBTEST(Memory, memoryTest(), "Memory");
  SUBTEST(ConnectionCtrl, connectionCtrlTest(), "ConnectionCtrl");
  SUBTEST(OutputCtrl, outputCtrlTest(), "OutputCtrl");
  SUBTEST(Pmu, pmuTest(), "Pmu");
}

void UT_Multiwave::getModSlot()
{
  // get first Multiwave module slot from test head config
  CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
  typedef std::vector<CSCTHConfigMap::SlotConfigMap> SlotConfigMapList;
  SlotConfigMapList slots;
  pMsgDrvIf->getTestHeadConfig(slots);

  for (SlotConfigMapList::iterator itr(slots.begin()), itrEnd(slots.end()); itr != itrEnd; ++itr) {
    csc::InstrumentTypeID instrumentType_ID = createInstrumentTypeID(itr->get_m_instrumentType(), 0);
    if (getInstrumentType(instrumentType_ID) == typeID) {
      module  = itr->get_m_module();
      slot = itr->get_m_slot();
      break;
    }
  }
}

void UT_Multiwave::waveArbitraryTest()
{
  CSCMultiWaveArbitraryWave wave("Wave");

  //********** creation
  BEGIN_SUBTEST(ArbitraryWaveCtor) {
  {
    CSCMultiWaveArbitraryWave wave(""); // warning: accept empty string
    out.log(!wave.getName().empty(), "Wave name empty string");
  }
  // gross tests
  out.log("Wave" != wave.getName(), "Wave name C Style string");
  {
    std::string const name("StringWave");
    CSCMultiWaveArbitraryWave wave(name);
    out.log(name != wave.getName(), "Wave name C++ string");
  }
  END_SUBTEST("Constructor") }

  //********** void setDspWaveform (DspWaveform *dspWaveformPointer)
  //********** DspWaveform * getDspWaveform ()
  BEGIN_SUBTEST(ArbitraryWaveDsp) {
  // warning: no default value
  UT_CATCH_OR_FAIL(CSCException, wave.getDspWaveform());
  // negative tests
  wave.setDspWaveform(0); // warning: accept null ptr
  out.log(wave.getDspWaveform(), "set/get null DspWaveform pointer");
  // gross tests
  wave.setDspWaveform(new DspWaveform());
  DspWaveform const *const dsp(wave.getDspWaveform());
  out.log(!dsp || !dsp->getName().empty(), "set/get unnamed DspWaveform");
  END_SUBTEST("set/get DspWaveform") }

  //********** void setPath (CSC::DMD::CSCSignalPath path)
  //********** CSC::DMD::CSCSignalPath getPath ()
  BEGIN_SUBTEST(ArbitraryWavePath) {
  // warning: no default value
  UT_CATCH_OR_FAIL(CSCException, wave.getPath());
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, wave.setPath(static_cast<CSC::DMD::CSCSignalPath>(-1)));
  // gross tests
  CSC::DMD::CSCSignalPath sigPath = CSC::DMD::LOW_FREQUENCY;
  wave.setPath(sigPath);
  out.log(sigPath != wave.getPath(), "set/get signal path LOW_FREQUENCY");
  sigPath = CSC::DMD::HIGH_FREQUENCY;
  wave.setPath(sigPath);
  out.log(sigPath != wave.getPath(), "set/get signal path HIGH_FREQUENCY");
  END_SUBTEST("set/get Path") }

  //********** void setLength (unsigned long length)
  //********** unsigned long getLength ()
  BEGIN_SUBTEST(ArbitraryWaveLength) {
  // warning: no default value
  UT_CATCH_OR_FAIL(CSCException, wave.getLength());
  // boundary tests
  wave.setLength(0L);
  out.log(0L != wave.getLength(), "set/get min length");
  wave.setLength(ULONG_MAX);
  out.log(ULONG_MAX != wave.getLength(), "set/get max length");
  END_SUBTEST("set/get Length") }

  //********** void setIncrement (unsigned long inc)
  //********** unsigned long getIncrement ()
  BEGIN_SUBTEST(ArbitraryWaveIncrement) {
  { // default value
    unsigned long defVal = wave.getIncrement();
    std::ostringstream msg;
    msg << "get default increment = " << defVal;
    out.log(false, msg.str().c_str());
  }
  // boundary tests
  wave.setIncrement(0L);
  out.log(0L != wave.getIncrement(), "set/get min increment");
  wave.setIncrement(ULONG_MAX);
  out.log(ULONG_MAX != wave.getIncrement(), "set/get max increment");
  END_SUBTEST("set/get Increment") }

  //********** void setOffset (unsigned long offset)
  //********** unsigned long getOffset ()
  BEGIN_SUBTEST(ArbitraryWaveOffset) {
  { // default value
    unsigned long defVal = wave.getOffset();
    std::ostringstream msg;
    msg << "get default offset = " << defVal;
    out.log(false, msg.str());
  }
  // boundary tests
  wave.setOffset(0L);
  out.log(0L != wave.getOffset(), "set/get min offset");
  wave.setOffset(ULONG_MAX);
  out.log(ULONG_MAX != wave.getOffset(), "set/get max offset");
  END_SUBTEST("set/get Offset") }

  //********** void setLoop (double loop)
  //********** double getLoop ()
  BEGIN_SUBTEST(ArbitraryWaveLoop) {
  { // default value
    double defVal = wave.getLoop();
    std::ostringstream msg;
    msg << "get default loop = " << defVal;
    out.log(false, msg.str());
  }
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, wave.setLoop(-1.0));
  // boundary tests
  wave.setLoop(0.0);
  out.log(0.0 != wave.getLoop(), "set/get min loop");
  wave.setLoop(DBL_MAX);
  out.log(DBL_MAX != wave.getLoop(), "set/get max loop");
  END_SUBTEST("set/get Loop") }

  //********** void setAmplitude (double amplitude)
  //********** double getAmplitude ()
  BEGIN_SUBTEST(ArbitraryWaveAmplitude) {
  { // default value
    double defVal = wave.getAmplitude();
    std::ostringstream msg;
    msg << "get default amplitude = " << defVal;
    out.log(false, msg.str());
  }
  // boundary tests
  wave.setAmplitude(-DBL_MAX);
  out.log(-DBL_MAX != wave.getAmplitude(), "set/get min amplitude");
  wave.setAmplitude(DBL_MAX);
  out.log(DBL_MAX != wave.getAmplitude(), "set/get max amplitude");
  END_SUBTEST("set/get Amplitude") }

  //********** void setRange (double range)
  //********** double getRange ()
  BEGIN_SUBTEST(ArbitraryWaveRange) {
  // warning: no default value
  UT_CATCH_OR_FAIL(CSCException, wave.getRange());
  // boundary tests
  wave.setRange(-DBL_MAX);
  out.log(-DBL_MAX != wave.getRange(), "set/get min range");
  wave.setRange(DBL_MAX);
  out.log(DBL_MAX != wave.getRange(), "set/get max range");
  END_SUBTEST("set/get Range") }

  //********** void setSegmentCount (unsigned long segmentCount)
  //********** unsigned long getSegmentCount ()
  BEGIN_SUBTEST(ArbitraryWaveSegmentCount) {
  { // default value
    unsigned long defVal = wave.getSegmentCount();
    std::ostringstream msg;
    msg << "get default segment count = " << defVal;
    out.log(false, msg.str());
  }
  // boundary tests
  wave.setSegmentCount(0L);
  out.log(0L != wave.getSegmentCount(), "set/get min segment count");
  wave.setSegmentCount(ULONG_MAX);
  out.log(ULONG_MAX != wave.getSegmentCount(), "set/get max segment count");
  END_SUBTEST("set/get SegmentCount") }
}

void UT_Multiwave::waveRampTest()
{
  CSCMultiWaveRampWave wave("Wave");

  //********** creation
  BEGIN_SUBTEST(RampWaveCtor) {
  {
    CSCMultiWaveRampWave wave(""); // warning: accept empty string
    out.log(!wave.getName().empty(), "Wave name empty string");
  }
  // gross tests
  out.log("Wave" != wave.getName(), "Wave name C Style string");
  {
    std::string const name("StringWave");
    CSCMultiWaveRampWave wave(name);
    out.log(name != wave.getName(), "Wave name C++ string");
  }
  END_SUBTEST("Constructor") }

  //********** void setPath (CSC::DMD::CSCSignalPath path)
  //********** CSC::DMD::CSCSignalPath getPath ()
  BEGIN_SUBTEST(RampWavePath) {
  // warning: no default value
  UT_CATCH_OR_FAIL(CSCException, wave.getPath());
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, wave.setPath(static_cast<CSC::DMD::CSCSignalPath>(-1)));
  // gross tests
  CSC::DMD::CSCSignalPath sigPath = CSC::DMD::LOW_FREQUENCY;
  wave.setPath(sigPath);
  out.log(sigPath != wave.getPath(), "set/get signal path LOW_FREQUENCY");
  sigPath = CSC::DMD::HIGH_FREQUENCY;
  wave.setPath(sigPath);
  out.log(sigPath != wave.getPath(), "set/get signal path HIGH_FREQUENCY");
  END_SUBTEST("set/get Path") }

  //********** void setLoop (double loop)
  //********** double getLoop ()
  BEGIN_SUBTEST(RampWaveLoop) {
  // warning: no default value
  UT_CATCH_OR_FAIL(CSCException, wave.getLoop());
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, wave.setLoop(-1.0));
  // boundary tests
  wave.setLoop(0.0);
  out.log(LOOP_FOREVER != wave.getLoop(), "set/get min loop");
  wave.setLoop(DBL_MAX);
  out.log(DBL_MAX != wave.getLoop(), "set/get max loop");
  END_SUBTEST("set/get Loop") }

  //********** void setMin (double minU)
  //********** double getMin ()
  BEGIN_SUBTEST(RampWaveMin) {
  // warning: no default value
  UT_CATCH_OR_FAIL(CSCException, wave.getMin());
  // boundary tests
  wave.setMin(-DBL_MAX);
  out.log(-DBL_MAX != wave.getMin(), "set/get min minimum voltage");
  wave.setMin(DBL_MAX);
  out.log(DBL_MAX != wave.getMin(), "set/get max minimum voltage");
  END_SUBTEST("set/get Min") }

  //********** void setMax (double maxU)
  //********** double getMax ()
  BEGIN_SUBTEST(RampWaveMax) {
  // warning: no default value
  UT_CATCH_OR_FAIL(CSCException, wave.getMax());
  // boundary tests
  wave.setMax(-DBL_MAX);
  out.log(-DBL_MAX != wave.getMax(), "set/get min maximum voltage");
  wave.setMax(DBL_MAX);
  out.log(DBL_MAX != wave.getMax(), "set/get max maximum voltage");
  END_SUBTEST("set/get Max") }

  //********** void setStartDirection (rampDirection_t direction)
  //********** rampDirection_t getStartDirection ()
  BEGIN_SUBTEST(RampWaveStartDirection) {
  // warning: no default value
  UT_CATCH_OR_FAIL(CSCException, wave.getStartDirection());
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, wave.setStartDirection(static_cast<CSCMultiWaveRampWave::rampDirection_t>(-1)));
  // gross tests
  CSCMultiWaveRampWave::rampDirection_t startDir = CSCMultiWaveRampWave::DIRECTION_POSITIVE;
  wave.setStartDirection(startDir);
  out.log(startDir != wave.getStartDirection(), "set/get start direction DIRECTION_POSITIVE");
  startDir = CSCMultiWaveRampWave::DIRECTION_NEGATIVE;
  wave.setStartDirection(startDir);
  out.log(startDir != wave.getStartDirection(), "set/get start direction DIRECTION_NEGATIVE");
  END_SUBTEST("set/get StartDirection") }

  //********** void setSlewRatePositive (double pos)
  //********** double getSlewRatePositive ()
  BEGIN_SUBTEST(RampWaveSlewRatePositive) {
  // warning: no default value
  UT_CATCH_OR_FAIL(CSCException, wave.getSlewRatePositive());
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, wave.setSlewRatePositive(-DBL_MIN));
  // boundary tests
  wave.setSlewRatePositive(0.0);
  out.log(0.0 != wave.getSlewRatePositive(), "set/get min slewRatePositive");
  wave.setSlewRatePositive(DBL_MAX);
  out.log(DBL_MAX != wave.getSlewRatePositive(), "set/get max slewRatePositive");
  END_SUBTEST("set/get SlewRatePositive") }

  //********** void setSlewRateNegative (double neg)
  //********** double getSlewRateNegative ()
  BEGIN_SUBTEST(RampWaveSlewRateNegative) {
  // warning: no default value
  UT_CATCH_OR_FAIL(CSCException, wave.getSlewRateNegative());
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, wave.setSlewRateNegative(-DBL_MIN));
  // boundary tests
  wave.setSlewRateNegative(0.0);
  out.log(0.0 != wave.getSlewRateNegative(), "set/get min slewRateNegative");
  wave.setSlewRateNegative(DBL_MAX);
  out.log(DBL_MAX != wave.getSlewRateNegative(), "set/get max slewRateNegative");
  END_SUBTEST("set/get SlewRateNegative") }

  //********** void setStartOffset (double start)
  //********** double getStartOffset ()
  BEGIN_SUBTEST(RampWaveStartOffset) {
  // warning: no default value
  UT_CATCH_OR_FAIL(CSCException, wave.getStartOffset());
  // boundary tests
  wave.setStartOffset(-DBL_MAX);
  out.log(-DBL_MAX != wave.getStartOffset(), "set/get min startOffset");
  wave.setStartOffset(DBL_MAX);
  out.log(DBL_MAX != wave.getStartOffset(), "set/get max startOffset");
  END_SUBTEST("set/get StartOffset") }
}

void UT_Multiwave::waveSineTest()
{
  CSCMultiWaveSineWave wave("Wave");

  //********** creation
  BEGIN_SUBTEST(SineWaveCtor) {
  {
    CSCMultiWaveSineWave wave(""); // warning: accept empty string
    out.log(!wave.getName().empty(), "Wave name empty string");
  }
  // gross tests
  out.log("Wave" != wave.getName(), "Wave name C Style string");
  {
    std::string const name("StringWave");
    CSCMultiWaveSineWave wave(name);
    out.log(name != wave.getName(), "Wave name C++ string");
  }
  END_SUBTEST("Constructor") }

  //********** void setPath (CSC::DMD::CSCSignalPath path)
  //********** CSC::DMD::CSCSignalPath getPath ()
  BEGIN_SUBTEST(SineWavePath) {
  // warning: no default value
  UT_CATCH_OR_FAIL(CSCException, wave.getPath());
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, wave.setPath(static_cast<CSC::DMD::CSCSignalPath>(-1)));
  // gross tests
  CSC::DMD::CSCSignalPath sigPath = CSC::DMD::LOW_FREQUENCY;
  wave.setPath(sigPath);
  out.log(sigPath != wave.getPath(), "set/get signal path LOW_FREQUENCY");
  sigPath = CSC::DMD::HIGH_FREQUENCY;
  wave.setPath(sigPath);
  out.log(sigPath != wave.getPath(), "set/get signal path HIGH_FREQUENCY");
  END_SUBTEST("set/get Path") }

  //********** void setPhaseOffset (double offset)
  //********** unsigned long getOffset ()
  BEGIN_SUBTEST(SineWaveOffset) {
  { // default value
    double defVal = wave.getOffset();
    std::ostringstream msg;
    msg << "get default offset = " << defVal;
    out.log(false, msg.str());
  }
  // negative tests
  double const offsetConst = 1024.0 / 2.0 / M_PI;
  UT_CATCH_OR_FAIL(CSCException, wave.setPhaseOffset(-DBL_MIN));
  UT_CATCH_OR_FAIL(CSCException, wave.setPhaseOffset(ULONG_MAX / offsetConst + DBL_MIN));
  // boundary tests
  out.log(0L != wave.getOffset(), "set double/get ulong 0 offset");
  wave.setPhaseOffset(0.0);
  out.log(0L != wave.getOffset(), "set double/get ulong 0 offset");
  wave.setPhaseOffset(0.5 / offsetConst - DBL_MIN);
  out.log(0L != wave.getOffset(), "set double/get ulong 0.5-LSB offset");
  wave.setPhaseOffset(0.5 / offsetConst);
  out.log(1L != wave.getOffset(), "set double/get ulong 0.5 offset");
  wave.setPhaseOffset(1.0 / offsetConst);
  out.log(1L != wave.getOffset(), "set double/get ulong 1 offset");
  wave.setPhaseOffset(ULONG_MAX / offsetConst);
  out.log(ULONG_MAX != wave.getOffset(), "set double/get ulong ULONG_MAX offset");
  END_SUBTEST("set/get Offset") }

  //********** void setAmplitude (double amplitude)
  //********** double getAmplitude ()
  BEGIN_SUBTEST(SineWaveAmplitude) {
  // warning: no default value
  UT_CATCH_OR_FAIL(CSCException, wave.getAmplitude());
  // boundary tests
  wave.setAmplitude(-DBL_MAX);
  out.log(DBL_MAX != wave.getAmplitude(), "set/get min amplitude");
  wave.setAmplitude(DBL_MAX);
  out.log(DBL_MAX != wave.getAmplitude(), "set/get max amplitude");
  END_SUBTEST("set/get Amplitude") }

  //********** void setIncrement (unsigned long inc)
  //********** unsigned long getIncrement ()
  BEGIN_SUBTEST(SineWaveIncrement) {
  { // default value
    unsigned long defVal = wave.getIncrement();
    std::ostringstream msg;
    msg << "get default increment = " << defVal;
    out.log(false, msg.str().c_str());
  }
  // boundary tests
  wave.setIncrement(0L);
  out.log(0L != wave.getIncrement(), "set/get min increment");
  wave.setIncrement(ULONG_MAX);
  out.log(ULONG_MAX != wave.getIncrement(), "set/get max increment");
  END_SUBTEST("set/get Increment") }

  //********** void setLoop (double loop)
  //********** void setLoop (unsigned long loop)
  //********** double getLoop ()
  BEGIN_SUBTEST(SineWaveLoop) {
  { // default value
    double defVal = wave.getLoop();
    std::ostringstream msg;
    msg << "get default loop = " << defVal;
    out.log(false, msg.str());
  }
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, wave.setLoop(-DBL_MIN));
  // boundary tests
  wave.setLoop(0UL);
  out.log(0.0 != wave.getLoop(), "set ulong/get min loop");
  wave.setLoop(0.0);
  out.log(0.0 != wave.getLoop(), "set double/get min loop");
  // What is the real HW MAX?
  wave.setLoop(ULONG_MAX);
  out.log(ULONG_MAX != wave.getLoop(), "set ulong/get max loop");
  wave.setLoop(DBL_MAX);
  out.log(DBL_MAX != wave.getLoop(), "set double/get max loop");
  END_SUBTEST("set/get Loop") }
}

void UT_Multiwave::armCtrlTest()
{
  DspWaveform dspWave;
  dspWave.create(1024, DspWaveform::wftPolar, "Wave");

  //********** void armAWG (CSCMultiWaveRipples *waveFormObject)
  BEGIN_SUBTEST(ArmCtrlAwg_Wave) {
    BEGIN_SUBTEST(ArmCtrlAwg_WaveArbitrary) {
    // negative tests
    CSCMultiWaveArbitraryWave *wave = 0;
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // null waveform
    wave = new CSCMultiWaveArbitraryWave("WaveArbitrary");
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // no Path
    wave->setPath(CSC::DMD::LOW_FREQUENCY);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // no wave stored in memory

    wave->setDspWaveform(&dspWave);
    type->memory()->loadWaveform(sigAwg, wave);
    wave->setAmplitude(DBL_MAX);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // amplitude out of bound
    wave->setPath(CSC::DMD::HIGH_FREQUENCY);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // amplitude out of bound
    wave->setAmplitude(0.5);
    wave->setIncrement(ULONG_MAX);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // increment out of bound
    wave->setPath(CSC::DMD::LOW_FREQUENCY);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // increment out of bound
    wave->setOffset(ULONG_MAX);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // offset out of bound
    wave->setPath(CSC::DMD::HIGH_FREQUENCY);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // offset out of bound
    // test loop value? not check in code
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigDig, wave)); // sigDig for awg command
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAll, wave)); // sigAll for awg command
    wave->setPath(CSC::DMD::LOW_FREQUENCY);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigDig, wave)); // sigDig for awg command
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAll, wave)); // sigAll for awg command

    // gross tests
    type->armAwg(sigAwg, wave);
    wave->setPath(CSC::DMD::HIGH_FREQUENCY);
    type->armAwg(sigAwg, wave);

    delete wave;
    END_SUBTEST("armAWG(CSCMultiWaveRipples *arbitraryWave)") }
    BEGIN_SUBTEST(ArmCtrlAwg_WaveRamp) {
    // negative tests
    CSCMultiWaveRampWave *wave = new CSCMultiWaveRampWave("WaveRamp");
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // no Path
    wave->setPath(CSC::DMD::LOW_FREQUENCY);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // no min
    wave->setMin(DBL_MAX);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // no max
    wave->setMax(DBL_MAX);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // no +slewRate
    wave->setSlewRatePositive(0.0);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // no -slewRate
    wave->setSlewRateNegative(0.0);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // no offset
    wave->setStartOffset(DBL_MAX);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // no direction
    wave->setStartDirection(CSCMultiWaveRampWave::DIRECTION_POSITIVE);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // no loop
    wave->setLoop(1.0);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // not LOOP_FOREVER loop
    wave->setSlewRatePositive(5.0);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // invalid -slew
    wave->setSlewRateNegative(5.0);
    wave->setSlewRatePositive(0.0);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // invalid +slew
    try { // gross tests
      wave->setSlewRatePositive(5.0);
      type->armAwg(sigAwg, wave);
      wave->setLoop(LOOP_FOREVER); // LOOP_FOREVER = 0.0
      type->armAwg(sigAwg, wave);
      wave->setStartDirection(CSCMultiWaveRampWave::DIRECTION_NEGATIVE);
      type->armAwg(sigAwg, wave);
      out.log(false, "armAwg(sigAwg, rampWave) LOW_FREQUENCY");
    }
    catch (CSCException &exc) {
      std::string const &errMsg(exc.getMessage());
      std::string msg("armAwg(sigAwg, rampWave) LOW_FREQUENCY, caught unexpected ");
      msg.append(errMsg.c_str());
      out.log(true, msg, csc::Error_T);
    }

    wave->setPath(CSC::DMD::HIGH_FREQUENCY);
    wave->setLoop(DBL_MAX);
    wave->setSlewRatePositive(0.0);
    wave->setSlewRateNegative(0.0);
    // negative tests
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // not LOOP_FOREVER loop
    wave->setSlewRatePositive(5.0);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // invalid -slew
    wave->setSlewRateNegative(5.0);
    wave->setSlewRatePositive(0.0);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // invalid +slew
    try { // gross tests
      wave->setSlewRatePositive(5.0);
      type->armAwg(sigAwg, wave);
      wave->setLoop(LOOP_FOREVER); // LOOP_FOREVER = 0.0
      type->armAwg(sigAwg, wave);
      wave->setStartDirection(CSCMultiWaveRampWave::DIRECTION_NEGATIVE);
      type->armAwg(sigAwg, wave);
      out.log(false, "armAwg(sigAwg, rampWave) HIGH_FREQUENCY");
    }
    catch (CSCException &exc) {
      std::string const &errMsg(exc.getMessage());
      std::string msg("armAwg(sigAwg, rampWave) HIGH_FREQUENCY, caught unexpected ");
      msg.append(errMsg.c_str());
      out.log(true, msg, csc::Error_T);
    }

    // negative tests
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigDig, wave)); // sigDig for awg command
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAll, wave)); // sigAll for awg command
    delete wave;
    END_SUBTEST("armAWG(CSCMultiWaveRipples *rampWave)") }
    BEGIN_SUBTEST(ArmCtrlAwg_WaveSine) {
    // negative tests
    CSCMultiWaveSineWave *wave = new CSCMultiWaveSineWave("WaveSine");
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // no Path
    wave->setPath(CSC::DMD::LOW_FREQUENCY);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // no amplitude
    wave->setAmplitude(-DBL_MAX);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // invalid amplitude
    wave->setAmplitude(DBL_MAX);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // invalid amplitude
    try { // gross tests
      wave->setAmplitude(0.0);
      type->armAwg(sigAwg, wave);
      wave->setIncrement(0L);
      type->armAwg(sigAwg, wave);
      wave->setIncrement(ULONG_MAX);
      type->armAwg(sigAwg, wave);
      wave->setLoop(0UL);
      type->armAwg(sigAwg, wave);
      wave->setLoop(LOOP_FOREVER);
      type->armAwg(sigAwg, wave);
      wave->setLoop(ULONG_MAX);
      type->armAwg(sigAwg, wave);
      wave->setLoop(DBL_MAX);
      type->armAwg(sigAwg, wave);
      out.log(false, "armAwg(sigAwg, sineWave) LOW_FREQUENCY");
    }
    catch (CSCException &exc) {
      std::string const &errMsg(exc.getMessage());
      std::string msg("armAwg(sigAwg, sineWave) LOW_FREQUENCY, caught unexpected ");
      msg.append(errMsg.c_str());
      out.log(true, msg, csc::Error_T);
    }
    wave->setPath(CSC::DMD::HIGH_FREQUENCY);
    wave->setAmplitude(-DBL_MAX);
    // negative tests
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // invalid amplitude
    wave->setAmplitude(DBL_MAX);
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAwg, wave)); // invalid amplitude
    try { // gross tests
      wave->setAmplitude(0.0);
      type->armAwg(sigAwg, wave);
      wave->setIncrement(0L);
      type->armAwg(sigAwg, wave);
      wave->setIncrement(ULONG_MAX);
      type->armAwg(sigAwg, wave);
      wave->setLoop(0UL);
      type->armAwg(sigAwg, wave);
      wave->setLoop(LOOP_FOREVER);
      type->armAwg(sigAwg, wave);
      wave->setLoop(ULONG_MAX);
      type->armAwg(sigAwg, wave);
      wave->setLoop(DBL_MAX);
      type->armAwg(sigAwg, wave);
      out.log(false, "armAwg(sigAwg, sineWave) HIGH_FREQUENCY");
    }
    catch (CSCException &exc) {
      std::string const &errMsg(exc.getMessage());
      std::string msg("armAwg(sigAwg, sineWave) HIGH_FREQUENCY, caught unexpected ");
      msg.append(errMsg.c_str());
      out.log(true, msg, csc::Error_T);
    }

    // negative tests
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigDig, wave)); // sigDig for awg command
    UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAll, wave)); // sigAll for awg command
    delete wave;
    END_SUBTEST("armAWG(CSCMultiWaveRipples *sineWave)") }
  END_SUBTEST("armAWG(CSCMultiWaveRipples *)") }

  //********** void armAWG ()
  BEGIN_SUBTEST(ArmCtrlAwg) {
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigDig)); // sigDig for awg command
  UT_CATCH_OR_FAIL(CSCException, type->armAwg(sigAll)); // sigAll for awg command
  // gross tests
  type->armAwg(sigAwg);
  END_SUBTEST("armAWG()") }

  //********** void armDIG (CSC::DMD::CSCSignalPath path)
  BEGIN_SUBTEST(ArmCtrlDig_Path) {
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->armAcp(sigAwg, CSC::DMD::LOW_FREQUENCY)); // sigAwg for awg command
  UT_CATCH_OR_FAIL(CSCException, type->armAcp(sigAll, CSC::DMD::LOW_FREQUENCY)); // sigAll for awg command
  UT_CATCH_OR_FAIL(CSCException, type->armAcp(sigDig, static_cast<CSC::DMD::CSCSignalPath>(-1))); //invalid Path
  // gross tests
  type->armAcp(sigDig, CSC::DMD::LOW_FREQUENCY);
  type->armAcp(sigDig, CSC::DMD::HIGH_FREQUENCY);
  END_SUBTEST("armDIG(CSC::DMD::CSCSignalPath)") }

  //********** void armDIG (CSCMultiWaveRipples *waveFormObject)
  BEGIN_SUBTEST(ArmCtrlDig_Wave) {
    BEGIN_SUBTEST(ArmCtrlDig_WaveArbitrary) {
    // negative tests
    CSCMultiWaveArbitraryWave *wave = 0;
    UT_CATCH_OR_FAIL(CSCException, type->armAcp(sigDig, wave)); // null waveform
    wave = new CSCMultiWaveArbitraryWave("WaveArbitrary");
    UT_CATCH_OR_FAIL(CSCException, type->armAcp(sigDig, wave)); // no Path
    wave->setPath(CSC::DMD::LOW_FREQUENCY);
    UT_CATCH_OR_FAIL(CSCException, type->armAcp(sigDig, wave)); // no wave stored in memory

    wave->setDspWaveform(&dspWave);
    type->memory()->loadWaveform(sigDig, wave);
    wave->setLength(ULONG_MAX);
    UT_CATCH_OR_FAIL(CSCException, type->armAcp(sigDig, wave)); // length out of bound
    wave->setPath(CSC::DMD::HIGH_FREQUENCY);
    UT_CATCH_OR_FAIL(CSCException, type->armAcp(sigDig, wave)); // length out of bound
    wave->setLength(1024);
    wave->setIncrement(ULONG_MAX);
    UT_CATCH_OR_FAIL(CSCException, type->armAcp(sigDig, wave)); // increment out of bound
    wave->setPath(CSC::DMD::LOW_FREQUENCY);
    UT_CATCH_OR_FAIL(CSCException, type->armAcp(sigDig, wave)); // increment out of bound
    UT_CATCH_OR_FAIL(CSCException, type->armAcp(sigAwg, wave)); // sigDig for awg command
    UT_CATCH_OR_FAIL(CSCException, type->armAcp(sigAll, wave)); // sigAll for awg command
    wave->setPath(CSC::DMD::HIGH_FREQUENCY);
    UT_CATCH_OR_FAIL(CSCException, type->armAcp(sigAwg, wave)); // sigDig for awg command
    UT_CATCH_OR_FAIL(CSCException, type->armAcp(sigAll, wave)); // sigAll for awg command

    // gross tests
    type->armAcp(sigDig, wave);
    wave->setPath(CSC::DMD::LOW_FREQUENCY);
    type->armAcp(sigDig, wave);

    delete wave;
    END_SUBTEST("armAWG(CSCMultiWaveRipples *arbitraryWave)") }

  // negative tests
  CSCMultiWaveRampWave waveRamp("WaveRamp");
  UT_CATCH_OR_FAIL(CSCException, type->armAcp(sigDig, &waveRamp)); // not arbitrary
  CSCMultiWaveSineWave waveSine("WaveSine");
  UT_CATCH_OR_FAIL(CSCException, type->armAcp(sigDig, &waveSine)); // not arbitrary
  END_SUBTEST("armDIG(CSCMultiWaveRipples *)") }
}

void UT_Multiwave::clockTest()
{
  CSCMultiWaveTypeClock *const clock = type->clock();

  //********** void setClockDivider (CSC::DMD::CSCClockSelection clock, unsigned long divider)
  BEGIN_SUBTEST(ClockDivider) {
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, clock->setClockDivider(sigAwg, static_cast<CSC::DMD::CSCClockSelection>(-1), 0));
  UT_CATCH_OR_FAIL(CSCException, clock->setClockDivider(sigDig, static_cast<CSC::DMD::CSCClockSelection>(-1), 0));
  UT_CATCH_OR_FAIL(CSCException, clock->setClockDivider(sigAll, static_cast<CSC::DMD::CSCClockSelection>(-1), 0));
  //gross tests
  for (csc::SignalID sig = sigAwg; sig <= sigAll; ++sig) {
    std::string str((sig == sigAwg) ? "sigAwg, " : (sig == sigDig) ? "sigDig, " : (sig == sigAll) ? "sigAll, " : "Unknown, ");
    try {
      clock->setClockDivider(sig, CSC::DMD::CLOCK_1, 0);
      clock->setClockDivider(sig, CSC::DMD::CLOCK_1, ULONG_MAX);
      clock->setClockDivider(sig, CSC::DMD::CLOCK_2, 0);
      clock->setClockDivider(sig, CSC::DMD::CLOCK_2, ULONG_MAX);
      std::string msg("setClockDivider ");
      msg.append(str);
      out.log(false, msg);
    }
    catch (CSCException &exc) {
      std::string const &errMsg(exc.getMessage());
      std::string msg("with (");
      msg.append(str).append("), caught unexpected ").append(errMsg.c_str());
      out.log(true, msg, csc::Error_T);
    }
  }
  END_SUBTEST("setClockDivider") }

  //********** void setClockEnable (bool enable)
  BEGIN_SUBTEST(ClockEnable) {
  //gross tests
  for (csc::SignalID sig = sigAwg; sig <= sigAll; ++sig) {
    std::string str((sig == sigAwg) ? "sigAwg, " : (sig == sigDig) ? "sigDig, " : (sig == sigAll) ? "sigAll, " : "Unknown, ");
    try {
      clock->setClockEnable(sig, false);
      clock->setClockEnable(sig, true);
      std::string msg("setClockEnable ");
      msg.append(str);
      out.log(false, msg);
    }
    catch (CSCException &exc) {
      std::string const &errMsg(exc.getMessage());
      std::string msg("with (");
      msg.append(str).append("), caught unexpected ").append(errMsg.c_str());
      out.log(true, msg, csc::Error_T);
    }
  }
  END_SUBTEST("setClockEnable") }

  //********** void setClock (CSC::DMD::CSCClockSelection clock, double frequency, unsigned long divider, bool enable)
  BEGIN_SUBTEST(Clock_Divider) {
  double const multiplier = 10.0;
  double const fmin = 315e6 * multiplier, fmax = 390e6 * multiplier, dlsb = 1e-6/*DBL_MIN*/;
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, clock->setClock(sigAwg, static_cast<CSC::DMD::CSCClockSelection>(-1), 0.0, 0, false));
  UT_CATCH_OR_FAIL(CSCException, clock->setClock(sigAwg, CSC::DMD::CLOCK_1, fmin - dlsb, 0, false));
  UT_CATCH_OR_FAIL(CSCException, clock->setClock(sigAwg, CSC::DMD::CLOCK_2, fmax + dlsb, 0, false));
  UT_CATCH_OR_FAIL(CSCException, clock->setClock(sigDig, CSC::DMD::CLOCK_1, fmin - dlsb, 0, false));
  UT_CATCH_OR_FAIL(CSCException, clock->setClock(sigDig, CSC::DMD::CLOCK_2, fmax + dlsb, 0, false));
  UT_CATCH_OR_FAIL(CSCException, clock->setClock(sigAll, CSC::DMD::CLOCK_1, fmin - dlsb, 0, false));
  UT_CATCH_OR_FAIL(CSCException, clock->setClock(sigAll, CSC::DMD::CLOCK_2, fmax + dlsb, 0, false));
  //gross tests
  for (csc::SignalID sig = sigAwg; sig <= sigAll; ++sig) {
    std::string str((sig == sigAwg) ? "sigAwg, " : (sig == sigDig) ? "sigDig, " : (sig == sigAll) ? "sigAll, " : "Unknown, ");
    try {
      clock->setClock(sig, CSC::DMD::CLOCK_1, fmin, 0, false);
      clock->setClock(sig, CSC::DMD::CLOCK_1, fmin, 0, true);
      clock->setClock(sig, CSC::DMD::CLOCK_1, fmin, ULONG_MAX, false);
      clock->setClock(sig, CSC::DMD::CLOCK_1, fmin, ULONG_MAX, true);
      clock->setClock(sig, CSC::DMD::CLOCK_1, fmax, 0, false);
      clock->setClock(sig, CSC::DMD::CLOCK_1, fmax, 0, true);
      clock->setClock(sig, CSC::DMD::CLOCK_1, fmax, ULONG_MAX, false);
      clock->setClock(sig, CSC::DMD::CLOCK_1, fmax, ULONG_MAX, true);
      clock->setClock(sig, CSC::DMD::CLOCK_2, fmin, 0, false);
      clock->setClock(sig, CSC::DMD::CLOCK_2, fmin, 0, true);
      clock->setClock(sig, CSC::DMD::CLOCK_2, fmin, ULONG_MAX, false);
      clock->setClock(sig, CSC::DMD::CLOCK_2, fmin, ULONG_MAX, true);
      clock->setClock(sig, CSC::DMD::CLOCK_2, fmax, 0, false);
      clock->setClock(sig, CSC::DMD::CLOCK_2, fmax, 0, true);
      clock->setClock(sig, CSC::DMD::CLOCK_2, fmax, ULONG_MAX, false);
      clock->setClock(sig, CSC::DMD::CLOCK_2, fmax, ULONG_MAX, true);
      std::string msg("setClockEnable ");
      msg.append(str);
      out.log(false, msg);
    }
    catch (CSCException &exc) {
      std::string const &errMsg(exc.getMessage());
      std::string msg("with (");
      msg.append(str).append("), caught unexpected ").append(errMsg.c_str());
      out.log(true, msg, csc::Error_T);
    }
  }
  END_SUBTEST("setClock with divider") }

  //********** void setClock (CSC::DMD::CSCSignalPath path, double frequency, CSC::DMD::CSCClockSelection clock)
  BEGIN_SUBTEST(Clock_SignalPath) {
  /* should also have an UT in RTOM for this one, calling type methods:
    methods previously tested from dds() and clock()
    setAcpHfClock(csc::SignalID, bool)
    setAcpLfClock(csc::SignalID, bool)
    setAwgHfClock(csc::SignalID, bool)
    setAwgLfClock(csc::SignalID, bool)
  */
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfClock(sigAll, false));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfClock(sigAll, false));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgHfClock(sigAll, false));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgLfClock(sigAll, false));
  for (csc::SignalID sig = sigAwg; sig < sigAll; ++sig) {
    std::string str((sig == sigAwg) ? "sigAwg, " : (sig == sigDig) ? "sigDig, " : "Unknown, ");
    try {
      //gross tests
      type->setAcpHfClock(sig, false);
      type->setAcpHfClock(sig, true);
      type->setAcpLfClock(sig, false);
      type->setAcpLfClock(sig, true);
      type->setAwgHfClock(sig, false);
      type->setAwgHfClock(sig, true);
      type->setAwgLfClock(sig, false);
      type->setAwgLfClock(sig, true);
      std::string msg("set{Acp/Awg}{Hf/Lf}Clock ");
      msg.append(str);
      out.log(false, msg);
    }
    catch (CSCException &exc) {
      std::string const &errMsg(exc.getMessage());
      std::string msg("with (");
      msg.append(str).append("), caught unexpected ").append(errMsg.c_str());
      out.log(true, msg, csc::Error_T);
    }
  }
  END_SUBTEST("setClock with SignalPath") }
}

void UT_Multiwave::ddsCtrlTest()
{
  CSCMultiWaveTypeDDS *const dds = type->dds();

  //********** void setRefFrequency (CSC::DMD::CSCClockSelection clock, double frequency)
  BEGIN_SUBTEST(DdsCtrlFrequency) {
  double const fmin = 315e6, fmax = 390e6, dlsb = 1e-7/*DBL_MIN*/;
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, dds->setRefFrequency(sigAll, static_cast<CSC::DMD::CSCClockSelection>(-1), fmin));
  UT_CATCH_OR_FAIL(CSCException, dds->setRefFrequency(sigAll, CSC::DMD::CLOCK_1, fmin - dlsb));
  UT_CATCH_OR_FAIL(CSCException, dds->setRefFrequency(sigAll, CSC::DMD::CLOCK_2, fmax + dlsb));
  //gross tests
  try {
    dds->setRefFrequency(sigAll, CSC::DMD::CLOCK_1, fmin);
    dds->setRefFrequency(sigAll, CSC::DMD::CLOCK_1, fmax);
    dds->setRefFrequency(sigAll, CSC::DMD::CLOCK_2, fmin);
    dds->setRefFrequency(sigAll, CSC::DMD::CLOCK_2, fmax);
    out.log(false, "setRefFrequency");
  }
  catch (CSCException &exc) {
    out.log(true, exc.getMessage(), csc::Error_T);
  }
  END_SUBTEST("setRefFrequency") }

  //********** void enableRefClock (CSC::DMD::CSCClockSelection clock, bool enable)
  BEGIN_SUBTEST(DdsCtrlEnable) {
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, dds->enableRefClock(sigAll, static_cast<CSC::DMD::CSCClockSelection>(-1), false));
  //gross tests
  try {
    dds->enableRefClock(sigAll, CSC::DMD::CLOCK_1, false);
    dds->enableRefClock(sigAll, CSC::DMD::CLOCK_1, true);
    dds->enableRefClock(sigAll, CSC::DMD::CLOCK_2, false);
    dds->enableRefClock(sigAll, CSC::DMD::CLOCK_2, true);
    out.log(false, "enableRefClock");
  }
  catch (CSCException &exc) {
    out.log(true, exc.getMessage(), csc::Error_T);
  }
  END_SUBTEST("enableRefClock") }

  //********** void powerUpRefClock (CSC::DMD::CSCClockSelection clock, bool enable)
  BEGIN_SUBTEST(DdsCtrlPowerUp) {
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, dds->powerUpRefClock(sigAll, static_cast<CSC::DMD::CSCClockSelection>(-1), false));
  //gross tests
  try {
    dds->enableRefClock(sigAll, CSC::DMD::CLOCK_1, false);
    dds->enableRefClock(sigAll, CSC::DMD::CLOCK_1, true);
    dds->enableRefClock(sigAll, CSC::DMD::CLOCK_2, false);
    dds->enableRefClock(sigAll, CSC::DMD::CLOCK_2, true);
    out.log(false, "powerUpRefClock");
  }
  catch (CSCException &exc) {
    out.log(true, exc.getMessage(), csc::Error_T);
  }
  END_SUBTEST("powerUpRefClock") }
}

template<typename VALTYPE, typename CLASSTYPE>
void UT_Multiwave::set1enum(std::string const &name, CLASSTYPE *driver, void (CLASSTYPE:: *function)(csc::SignalID, VALTYPE), char const *const values[], csc::SignalID sig, int validValues)
{
  std::string str((sig == sigAwg) ? "sigAwg, " : (sig == sigDig) ? "sigDig, " : (sig == sigAll) ? "sigAll, " : "Unknown, ");
  int idx = -1;
  while (values[++idx] != "") {
    VALTYPE val((VALTYPE)(idx));//static_cast<VALTYPE>(idx));
    if (validValues & (1 << idx)) {
      // gross tests
      try {
        (driver->*function)(sig, val);
        std::string msg(name);
        msg.append(str).append(values[idx]).append(")");
        out.log(false, msg);
      }
      catch (CSCException &exc) {
        std::string const &errMsg(exc.getMessage());
        std::string msg("with (");
        msg.append(str).append(values[idx]).append("), caught unexpected ").append(errMsg.c_str());
        out.log(true, msg, csc::Error_T);
      }
    }
    else {
      // negative tests
      try {
        (driver->*function)(sig, val);
        std::string msg("Expecting CSCException for: ");
        msg.append(name).append(str).append(values[idx]).append(")");
        out.log(true, msg, csc::Error_T);
      }
      catch (CSCException &exc) {
        std::string const &errMsg(exc.getMessage());
        std::string msg("with (");
        msg.append(str).append(values[idx]).append("), caught expected ").append(errMsg.c_str());
        out.log(false, msg, csc::Error_T);
      }
    }
  }
}

template<typename VALTYPE>
void UT_Multiwave::set2enum(std::string const &name, void (CSCMultiWaveType:: *function)(csc::SignalID, double, VALTYPE), char const *const values[], csc::SignalID sig, int validValues, double range)
{
  std::string str((sig == sigAwg) ? "sigAwg, " : (sig == sigDig) ? "sigDig, " : (sig == sigAll) ? "sigAll, " : "Unknown, ");
  int idx = -1;
  while (values[++idx] != "") {
    VALTYPE val(static_cast<VALTYPE>(idx));
    if (validValues & (1 << idx)) {
      // gross tests
      try {
        (type->*function)(sig, range, val);
        std::ostringstream msg;
        msg << name << str << range << ", " << values[idx] << ")";
        out.log(false, msg.str());
      }
      catch (CSCException &exc) {
        std::ostringstream msg;
        msg << "with (" << str << range << ", " << values[idx] << "), caught unexpected " << exc.getMessage();
        out.log(true, msg.str(), csc::Error_T);
      }
    }
    else {
      // negative tests
      try {
        (type->*function)(sig, range, val);
        std::ostringstream msg;
        msg << "Expecting CSCException for: " << name << str << range << ", " << values[idx] << ")";
        out.log(true, msg.str(), csc::Error_T);
      }
      catch (CSCException &exc) {
        std::ostringstream msg;
        msg << "with (" << str << range << ", " << values[idx] << "), caught expected " << exc.getMessage();
        out.log(false, msg.str(), csc::Error_T);
      }
    }
  }
}

char const *const CSCRunStatusStr[] = {
  "READY", "BUSY", "ARMED", "UNKNOWN_STATUS", ""};

void UT_Multiwave::inputCtrlTest()
{
  //********** void setLfOSRMode (unsigned long divider, CSC::DMD::CSCFilterTypeSettings mode)
  BEGIN_SUBTEST(InputCtrlLfOSRMode) {
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfOSRMode(sigAwg, 8, CSC::DMD::FULLY_FILTERED));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfOSRMode(sigAll, 8, CSC::DMD::FULLY_FILTERED));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfOSRMode(sigDig, 0, CSC::DMD::FULLY_FILTERED));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfOSRMode(sigDig, ULONG_MAX, CSC::DMD::PARTIAL_FILTERED));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfOSRMode(sigDig, 8, static_cast<CSC::DMD::CSCFilterTypeSettings>(-1)));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfOSRMode(sigDig, 4, CSC::DMD::PARTIAL_FILTERED));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfOSRMode(sigDig, 4, CSC::DMD::FULLY_FILTERED));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfOSRMode(sigDig, 256, CSC::DMD::PARTIAL_FILTERED));
  // gross tests
  unsigned long divider = 8;
  do {
    std::ostringstream msg;
    msg << "setAcpLfOSRMode(sigDig, " << divider << ", FULLY_FILTERED)";
    try {
      type->setAcpLfOSRMode(sigDig, divider, CSC::DMD::FULLY_FILTERED);
      out.log(false, msg.str());
    }
    catch (CSCException &exc) {
      std::ostringstream errMsg;
      errMsg << msg << ", caught unexpected " << exc.getMessage();
      out.log(true, msg.str(), csc::Error_T);
    }
  } while ((divider <<= 1) <= 256);
  divider = 8;
  do {
    std::ostringstream msg;
    msg << "setAcpLfOSRMode(sigDig, " << divider << ", PARTIAL_FILTERED)";
    try {
      type->setAcpLfOSRMode(sigDig, divider, CSC::DMD::PARTIAL_FILTERED);
      out.log(false, msg.str());
    }
    catch (CSCException &exc) {
      std::ostringstream errMsg;
      errMsg << msg << ", caught unexpected " << exc.getMessage();
      out.log(true, msg.str(), csc::Error_T);
    }
  } while ((divider <<= 1) < 256);
  END_SUBTEST("setAcpLfOSRMode") }

  //********** void start ()
  //********** void stop ()
  BEGIN_SUBTEST(InputCtrlStartStop) {
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->startAcp(sigAwg));
  UT_CATCH_OR_FAIL(CSCException, type->startAcp(sigAll));
  UT_CATCH_OR_FAIL(CSCException, type->stopAcp(sigAwg));
  UT_CATCH_OR_FAIL(CSCException, type->stopAcp(sigAll));
  // gross tests
  type->startAcp(sigDig);
  type->stopAcp(sigDig);
  END_SUBTEST("start/stop") }

  //********** void setHfLowPassFilter (CSC::DMD::CSCFilterSelections filter)
  //********** void setLfLowPassFilter (CSC::DMD::CSCFilterSelections filter)
  BEGIN_SUBTEST(InputCtrlFilter) {
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfLowPassFilter(sigAwg, CSC::DMD::BYPASS));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfLowPassFilter(sigAll, CSC::DMD::BYPASS));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfLowPassFilter(sigDig, static_cast<CSC::DMD::CSCFilterSelections>(-1)));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfLowPassFilter(sigAwg, CSC::DMD::BYPASS));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfLowPassFilter(sigAll, CSC::DMD::BYPASS));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfLowPassFilter(sigDig, static_cast<CSC::DMD::CSCFilterSelections>(-1)));
  // gross tests
  int validValues = // from datasheet
      1 << CSC::DMD::BYPASS   | 1 << CSC::DMD::F_1P2_MHZ |
      1 << CSC::DMD::F_12_MHZ | 1 << CSC::DMD::F_50_MHZ;
  set1enum<CSC::DMD::CSCFilterSelections, CSCMultiWaveType>("setAcpHfLowPassFilter(", type, &CSCMultiWaveType::setAcpHfLowPassFilter, CSCFilterStr, sigDig, validValues);
  validValues = // from datasheet
      1 << CSC::DMD::BYPASS    | 1 << CSC::DMD::NOTCH |
      1 << CSC::DMD::F_25_KHZ  |
      1 << CSC::DMD::F_100_KHZ | 1 << CSC::DMD::F_250_KHZ;
  validValues |= 1 << CSC::DMD::F_22_KHZ; // to catch deprecation warning
  set1enum<CSC::DMD::CSCFilterSelections, CSCMultiWaveType>("setAcpLfLowPassFilter(", type, &CSCMultiWaveType::setAcpLfLowPassFilter, CSCFilterStr, sigDig, validValues);
  END_SUBTEST("setHfLowPassFilter/setLfLowPassFilter") }

  //********** void setHfRange (double range, CSC::DMD::CSCChannelConfiguration mode)
  //********** void setLfRange (double range, CSC::DMD::CSCChannelConfiguration mode)
  BEGIN_SUBTEST(InputCtrlRange) {
  int validValues = 0;
   // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfRange(sigAwg, 1.0, CSC::DMD::DIFFERENTIAL));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfRange(sigAll, 1.0, CSC::DMD::DIFFERENTIAL));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfRange(sigDig, 1.0, static_cast<CSC::DMD::CSCChannelConfiguration>(-1)));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfRange(sigDig, 0.0, CSC::DMD::DIFFERENTIAL));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfRange(sigDig, 3.331, CSC::DMD::DIFFERENTIAL));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfRange(sigAwg, 1.0, CSC::DMD::DIFFERENTIAL));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfRange(sigAll, 1.0, CSC::DMD::DIFFERENTIAL));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfRange(sigDig, 1.0, static_cast<CSC::DMD::CSCChannelConfiguration>(-1)));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfRange(sigDig, 0.0, CSC::DMD::DIFFERENTIAL));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfRange(sigDig, 10.001, CSC::DMD::DIFFERENTIAL));
  // gross tests
  validValues = 1 << CSC::DMD::DIFFERENTIAL | 1 << CSC::DMD::SINGLE_ENDED;
  set2enum<CSC::DMD::CSCChannelConfiguration>("setAcpHfRange(", &CSCMultiWaveType::setAcpHfRange, CSCSignalModeStr, sigDig, validValues, DBL_MIN);
  set2enum<CSC::DMD::CSCChannelConfiguration>("setAcpHfRange(", &CSCMultiWaveType::setAcpHfRange, CSCSignalModeStr, sigDig, validValues, 1.0);
  set2enum<CSC::DMD::CSCChannelConfiguration>("setAcpHfRange(", &CSCMultiWaveType::setAcpHfRange, CSCSignalModeStr, sigDig, validValues, 3.33);
  set2enum<CSC::DMD::CSCChannelConfiguration>("setAcpLfRange(", &CSCMultiWaveType::setAcpLfRange, CSCSignalModeStr, sigDig, validValues, DBL_MIN);
  set2enum<CSC::DMD::CSCChannelConfiguration>("setAcpLfRange(", &CSCMultiWaveType::setAcpLfRange, CSCSignalModeStr, sigDig, validValues, 1.25);
  set2enum<CSC::DMD::CSCChannelConfiguration>("setAcpLfRange(", &CSCMultiWaveType::setAcpLfRange, CSCSignalModeStr, sigDig, validValues, 2.5);
  set2enum<CSC::DMD::CSCChannelConfiguration>("setAcpLfRange(", &CSCMultiWaveType::setAcpLfRange, CSCSignalModeStr, sigDig, validValues, 5.0);
  set2enum<CSC::DMD::CSCChannelConfiguration>("setAcpLfRange(", &CSCMultiWaveType::setAcpLfRange, CSCSignalModeStr, sigDig, validValues, 10.0);
  END_SUBTEST("setHfRange/setLfRange") }

  //********** void setHfInputTermination (CSC::DMD::CSCChannelConfiguration mode)
  BEGIN_SUBTEST(InputCtrlSignalMode) {
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfInputTermination(sigAwg, CSC::DMD::DIFFERENTIAL));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfInputTermination(sigAll, CSC::DMD::DIFFERENTIAL));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfInputTermination(sigDig, static_cast<CSC::DMD::CSCChannelConfiguration>(-1)));
  // gross tests
  int validValues = 1 << CSC::DMD::DIFFERENTIAL | 1 << CSC::DMD::SINGLE_ENDED;
  set1enum<CSC::DMD::CSCChannelConfiguration, CSCMultiWaveType>("setAcpHfInputTermination(", type, &CSCMultiWaveType::setAcpHfInputTermination, CSCSignalModeStr, sigDig, validValues);
  END_SUBTEST("setHfInputTermination") }

  //********** void setHfTermMinus (CSC::DMD::CSCDIGHighFreqTermination term)
  //********** void setHfTermPlus (CSC::DMD::CSCDIGHighFreqTermination term)
  BEGIN_SUBTEST(InputCtrlTermination) {
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfTermMinus(sigAwg, CSC::DMD::DIG_HF_TERMINATION_50));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfTermMinus(sigAll, CSC::DMD::DIG_HF_TERMINATION_50));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfTermMinus(sigDig, static_cast<CSC::DMD::CSCDIGHighFreqTermination>(-1)));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfTermPlus(sigAwg, CSC::DMD::DIG_HF_TERMINATION_50));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfTermPlus(sigAll, CSC::DMD::DIG_HF_TERMINATION_50));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfTermPlus(sigDig, static_cast<CSC::DMD::CSCDIGHighFreqTermination>(-1)));
  // gross tests
  int validValues = 1 << CSC::DMD::DIG_HF_TERMINATION_50 | 1 << CSC::DMD::DIG_HF_TERMINATION_500;
  set1enum<CSC::DMD::CSCDIGHighFreqTermination, CSCMultiWaveType>("setAcpHfTermMinus(", type, &CSCMultiWaveType::setAcpHfTermMinus, CSCHfTerminationStr, sigDig, validValues);
  set1enum<CSC::DMD::CSCDIGHighFreqTermination, CSCMultiWaveType>("setAcpHfTermPlus(", type, &CSCMultiWaveType::setAcpHfTermPlus, CSCHfTerminationStr, sigDig, validValues);
  END_SUBTEST("setHfTermMinus/setHfTermPlus") }

  //********** void apply (CSCMultiWaveRipples *waveObject)
  BEGIN_SUBTEST(InputCtrlApply) {
  // negative tests
  // rtom UT should check waveObject can accept only CSCMultiWaveArbitraryWave
  CSCMultiWaveArbitraryWave *wave = 0;
  UT_CATCH_OR_FAIL(CSCException, type->applyAcp(sigDig, wave)); // null waveform
  wave = new CSCMultiWaveArbitraryWave("WaveArbitrary");
  UT_CATCH_OR_FAIL(CSCException, type->applyAcp(sigDig, wave)); // no Path
  wave->setPath(CSC::DMD::LOW_FREQUENCY);
  UT_CATCH_OR_FAIL(CSCException, type->applyAcp(sigDig, wave)); // no wave stored in memory

  DspWaveform dspWave;
  dspWave.create(1024, DspWaveform::wftPolar, "Wave");
  wave->setDspWaveform(&dspWave);
  type->memory()->loadWaveform(sigDig, wave);
  wave->setLength(ULONG_MAX);
  UT_CATCH_OR_FAIL(CSCException, type->applyAcp(sigDig, wave)); // length out of bound
  wave->setPath(CSC::DMD::HIGH_FREQUENCY);
  UT_CATCH_OR_FAIL(CSCException, type->applyAcp(sigDig, wave)); // length out of bound
  wave->setLength(1024);
  wave->setIncrement(ULONG_MAX);
  UT_CATCH_OR_FAIL(CSCException, type->applyAcp(sigDig, wave)); // increment out of bound
  wave->setPath(CSC::DMD::LOW_FREQUENCY);
  UT_CATCH_OR_FAIL(CSCException, type->applyAcp(sigDig, wave)); // increment out of bound
  UT_CATCH_OR_FAIL(CSCException, type->applyAcp(sigAwg, wave)); // sigDig for awg command
  UT_CATCH_OR_FAIL(CSCException, type->applyAcp(sigAll, wave)); // sigAll for awg command
  wave->setPath(CSC::DMD::HIGH_FREQUENCY);
  UT_CATCH_OR_FAIL(CSCException, type->applyAcp(sigAwg, wave)); // sigDig for awg command
  UT_CATCH_OR_FAIL(CSCException, type->applyAcp(sigAll, wave)); // sigAll for awg command

    // gross tests
  type->applyAcp(sigDig, wave);
  wave->setPath(CSC::DMD::LOW_FREQUENCY);
  type->applyAcp(sigDig, wave);

  delete wave;
  END_SUBTEST("apply(CSCMultiWaveRipples *)") }

  //********** void powerUpLf (bool powerUp)
  //********** void resetLf ()
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->powerUpLf(sigAwg, false));
  UT_CATCH_OR_FAIL(CSCException, type->powerUpLf(sigAll, false));
  UT_CATCH_OR_FAIL(CSCException, type->resetAcpLf(sigAwg));
  UT_CATCH_OR_FAIL(CSCException, type->resetAcpLf(sigAll));
  // gross tests
  type->powerUpLf(sigDig, false);
  type->powerUpLf(sigDig, true);
  type->resetAcpLf(sigDig);
  out.log(false, "powerUpLf/resetLf");

  //********** void setHfClock (bool on)
  //********** void setLfClock (bool on)
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfClock(sigAwg, false));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpHfClock(sigAll, false));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfClock(sigAwg, false));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfClock(sigAll, false));
  // gross tests
  type->setAcpHfClock(sigDig, false);
  type->setAcpHfClock(sigDig, true);
  type->setAcpLfClock(sigDig, false);
  type->setAcpLfClock(sigDig, true);
  out.log(false, "setHfClock/setLfClock");

  //********** bool waitForCaptureFinish (double t=5.0)
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->waitForAcpCaptureFinish(sigAwg));
  UT_CATCH_OR_FAIL(CSCException, type->waitForAcpCaptureFinish(sigAll));
  // gross tests
  type->waitForAcpCaptureFinish(sigDig);
  type->waitForAcpCaptureFinish(sigDig, 10);
  out.log(false, "waitForCaptureFinish");

  //********** void forceEvent (CSC::DMD::CSCTriggerForceEvent event)
  BEGIN_SUBTEST(InputCtrlForceEvent) {
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->doAcpForceEvent(sigAwg, CSC::DMD::FE_STEP_TRIGGER));
  UT_CATCH_OR_FAIL(CSCException, type->doAcpForceEvent(sigAll, CSC::DMD::FE_STEP_TRIGGER));
  UT_CATCH_OR_FAIL(CSCException, type->doAcpForceEvent(sigDig, static_cast<CSC::DMD::CSCTriggerForceEvent>(-1)));
  // gross tests
  int validValues = 1 << CSC::DMD::FE_STEP_TRIGGER | 1 << CSC::DMD::FE_START;
  set1enum<CSC::DMD::CSCTriggerForceEvent, CSCMultiWaveType>("doAcpForceEvent(", type, &CSCMultiWaveType::doAcpForceEvent, CSCTriggerFEventStr, sigDig, validValues);
  END_SUBTEST("forceEvent") }

  //********** void selectStartInput (const CSC::DMD::CSCTriggerQualification &qualification)
  //********** void selectStepTrigger (const CSC::DMD::CSCTriggerQualification &qualification)
  BEGIN_SUBTEST(InputCtrlTrigger) {
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->selectStartInput(sigAwg, CSC::DMD::TQ_SOFTWARE));
  UT_CATCH_OR_FAIL(CSCException, type->selectStartInput(sigAll, CSC::DMD::TQ_SOFTWARE));
  UT_CATCH_OR_FAIL(CSCException, type->selectStartInput(sigDig, static_cast<CSC::DMD::CSCTriggerQualification>(-1)));
  UT_CATCH_OR_FAIL(CSCException, type->selectStepTrigger(sigAwg, CSC::DMD::TQ_SOFTWARE));
  UT_CATCH_OR_FAIL(CSCException, type->selectStepTrigger(sigAll, CSC::DMD::TQ_SOFTWARE));
  UT_CATCH_OR_FAIL(CSCException, type->selectStepTrigger(sigDig, static_cast<CSC::DMD::CSCTriggerQualification>(-1)));
  // gross tests
  int validValues = // from api docs
      1 << CSC::DMD::TQ_SOFTWARE         |
      1 << CSC::DMD::TQ_GATE_LB          | 1 << CSC::DMD::TQ_GATE_BP          |
      1 << CSC::DMD::TQ_GATE_INVERTED_LB | 1 << CSC::DMD::TQ_GATE_INVERTED_BP |
      1 << CSC::DMD::TQ_RISING_EDGE_LB   | 1 << CSC::DMD::TQ_RISING_EDGE_BP   |
      1 << CSC::DMD::TQ_FALLING_EDGE_LB  | 1 << CSC::DMD::TQ_FALLING_EDGE_BP  |
      1 << CSC::DMD::TQ_ANY_EDGE_LB      | 1 << CSC::DMD::TQ_ANY_EDGE_BP;
  set1enum<CSC::DMD::CSCTriggerQualification const &, CSCMultiWaveType>("selectStartInput(", type, &CSCMultiWaveType::selectStartInput, CSCTriggerStr, sigDig, validValues);
  validValues = // from api docs
      1 << CSC::DMD::TQ_SOFTWARE        | 1 << CSC::DMD::TQ_DISABLE         |
      1 << CSC::DMD::TQ_RISING_EDGE_LB  | 1 << CSC::DMD::TQ_RISING_EDGE_BP  |
      1 << CSC::DMD::TQ_FALLING_EDGE_LB | 1 << CSC::DMD::TQ_FALLING_EDGE_BP |
      1 << CSC::DMD::TQ_ANY_EDGE_LB     | 1 << CSC::DMD::TQ_ANY_EDGE_BP;
  set1enum<CSC::DMD::CSCTriggerQualification const &, CSCMultiWaveType>("selectStepTrigger(", type, &CSCMultiWaveType::selectStepTrigger, CSCTriggerStr, sigDig, validValues);
  END_SUBTEST("selectStartInput/selectStepTrigger") }

  //********** void enableOutputClock(bool enable)
  //********** bool isOutputClockEnabled()
  BEGIN_SUBTEST(InputCtrlOutputClock) {
  bool status;
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->enableOutputClock(sigAwg, false));
  UT_CATCH_OR_FAIL(CSCException, type->enableOutputClock(sigAll, false));
  UT_CATCH_OR_FAIL(CSCException, type->isOutputClockEnabled(sigAwg, status));
  UT_CATCH_OR_FAIL(CSCException, type->isOutputClockEnabled(sigAll, status));
  { // default value
    type->isOutputClockEnabled(sigDig, status);
    std::ostringstream msg;
    msg << "get default acp OutputClock [0] = " << status;
    out.log(false != status, msg.str());
  }
  // gross tests
  CSCMultiWaveTypeDigitizer *const acp = type->acp();
  setget1<bool, CSCMultiWaveTypeDigitizer>("enableOutputClock/isOutputClockEnabled(", acp, &CSCMultiWaveTypeDigitizer::enableOutputClock, &CSCMultiWaveTypeDigitizer::isOutputClockEnabled, sigDig, false, false);
  setget1<bool, CSCMultiWaveTypeDigitizer>("enableOutputClock/isOutputClockEnabled(", type, &CSCMultiWaveTypeDigitizer::enableOutputClock, &CSCMultiWaveTypeDigitizer::isOutputClockEnabled, sigDig, true, true);
  END_SUBTEST("enableOutputClock/isOutputClockEnabled") }

  //********** CSC::DMD::CSCRunStatus getStatus ()
  // has to be after all other InputCtrl and ArmCtrl tests both are used to test getStatus
  // getStatus should be tested in FT with valid acp tests
  BEGIN_SUBTEST(InputCtrlStatus) {
  CSC::DMD::CSCRunStatus status;
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->getAcpStatus(sigAwg, status));
  UT_CATCH_OR_FAIL(CSCException, type->getAcpStatus(sigAll, status));
  { // default value
    type->getAcpStatus(sigDig, status);
    std::ostringstream msg;
    msg << "get default acp status [" << CSCRunStatusStr[CSC::DMD::READY] << "] = " << CSCRunStatusStr[status];
    out.log(CSC::DMD::READY != status, msg.str());
  }
  // should be in FT or online since HW behavior is required
  if (UT_ServicesUtil::isOnline()) {
    // gross tests
    type->armAcp(sigDig, CSC::DMD::LOW_FREQUENCY);
    { // arm value
      type->getAcpStatus(sigDig, status);
      std::ostringstream msg;
      msg << "get armed acp status [" << CSCRunStatusStr[CSC::DMD::ARMED] << "] = " << CSCRunStatusStr[status];
      out.log(CSC::DMD::ARMED != status, msg.str());
    }

    type->startAcp(sigDig);
    { // busy value
      type->getAcpStatus(sigDig, status);
      std::ostringstream msg;
      msg << "get busy acp status [" << CSCRunStatusStr[CSC::DMD::BUSY] << "] = " << CSCRunStatusStr[status];
      out.log(CSC::DMD::BUSY != status, msg.str());
    }

    type->waitForAcpCaptureFinish(sigDig, 1000);
    { // ready value
      type->getAcpStatus(sigDig, status);
      std::ostringstream msg;
      msg << "get ready acp status [" << CSCRunStatusStr[CSC::DMD::READY] << "] = " << CSCRunStatusStr[status];
      out.log(CSC::DMD::READY != status, msg.str());
    }

    type->stopAcp(sigDig);
    { // ready value
      type->getAcpStatus(sigDig, status);
      std::ostringstream msg;
      msg << "get ready acp status [" << CSCRunStatusStr[CSC::DMD::READY] << "] = " << CSCRunStatusStr[status];
      out.log(CSC::DMD::READY != status, msg.str());
    }
    // It's not possible to test for UNKNOWN_STATUS value
    // TODO: need test cannot load waveform when not in ready state?
  }
  END_SUBTEST("getStatus") }
}

void UT_Multiwave::memoryTest()
{
  CSCMultiWaveTypeMemory *const mem = type->memory();

  //********** void getWaveform (CSCMultiWaveArbitraryWave *waveFormObject)
  //********** void loadWaveform (CSCMultiWaveArbitraryWave *waveFormObject)
  //********** void createWaveform (CSCMultiWaveArbitraryWave *waveFormObject)
  //********** void removeWaveform (CSCMultiWaveArbitraryWave *waveFormObject)
  //default
  CSCMultiWaveArbitraryWave *wave = 0;
  UT_CATCH_OR_FAIL(CSCException, mem->getWaveform(sigAwg, wave)); // null ptr
  UT_CATCH_OR_FAIL(CSCException, mem->createWaveform(sigAwg, wave)); // null ptr
  UT_CATCH_OR_FAIL(CSCException, mem->loadWaveform(sigAwg, wave)); // null ptr
  UT_CATCH_OR_FAIL(CSCException, mem->removeWaveform(sigAwg, wave)); // null ptr

  wave = new CSCMultiWaveArbitraryWave("WaveArbitrary");
  // danger MLK: getWaveform if succeed will set new DspWaveform in arbiwave, thus potentially leak old DspWaveform if created on heap, who owns dspWaveform? should check (warning...)?
  UT_CATCH_OR_FAIL(CSCException, mem->getWaveform(sigAwg, wave)); // no path
  UT_CATCH_OR_FAIL(CSCException, mem->createWaveform(sigAwg, wave)); // no path
  UT_CATCH_OR_FAIL(CSCException, mem->loadWaveform(sigAwg, wave)); // no path
  UT_CATCH_OR_FAIL(CSCException, mem->removeWaveform(sigAwg, wave)); // not in memory

  wave->setPath(CSC::DMD::LOW_FREQUENCY);
  UT_CATCH_OR_FAIL(CSCException, mem->getWaveform(sigAwg, wave)); // not in memory
  UT_CATCH_OR_FAIL(CSCException, mem->createWaveform(sigAwg, wave)); // no length
  wave->setPath(CSC::DMD::HIGH_FREQUENCY);
  UT_CATCH_OR_FAIL(CSCException, mem->getWaveform(sigAwg, wave)); // not in memory
  UT_CATCH_OR_FAIL(CSCException, mem->createWaveform(sigAwg, wave)); // no length

  wave->setLength(ULONG_MAX);
  UT_CATCH_OR_FAIL(CSCException, mem->createWaveform(sigAwg, wave)); // out of memory
  wave->setPath(CSC::DMD::LOW_FREQUENCY);
  UT_CATCH_OR_FAIL(CSCException, mem->createWaveform(sigAwg, wave)); // out of memory

  wave->setSegmentCount(ULONG_MAX); // overwrite defaulted value of 1
  UT_CATCH_OR_FAIL(CSCException, mem->createWaveform(sigAwg, wave)); // out of bound calculation
  wave->setPath(CSC::DMD::HIGH_FREQUENCY);
  UT_CATCH_OR_FAIL(CSCException, mem->createWaveform(sigAwg, wave)); // out of bound calculation

  UT_CATCH_OR_FAIL(CSCException, mem->loadWaveform(sigAwg, wave)); // no DspWaveform
  wave->setPath(CSC::DMD::LOW_FREQUENCY);
  UT_CATCH_OR_FAIL(CSCException, mem->loadWaveform(sigAwg, wave)); // no DspWaveform

  wave->setDspWaveform(0);
  UT_CATCH_OR_FAIL(CSCException, mem->loadWaveform(sigAwg, wave)); // null DspWaveform
  wave->setPath(CSC::DMD::HIGH_FREQUENCY);
  UT_CATCH_OR_FAIL(CSCException, mem->loadWaveform(sigAwg, wave)); // null DspWaveform
  {
    DspWaveform dspWave;
    dspWave.create(1024, DspWaveform::wftRLong, "Wave");
    wave->setDspWaveform(&dspWave);
    UT_CATCH_OR_FAIL(CSCException, mem->loadWaveform(sigAwg, wave)); // not normalized dspWaveform
    wave->setPath(CSC::DMD::LOW_FREQUENCY);
    UT_CATCH_OR_FAIL(CSCException, mem->loadWaveform(sigAwg, wave)); // not normalized dspWaveform
  }

  // gross tests
  DspWaveform dspWave;
  dspWave.create(1024, DspWaveform::wftPolar, "Wave");
  wave->setDspWaveform(&dspWave);
  mem->loadWaveform(sigAwg, wave);
  wave->setPath(CSC::DMD::HIGH_FREQUENCY);
  mem->loadWaveform(sigAwg, wave);

  //********** void permitBlockTransfer ()
  //********** void forbidBlockTransfer ()
  //********** bool isBlockTransferPermitted ()
  // default
  //out.log(!mem->isBlockTransferPermitted(sigAwg), "isBlockTransferPermitted sigAwg");
  //out.log(!mem->isBlockTransferPermitted(sigDig), "isBlockTransferPermitted sigDig");
  out.log(!mem->isBlockTransferPermitted(sigAll), "isBlockTransferPermitted sigAll");
  // gross tests
  mem->forbidBlockTransfer(sigAwg);
  //out.log(!mem->isBlockTransferPermitted(sigAwg), "forbidBlockTransfer Awg sigAwg");
  //out.log(!mem->isBlockTransferPermitted(sigDig), "forbidBlockTransfer Awg sigDig");
  out.log(!mem->isBlockTransferPermitted(sigAll), "forbidBlockTransfer Awg sigAll");
  mem->permitBlockTransfer(sigAwg);
  //out.log(!mem->isBlockTransferPermitted(sigAwg), "permitBlockTransfer Awg sigAwg");
  //out.log(!mem->isBlockTransferPermitted(sigDig), "permitBlockTransfer Awg sigDig");
  out.log(!mem->isBlockTransferPermitted(sigAll), "permitBlockTransfer Awg sigAll");
  mem->forbidBlockTransfer(sigDig);
  //out.log(!mem->isBlockTransferPermitted(sigAwg), "forbidBlockTransfer Dig sigAwg");
  //out.log(!mem->isBlockTransferPermitted(sigDig), "forbidBlockTransfer Dig sigDig");
  out.log(!mem->isBlockTransferPermitted(sigAll), "forbidBlockTransfer Dig sigAll");
  mem->permitBlockTransfer(sigDig);
  //out.log(!mem->isBlockTransferPermitted(sigAwg), "permitBlockTransfer Dig sigAwg");
  //out.log(!mem->isBlockTransferPermitted(sigDig), "permitBlockTransfer Dig sigDig");
  out.log(!mem->isBlockTransferPermitted(sigAll), "permitBlockTransfer Dig sigAll");
  mem->forbidBlockTransfer(sigAll);
  //out.log(!mem->isBlockTransferPermitted(sigAwg), "forbidBlockTransfer All sigAwg");
  //out.log(!mem->isBlockTransferPermitted(sigDig), "forbidBlockTransfer All sigDig");
  out.log(!mem->isBlockTransferPermitted(sigAll), "forbidBlockTransfer All sigAll");
  mem->permitBlockTransfer(sigAll);
  //out.log(!mem->isBlockTransferPermitted(sigAwg), "permitBlockTransfer All sigAwg");
  //out.log(!mem->isBlockTransferPermitted(sigDig), "permitBlockTransfer All sigDig");
  out.log(!mem->isBlockTransferPermitted(sigAll), "permitBlockTransfer All sigAll");
}

namespace {
  char const *const CSCLinkPathStr[] = {
    "SIGNAL_PATH_LF", "SIGNAL_PATH_HF", "PMU_PATH", "CAL_BUS", "GND_SENSE", ""};
  char const *const CSCMuxPathStr[] = {
    "MUX_DIFFERENTIAL", "MUX_SINGLE_P", "MUX_SINGLE_N",
    "MUX_LOOP_BACK", "MUX_LOOP_BACK_P", "MUX_LOOP_BACK_N",
    "MUX_KELVIN_P", "MUX_KELVIN_N", "MUX_KELVIN_DIFF",
    "MUX_EXTERN", "MUX_INTERN", "MUX_DISCONNECT",
    "MUX_VCM_SENSE_INTERN", "MUX_VCM_SENSE_EXTERN",
    "MUX_DRIVE", "MUX_SENSE", "MUX_KELVIN", "MUX_INVALID", ""};
}

void UT_Multiwave::connectionTest(CSCMultiWaveTypeMux *const mux, csc::SignalID sig, int muxes[])
{
  int linkIdx = -1;
  std::string str((sig == sigAwg) ? "sigAwg, " : (sig == sigDig) ? "sigDig, " : (sig == sigAll) ? "sigAll, " : "Unknown, ");
  while (CSCLinkPathStr[++linkIdx] != "") {
    CSC::DMD::CSCLinkPath link(static_cast<CSC::DMD::CSCLinkPath>(linkIdx));
    int muxIdx = -1;
    while (CSCMuxPathStr[++muxIdx] != "") {
      CSC::DMD::CSCMuxPath setVal(static_cast<CSC::DMD::CSCMuxPath>(muxIdx));
      if (muxes[linkIdx] & (1 << muxIdx)) {
        // gross tests
        try {
          mux->connect(sig, link, setVal);
          CSC::DMD::CSCMuxPath val;
          mux->getConnection(sig, link, val);
          std::string msg("connect/getConnection(");
          msg.append(str).append(CSCLinkPathStr[link]).append(", ").append(CSCMuxPathStr[setVal]).append(") = ").append(CSCMuxPathStr[val]);
          out.log(setVal != val, msg);
        }
        catch (CSCException &exc) {
          std::string const &errMsg(exc.getMessage());
          std::string msg("with (");
          msg.append(str).append(CSCLinkPathStr[link]).append(", ").append(CSCMuxPathStr[setVal]).append("), caught unexpected ").append(errMsg.c_str());
          out.log(true, msg, csc::Error_T);
        }
      }
      else {
        try {
          mux->connect(sig, link, setVal);
          std::string msg("Expecting CSCException for: connect(");
          msg.append(str).append(CSCLinkPathStr[link]).append(", ").append(CSCMuxPathStr[setVal]).append(")");
          out.log(true, msg, csc::Error_T);
        }
        catch (CSCException &exc) {
          std::string const &errMsg(exc.getMessage());
          std::string msg("with (");
          msg.append(str).append(CSCLinkPathStr[link]).append(", ").append(CSCMuxPathStr[setVal]).append("), caught expected ").append(errMsg.c_str());
          out.log(false, msg, csc::Error_T);
        }
      }
    }
  }
}

void UT_Multiwave::connectionCtrlTest()
{
  CSCMultiWaveTypeMux *const mux = type->mux();

  //********** void connect (CSC::DMD::CSCLinkPath path, CSC::DMD::CSCMuxPath mode)
  //********** CSC::DMD::CSCMuxPath getConnection (CSC::DMD::CSCLinkPath path)
  BEGIN_SUBTEST(ConnectionCtrlDefault) {
  CSC::DMD::CSCMuxPath val;
  int linkIdx = -1;
  while (CSCLinkPathStr[++linkIdx] != "") {
    CSC::DMD::CSCLinkPath link(static_cast<CSC::DMD::CSCLinkPath>(linkIdx));
    /*not in api doc
    if (CSC::DMD::CAL_BUS == link) {
      // negative tests
      UT_CATCH_OR_FAIL(CSCException, mux->getConnection(sigAll, CSC::DMD::CAL_BUS, val));
    }
    else*/ { // default value
      mux->getConnection(sigAll, link, val);
      std::string msg("get default connection(sigAll, ");
      msg.append(CSCLinkPathStr[linkIdx]).append(") = ").append(CSCMuxPathStr[val]);
      out.log(false, msg);
    }
  }
  END_SUBTEST("getConnection default") }

  int muxesAwg[] = {
    ( // CSC::DMD::SIGNAL_PATH_LF
     (1 << CSC::DMD::MUX_DIFFERENTIAL)     |
     (1 << CSC::DMD::MUX_SINGLE_P)         |
     (1 << CSC::DMD::MUX_SINGLE_N)         |
     (1 << CSC::DMD::MUX_LOOP_BACK)        | // not in api doc
     (1 << CSC::DMD::MUX_LOOP_BACK_P)      | // not in api doc
     (1 << CSC::DMD::MUX_LOOP_BACK_N)      | // not in api doc
     (1 << CSC::DMD::MUX_KELVIN_P)         |
     (1 << CSC::DMD::MUX_KELVIN_N)         |
     (1 << CSC::DMD::MUX_KELVIN_DIFF)      |
   //(1 << CSC::DMD::MUX_EXTERN)           |
   //(1 << CSC::DMD::MUX_INTERN)           |
     (1 << CSC::DMD::MUX_DISCONNECT)       |
     (1 << CSC::DMD::MUX_VCM_SENSE_INTERN) |
     (1 << CSC::DMD::MUX_VCM_SENSE_EXTERN) |
   //(1 << CSC::DMD::MUX_DRIVE)            |
   //(1 << CSC::DMD::MUX_SENSE)            |
   //(1 << CSC::DMD::MUX_KELVIN)           |
   //(1 << CSC::DMD::MUX_INVALID)          |
    0),
    ( // CSC::DMD::SIGNAL_PATH_HF
     (1 << CSC::DMD::MUX_DIFFERENTIAL)     |
     (1 << CSC::DMD::MUX_SINGLE_P)         |
     (1 << CSC::DMD::MUX_SINGLE_N)         |
     (1 << CSC::DMD::MUX_LOOP_BACK)        | // not in api doc
     (1 << CSC::DMD::MUX_LOOP_BACK_P)      | // not in api doc
     (1 << CSC::DMD::MUX_LOOP_BACK_N)      | // not in api doc
   //(1 << CSC::DMD::MUX_KELVIN_P)         |
   //(1 << CSC::DMD::MUX_KELVIN_N)         |
   //(1 << CSC::DMD::MUX_KELVIN_DIFF)      |
   //(1 << CSC::DMD::MUX_EXTERN)           |
   //(1 << CSC::DMD::MUX_INTERN)           |
     (1 << CSC::DMD::MUX_DISCONNECT)       |
     (1 << CSC::DMD::MUX_VCM_SENSE_INTERN) |
     (1 << CSC::DMD::MUX_VCM_SENSE_EXTERN) |
   //(1 << CSC::DMD::MUX_DRIVE)            |
   //(1 << CSC::DMD::MUX_SENSE)            |
   //(1 << CSC::DMD::MUX_KELVIN)           |
   //(1 << CSC::DMD::MUX_INVALID))         |
    0),
    ( // CSC::DMD::PMU_PATH
   //(1 << CSC::DMD::MUX_DIFFERENTIAL)     |
     (1 << CSC::DMD::MUX_SINGLE_P)         |
     (1 << CSC::DMD::MUX_SINGLE_N)         |
   //(1 << CSC::DMD::MUX_LOOP_BACK)        |
     (1 << CSC::DMD::MUX_LOOP_BACK_P)      | // not in api doc
     (1 << CSC::DMD::MUX_LOOP_BACK_N)      | // not in api doc
     (1 << CSC::DMD::MUX_KELVIN_P)         |
     (1 << CSC::DMD::MUX_KELVIN_N)         |
   //(1 << CSC::DMD::MUX_KELVIN_DIFF)      |
   //(1 << CSC::DMD::MUX_EXTERN)           |
   //(1 << CSC::DMD::MUX_INTERN)           |
     (1 << CSC::DMD::MUX_DISCONNECT)       |
   //(1 << CSC::DMD::MUX_VCM_SENSE_INTERN) |
   //(1 << CSC::DMD::MUX_VCM_SENSE_EXTERN) |
   //(1 << CSC::DMD::MUX_DRIVE)            |
   //(1 << CSC::DMD::MUX_SENSE)            |
   //(1 << CSC::DMD::MUX_KELVIN)           |
   //(1 << CSC::DMD::MUX_INVALID)          |
    0),
    ( // CSC::DMD::CAL_BUS
     (1 << CSC::DMD::MUX_DIFFERENTIAL)     | // not in api doc
     (1 << CSC::DMD::MUX_SINGLE_P)         | // not in api doc
     (1 << CSC::DMD::MUX_SINGLE_N)         | // not in api doc
   //(1 << CSC::DMD::MUX_LOOP_BACK)        |
   //(1 << CSC::DMD::MUX_LOOP_BACK_P)      |
   //(1 << CSC::DMD::MUX_LOOP_BACK_N)      |
   //(1 << CSC::DMD::MUX_KELVIN_P)         |
   //(1 << CSC::DMD::MUX_KELVIN_N)         |
   //(1 << CSC::DMD::MUX_KELVIN_DIFF)      |
   //(1 << CSC::DMD::MUX_EXTERN)           |
   //(1 << CSC::DMD::MUX_INTERN)           |
     (1 << CSC::DMD::MUX_DISCONNECT)       | // not in api doc
   //(1 << CSC::DMD::MUX_VCM_SENSE_INTERN) |
   //(1 << CSC::DMD::MUX_VCM_SENSE_EXTERN) |
   //(1 << CSC::DMD::MUX_DRIVE)            |
   //(1 << CSC::DMD::MUX_SENSE)            |
   //(1 << CSC::DMD::MUX_KELVIN)           |
   //(1 << CSC::DMD::MUX_INVALID)          |
    0),
    ( // CSC::DMD::GND_SENSE
   //(1 << CSC::DMD::MUX_DIFFERENTIAL)     |
   //(1 << CSC::DMD::MUX_SINGLE_P)         |
   //(1 << CSC::DMD::MUX_SINGLE_N)         |
   //(1 << CSC::DMD::MUX_LOOP_BACK)        |
   //(1 << CSC::DMD::MUX_LOOP_BACK_P)      |
   //(1 << CSC::DMD::MUX_LOOP_BACK_N)      |
   //(1 << CSC::DMD::MUX_KELVIN_P)         |
   //(1 << CSC::DMD::MUX_KELVIN_N)         |
   //(1 << CSC::DMD::MUX_KELVIN_DIFF)      |
     (1 << CSC::DMD::MUX_EXTERN)           |
     (1 << CSC::DMD::MUX_INTERN)           |
   //(1 << CSC::DMD::MUX_DISCONNECT)       |
   //(1 << CSC::DMD::MUX_VCM_SENSE_INTERN) |
   //(1 << CSC::DMD::MUX_VCM_SENSE_EXTERN) |
   //(1 << CSC::DMD::MUX_DRIVE)            |
   //(1 << CSC::DMD::MUX_SENSE)            |
   //(1 << CSC::DMD::MUX_KELVIN)           |
   //(1 << CSC::DMD::MUX_INVALID)          |
    0),
    };
  BEGIN_SUBTEST(ConnectionCtrl_Awg) {
  connectionTest(mux, sigAwg, muxesAwg);
  END_SUBTEST("Connect sigAwg") }

  int muxesDig[] = {
    ( // CSC::DMD::SIGNAL_PATH_LF
     (1 << CSC::DMD::MUX_DIFFERENTIAL)     |
     (1 << CSC::DMD::MUX_SINGLE_P)         |
     (1 << CSC::DMD::MUX_SINGLE_N)         |
     (1 << CSC::DMD::MUX_LOOP_BACK)        | // not in api doc
     (1 << CSC::DMD::MUX_LOOP_BACK_P)      | // not in api doc
     (1 << CSC::DMD::MUX_LOOP_BACK_N)      | // not in api doc
   //(1 << CSC::DMD::MUX_KELVIN_P)         | // not clear in api doc
   //(1 << CSC::DMD::MUX_KELVIN_N)         | // not clear in api doc
   //(1 << CSC::DMD::MUX_KELVIN_DIFF)      | // not clear in api doc
   //(1 << CSC::DMD::MUX_EXTERN)           |
   //(1 << CSC::DMD::MUX_INTERN)           |
     (1 << CSC::DMD::MUX_DISCONNECT)       |
   //(1 << CSC::DMD::MUX_VCM_SENSE_INTERN) | // not clear in api doc
   //(1 << CSC::DMD::MUX_VCM_SENSE_EXTERN) | // not clear in api doc
   //(1 << CSC::DMD::MUX_DRIVE)            |
   //(1 << CSC::DMD::MUX_SENSE)            |
   //(1 << CSC::DMD::MUX_KELVIN)           |
   //(1 << CSC::DMD::MUX_INVALID)          |
    0),
    ( // CSC::DMD::SIGNAL_PATH_HF
     (1 << CSC::DMD::MUX_DIFFERENTIAL)     |
     (1 << CSC::DMD::MUX_SINGLE_P)         |
     (1 << CSC::DMD::MUX_SINGLE_N)         |
     (1 << CSC::DMD::MUX_LOOP_BACK)        | // not in api doc
     (1 << CSC::DMD::MUX_LOOP_BACK_P)      | // not in api doc
     (1 << CSC::DMD::MUX_LOOP_BACK_N)      | // not in api doc
   //(1 << CSC::DMD::MUX_KELVIN_P)         |
   //(1 << CSC::DMD::MUX_KELVIN_N)         |
   //(1 << CSC::DMD::MUX_KELVIN_DIFF)      |
   //(1 << CSC::DMD::MUX_EXTERN)           |
   //(1 << CSC::DMD::MUX_INTERN)           |
     (1 << CSC::DMD::MUX_DISCONNECT)       |
   //(1 << CSC::DMD::MUX_VCM_SENSE_INTERN) | // not clear in api doc
   //(1 << CSC::DMD::MUX_VCM_SENSE_EXTERN) | // not clear in api doc
   //(1 << CSC::DMD::MUX_DRIVE)            |
   //(1 << CSC::DMD::MUX_SENSE)            |
   //(1 << CSC::DMD::MUX_KELVIN)           |
   //(1 << CSC::DMD::MUX_INVALID))         |
    0),
    ( // CSC::DMD::PMU_PATH
   //(1 << CSC::DMD::MUX_DIFFERENTIAL)     |
     (1 << CSC::DMD::MUX_SINGLE_P)         |
     (1 << CSC::DMD::MUX_SINGLE_N)         |
   //(1 << CSC::DMD::MUX_LOOP_BACK)        |
     (1 << CSC::DMD::MUX_LOOP_BACK_P)      | // not in api doc
     (1 << CSC::DMD::MUX_LOOP_BACK_N)      | // not in api doc
     (1 << CSC::DMD::MUX_KELVIN_P)         |
     (1 << CSC::DMD::MUX_KELVIN_N)         |
   //(1 << CSC::DMD::MUX_KELVIN_DIFF)      |
   //(1 << CSC::DMD::MUX_EXTERN)           |
   //(1 << CSC::DMD::MUX_INTERN)           |
     (1 << CSC::DMD::MUX_DISCONNECT)       |
   //(1 << CSC::DMD::MUX_VCM_SENSE_INTERN) |
   //(1 << CSC::DMD::MUX_VCM_SENSE_EXTERN) |
   //(1 << CSC::DMD::MUX_DRIVE)            |
   //(1 << CSC::DMD::MUX_SENSE)            |
   //(1 << CSC::DMD::MUX_KELVIN)           |
   //(1 << CSC::DMD::MUX_INVALID)          |
    0),
    ( // CSC::DMD::CAL_BUS
     (1 << CSC::DMD::MUX_DIFFERENTIAL)     | // not in api doc
     (1 << CSC::DMD::MUX_SINGLE_P)         | // not in api doc
     (1 << CSC::DMD::MUX_SINGLE_N)         | // not in api doc
   //(1 << CSC::DMD::MUX_LOOP_BACK)        |
   //(1 << CSC::DMD::MUX_LOOP_BACK_P)      |
   //(1 << CSC::DMD::MUX_LOOP_BACK_N)      |
   //(1 << CSC::DMD::MUX_KELVIN_P)         |
   //(1 << CSC::DMD::MUX_KELVIN_N)         |
   //(1 << CSC::DMD::MUX_KELVIN_DIFF)      |
   //(1 << CSC::DMD::MUX_EXTERN)           |
   //(1 << CSC::DMD::MUX_INTERN)           |
     (1 << CSC::DMD::MUX_DISCONNECT)       | // not in api doc
   //(1 << CSC::DMD::MUX_VCM_SENSE_INTERN) |
   //(1 << CSC::DMD::MUX_VCM_SENSE_EXTERN) |
   //(1 << CSC::DMD::MUX_DRIVE)            |
   //(1 << CSC::DMD::MUX_SENSE)            |
   //(1 << CSC::DMD::MUX_KELVIN)           |
   //(1 << CSC::DMD::MUX_INVALID)          |
    0),
    ( // CSC::DMD::GND_SENSE
   //(1 << CSC::DMD::MUX_DIFFERENTIAL)     |
   //(1 << CSC::DMD::MUX_SINGLE_P)         |
   //(1 << CSC::DMD::MUX_SINGLE_N)         |
   //(1 << CSC::DMD::MUX_LOOP_BACK)        |
   //(1 << CSC::DMD::MUX_LOOP_BACK_P)      |
   //(1 << CSC::DMD::MUX_LOOP_BACK_N)      |
   //(1 << CSC::DMD::MUX_KELVIN_P)         |
   //(1 << CSC::DMD::MUX_KELVIN_N)         |
   //(1 << CSC::DMD::MUX_KELVIN_DIFF)      |
     (1 << CSC::DMD::MUX_EXTERN)           |
     (1 << CSC::DMD::MUX_INTERN)           |
   //(1 << CSC::DMD::MUX_DISCONNECT)       |
   //(1 << CSC::DMD::MUX_VCM_SENSE_INTERN) |
   //(1 << CSC::DMD::MUX_VCM_SENSE_EXTERN) |
   //(1 << CSC::DMD::MUX_DRIVE)            |
   //(1 << CSC::DMD::MUX_SENSE)            |
   //(1 << CSC::DMD::MUX_KELVIN)           |
   //(1 << CSC::DMD::MUX_INVALID)          |
    0),
    };
  BEGIN_SUBTEST(ConnectionCtrl_Dig) {
  connectionTest(mux, sigDig, muxesDig);
  END_SUBTEST("Connect sigDig") }

  BEGIN_SUBTEST(ConnectionCtrl_All) {
  int const len = sizeof(muxesAwg) / sizeof(int);
  int muxesAll[len] = {0};
  for (int idx = len; --idx >= 0;)
    muxesAll[idx] = muxesAwg[idx] & muxesDig[idx];
  connectionTest(mux, sigAll, muxesAll);
  END_SUBTEST("Connect sigAll") }
}

void UT_Multiwave::outputCtrlTest()
{
  //********** CSC::DMD::CSCRunStatus getAWGStatus ()
  BEGIN_SUBTEST(OutputCtrlStatus) {
  CSC::DMD::CSCRunStatus status;
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->getAwgStatus(sigDig, status));
  UT_CATCH_OR_FAIL(CSCException, type->getAwgStatus(sigAll, status));
  { // default value
    type->getAwgStatus(sigAwg, status);
    std::ostringstream msg;
    msg << "get default awg status = " << status;
    out.log(false, msg.str());
  }
  END_SUBTEST("getStatus") }

  //********** void setHfFilter (CSC::DMD::CSCFilterSelections filter)
  //********** void setLfFilter (CSC::DMD::CSCFilterSelections filter)
  BEGIN_SUBTEST(OutputCtrlFilter) {
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->setAwgHfFilter(sigDig, CSC::DMD::BYPASS));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgHfFilter(sigAll, CSC::DMD::BYPASS));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgHfFilter(sigAwg, static_cast<CSC::DMD::CSCFilterSelections>(-1)));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgLfFilter(sigDig, CSC::DMD::BYPASS));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgLfFilter(sigAll, CSC::DMD::BYPASS));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgLfFilter(sigAwg, static_cast<CSC::DMD::CSCFilterSelections>(-1)));
  // gross tests
  int validValues = // from datasheet
      1 << CSC::DMD::BYPASS   | 1 << CSC::DMD::F_1P2_MHZ |
      1 << CSC::DMD::F_12_MHZ | 1 << CSC::DMD::F_50_MHZ;
  validValues |= 1 << CSC::DMD::F_100_MHZ; // to catch deprecation warning
  set1enum<CSC::DMD::CSCFilterSelections, CSCMultiWaveType>("setAwgHfFilter(", type, &CSCMultiWaveType::setAwgHfFilter, CSCFilterStr, sigAwg, validValues);
  validValues = // from datasheet
      1 << CSC::DMD::BYPASS   | 1 << CSC::DMD::F_1P4_KHZ |
      1 << CSC::DMD::F_5_KHZ  | 1 << CSC::DMD::F_10_KHZ  |
      1 << CSC::DMD::F_25_KHZ | 1 << CSC::DMD::F_110_KHZ;
  set1enum<CSC::DMD::CSCFilterSelections, CSCMultiWaveType>("setAwgLfFilter(", type, &CSCMultiWaveType::setAwgLfFilter, CSCFilterStr, sigAwg, validValues);
  END_SUBTEST("setHfFilter/setLfFilter") }

  //********** void setHfRange (double range)
  //********** void setLfRange (double range)
  BEGIN_SUBTEST(OutputCtrlRange) {
   // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->setAwgHfRange(sigDig, 1.0));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgHfRange(sigAll, 1.0));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgHfRange(sigAwg, 3.401));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgLfRange(sigDig, 1.0));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgLfRange(sigAll, 1.0));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgLfRange(sigAwg, 10.001));
  // gross tests
  type->setAwgHfRange(sigAwg, 0);
  type->setAwgHfRange(sigAwg, 0.5);
  type->setAwgHfRange(sigAwg, 1.0);
  type->setAwgHfRange(sigAwg, 2.0);
  type->setAwgHfRange(sigAwg, 3.4);
  type->setAwgLfRange(sigAwg, 0);
  type->setAwgLfRange(sigAwg, 1.25);
  type->setAwgLfRange(sigAwg, 2.5);
  type->setAwgLfRange(sigAwg, 5.0);
  type->setAwgLfRange(sigAwg, 10.0);
  out.log(false, "setHfRange/setLfRange");
  END_SUBTEST("setHfRange/setLfRange") }

  //********** void setHfBaseline (double baseP, double baseN)
  //********** void setLfBaseline (double baseP, double baseN)
  BEGIN_SUBTEST(OutputCtrlBaseline) {
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->setAwgHfBaseline(sigDig, 0.0, 0.0));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgHfBaseline(sigAll, 0.0, 0.0));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgHfBaseline(sigAwg, -3.401,  0.0));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgHfBaseline(sigAwg,  3.401,  0.0));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgHfBaseline(sigAwg,  0.0  , -3.401));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgHfBaseline(sigAwg,  0.0  ,  3.401));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgLfBaseline(sigDig, 0.0, 0.0));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgLfBaseline(sigAll, 0.0, 0.0));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgLfBaseline(sigAwg, -10.001,    0.0));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgLfBaseline(sigAwg,  10.001,    0.0));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgLfBaseline(sigAwg,  0.0   , -10.001));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgLfBaseline(sigAwg,  0.0   ,  10.001));
  // gross tests
  type->setAwgHfBaseline(sigAwg, -3.4,  0.0);
  type->setAwgHfBaseline(sigAwg,  3.4,  0.0);
  type->setAwgHfBaseline(sigAwg,  0.0,  0.0);
  type->setAwgHfBaseline(sigAwg,  0.0, -3.4);
  type->setAwgHfBaseline(sigAwg,  0.0,  3.4);
  type->setAwgLfBaseline(sigAwg, -10.0,   0.0);
  type->setAwgLfBaseline(sigAwg,  10.0,   0.0);
  type->setAwgLfBaseline(sigAwg,   0.0,   0.0);
  type->setAwgLfBaseline(sigAwg,   0.0, -10.0);
  type->setAwgLfBaseline(sigAwg,   0.0,  10.0);
  out.log(false, "setHfBaseline/setLfBaseline");
  END_SUBTEST("setHfBaseline/setLfBaseline") }

  //********** void start ()
  //********** void stop ()
  BEGIN_SUBTEST(OutputCtrlStartStop) {
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->startAwg(sigDig));
  UT_CATCH_OR_FAIL(CSCException, type->startAwg(sigAll));
  UT_CATCH_OR_FAIL(CSCException, type->stopAwg(sigDig));
  UT_CATCH_OR_FAIL(CSCException, type->stopAwg(sigAll));
  // gross tests
  type->startAwg(sigAwg);
  type->stopAwg(sigAwg);
  out.log(false, "start/stop");
  END_SUBTEST("start/stop") }

  //********** void apply (CSCMultiWaveRipples *waveObject)
  BEGIN_SUBTEST(OutputCtrlApply) {
  // negative tests
  CSCMultiWaveArbitraryWave *wave = 0;
  UT_CATCH_OR_FAIL(CSCException, type->applyAwg(sigAwg, wave)); // null waveform
  wave = new CSCMultiWaveArbitraryWave("WaveArbitrary");
  UT_CATCH_OR_FAIL(CSCException, type->applyAwg(sigAwg, wave)); // no Path
  wave->setPath(CSC::DMD::LOW_FREQUENCY);
  UT_CATCH_OR_FAIL(CSCException, type->applyAwg(sigAwg, wave)); // no wave stored in memory

  DspWaveform dspWave;
  dspWave.create(1024, DspWaveform::wftPolar, "Wave");
  wave->setDspWaveform(&dspWave);
  type->memory()->loadWaveform(sigAwg, wave);
  wave->setAmplitude(DBL_MAX);
  UT_CATCH_OR_FAIL(CSCException, type->applyAwg(sigAwg, wave)); // amplitude out of bound
  wave->setPath(CSC::DMD::HIGH_FREQUENCY);
  UT_CATCH_OR_FAIL(CSCException, type->applyAwg(sigAwg, wave)); // amplitude out of bound
  wave->setAmplitude(0.5);
  wave->setIncrement(ULONG_MAX);
  UT_CATCH_OR_FAIL(CSCException, type->applyAwg(sigAwg, wave)); // increment out of bound
  wave->setPath(CSC::DMD::LOW_FREQUENCY);
  UT_CATCH_OR_FAIL(CSCException, type->applyAwg(sigAwg, wave)); // increment out of bound
  wave->setOffset(ULONG_MAX);
  UT_CATCH_OR_FAIL(CSCException, type->applyAwg(sigAwg, wave)); // offset out of bound
  wave->setPath(CSC::DMD::HIGH_FREQUENCY);
  UT_CATCH_OR_FAIL(CSCException, type->applyAwg(sigAwg, wave)); // offset out of bound
  // test loop value? not check in code
  UT_CATCH_OR_FAIL(CSCException, type->applyAwg(sigDig, wave)); // sigDig for awg command
  UT_CATCH_OR_FAIL(CSCException, type->applyAwg(sigAll, wave)); // sigAll for awg command
  wave->setPath(CSC::DMD::LOW_FREQUENCY);
  UT_CATCH_OR_FAIL(CSCException, type->applyAwg(sigDig, wave)); // sigDig for awg command
  UT_CATCH_OR_FAIL(CSCException, type->applyAwg(sigAll, wave)); // sigAll for awg command
  // gross tests
  type->applyAwg(sigAwg, wave);
  wave->setPath(CSC::DMD::HIGH_FREQUENCY);
  type->applyAwg(sigAwg, wave);
  out.log(false, "apply(CSCMultiWaveRipples *)");
  delete wave;
  END_SUBTEST("apply(CSCMultiWaveRipples *)") }

  //********** void setHfClock (bool on)
  //********** void setLfClock (bool on)
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->setAwgHfClock(sigDig, false));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgHfClock(sigAll, false));
  UT_CATCH_OR_FAIL(CSCException, type->setAwgLfClock(sigDig, false));
  UT_CATCH_OR_FAIL(CSCException, type->setAcpLfClock(sigAll, false));
  // gross tests
  type->setAwgHfClock(sigAwg, false);
  type->setAwgHfClock(sigAwg, true);
  type->setAwgLfClock(sigAwg, false);
  type->setAwgLfClock(sigAwg, true);
  out.log(false, "setHfClock/setLfClock");

  //********** void forceEvent (CSC::DMD::CSCTriggerForceEvent event)
  BEGIN_SUBTEST(OutputCtrlForceEvent) {
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->doAwgForceEvent(sigDig, CSC::DMD::FE_STEP_TRIGGER));
  UT_CATCH_OR_FAIL(CSCException, type->doAwgForceEvent(sigAll, CSC::DMD::FE_STEP_TRIGGER));
  UT_CATCH_OR_FAIL(CSCException, type->doAwgForceEvent(sigAwg, static_cast<CSC::DMD::CSCTriggerForceEvent>(-1)));
  // gross tests
  int validValues =
      1 << CSC::DMD::FE_STEP_TRIGGER | 1 << CSC::DMD::FE_START |
      1 << CSC::DMD::FE_RAMP_UP      | 1 << CSC::DMD::FE_RAMP_DOWN;
  set1enum<CSC::DMD::CSCTriggerForceEvent, CSCMultiWaveType>("doAwgForceEvent(", type, &CSCMultiWaveType::doAwgForceEvent, CSCTriggerFEventStr, sigAwg, validValues);
  END_SUBTEST("forceEvent") }

  //********** void selectStartInput (const CSC::DMD::CSCTriggerQualification &qualification)
  //********** void selectStepTrigger (const CSC::DMD::CSCTriggerQualification &qualification)
  BEGIN_SUBTEST(OutputCtrlTrigger) {
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, type->selectStartInput(sigDig, CSC::DMD::TQ_SOFTWARE));
  UT_CATCH_OR_FAIL(CSCException, type->selectStartInput(sigAll, CSC::DMD::TQ_SOFTWARE));
  UT_CATCH_OR_FAIL(CSCException, type->selectStartInput(sigAwg, static_cast<CSC::DMD::CSCTriggerQualification>(-1)));
  UT_CATCH_OR_FAIL(CSCException, type->selectStepTrigger(sigDig, CSC::DMD::TQ_SOFTWARE));
  UT_CATCH_OR_FAIL(CSCException, type->selectStepTrigger(sigAll, CSC::DMD::TQ_SOFTWARE));
  UT_CATCH_OR_FAIL(CSCException, type->selectStepTrigger(sigAwg, static_cast<CSC::DMD::CSCTriggerQualification>(-1)));
  // gross tests
  int validValues = // from api docs
      1 << CSC::DMD::TQ_SOFTWARE         |
      1 << CSC::DMD::TQ_GATE_LB          | 1 << CSC::DMD::TQ_GATE_BP          |
      1 << CSC::DMD::TQ_GATE_INVERTED_LB | 1 << CSC::DMD::TQ_GATE_INVERTED_BP |
      1 << CSC::DMD::TQ_RISING_EDGE_LB   | 1 << CSC::DMD::TQ_RISING_EDGE_BP   |
      1 << CSC::DMD::TQ_FALLING_EDGE_LB  | 1 << CSC::DMD::TQ_FALLING_EDGE_BP  |
      1 << CSC::DMD::TQ_ANY_EDGE_LB      | 1 << CSC::DMD::TQ_ANY_EDGE_BP;
  set1enum<CSC::DMD::CSCTriggerQualification const &, CSCMultiWaveType>("selectStartInput(", type, &CSCMultiWaveType::selectStartInput, CSCTriggerStr, sigAwg, validValues);
  validValues = // from api docs
      1 << CSC::DMD::TQ_SOFTWARE        | 1 << CSC::DMD::TQ_DISABLE         |
      1 << CSC::DMD::TQ_RISING_EDGE_LB  | 1 << CSC::DMD::TQ_RISING_EDGE_BP  |
      1 << CSC::DMD::TQ_FALLING_EDGE_LB | 1 << CSC::DMD::TQ_FALLING_EDGE_BP |
      1 << CSC::DMD::TQ_ANY_EDGE_LB     | 1 << CSC::DMD::TQ_ANY_EDGE_BP;
  set1enum<CSC::DMD::CSCTriggerQualification const &, CSCMultiWaveType>("selectStepTrigger(", type, &CSCMultiWaveType::selectStepTrigger, CSCTriggerStr, sigAwg, validValues);
  END_SUBTEST("selectStartInput/selectStepTrigger") }
}

namespace {
  char const *const CSCFModeStr[] = {
    "IFVM", "VFIM", "IFIM", "VFVM", "RFIM", "RFVM", "MIXED", "UNKNOWN_FORCEMODE", ""};
}

void UT_Multiwave::pmuModeTest(CSCMultiWaveTypePmu *const pmu, csc::SignalID sig, int validValues)
{
  std::string str((sig == sigAwg) ? "sigAwg, " : (sig == sigDig) ? "sigDig, " : (sig == sigAll) ? "sigAll, " : "Unknown, ");
  int idx = -1;
  while (CSCFModeStr[++idx] != "") {
    CSC::DMD::CSCForceMode setVal(static_cast<CSC::DMD::CSCForceMode>(idx));
    if (validValues & (1 << idx)) {
      // gross tests
      try {
        pmu->setForceMode(sig, setVal);
        CSC::DMD::CSCForceMode val(pmu->getForceMode(sig));
        std::string msg("setForceMode/getForceMode(");
        msg.append(str).append(CSCFModeStr[idx]).append(") = ").append(CSCFModeStr[val]);
        out.log(setVal != val, msg);
      }
      catch (CSCException &exc) {
        std::string const &errMsg(exc.getMessage());
        std::string msg("with (");
        msg.append(str).append(CSCFModeStr[idx]).append("), caught unexpected ").append(errMsg.c_str());
        out.log(true, msg, csc::Error_T);
      }
    }
    else {
      // negative tests
      try {
        pmu->setForceMode(sig, setVal);
        std::string msg("Expecting CSCException for: setForceMode(");
        msg.append(str).append(CSCFModeStr[idx]).append(")");
        out.log(true, msg, csc::Error_T);
      }
      catch (CSCException &exc) {
        std::string const &errMsg(exc.getMessage());
        std::string msg("with (");
        msg.append(str).append(CSCFModeStr[idx]).append("), caught expected ").append(errMsg.c_str());
        out.log(false, msg, csc::Error_T);
      }
    }
  }
}

template<typename VALTYPE, typename CLASSTYPE>
void UT_Multiwave::setget1(std::string const &name, CLASSTYPE *const driver, void (CLASSTYPE:: *SET)(csc::SignalID, VALTYPE), void (CLASSTYPE:: *GET)(csc::SignalID, VALTYPE &), csc::SignalID sig, VALTYPE setVal, VALTYPE getVal, VALTYPE lsb)
{
  std::string str((sig == sigAwg) ? "sigAwg, " : (sig == sigDig) ? "sigDig, " : (sig == sigAll) ? "sigAll, " : "Unknown, ");
  // gross tests
  try {
    (driver->*SET)(sig, setVal);
    VALTYPE val;
    (driver->*GET)(sig, val);
    std::ostringstream msg;
    msg << name << str << setVal << ") = " << val;
    if (lsb)
      msg << " with lsb = " << lsb;
    VALTYPE halfLsb(lsb / 2);
    out.log(val < (getVal - halfLsb) || val > (getVal + halfLsb), msg.str().c_str());
  }
  catch (CSCException &exc) {
    std::ostringstream msg;
    msg << "with (" << str << setVal << "), caught unexpected " << exc.getMessage();
    out.log(true, msg.str().c_str(), csc::Error_T);
  }
}

template<typename VALTYPE, typename CLASSTYPE>
void UT_Multiwave::setget2(std::string const &name, CLASSTYPE *const driver, void (CLASSTYPE:: *SET)(csc::SignalID, VALTYPE, VALTYPE), void (CLASSTYPE:: *GET)(csc::SignalID, VALTYPE &), csc::SignalID sig, VALTYPE setVal1, VALTYPE setVal2, VALTYPE getVal, VALTYPE lsb)
{
  std::string str((sig == sigAwg) ? "sigAwg, " : (sig == sigDig) ? "sigDig, " : (sig == sigAll) ? "sigAll, " : "Unknown, ");
  // gross tests
  try {
    (driver->*SET)(sig, setVal1, setVal2);
    VALTYPE val;
    (driver->*GET)(sig, val);
    std::ostringstream msg;
    msg << name << str << setVal1 << ", " << setVal2 << ") = " << val;
    if (lsb)
      msg << " with lsb = " << lsb;
    VALTYPE halfLsb(lsb / 2);
    out.log(val < (getVal - halfLsb) || val > (getVal + halfLsb), msg.str().c_str());
  }
  catch (CSCException &exc) {
    std::ostringstream msg;
    msg << "with (" << str << setVal1 << ", " << setVal2 << "), caught unexpected " << exc.getMessage();
    out.log(true, msg.str().c_str(), csc::Error_T);
  }
}

void UT_Multiwave::pmuTest()
{
  CSCMultiWaveTypePmu *const pmu = type->pmu();

  //********** void setForceMode (const CSC::DMD::CSCForceMode mode)
  //********** CSC::DMD::CSCForceMode getForceMode ()
  BEGIN_SUBTEST(PmuFMode) {
  { // default value
    std::string msg("get default force mode: sigAll=>");
    msg.append(CSCFModeStr[pmu->getForceMode(sigAll)]);
    //msg.append(",  sigAwg=>").append(CSCFModeStr[pmu->getForceMode(sigAwg)]);
    //msg.append(",  sigDig=>").append(CSCFModeStr[pmu->getForceMode(sigDig)]);
    out.log(false, msg);
  }
  // negative and gross tests
  UT_CATCH_OR_FAIL(CSCException, pmu->setForceMode(sigAll, static_cast<CSC::DMD::CSCForceMode>(-1)));
  int validValues = 1 << CSC::DMD::IFVM | 1 << CSC::DMD::VFIM | 1 << CSC::DMD::IFIM | 1 << CSC::DMD::VFVM;
  pmuModeTest(pmu, sigAll, validValues);
  END_SUBTEST("setForceMode/getForceMode") }

  double dval;
  double lsbV = 20 / 65535.0;
  //********** double getMeasValueV ()
  //********** double getMeasValueI ()
  //********** double getVRange ()
  //********** double getIRange ()
  BEGIN_SUBTEST(PmuMeas) {
  { // default value
    std::ostringstream msg;
    pmu->getVRange(sigAll, dval);
    msg << "get defaults: Vrange = " << dval;
    pmu->getMeasValueV(sigAll, dval);
    msg << ", Vmeas = " << dval;
    pmu->getIRange(sigAll, dval);
    msg << ", Irange = " << dval;
    pmu->getMeasValueI(sigAll, dval);
    msg << ", Imeas = " << dval;
    out.log(false, msg.str().c_str());
  }
  END_SUBTEST("getMeasValue[V/I]/get[V/I]Range") }

  //********** void setVForce (double voltage, double range)
  //********** double getVForce ()
  //********** void setIForce (double current, double range)
  //********** double getIForce ()
  BEGIN_SUBTEST(PmuForce) {
  { // default value
    std::ostringstream msg;
    pmu->getVForce(sigAll, dval);
    msg << "get defaults: V Force = " << dval;
    pmu->getIForce(sigAll, dval);
    msg << ", I Force = " << dval;
    out.log(false, msg.str().c_str());
  }
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, pmu->setVForce(sigAll, 0.0, -4.4 - lsbV));
  UT_CATCH_OR_FAIL(CSCException, pmu->setVForce(sigAll, 0.0, 14.4 + lsbV));
  UT_CATCH_OR_FAIL(CSCException, pmu->setVForce(sigAll, DBL_MAX, 0.0));
  UT_CATCH_OR_FAIL(CSCException, pmu->setIForce(sigAll, 0.0, -0.025001));
  UT_CATCH_OR_FAIL(CSCException, pmu->setIForce(sigAll, 0.0,  0.025001));
  UT_CATCH_OR_FAIL(CSCException, pmu->setIForce(sigAll, DBL_MAX, 0.0));
  // gross tests
  setget2<double, CSCMultiWaveTypePmu>("set/getVForce(", pmu, &CSCMultiWaveTypePmu::setVForce, &CSCMultiWaveTypePmu::getVForce, sigAll, 0.0, -4.4, 0.0, lsbV);
  setget2<double, CSCMultiWaveTypePmu>("set/getVForce(", pmu, &CSCMultiWaveTypePmu::setVForce, &CSCMultiWaveTypePmu::getVForce, sigAll, 0.0, 0.0, 0.0, lsbV);
  setget2<double, CSCMultiWaveTypePmu>("set/getVForce(", pmu, &CSCMultiWaveTypePmu::setVForce, &CSCMultiWaveTypePmu::getVForce, sigAll, 0.0, 14.4, 0.0, lsbV);
  setget2<double, CSCMultiWaveTypePmu>("set/getIForce(", pmu, &CSCMultiWaveTypePmu::setIForce, &CSCMultiWaveTypePmu::getIForce, sigAll, 0.0, -0.025, 0.0);
  setget2<double, CSCMultiWaveTypePmu>("set/getIForce(", pmu, &CSCMultiWaveTypePmu::setIForce, &CSCMultiWaveTypePmu::getIForce, sigAll, 0.0, -0.002, 0.0);
  setget2<double, CSCMultiWaveTypePmu>("set/getIForce(", pmu, &CSCMultiWaveTypePmu::setIForce, &CSCMultiWaveTypePmu::getIForce, sigAll, 0.0, -0.0002, 0.0);
  setget2<double, CSCMultiWaveTypePmu>("set/getIForce(", pmu, &CSCMultiWaveTypePmu::setIForce, &CSCMultiWaveTypePmu::getIForce, sigAll, 0.0, -0.00002, 0.0);
  setget2<double, CSCMultiWaveTypePmu>("set/getIForce(", pmu, &CSCMultiWaveTypePmu::setIForce, &CSCMultiWaveTypePmu::getIForce, sigAll, 0.0, -0.000002, 0.0);
  setget2<double, CSCMultiWaveTypePmu>("set/getIForce(", pmu, &CSCMultiWaveTypePmu::setIForce, &CSCMultiWaveTypePmu::getIForce, sigAll, 0.0, 0.0, 0.0);
  setget2<double, CSCMultiWaveTypePmu>("set/getIForce(", pmu, &CSCMultiWaveTypePmu::setIForce, &CSCMultiWaveTypePmu::getIForce, sigAll, 0.0, 0.000002, 0.0);
  setget2<double, CSCMultiWaveTypePmu>("set/getIForce(", pmu, &CSCMultiWaveTypePmu::setIForce, &CSCMultiWaveTypePmu::getIForce, sigAll, 0.0, 0.00002, 0.0);
  setget2<double, CSCMultiWaveTypePmu>("set/getIForce(", pmu, &CSCMultiWaveTypePmu::setIForce, &CSCMultiWaveTypePmu::getIForce, sigAll, 0.0, 0.0002, 0.0);
  setget2<double, CSCMultiWaveTypePmu>("set/getIForce(", pmu, &CSCMultiWaveTypePmu::setIForce, &CSCMultiWaveTypePmu::getIForce, sigAll, 0.0, 0.002, 0.0);
  setget2<double, CSCMultiWaveTypePmu>("set/getIForce(", pmu, &CSCMultiWaveTypePmu::setIForce, &CSCMultiWaveTypePmu::getIForce, sigAll, 0.0, 0.025, 0.0);
  END_SUBTEST("set[V/I]Force/get[V/I]Force") }

  unsigned long ulval;
  //********** void setMultiple (unsigned long count)
  //********** unsigned long getMultiple ()
  BEGIN_SUBTEST(PmuTriggerSamples) {
  { // default value
    std::ostringstream msg;
    pmu->getMultiple(sigAll, ulval);
    msg << "get default Multiple = " << ulval;
    out.log(false, msg.str().c_str());
  }
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, pmu->setMultiple(sigAll, ULONG_MAX));
  // gross tests
  setget1<unsigned long, CSCMultiWaveTypePmu>("set/getMultiple(", pmu, &CSCMultiWaveTypePmu::setMultiple, &CSCMultiWaveTypePmu::getMultiple, sigAll, 0, 0);
  setget1<unsigned long, CSCMultiWaveTypePmu>("set/getMultiple(", pmu, &CSCMultiWaveTypePmu::setMultiple, &CSCMultiWaveTypePmu::getMultiple, sigAll, 65535, 65535);
  END_SUBTEST("setMultiple/getMultiple") }

  //********** void setVClampPositive (double clamp)
  //********** double getVClampPositive ()
  //********** void setVClampNegative (double clamp)
  //********** double getVClampNegative ()
  BEGIN_SUBTEST(PmuVClamp) {
  { // default value
    std::ostringstream msg;
    pmu->getVClampPositive(sigAll, dval);
    msg << "get defaults: VClamp Positive = " << dval;
    pmu->getVClampNegative(sigAll, dval);
    msg << ", VClamp Negative = " << dval;
    out.log(false, msg.str().c_str());
  }
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, pmu->setVClampPositive(sigAll, -lsbV));
  UT_CATCH_OR_FAIL(CSCException, pmu->setVClampPositive(sigAll, 15.0 + lsbV));
  UT_CATCH_OR_FAIL(CSCException, pmu->setVClampNegative(sigAll, -5.0 - lsbV));
  UT_CATCH_OR_FAIL(CSCException, pmu->setVClampNegative(sigAll, lsbV));
  // gross tests
  setget1<double, CSCMultiWaveTypePmu>("set/getVClampPositive(", pmu, &CSCMultiWaveTypePmu::setVClampPositive, &CSCMultiWaveTypePmu::getVClampPositive, sigAll, 0.0, 0.0, lsbV);
  setget1<double, CSCMultiWaveTypePmu>("set/getVClampPositive(", pmu, &CSCMultiWaveTypePmu::setVClampPositive, &CSCMultiWaveTypePmu::getVClampPositive, sigAll, 15.0, 15.0, lsbV);
  setget1<double, CSCMultiWaveTypePmu>("set/getVClampNegative(", pmu, &CSCMultiWaveTypePmu::setVClampNegative, &CSCMultiWaveTypePmu::getVClampNegative, sigAll, -5.0, -5.0, lsbV);
  setget1<double, CSCMultiWaveTypePmu>("set/getVClampNegative(", pmu, &CSCMultiWaveTypePmu::setVClampNegative, &CSCMultiWaveTypePmu::getVClampNegative, sigAll, 0.0, 0.0, lsbV);
  END_SUBTEST("setVClamp[Posi/Nega]tive/getVClamp[Posi/Nega]tive") }

  bool bval;
  //********** void linkFS (bool linkIt)
  //********** bool islinkFS ()
  BEGIN_SUBTEST(PmuKelvin) {
  { // default value
    std::ostringstream msg;
    pmu->islinkFS(sigAll, bval);
    msg << "get default linkFS = " << bval;
    out.log(false, msg.str().c_str());
  }
  // gross tests
  setget1<bool, CSCMultiWaveTypePmu>("linkFS/islinkFS(", pmu, &CSCMultiWaveTypePmu::linkFS, &CSCMultiWaveTypePmu::islinkFS, sigAll, false, false);
  setget1<bool, CSCMultiWaveTypePmu>("linkFS/islinkFS(", pmu, &CSCMultiWaveTypePmu::linkFS, &CSCMultiWaveTypePmu::islinkFS, sigAll, true, true);
  //setget1<bool, CSCMultiWaveTypePmu>("linkFS/islinkFS(", pmu, &CSCMultiWaveTypePmu::linkFS, &CSCMultiWaveTypePmu::islinkFS, sigAwg, false, false);
  //setget1<bool, CSCMultiWaveTypePmu>("linkFS/islinkFS(", pmu, &CSCMultiWaveTypePmu::linkFS, &CSCMultiWaveTypePmu::islinkFS, sigAwg, true, true);
  //setget1<bool, CSCMultiWaveTypePmu>("linkFS/islinkFS(", pmu, &CSCMultiWaveTypePmu::linkFS, &CSCMultiWaveTypePmu::islinkFS, sigDig, false, false);
  //setget1<bool, CSCMultiWaveTypePmu>("linkFS/islinkFS(", pmu, &CSCMultiWaveTypePmu::linkFS, &CSCMultiWaveTypePmu::islinkFS, sigDig, true, true);
  END_SUBTEST("linkFS/islinkFS") }

  //********** void trigger ()
  //********** void turnOn ()
  //********** bool isTurnOn ()
  //********** void turnOff ()
  BEGIN_SUBTEST(PmuStatus) {
  { // default value
    std::ostringstream msg;
    pmu->isTurnOn(sigAll, bval);
    msg << "get default TurnOn = " << bval;
    out.log(false, msg.str().c_str());
  }
  // gross tests
  pmu->trigger(sigAll);
  out.log(false, "trigger");
  {
    pmu->turnOn(sigAll);
    pmu->isTurnOn(sigAll, bval);
    std::ostringstream msg;
    msg << "turnOn(sigAll) = " << bval;
    out.log(!bval, msg.str().c_str());
  }
  {
    pmu->turnOff(sigAll);
    pmu->isTurnOn(sigAll, bval);
    std::ostringstream msg;
    msg << "turnOff(sigAll) = " << bval;
    out.log(bval, msg.str().c_str());
  }
  END_SUBTEST("trigger/[is]turnOn/turnOff") }

  //********** void setVMeasRange (double range)
  //********** alternative: setExpectedVoltage (double p)
  //********** double getVMeasRange ()
  //********** void setIMeasRange (double range)
  //********** alternative: setExpectedCurrent (double range)
  //********** double getIMeasRange ()
  BEGIN_SUBTEST(PmuMRange) {
  try { // default value
    std::ostringstream msg;
    pmu->getVMeasRange(sigAll, dval);
    msg << "get defaults: Vmeas range = " << dval;
    pmu->getIMeasRange(sigAll, dval);
    msg << ", Imeas range = " << dval;
    out.log(false, msg.str().c_str());
  }
  catch (CSCException &exc) {
    out.log(true, exc.getMessage(), csc::Error_T);
  }
  // negative tests
  UT_CATCH_OR_FAIL(CSCException, pmu->setVMeasRange(sigAll, -4.4 - lsbV));
  UT_CATCH_OR_FAIL(CSCException, pmu->setVMeasRange(sigAll, 14.4 + lsbV));
  UT_CATCH_OR_FAIL(CSCException, pmu->setIMeasRange(sigAll, -25.001e-3));
  UT_CATCH_OR_FAIL(CSCException, pmu->setIMeasRange(sigAll,  25.001e-3));
  // gross tests
  double UNUSED = 0.0;
  setget2<double, CSCMultiWaveTypePmu>("set/getVMeasRange(", pmu, &CSCMultiWaveTypePmu::setVMeasRange, &CSCMultiWaveTypePmu::getVMeasRange, sigAll, -4.4, UNUSED, 14.4);
  if (boardVersion >= 7) // Only 14.4V range for earlier versions
    setget2<double, CSCMultiWaveTypePmu>("set/getVMeasRange(", pmu, &CSCMultiWaveTypePmu::setVMeasRange, &CSCMultiWaveTypePmu::getVMeasRange, sigAll, -2.5, UNUSED, 7.5);
  setget2<double, CSCMultiWaveTypePmu>("set/getVMeasRange(", pmu, &CSCMultiWaveTypePmu::setVMeasRange, &CSCMultiWaveTypePmu::getVMeasRange, sigAll,  0.0, UNUSED, (boardVersion >= 7) ? 7.5 : 14.4);
  if (boardVersion >= 7) // Only 14.4V range for earlier versions
    setget2<double, CSCMultiWaveTypePmu>("set/getVMeasRange(", pmu, &CSCMultiWaveTypePmu::setVMeasRange, &CSCMultiWaveTypePmu::getVMeasRange, sigAll,  7.5, UNUSED, 7.5);
  setget2<double, CSCMultiWaveTypePmu>("set/getVMeasRange(", pmu, &CSCMultiWaveTypePmu::setVMeasRange, &CSCMultiWaveTypePmu::getVMeasRange, sigAll, 14.4, UNUSED, 14.4);
  setget1<double, CSCMultiWaveTypePmu>("set/getIMeasRange(", pmu, &CSCMultiWaveTypePmu::setIMeasRange, &CSCMultiWaveTypePmu::getIMeasRange, sigAll,  -25e-3,  25e-3);
  setget1<double, CSCMultiWaveTypePmu>("set/getIMeasRange(", pmu, &CSCMultiWaveTypePmu::setIMeasRange, &CSCMultiWaveTypePmu::getIMeasRange, sigAll,   -2e-3,   2e-3);
  setget1<double, CSCMultiWaveTypePmu>("set/getIMeasRange(", pmu, &CSCMultiWaveTypePmu::setIMeasRange, &CSCMultiWaveTypePmu::getIMeasRange, sigAll, -200e-6, 200e-6);
  setget1<double, CSCMultiWaveTypePmu>("set/getIMeasRange(", pmu, &CSCMultiWaveTypePmu::setIMeasRange, &CSCMultiWaveTypePmu::getIMeasRange, sigAll,  -20e-6,  20e-6);
  setget1<double, CSCMultiWaveTypePmu>("set/getIMeasRange(", pmu, &CSCMultiWaveTypePmu::setIMeasRange, &CSCMultiWaveTypePmu::getIMeasRange, sigAll,   -2e-6,   2e-6);
  setget1<double, CSCMultiWaveTypePmu>("set/getIMeasRange(", pmu, &CSCMultiWaveTypePmu::setIMeasRange, &CSCMultiWaveTypePmu::getIMeasRange, sigAll,    0.0,    2e-6);
  setget1<double, CSCMultiWaveTypePmu>("set/getIMeasRange(", pmu, &CSCMultiWaveTypePmu::setIMeasRange, &CSCMultiWaveTypePmu::getIMeasRange, sigAll,   2e-6,    2e-6);
  setget1<double, CSCMultiWaveTypePmu>("set/getIMeasRange(", pmu, &CSCMultiWaveTypePmu::setIMeasRange, &CSCMultiWaveTypePmu::getIMeasRange, sigAll,  20e-6,   20e-6);
  setget1<double, CSCMultiWaveTypePmu>("set/getIMeasRange(", pmu, &CSCMultiWaveTypePmu::setIMeasRange, &CSCMultiWaveTypePmu::getIMeasRange, sigAll, 200e-6,  200e-6);
  setget1<double, CSCMultiWaveTypePmu>("set/getIMeasRange(", pmu, &CSCMultiWaveTypePmu::setIMeasRange, &CSCMultiWaveTypePmu::getIMeasRange, sigAll,   2e-3,    2e-3);
  setget1<double, CSCMultiWaveTypePmu>("set/getIMeasRange(", pmu, &CSCMultiWaveTypePmu::setIMeasRange, &CSCMultiWaveTypePmu::getIMeasRange, sigAll,  25e-3,   25e-3);
  END_SUBTEST("set[V/I]MeasRange/get[V/I]MeasRange") }
}

#if 0
void readConfig(CSCMultiWaveType *const type)
{
  std::cout << "< Read Back Testing >\n";
  csc::UINT32 config;

  type->getConfiguration(module, slot, config);
  std::cout << "getConfiguration(mod=" << module << ", slot=" << slot << ")=0x"
      << std::hex << config << std::dec
      << "\n---------------------------------------------------------------\n";

  csc::UINT32 siteReg;
  type->readReg(module, slot, 0xA0, siteReg, -1);
  std::cout << "get enabled site register(mod=" << module << ", slot=" << slot << ")=0x"
      << std::hex << siteReg << std::dec
      << "\n---------------------------------------------------------------\n";

  csc::UINT32 *data = new csc::UINT32[MULTIWAVECHANNEL_COUNT];
  memset(data, 0, sizeof(csc::UINT32) * MULTIWAVECHANNEL_COUNT);
  type->getSigGrpTable(module, slot, MULTIWAVECHANNEL_COUNT, data);
  for (int idx = 0; idx < MULTIWAVECHANNEL_COUNT; ++idx) {
    std::cout << "getSigGrpTable(mod=" << module <<", slot=" << slot << ", sig" << idx << ")=0x"
        << std::hex << *(data + idx) << std::dec << '\n';
  }
  delete [] data;
  std::cout << "---------------------------------------------------------------\n";

  data = new csc::UINT32[SITE_COUNT];
  memset(data, 0, sizeof(csc::UINT32) * SITE_COUNT);
  type->getSiteTable(module, slot, SITE_COUNT, data);
  for (int idx = 0; idx < SITE_COUNT; idx) {
    std::cout << "getSiteTable(mod=" << module << ", slot=" << slot << ", site" << idx << ")=0x"
        << std::hex << *(data + idx) << std::dec << '\n';
  }
  delete [] data;
  std::cout << "---------------------------------------------------------------" << std::endl;
}
#endif
