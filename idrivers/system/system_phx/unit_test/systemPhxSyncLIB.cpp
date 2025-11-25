// LIB for Phoenix SyncRefs/Triggers

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include <utl_PinML.h>
#include <unit_test/LtxUtso.h>
#include "testerbus/manager/TesterBusIf.h"

namespace {

  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    return isSim;
  }

  // dump helper to debug on tester
  bool isDebug() {
    static bool debug = !!::getenv("PHX_DEBUG");
    return debug;
  }

  void DumpDebug(std::string const &str) {
      static char const padding[] = "********************";
      std::cout << padding << " " << str << std::endl;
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
    //----------------------------------------------------------------------------
    bool GetBoolVariable(const char* name)
    {
        BoolM result(false);
        OpVar OpVar = OpVar::Find(name);
        if (OpVar.Valid()) {
            result = OpVar.GetContent().GetBoolValue();
        }
        return result[ActiveSites.Begin().GetValue()];
    }

    //----------------------------------------------------------------------------
    bool IsHUT()
    {
        static bool hut(UTL::SYS.GetProgramFileName().Length() != 0);
        return hut;
    }

    //--------------------------------------------------------------------------
    class TestMsg 
    {
    private:
        const std::string _test;
        bool _skip;

    public:
        TestMsg(const std::string &test) : _test(test), _skip(false) {
            if(IsHUT()) {
                std::ostringstream opVarStr;
                opVarStr << "Enable" << _test;
                _skip = !GetBoolVariable(opVarStr.str().c_str());
            }

            std::cout << "-----------------------------" << std::endl;
            std::cout << (_skip ? "Skipping" : "Entering") << " TEST(" << _test << ")" << std::endl;
        }

        ~TestMsg() {
            if(_skip) {
                std::cout << std::endl;
                std::cout << std::endl;
            }
            else {
                std::cout << "Exiting  TEST(" << _test << ")" << std::endl;
                std::cout << "-----------------------------" << std::endl;
            }
        }

        bool Skip() { 
            return _skip; 
        }
    };

    //--------------------------------------------------------------------------
    std::string TestName(const std::string& prettyFunction)
    {
        size_t colons = prettyFunction.find("::");
        if (colons == std::string::npos)
            return "::";
        size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
        size_t end = colons - begin;
        return prettyFunction.substr(begin, end);
    }
}

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

TEST(CpuTriggerOutMultiple)                     
{
  std::string testName(TestName(__PRETTY_FUNCTION__));
  TestMsg tm(testName);
  if(tm.Skip())
      return;

  Breakpoint("CpuTriggerOutMultiple entry");

  if(isDebug()) {
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
  }

  UnitTestSetupObjects setupObjects("MySyncTable");
  CHECK(setupObjects.Valid());

  PinML trigOutPin = "trigOut";
  CHECK(trigOutPin.Valid());

  // SyncRefs connection
  SYS.ConnectSyncRef(trigOutPin, "SyncOut2");
  PinML digPins = "dspDigPins";

  // measure
  DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, "SyncOut2");
  DSP.Connect(digPins, DSP_TO_DUT, DSP_MODE_SE);
  DSP.DisableLowSamplingMode(digPins);
  DSP.DisableDownconversionMode(digPins);
  DSP.SetOffsetMode(digPins, DSP_OFFSET_GROUND);
  DSP.SetCommonModeOffset(digPins, 0.0);

  DSP.DefineWaveform("MeasureWave", digPins);
  DSP.SetLoopCount("MeasureWave", 1);
  DSP.SetSampleRate("MeasureWave", 3.2e6);
  DSP.SetPoints("MeasureWave", 16);
  DSP.SetFilter("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
  DSP.SetRange("MeasureWave", 1.0);
  DSP.Select("MeasureWave", digPins);
  DSP.Prepare();

  for (int idx(0); idx < 4; ++idx) {
    DSP.Start(digPins);

    // should time out here; no trigger
    DSP.SetTimeout(1.0);
    CHECK_EQUAL(!isSim(), DSP.Wait(digPins));

    // force a trigger
    SYS.GenerateTrigger(trigOutPin);
    TIME.Wait(0.5);

    // should NOT time out; trigger was forced in previous stmt
    BoolM1D waitStatus = DSP.Wait(digPins);
    CHECK_EQUAL(false, waitStatus);

    // read the digitized data
    if (waitStatus == false) {
      // Read the waveform 
      FloatM2D simData(digPins.GetNumPins(), 16);
      FloatM2D waveData(digPins.GetNumPins(), 16);
      simData  = -0.001;
      waveData =  0.1234;
      DSP.ReadWaveform("MeasureWave", digPins, waveData, simData);

      for (utl_IPinMLIter itr = utl_PinML::GetInternal(digPins)->GetInternalPinML().Begin(); !itr.End(); ++itr) {
        FloatS1D const &data = waveData[(*itr).GetSite()][(*itr).GetPinIndex()];
        double avg;
        try {
          CHECK(data.GetSize() > 0);
          if (data.GetSize() <= 0)
            std::cout << "SPR138796 Error: null data size " << data.GetSize() << std::endl;
          avg = (MATH.Average(data));
        } catch (std::exception &exc) {
          std::cout << "SPR138796 Exception: " << exc.what()
                    << "\nsite" <<((*itr).GetSite()) << ": size " << data.GetSize() << ": data " << data << std::endl;
        }
        catch (...) {
          std::cout << "SPR138796 unknown Exception: "
                    << "\nsite" <<((*itr).GetSite()) << ": size " << data.GetSize() << ": data " << data << std::endl;
        }
        CHECK_CLOSE(0.0, fabs(avg), 0.005);
      }
    }
    DSP.Stop(digPins);
  }
  DSP.DisconnectTrigger(digPins, DSP_TRIGGER_START);
  DSP.Disconnect(digPins, DSP_TO_DUT);
  SYS.DisconnectSyncRef(trigOutPin);

  if(isDebug()) {
    std::cout << "CpuTriggerOutMultiple displayEvents at exit" << std::endl;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
  }

  Breakpoint("CpuTriggerOutMultiple exit");
}

TEST(TriggerOutFromSequenceWithoutHW)
{
  std::string testName(TestName(__PRETTY_FUNCTION__));
  TestMsg tm(testName);
  if(tm.Skip())
      return;

  Breakpoint("TriggerOutFromSequenceWithoutHW entry");

  if(isDebug()) {
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
  }

  UnitTestSetupObjects setupObjects("MySyncTable");
  CHECK(setupObjects.Valid());

  PinML trigOutPin = "trigOut";
  PinML digPins = "dspDigPins";
  CHECK(trigOutPin.Valid());
  CHECK(digPins.Valid());

  // SyncRefs connection
  SYS.ConnectSyncRef(trigOutPin, "SyncOut2", SYNC_REF_SOURCE_SEQUENCE);

  // define a sequence to generate trigger
  SEQ.SetTimeout(0.5);
  SEQ.BeginRecording("SeqGenTrig");
  SEQ.Wait(0.5);
  SYS.GenerateTrigger(trigOutPin);
  SEQ.EndRecording();

  // measure
  DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, "SyncOut2");
  DSP.Connect(digPins, DSP_TO_DUT, DSP_MODE_SE);
  DSP.DisableLowSamplingMode(digPins);
  DSP.DisableDownconversionMode(digPins);
  DSP.SetOffsetMode(digPins, DSP_OFFSET_GROUND);
  DSP.SetCommonModeOffset(digPins, 0.0);              

  DSP.DefineWaveform("MeasureWave", digPins);
  DSP.SetSampleRate("MeasureWave", 100e6);
  DSP.SetPoints("MeasureWave", 1046);
  DSP.SetFilter("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
  DSP.SetRange("MeasureWave", 1.0);
  DSP.Select("MeasureWave", digPins);

  DSP.Prepare();
  DSP.Start(digPins);

  // should time out here; no trigger
  DSP.SetTimeout(1.0);
  CHECK_EQUAL(!isSim(), DSP.Wait(digPins));

  // force a trigger
  //SYS.GenerateTrigger(trigOutPin);
  SEQ.Start("SeqGenTrig");
  CHECK(SEQ.Wait() == false);
  SEQ.Stop();

  if(isDebug()) {
    std::cout << "TriggerOutFromSequenceWithoutHW after SEQ.Stop()" << std::endl;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
    UTL_DataSeqManager::getInstance().display();
  }

  // should NOT time out; trigger was forced in previous stmt
  BoolM1D waitStatus = DSP.Wait(digPins);
  CHECK_EQUAL(false, waitStatus);

  if (waitStatus == false) {
    // Read the waveform 
    FloatM2D simData(digPins.GetNumPins(), 10000);
    FloatM2D waveData(digPins.GetNumPins(), 10000);
    simData  = 0.0;
    waveData = 0.0;
    DSP.ReadWaveform("MeasureWave", digPins, waveData, simData); 
  }
  SYS.DisconnectSyncRef(trigOutPin);
  DSP.DisconnectTrigger(digPins, DSP_TRIGGER_START);

  if(isDebug()) {
    std::cout << "TriggerOutFromSequenceWithoutHW displayEvents at exit" << std::endl;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
  }

  Breakpoint("TriggerOutFromSequenceWithoutHW exit");
}

TEST(TriggerIn)
{
  std::string testName(TestName(__PRETTY_FUNCTION__));
  TestMsg tm(testName);
  if(tm.Skip())
      return;

  Breakpoint("TriggerIn entry");

  if(isDebug()) {
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
  }

  PinML trigInPin = "trigIn";
  PinML awgPins = "dspAwgPins";
  CHECK(trigInPin.Valid());
  CHECK(awgPins.Valid());

  DSP.DeleteAllWaveforms();
  DSP.Initialize(awgPins);

  UnitTestSetupObjects setupObjects("MySyncTable");
  CHECK(setupObjects.Valid());

  // generate trigger using the dsp awg marker
  // set up dsp awg
  DSP.SetOffsetMode(awgPins, DSP_OFFSET_GROUND);

  int NumPts = 4096;
  DSP.DefineRampWaveform("Wave", awgPins, -1.0, 1.0, NumPts);
  DSP.LoadWaveform("Wave");
  DSP.SetSampleRate("Wave", 30e6);
  DSP.SetRange("Wave", 1.0);
  DSP.SetLoopCount("Wave", 0);

  UnsignedM2D markerData(awgPins.GetNumPins(), 1);
  for (utl_IPinMLIter itr = utl_PinML::GetInternal(awgPins)->GetInternalPinML().Begin(); !itr.End(); ++itr)
    markerData[(*itr).GetSite()][(*itr).GetPinIndex()][0] = 1;
  DSP.LoadMarkers("Wave", awgPins, markerData, BoolS(false));

  DSP.Select("Wave", awgPins);  
  DSP.Prepare();

  // connect syncrefs
  SYS.ConnectSyncRef(trigInPin, "SyncIn1");
  DSP.ConnectTrigger(awgPins, DSP_TRIGGER_MARKER_1, "SyncIn1");

  TIME.Wait(0.1);
  SYS.ClearTrigger(trigInPin);
  CHECK_EQUAL(false, SYS.ReadTriggerState(trigInPin, UTL_VOID));

  DSP.Start(awgPins);
  Breakpoint("TriggerIn after DSP.Start");

  if (isDebug()) { // enable to verify that awghsb is running
    PinML digPins = "dspDigPins";
    CHECK(digPins.Valid());
    DSP.Initialize(digPins);

    // set up dighsb
    DSP.DisableLowSamplingMode(digPins);
    DSP.DefineWaveform("msr_wfm", digPins);
    DSP.SetSampleRate("msr_wfm", 75e6);
    DSP.SetPoints("msr_wfm", NumPts);
    DSP.SetFilter("msr_wfm", DSP_FILTER_BYPASS, 0.0e6);
    DSP.SetRange("msr_wfm", 2.0);

    DSP.SetOffsetMode(digPins, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset(digPins, 0.0);

    SYS.Connect(awgPins, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE,
                digPins, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE);

    DSP.Select("msr_wfm", digPins);
    DSP.Prepare();

    // Start the digitizer and wait for capture to finish
    TIME.Wait(0.5);
    DSP.SetTimeout(1);
    DSP.Start(digPins);
    BoolM1D timeoutM1D = DSP.Wait(digPins);
    CHECK_EQUAL(false, timeoutM1D);
    if (timeoutM1D == false) {
      FloatM2D simData (digPins.GetNumPins(), NumPts);
      FloatM2D waveData(digPins.GetNumPins(), NumPts);
      DSP.ReadWaveform("msr_wfm", digPins, waveData, simData);
      for (utl_IPinMLIter itr = utl_PinML::GetInternal(digPins)->GetInternalPinML().Begin(); !itr.End(); ++itr) {
        FloatS1D const &data1 = waveData[(*itr).GetSite()][(*itr).GetPinIndex()];
        std::cout<< "======== min " << MATH.Min(data1) << "   max " << MATH.Max(data1) << std::endl;
      }
    }
    SYS.Disconnect(awgPins, digPins);
  }

  BoolM1D simBoolM1D(trigInPin.GetNumPins(), true);
  for (int idx(0); idx < 4; ++idx) {
    // 1st time: Read TriggerState() after awg Marker; make sure it returns 'true'
    // other times: clear trigger status and read again should return 'true' - awg is still producing marker
    if (idx)
      SYS.ClearTrigger(trigInPin);

    TIME.Wait(0.5);
    CHECK_EQUAL(true, SYS.ReadTriggerState(trigInPin, simBoolM1D));
  }

  // no more awghsb markers
  DSP.Stop(awgPins);

  SYS.DisconnectSyncRef(trigInPin);
  DSP.DisconnectTrigger(awgPins, DSP_TRIGGER_MARKER_1);
  DSP.Disconnect(awgPins, DSP_TO_DUT);
  DSP.DeleteAllWaveforms();

  // Read TriggerState() after ClearTrigger(); make sure it returns 'false'
  TIME.Wait(0.1);
  SYS.ClearTrigger(trigInPin);
  CHECK_EQUAL(false, SYS.ReadTriggerState(trigInPin, UTL_VOID));

  if(isDebug()) {
    std::cout << "TriggerIn displayEvents at exit" << std::endl;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
  }

  Breakpoint("TriggerIn exit");
}

TEST(TriggerOutFromSequenceWithHW)                     
{
  std::string testName(TestName(__PRETTY_FUNCTION__));
  TestMsg tm(testName);
  if(tm.Skip())
      return;

  Breakpoint("TriggerOutFromSequenceWithHW entry");

  if(isDebug()) {
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
  }

  UnitTestSetupObjects setupObjects("MySyncTable");
  CHECK(setupObjects.Valid());

  PinML trigOutPin = "trigOut";
  PinML digPins = "dspDigPins";
  PinML vis16Pins = "vis16Pins"; // simply used to identify an instrument sequencer.
  CHECK(trigOutPin.Valid());
  CHECK(digPins.Valid());
  CHECK(vis16Pins.Valid());

  // SyncRefs connection
  SYS.ConnectSyncRef(trigOutPin, "SyncOut2", SYNC_REF_SOURCE_SEQUENCE);

  // define a sequence to generate trigger
  VI.SetClampsI (vis16Pins, 0, 0);
  SEQ.SetTimeout(0.5);
  SEQ.BeginRecording("SeqGenTrig");
  VI.SetClampsI (vis16Pins, 10 mA, -10 mA); // Added so that a real hw data sequencer is used
  SEQ.Wait(0.5);
  SYS.GenerateTrigger(trigOutPin);
  SEQ.EndRecording();

  if(isDebug()) {
    std::cout << "TriggerOutFromSequenceWithHW after SEQ.EndRecording()" << std::endl;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
  }

  // measure
  DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, "SyncOut2");
  DSP.Connect(digPins, DSP_TO_DUT, DSP_MODE_SE);
  DSP.DisableLowSamplingMode(digPins);
  DSP.DisableDownconversionMode(digPins);
  DSP.SetOffsetMode(digPins, DSP_OFFSET_GROUND);
  DSP.SetCommonModeOffset(digPins, 0.0);              

  DSP.DefineWaveform("MeasureWave", digPins);
  DSP.SetSampleRate("MeasureWave", 100e6);
  DSP.SetPoints("MeasureWave", 1046);
  DSP.SetFilter("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
  DSP.SetRange("MeasureWave", 1.0);
  DSP.Select("MeasureWave", digPins);

  DSP.Prepare();
  DSP.Start(digPins);

  if(isDebug()) {
    std::cout << "TriggerOutFromSequenceWithHW after Connects" << std::endl;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
  }

  // should time out here; no trigger
  DSP.SetTimeout(1.0);
  CHECK_EQUAL(!isSim(), DSP.Wait(digPins));

  // force a trigger
  //SYS.GenerateTrigger(trigOutPin);
  SEQ.Start("SeqGenTrig");
  CHECK(SEQ.Wait() == false);
  SEQ.Stop();

  if(isDebug()) {
    std::cout << "TriggerOutFromSequenceWithHW after SEQ.Stop()" << std::endl;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
    UTL_DataSeqManager::getInstance().display();
  }

  Breakpoint("TriggerOutFromSequenceWithHW after SEQ.Stop()");

  // should NOT time out; trigger was forced in previous stmt
  BoolM1D waitStatus = DSP.Wait(digPins);
  CHECK_EQUAL(false, waitStatus);

  if (waitStatus == false) {
    // Read the waveform 
    FloatM2D simData(digPins.GetNumPins(), 10000);
    FloatM2D waveData(digPins.GetNumPins(), 10000);
    simData  = 0.0;
    waveData = 0.0;
    DSP.ReadWaveform("MeasureWave", digPins, waveData, simData); 
  }
  SYS.DisconnectSyncRef(trigOutPin);
  DSP.DisconnectTrigger(digPins, DSP_TRIGGER_START);
  VI.SetClampsI (vis16Pins, 0, 0);

  if(isDebug()) {
    std::cout << "TriggerOutFromSequenceWithHW displayEvents at exit" << std::endl;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
  }

  Breakpoint("TriggerOutFromSequenceWithHW exit");
}

TEST(TriggerIntoSequenceWithHW)
{
  std::string testName(TestName(__PRETTY_FUNCTION__));
  TestMsg tm(testName);
  if(tm.Skip())
      return;

  Breakpoint("TriggerIntoSequenceWithHW entry");

  if(isDebug()) {
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
  }

  UnitTestSetupObjects setupObjects("MySyncTable");
  CHECK(setupObjects.Valid());

  PinM trigInPin = "trigIn";
  PinML awgPins = "dspAwgPins";
  PinML digPins = "dspDigPins";
  PinML vis16Pins = "vis16Pins"; // simply used to identify an instrument sequencer.

  CHECK(trigInPin.Valid());
  CHECK(awgPins.Valid());
  CHECK(digPins.Valid());
  CHECK(vis16Pins.Valid());

  DSP.Initialize(awgPins);
  DSP.Initialize(digPins);

  // connect syncrefs
  SYS.ConnectSyncRef(trigInPin, "SyncIn1");

  // make sure ReadTriggerState() returns 'false' load synctable
  CHECK_EQUAL(false, SYS.ReadTriggerState(trigInPin, UTL_VOID));

  VI.SetClampsI (vis16Pins, 0, 0); // Initialize to a known state

  SEQ.SetTimeout(0.2755081); // 0x43434 usec -> 0x86868 RTC for easy debugging in BringUp
  SEQ.BeginRecording("SeqWaitForTrig");
  VI.SetClampsI (vis16Pins, 10 mA, -10 mA); // Added so that a real hw data sequencer is used
  SEQ.Wait(0.0740171); // 0x12121 usec -> 0x24242 RTC
  SEQ.WaitForTrigger(trigInPin);
  SEQ.EndRecording();

  SEQ.SetTimeout(0.9);
  SEQ.Start("SeqWaitForTrig");

  // SEQ should have timed out on real hw
  CHECK_EQUAL(!isSim(), SEQ.Wait());
  SEQ.Stop();
  Breakpoint("TriggerIntoSequenceWithHW after SEQ.Stop() #1");

  // trigger should not have occured
  CHECK_EQUAL(false, SYS.ReadTriggerState(trigInPin, UTL_VOID));

  // generate trigger using the dsp awg marker
  DSP.SetOffsetMode(awgPins, DSP_OFFSET_GROUND);

  DSP.DefineRampWaveform("Wave", awgPins, -1.0, 1.0, 4096);
  DSP.LoadWaveform("Wave");

  DSP.SetSampleRate("Wave", 10e6);
  DSP.SetRange("Wave", 1.0);
  DSP.SetLoopCount("Wave", 0);

  UnsignedM2D markerData(awgPins.GetNumPins(), 1);
  for (utl_IPinMLIter itr = utl_PinML::GetInternal(awgPins)->GetInternalPinML().Begin(); !itr.End(); ++itr)
    markerData[(*itr).GetSite()][(*itr).GetPinIndex()][0] = 100;

  DSP.LoadMarkers("Wave", awgPins, markerData, BoolS(false));
  DSP.Connect(awgPins, DSP_TO_DUT, DSP_MODE_SE);

  DSP.Select("Wave", awgPins);
  DSP.Prepare();

  DSP.ConnectTrigger(awgPins, DSP_TRIGGER_MARKER_1, "SyncIn1");
  DSP.Start(awgPins);

  SYS.ClearTrigger(trigInPin);
  SEQ.Start("SeqWaitForTrig");

  // SEQ should not have timed out
  CHECK_EQUAL(false, SEQ.Wait());
  SEQ.Stop();
  Breakpoint("TriggerIntoSequenceWithHW after SEQ.Stop() #2");

  if(isDebug()) {
    std::cout << "TriggerIntoSequenceWithHW after SEQ.Stop()" << std::endl;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
    UTL_DataSeqManager::getInstance().display();
  }

  // trigger should have occurred
  CHECK_EQUAL(true, SYS.ReadTriggerState(trigInPin, BoolM1D(PinML(trigInPin).GetNumPins(), true)));

  DSP.Stop(awgPins);

  SYS.DisconnectSyncRef(trigInPin);
  DSP.Disconnect(awgPins, DSP_TO_DUT);
  DSP.DisconnectTrigger(awgPins, DSP_TRIGGER_MARKER_1);
  VI.SetClampsI (vis16Pins, 0, 0);

  // Read TriggerState() after ClearTrigger(); make sure it returns 'false'
  TIME.Wait(0.1);
  SYS.ClearTrigger(trigInPin);
  CHECK_EQUAL(false, SYS.ReadTriggerState(trigInPin, UTL_VOID));

  if(isDebug()) {
    std::cout << "TriggerIntoSequenceWithHW displayEvents at exit" << std::endl;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
  }

  Breakpoint("TriggerIntoSequenceWithHW exit");

  // Verify that EOT does NOT delete the recorded sequence
  // which will be used in the next test.
  dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}

TEST(TriggerIntoSequenceWithHW2)
{
  DumpDebug("TriggerIntoSequenceWithHW2: SEQ Trigger IN  <to a previously recorded Sequence>");

  Breakpoint("TriggerIntoSequenceWithHW2 entry");

  if(isDebug()) {
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
  }

  UnitTestSetupObjects setupObjects("MySyncTable");
  CHECK(setupObjects.Valid());

  PinM trigInPin = "trigIn";
  PinML awgPins = "dspAwgPins";
  PinML digPins = "dspDigPins";
  PinML vis16Pins = "vis16Pins"; // simply used to identify an instrument sequencer.

  CHECK(trigInPin.Valid());
  CHECK(awgPins.Valid());
  CHECK(digPins.Valid());
  CHECK(vis16Pins.Valid());

  DSP.Initialize(awgPins);
  DSP.Initialize(digPins);

  // connect syncrefs
  SYS.ConnectSyncRef(trigInPin, "SyncIn1");

  // make sure ReadTriggerState() returns 'false' load synctable
  CHECK_EQUAL(false, SYS.ReadTriggerState(trigInPin, UTL_VOID));

  VI.SetClampsI (vis16Pins, 0, 0); // Initialize to a known state

  SEQ.SetTimeout(0.2755081); // 0x43434 usec -> 0x86868 RTC for easy debugging in BringUp

  // Use the sequence recorded in the previous test 
  // to prove that it survives EOT.
  SEQ.SetTimeout(0.9);
  SEQ.Start("SeqWaitForTrig");

  // SEQ should have timed out on real hw
  CHECK_EQUAL(!isSim(), SEQ.Wait());
  SEQ.Stop();

  // trigger should not have occured
  CHECK_EQUAL(false, SYS.ReadTriggerState(trigInPin, UTL_VOID));

  // generate trigger using the dsp awg marker
  DSP.SetOffsetMode(awgPins, DSP_OFFSET_GROUND);

  DSP.DefineRampWaveform("Wave", awgPins, -1.0, 1.0, 4096);
  DSP.LoadWaveform("Wave");

  DSP.SetSampleRate("Wave", 10e6);
  DSP.SetRange("Wave", 1.0);
  DSP.SetLoopCount("Wave", 0);

  UnsignedM2D markerData(awgPins.GetNumPins(), 1);
  for (utl_IPinMLIter itr = utl_PinML::GetInternal(awgPins)->GetInternalPinML().Begin(); !itr.End(); ++itr)
    markerData[(*itr).GetSite()][(*itr).GetPinIndex()][0] = 100;

  DSP.LoadMarkers("Wave", awgPins, markerData, BoolS(false));
  DSP.Connect(awgPins, DSP_TO_DUT, DSP_MODE_SE);

  DSP.Select("Wave", awgPins);
  DSP.Prepare();

  DSP.ConnectTrigger(awgPins, DSP_TRIGGER_MARKER_1, "SyncIn1");
  DSP.Start(awgPins);

  SYS.ClearTrigger(trigInPin);
  SEQ.Start("SeqWaitForTrig");

  // SEQ should not have timed out
  CHECK_EQUAL(false, SEQ.Wait());
  SEQ.Stop();

  if(isDebug()) {
    std::cout << "TriggerIntoSequenceWithHW2 after SEQ.Stop()" << std::endl;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
    UTL_DataSeqManager::getInstance().display();
  }

  // trigger should have occurred
  CHECK_EQUAL(true, SYS.ReadTriggerState(trigInPin, BoolM1D(PinML(trigInPin).GetNumPins(), true)));

  DSP.Stop(awgPins);

  SYS.DisconnectSyncRef(trigInPin);
  DSP.Disconnect(awgPins, DSP_TO_DUT);
  DSP.DisconnectTrigger(awgPins, DSP_TRIGGER_MARKER_1);
  VI.SetClampsI (vis16Pins, 0, 0);

  // Read TriggerState() after ClearTrigger(); make sure it returns 'false'
  TIME.Wait(0.1);
  SYS.ClearTrigger(trigInPin);
  CHECK_EQUAL(false, SYS.ReadTriggerState(trigInPin, UTL_VOID));

  if(isDebug()) {
    std::cout << "TriggerIntoSequenceWithHW2 displayEvents at exit" << std::endl;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
  }

  Breakpoint("TriggerIntoSequenceWithHW2 exit");
}

#if 0
TEST(TriggerIntoSequenceWithHW3)
{
  DumpDebug("TriggerIntoSequenceWithHW3: SEQ Trigger IN  <to a previously recorded Sequence using wrong syncref>");

  Breakpoint("TriggerIntoSequenceWithHW3 entry");

  if(isDebug()) {
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
  }

  UnitTestSetupObjects setupObjects("MySyncTable2"); // This is the wrong SyncTable for this sequence
  CHECK(setupObjects.Valid());

  PinM trigInPin = "trigIn2";
  PinML awgPins = "dspAwgPins2";
  PinML digPins = "dspDigPins";
  PinML vis16Pins = "vis16Pins"; // simply used to identify an instrument sequencer.

  CHECK(trigInPin.Valid());
  CHECK(awgPins.Valid());
  CHECK(digPins.Valid());
  CHECK(vis16Pins.Valid());

  DSP.Initialize(awgPins);
  DSP.Initialize(digPins);

  // connect syncrefs
  SYS.ConnectSyncRef(trigInPin, "SyncIn1");

  // make sure ReadTriggerState() returns 'false' load synctable
  CHECK_EQUAL(false, SYS.ReadTriggerState(trigInPin, UTL_VOID));

  VI.SetClampsI (vis16Pins, 0, 0); // Initialize to a known state

  SEQ.SetTimeout(0.2755081); // 0x43434 usec -> 0x86868 RTC for easy debugging in BringUp

  // Use the sequence recorded in the previous test 
  // to prove that it survives EOT.
  SEQ.SetTimeout(0.9);
  SEQ.Start("SeqWaitForTrig");

  // SEQ should have timed out on real hw
  CHECK_EQUAL(!isSim(), SEQ.Wait());
  SEQ.Stop();

  // trigger should not have occured
  CHECK_EQUAL(false, SYS.ReadTriggerState(trigInPin, UTL_VOID));

  // generate trigger using the dsp awg marker
  DSP.SetOffsetMode(awgPins, DSP_OFFSET_GROUND);

  DSP.DefineRampWaveform("Wave", awgPins, -1.0, 1.0, 4096);
  DSP.LoadWaveform("Wave");

  DSP.SetSampleRate("Wave", 10e6);
  DSP.SetRange("Wave", 1.0);
  DSP.SetLoopCount("Wave", 0);

  UnsignedM2D markerData(awgPins.GetNumPins(), 1);
  for (utl_IPinMLIter itr = utl_PinML::GetInternal(awgPins)->GetInternalPinML().Begin(); !itr.End(); ++itr)
    markerData[(*itr).GetSite()][(*itr).GetPinIndex()][0] = 100;

  DSP.LoadMarkers("Wave", awgPins, markerData, BoolS(false));
  DSP.Connect(awgPins, DSP_TO_DUT, DSP_MODE_SE);

  DSP.Select("Wave", awgPins);
  DSP.Prepare();

  DSP.ConnectTrigger(awgPins, DSP_TRIGGER_MARKER_1, "SyncIn1");
  DSP.Start(awgPins);

  SYS.ClearTrigger(trigInPin);
  SEQ.Start("SeqWaitForTrig");

  // SEQ should not have timed out
  CHECK_EQUAL(false, SEQ.Wait());
  SEQ.Stop();

  if(isDebug()) {
    std::cout << "TriggerIntoSequenceWithHW3 after SEQ.Stop()" << std::endl;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
    UTL_DataSeqManager::getInstance().display();
  }

  // trigger should have occurred
  CHECK_EQUAL(true, SYS.ReadTriggerState(trigInPin, BoolM1D(PinML(trigInPin).GetNumPins(), true)));

  DSP.Stop(awgPins);

  SYS.DisconnectSyncRef(trigInPin);
  DSP.Disconnect(awgPins, DSP_TO_DUT);
  DSP.DisconnectTrigger(awgPins, DSP_TRIGGER_MARKER_1);
  VI.SetClampsI (vis16Pins, 0, 0);

  // Read TriggerState() after ClearTrigger(); make sure it returns 'false'
  TIME.Wait(0.1);
  SYS.ClearTrigger(trigInPin);
  CHECK_EQUAL(false, SYS.ReadTriggerState(trigInPin, UTL_VOID));

  if(isDebug()) {
    std::cout << "TriggerIntoSequenceWithHW3 displayEvents at exit" << std::endl;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
  }

  Breakpoint("TriggerIntoSequenceWithHW3 exit");
}
#endif
