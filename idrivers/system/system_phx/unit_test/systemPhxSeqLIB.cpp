///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// systemPhxSeqLIB.cpp
//
// When used on a tester requires VIS16.
//
// The X Series sequencer is present on every X tester but the
// Phoenix data sequencers are located in the individual instruments.
// For this reason these statements require special handling:
//
//   SEQ.QueueDelay(const StringS& DelayName, const FloatS& Time);
//   SEQ.Wait(const StringS& DelayName)
//   SEQ.Wait(const FloatS& Time)
//   SEQ.WaitForTrigger(const PinM &Pin)
//   SYS.GenerateTrigger(const PinML &Pins)
//   SYS.ClearHistory()
//   SYS.ReadTriggerState(const PinML &Pins, const BoolM1D &SimulatedData)
//
// If the statement is given before the instrument is identified then it is cached
// and recorded once the instrument is identified.
//
// If the instrument is never identified then a CPU equivalent command 
// will occur at SEQ.Start().
//
// Both conditions need to be tested in both EUTs and HUTs. In general:
//
//   TEST(*WithoutHw) is a test that does not identify an instrument.
//   TEST(*WithHw)    is a test that does identify an instrument e.g. VI.SetClampsI
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Include Files
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

using namespace std;

// Only valid for HUTs
//#define DEBUG_GDT

#ifdef DEBUG_GDT
extern void EV_BreakPoint(const char* breakPointName);
#else
#define EV_BreakPoint(str) 
#endif

#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"
#include "registers/THCTL.h"
#include "registers/CPIN_ONLY.h"
#include "registers/PHX_VTAP.h"  // for VTAP XDB info

#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

    const int NUM_SAMPLES (100);
    const double MEASURE_DELAY(4e-6); // These values were optimized using 
    const double RANGE_DELAY  (2e-2); // disabled TEST(SeqFVMV_TEMP)

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    // return true is on simulator
    bool isSim() {
        static bool isSim = dvrMgr->isSimulator();
        return isSim;
    }

    bool IsEUT()
    {
        static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
        return eut;
    }

    double recordTimeout(0.5);
    double startTimeout(2.0);

    // dump helper to debug on tester
    bool isDebug() {
        static bool debug = !!::getenv("PHX_SEQ_DEBUG");
        return debug;
    }

    bool isDebugDisplayDataSeq() {
        static bool debug = !!::getenv("PHX_SEQ_DEBUG_DISPLAY_DATA_SEQ");
        return debug;
    }

    void DumpDebug0(std::string const &str) {
        static char const padding[] = "********************";
        std::cout << padding << " " << str << std::endl;
    }

    void Breakpoint (const char* BPName)
    {
        if (RunTime.BreakpointActive(BPName)) { 
            StringS UserStr = "At Breakpoint: "; 
            UserStr += BPName; 
            RunTime.Breakpoint(BPName, UserStr); 
        }
    }

    void PrintException(LTXC::Cosmos::BaseException& e, const char *cmd)
    {
        std::cout << "Command \"" << cmd << "\" threw this exception" << std::endl;
        std::cout << e.what() << std::endl;
    }

    class NotTag : public LTXC::Cosmos::MicroSecDelay::DelayItem
    {
    public:
        NotTag(unsigned int usDly) : LTXC::Cosmos::MicroSecDelay::DelayItem(), _usDly(usDly) {}
        ~NotTag() {}
        bool canMerge(LTXC::Cosmos::MicroSecDelay::DelayItem*) { return false; }
        int resolveDelay(bool okToSuspend) { return 0; }
    private: // Disallow copies of any kind.
        NotTag(const NotTag&);
        NotTag &operator=(const NotTag&);
        unsigned int _usDly;
    };
    typedef LTXC::Cosmos::ManagedObjectPointer<NotTag> ManagedNotTag;

    unsigned int TH_CSR_FUNC_    = LTXC::THCTL::SEG2::THC::TH_CSR;
    unsigned int TH_DC_ADC_FUNC_ = LTXC::THCTL::SEG2::THC::TH_DC_ADC;
    bool isVTAP=false;

} // end namespace

#define _NegSeqDelete                1
#define _NegSeqTime                  1
#define _NegSeqFlow                  1
#define _SeqGDT_1                    1
#define _SeqGDT_2                    1
#define _SeqGDT_3                    1
#define _SequencerNames_1            1
#define _SequencerNames_2            1
#define _SequencerNames_3            1
#define _SeqPersistsAcrossTests1     1
#define _SeqPersistsAcrossTests2     1
#define _SeqDelete                   1
#define _SeqTimeWithoutHW            1
#define _SeqTimeWithHW               1
#define _SeqQueueWaitWithoutHW       1
#define _SeqQueueWaitWithHW          1
#define _SeqFlowWithoutHW            1
#define _SeqFlowWithHW               1
#define _SeqCachedTime               1
#define _SequenceWait                1
#define _SeqFVMV                     1
#define _SeqDMM                      0 // enable when dmm is working
#define _SequenceSyncTest0           1
#define _SequenceSyncTest1           1
#define _SequenceSyncTest2           1
#define _SequenceSyncTest3           1
#define _SequenceSyncTest4           1
#define _SequenceSyncTest5           1
#define _SequenceSyncTest6           1
#define _SequenceSyncTest7           1          
#define _SeqGetLastEvent             1
#define _WaitForStatusItem           1
#define _WaitForStatusItem2Seq       1
#define _WaitForStatusItemUsDelay    1
#define _ContextTimeWithHW1          1
#define _DSeqMicroSecDelayWithHW     1
#define _DSeqMicroSecDelayWithoutHW  1
#define _NegDSeqMicroSecDelay        1
#define _SeqSequentialWaits          1
#define _SeqIsRedundant              1
#define _SeqGetRegBus                1
#define _DelayManagerTests           1
//-----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

//-----------------------------------------------------------------------------
// Second test, wait for any init-time delays.
// Add tester specific initialization.
//-----------------------------------------------------------------------------
TEST(InitForTest)
{
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

    TIME.Wait(1e-6); // Assure all prior delays are waited prior to starting sequence recordings.
    if ( LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP"){
        isVTAP = true;
        TH_CSR_FUNC_ =  LTXC::PHX_VTAP::SEG2::VTMC::TH_CSR;
        TH_DC_ADC_FUNC_ =  LTXC::PHX_VTAP::SEG2::VTREF::TH_DC_ADC;
    }
    else {
        isVTAP = false;
        TH_CSR_FUNC_ =  LTXC::THCTL::SEG2::THC::TH_CSR;
        TH_DC_ADC_FUNC_ =  LTXC::THCTL::SEG2::THC::TH_DC_ADC;
    }
}

//-----------------------------------------------------------------------------
// Negative test of routines
//-----------------------------------------------------------------------------
#if _NegSeqDelete
TEST(NegSeqDelete)
{
    if(!IsEUT())
       return;

    DumpDebug0("NegSeqDelete");
    SEQ.SetTimeout(0.5);

    SEQ.BeginRecording("NegSeqDelete1");
    SEQ.QueueDelay("NegSeqDelete1Delay1", 0.0011);
    SEQ.EndRecording();

    SEQ.BeginRecording("NegSeqDelete2");
    SEQ.QueueDelay("NegSeqDelete2Delay1", 0.0021);
    SEQ.EndRecording();

    SEQ.Delete("NonExistingSeq");        // expect fault "Deletion of a single bus sequence is not supported at this time. Use SEQ.DeleteAll() instead"
    SEQ.Delete("NegSeqDelete1");         // expect fault "Deletion of a single bus sequence is not supported at this time. Use SEQ.DeleteAll() instead"
    SEQ.Delete("NegSeqDelete2");         // expect fault "Deletion of a single bus sequence is not supported at this time. Use SEQ.DeleteAll() instead"

    SEQ.DeleteAll();

    SEQ.Start("NegSeqDeleteUndefined");  // expect fault "Attempt to start a sequence that doesn't exist"
    SEQ.Start("NegSeqDelete1");          // expect fault "Attempt to start a sequence that doesn't exist"
    SEQ.Start("NegSeqDelete2");          // expect fault "Attempt to start a sequence that doesn't exist"
}
#endif

#if _NegSeqTime
TEST(NegSeqTime)
{
    if(!IsEUT())
        return;

    DumpDebug0("NegSeqTime");
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

    PinM trigInPin = "trigIn";
    PinML vis16PinML = "vis16Pin"; // simply used to identify an instrument sequencer.
    CHECK(vis16PinML.Valid());

    CHECK_EQUAL(120.0, SEQ.GetTimeout()); // default
    SEQ.SetTimeout(0);                    // expect fault "Out of range"
    CHECK_EQUAL(120.0, SEQ.GetTimeout()); // default
    SEQ.SetTimeout(0.5);
    CHECK_EQUAL(0.5, SEQ.GetTimeout());

    SEQ.QueueDelay("NegDelay1", 0.001); // expect fault "Sequencer delays can only be queued during sequence recording"

    SEQ.BeginRecording("NegSeqTime1");
    SEQ.Wait();                        // expect fault "Wait for sequencer syntax is not valid during sequence recording"
    SEQ.SetTimeout(0.4);               // expect fault "Sequencer timout can only be set while sequence is not recording"
    SEQ.QueueDelay("NegSeqTime1Delay1", 0.0011);
    SEQ.Wait("NegSeqTime1Delay1");
    SEQ.Wait(0.001);
    SEQ.Wait("NegSeqTime1UndefinedDelay"); // Before SPR149484 "Attempt to use undefined timer"
    SEQ.EndRecording();
    SEQ.Start("NegSeqTime1");

    SEQ.Wait("Delay1"); // expect fault "Sequencer delays can only be queued during sequence recording" 
    SEQ.Wait(0.001);    // expect fault "Sequencer delays can only be queued during sequence recording."

    SEQ.BeginRecording("NegSeqTime2");
    SEQ.QueueDelay("NegSeqTime2Delay1", 0.0021);
    SEQ.QueueDelay("NegSeqTime2Delay2", 0.0022);
    SEQ.QueueDelay("NegSeqTime2Delay3", 0.0023); // Before SPR149484 "Attempt to use more than 2 timers"
    SEQ.Wait("NegSeqTime2Delay1");
    SEQ.Wait("NegSeqTime2Delay2");
    SEQ.Wait("NegSeqTime2Delay3"); // Before SPR149484 "Attempt to use undefined timer"
    SEQ.EndRecording();
    SEQ.Start("NegSeqTime2");

    // Wait for a timer twice
    SEQ.BeginRecording("NegSeqTime3");
    SEQ.QueueDelay("NegSeqTime3Delay1", 0.0061);
    SEQ.Wait("NegSeqTime3Delay1");
    SEQ.Wait("NegSeqTime3Delay1"); // Before SPR149484 "Attempt to use undefined timer"
    SEQ.EndRecording();
    SEQ.Start("NegSeqTime3");

    // Set timeout greater than 0.524287 without hw
    SEQ.SetTimeout(0.524288);
    SEQ.BeginRecording("NegSeqTime4");
    SEQ.Wait(0.004);
    SEQ.WaitForTrigger(trigInPin); // SPR152233 We changed the behavior so that an error occurs only when using SEQ.WaitForTrigger()
    SEQ.EndRecording(); // expect fault "timeout out of range"

    // Set timeout greater than 0.524287 with hw
    SEQ.SetTimeout(0.524288);
    SEQ.BeginRecording("NegSeqTime5");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.WaitForTrigger(trigInPin);
    SEQ.Wait(0.005);
    SEQ.EndRecording(); // expect fault "timeout out of range"

    SEQ.DeleteAll();
}
#endif

#if _NegSeqFlow
TEST(NegSeqFlow)
{
    if(!IsEUT())
        return;

    DumpDebug0("NegSeqFlow");

    SEQ.SetTimeout(0.5);

    SEQ.BeginRecording("NegSeqFlow1");
    SEQ.BeginRecording("NegSeqFlow2"); // expect fault "Attempt to start a sequence recording while a sequence is already being recorded."
    SEQ.QueueDelay("NegSeqFlow1Delay1", 0.0011);
    SEQ.EndRecording();
    SEQ.EndRecording(); // expect fault "Attempt to finish sequence recording while the sequence is not being recorded."

    SEQ.SetTimeout(5.0);
    SEQ.Start("NegSeqFlow1");
    BoolS timedOut1 = SEQ.Wait();
    CHECK (timedOut1 == false);
    SEQ.Stop();

    SEQ.Start("NegSeqFlow2"); // expect fault "Attempt to start a sequence that doesn't exist."

    SEQ.DeleteAll();
}
#endif

//-----------------------------------------------------------------------------
// GDT tests
//-----------------------------------------------------------------------------
#if _SeqGDT_1
TEST(SeqGDT_1)
{
    // OK in sim and tester
    DumpDebug0("SeqGDT_1");

    EV_BreakPoint("TEST(SeqGDT_1) expect no sequences");

    SEQ.SetTimeout(0.5);

    SEQ.BeginRecording("SeqGDT_1");
    SEQ.Wait(0.001);
    SEQ.EndRecording();
    EV_BreakPoint("TEST(SeqGDT_1) expect sequence(s) SeqGDT_1");
}
#endif

#if _SeqGDT_2
TEST(SeqGDT_2)
{
    // OK in sim and tester
    DumpDebug0("SeqGDT_2");

    EV_BreakPoint("TEST(SeqGDT_2) expect sequence(s) SeqGDT_1");

    SEQ.SetTimeout(0.5);

    SEQ.BeginRecording("SeqGDT_2");
    SEQ.Wait(0.001);
    SEQ.EndRecording();
    EV_BreakPoint("TEST(SeqGDT_2) expect sequence(s) SeqGDT_1, SeqGDT_2");

    SEQ.DeleteAll();
    EV_BreakPoint("TEST(SeqGDT_2) expect no sequences");
}
#endif

#if _SeqGDT_3
TEST(SeqGDT_3)
{
    // OK in sim and tester
    DumpDebug0("SeqGDT_3");

    EV_BreakPoint("TEST(SeqGDT_3) expect no sequences");

    SEQ.SetTimeout(0.5);

    SEQ.BeginRecording("SeqGDT_3.3");
    SEQ.Wait(0.001);
    SEQ.EndRecording();
    EV_BreakPoint("TEST(SeqGDT_3) expect sequence(s) SeqGDT_3.3");

    SEQ.BeginRecording("SeqGDT_3.1");
    SEQ.Wait(0.001);
    SEQ.EndRecording();
    EV_BreakPoint("TEST(SeqGDT_3) expect sequence(s) SeqGDT_3.1, SeqGDT3.3");

    SEQ.BeginRecording("SeqGDT_3.2");
    SEQ.Wait(0.001);
    SEQ.EndRecording();
    EV_BreakPoint("TEST(SeqGDT_3) expect sequence(s) SeqGDT_3.1, SeqGDT_3.2, SeqGDT3.3");

    SEQ.DeleteAll();
    EV_BreakPoint("TEST(SeqGDT3) expect no sequences");
}
#endif

//-----------------------------------------------------------------------------
// Sequencer name tests
//-----------------------------------------------------------------------------
#if _SequencerNames_1
TEST(SequencerNames_1)
{
    if(!IsEUT())
        return;

    DumpDebug0("SequencerNames_1");

    // Verify that the test before this one deleted all of it's sequences.
    StringS1D seqNames0 = SEQ.GetSequenceNames();
    CHECK_EQUAL(0, seqNames0.GetSize());

    SEQ.SetTimeout(0.5);
    SEQ.BeginRecording("SeqName_1");
    SEQ.Wait(0.001);
    SEQ.EndRecording();

    // Verify that the new sequence was added.
    StringS1D seqNames1 = SEQ.GetSequenceNames();
    if(seqNames1.GetSize() != 1)
        CHECK(false);
    else
        CHECK_EQUAL("SeqName_1", seqNames1[0]);
}
#endif

#if _SequencerNames_2
TEST(SequencerNames_2)
{
    if(!IsEUT())
        return;

    DumpDebug0("SequencerNames_2");

    // Verify that the sequence from the previous test survived.
    StringS1D seqNames0 = SEQ.GetSequenceNames();
    if(seqNames0.GetSize() != 1)
        CHECK(false);
    else
        CHECK_EQUAL("SeqName_1", seqNames0[0]);

    SEQ.SetTimeout(0.5);
    SEQ.BeginRecording("SeqName_2");
    SEQ.Wait(0.001);
    SEQ.EndRecording();

    // Verify that the new sequence was added.
    StringS1D seqNames1 = SEQ.GetSequenceNames();
    if(seqNames1.GetSize() != 2)
        CHECK(false);
    else {
        CHECK_EQUAL("SeqName_1", seqNames1[0]);
        CHECK_EQUAL("SeqName_2", seqNames1[1]);
    }

    SEQ.DeleteAll();

    // Verify that they are all gone.
    StringS1D seqNames2 = SEQ.GetSequenceNames();
    CHECK_EQUAL(0, seqNames2.GetSize());
}
#endif

#if _SequencerNames_3
TEST(SequencerNames_3)
{
    if(!IsEUT())
        return;

    DumpDebug0("SequencerNames_3");

    // Verify that no sequences survived from the previous test.
    StringS1D seqNames0 = SEQ.GetSequenceNames();
    CHECK_EQUAL(0, seqNames0.GetSize());

    SEQ.SetTimeout(0.5);
    SEQ.BeginRecording("SeqName_3.3");
    SEQ.Wait(0.001);
    SEQ.EndRecording();

    // Verify that new sequences are added 
    // and sorted alphabetically as they are added.
    //
    StringS1D seqNames1 = SEQ.GetSequenceNames();
    if(seqNames1.GetSize() != 1)
        CHECK(false);
    else {
        CHECK_EQUAL("SeqName_3.3", seqNames1[0]);
    }

    SEQ.BeginRecording("SeqName_3.1");
    SEQ.Wait(0.001);
    SEQ.EndRecording();

    StringS1D seqNames2 = SEQ.GetSequenceNames();
    if(seqNames2.GetSize() != 2)
        CHECK(false);
    else {
        CHECK_EQUAL("SeqName_3.1", seqNames2[0]);
        CHECK_EQUAL("SeqName_3.3", seqNames2[1]);
    }

    SEQ.BeginRecording("SeqName_3.2");
    SEQ.Wait(0.001);
    SEQ.EndRecording();

    StringS1D seqNames3 = SEQ.GetSequenceNames();
    if(seqNames3.GetSize() != 3)
        CHECK(false);
    else {
        CHECK_EQUAL("SeqName_3.1", seqNames3[0]);
        CHECK_EQUAL("SeqName_3.2", seqNames3[1]);
        CHECK_EQUAL("SeqName_3.3", seqNames3[2]);
    }

    SEQ.DeleteAll();

    StringS1D seqNames4 = SEQ.GetSequenceNames();
    CHECK_EQUAL(0, seqNames4.GetSize());
}
#endif

//-----------------------------------------------------------------------------
// Positive test of routines
//-----------------------------------------------------------------------------

#if _SeqPersistsAcrossTests1
TEST(SeqPersistsAcrossTests1)
{
    // OK in sim and tester
    DumpDebug0("SeqPersistsAcrossTests1");

    PinML vis16PinML = "vis16Pin"; // simply used to identify an instrument sequencer.
    CHECK(vis16PinML.Valid());

    SEQ.SetTimeout(0.5);
    SEQ.BeginRecording("SeqPersistsAcrossTests");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.Wait(0.001);
    SEQ.EndRecording();
}
#endif

#if _SeqPersistsAcrossTests2
TEST(SeqPersistsAcrossTests2)
{
    // OK in sim and tester
    DumpDebug0("SeqPersistsAcrossTests2");

    SEQ.SetTimeout(5.0);
    SEQ.Start("SeqPersistsAcrossTests");
    BoolS timedOut = SEQ.Wait();
    CHECK(timedOut == false);
    SEQ.Stop();

    SEQ.DeleteAll();
}
#endif

#if _SeqDelete
TEST(SeqDelete)
{
    // OK in sim and tester
    DumpDebug0("SeqDelete");

    PinML vis16PinML = "vis16Pin"; // simply used to identify an instrument sequencer.
    CHECK(vis16PinML.Valid());
    
    SEQ.SetTimeout(0.5); // Must over-ride default timeout of 120 sec to 0.5 sec or less
    //---------------------------------
    // Does not use hw sequencer
    SEQ.BeginRecording("SeqDelete1");
    SEQ.Wait(0.001);
    SEQ.EndRecording();

    SEQ.BeginRecording("SeqDelete2");
    SEQ.Wait(0.002);
    SEQ.EndRecording();

    //---------------------------------
    // Does use hw sequencer
    SEQ.BeginRecording("SeqDelete3");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.Wait(0.003);
    SEQ.EndRecording();

    SEQ.BeginRecording("SeqDelete4");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.Wait(0.004);
    SEQ.EndRecording();

    //---------------------------------
    // delete them
    SEQ.DeleteAll();
    SEQ.DeleteAll(); // should be Ok to delete again
}
#endif

#if _SeqTimeWithoutHW
TEST(SeqTimeWithoutHW)
{
    // OK in sim and tester
    DumpDebug0("SeqTimeWithoutHW");

    SEQ.SetTimeout(0.5);
    CHECK_EQUAL(0.5, SEQ.GetTimeout());

    SEQ.BeginRecording("SeqTime1");
    SEQ.QueueDelay("SeqTime1Delay1", 0.0011);
    SEQ.Wait("SeqTime1Delay1");
    SEQ.Wait(0.001);
    SEQ.EndRecording();
    SEQ.Start("SeqTime1");
    BoolS timedOut1 = SEQ.Wait();
    if(timedOut1 == true)
        SEQ.Stop();
    CHECK(timedOut1 == false);
    SEQ.Stop(); // should be OK to stop again
    SEQ.Stop();

    // QueueDelay, QueueDelay, Wait, Wait
    SEQ.BeginRecording("SeqTime2");
    SEQ.QueueDelay("SeqTime2Delay1", 0.0021);
    SEQ.QueueDelay("SeqTime2Delay2", 0.0022);
    SEQ.Wait("SeqTime2Delay1");
    SEQ.Wait("SeqTime2Delay2");
    SEQ.EndRecording();
    SEQ.Start("SeqTime2");
    BoolS timedOut2 = SEQ.Wait();
    if(timedOut2 == true)
        SEQ.Stop();
    CHECK(timedOut2 == false);

    // any number of QueueDelay/Wait(name) pairs are allowed
    SEQ.BeginRecording("SeqTime3");
    SEQ.QueueDelay("SeqTime3Delay1", 0.0031); 
    SEQ.Wait("SeqTime3Delay1");
    SEQ.QueueDelay("SeqTime3Delay2", 0.0032);
    SEQ.Wait("SeqTime3Delay2");
    SEQ.QueueDelay("SeqTime3Delay3", 0.0033);
    SEQ.Wait("SeqTime3Delay3");
    SEQ.EndRecording();
    SEQ.Start("SeqTime3");
    BoolS timedOut3 = SEQ.Wait();
    if(timedOut3 == true)
        SEQ.Stop();
    CHECK(timedOut3 == false);

    // any number of Wait(time) calls are allowed
    SEQ.BeginRecording("SeqTime4");
    SEQ.Wait(0.0041);
    SEQ.Wait(0.0042);
    SEQ.Wait(0.0043);
    SEQ.Wait(0.0044);
    SEQ.EndRecording();
    SEQ.Start("SeqTime4");
    BoolS timedOut4 = SEQ.Wait();
    if(timedOut4 == true)
        SEQ.Stop();
    CHECK(timedOut4 == false);

    // Wait for them out of order
    SEQ.BeginRecording("SeqTime5");
    SEQ.QueueDelay("SeqTime5Delay1", 0.0051);
    SEQ.QueueDelay("SeqTime5Delay2", 0.0052);
    SEQ.Wait("SeqTime5Delay2");
    SEQ.Wait("SeqTime5Delay1");
    SEQ.EndRecording();
    SEQ.Start("SeqTime5");
    BoolS timedOut5 = SEQ.Wait();
    if(timedOut5 == true)
        SEQ.Stop();
    CHECK(timedOut5 == false);

    // Should be able to Wait() multiple times with different timeout values
    SEQ.BeginRecording("SeqTime6");
    SEQ.Wait(0.006);
    SEQ.EndRecording();
    SEQ.Start("SeqTime6");
    SEQ.SetTimeout(0.1);
    BoolS timedOut6_0_1 = SEQ.Wait();
    CHECK(timedOut6_0_1 == false);
    SEQ.SetTimeout(0.2);
    BoolS timedOut6_0_2 = SEQ.Wait();
    CHECK(timedOut6_0_2 == false);
    SEQ.Stop();

    SEQ.DeleteAll();
}
#endif

#if _SeqTimeWithHW
TEST(SeqTimeWithHW)
{
    // OK in sim and tester
    DumpDebug0("SeqTimeWithHW");

    PinML vis16PinML = "vis16Pin"; // simply used to identify an instrument sequencer.
    CHECK(vis16PinML.Valid());

    SEQ.SetTimeout(0.5);
    CHECK_EQUAL(0.5, SEQ.GetTimeout());

    SEQ.BeginRecording("SeqTime1");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.QueueDelay("SeqTime1Delay1", 0.0011);
    SEQ.Wait("SeqTime1Delay1");
    SEQ.Wait(0.001);
    SEQ.EndRecording();
    SEQ.Start("SeqTime1");
    BoolS timedOut1 = SEQ.Wait();
    CHECK(timedOut1 == false);
    SEQ.Stop();
    SEQ.Stop(); // should be OK to stop multiple times

    // QueueDelay, QueueDelay, Wait, Wait
    SEQ.BeginRecording("SeqTime2");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.QueueDelay("SeqTime2Delay1", 0.0021);
    SEQ.QueueDelay("SeqTime2Delay2", 0.0022);
    SEQ.Wait("SeqTime2Delay1");
    SEQ.Wait("SeqTime2Delay2");
    SEQ.EndRecording();
    SEQ.Start("SeqTime2");
    BoolS timedOut2 = SEQ.Wait();
    CHECK(timedOut2 == false);
    SEQ.Stop();

    // any number of QueueDelay/Wait(name) pairs are allowed
    SEQ.BeginRecording("SeqTime3");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.QueueDelay("SeqTime3Delay1", 0.0031);
    SEQ.Wait("SeqTime3Delay1");
    SEQ.QueueDelay("SeqTime3Delay2", 0.0032);
    SEQ.Wait("SeqTime3Delay2");
    SEQ.QueueDelay("SeqTime3Delay3", 0.0033);
    SEQ.Wait("SeqTime3Delay3");
    SEQ.EndRecording();
    SEQ.Start("SeqTime3");
    BoolS timedOut3 = SEQ.Wait();
    CHECK(timedOut3 == false);
    SEQ.Stop();

    // any number of Wait(time) calls are allowed
    SEQ.BeginRecording("SeqTime4");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.Wait(0.0041); 
    SEQ.Wait(0.0042);
    SEQ.Wait(0.0043);
    SEQ.Wait(0.0044);
    SEQ.EndRecording();
    SEQ.Start("SeqTime4");
    BoolS timedOut4 = SEQ.Wait();
    CHECK(timedOut4 == false);
    SEQ.Stop();

    // Wait for them out of order
    SEQ.BeginRecording("SeqTime5");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.QueueDelay("SeqTime5Delay1", 0.0051);
    SEQ.QueueDelay("SeqTime5Delay2", 0.0052);
    SEQ.Wait("SeqTime5Delay2");
    SEQ.Wait("SeqTime5Delay1");
    SEQ.EndRecording();
    SEQ.Start("SeqTime5");
    BoolS timedOut5 = SEQ.Wait();
    CHECK(timedOut5 == false);
    SEQ.Stop();

    // Should be able to Wait() multiple times with different timeout values
    SEQ.BeginRecording("SeqTime6");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.Wait(0.006);
    SEQ.EndRecording();
    SEQ.Start("SeqTime6");
    SEQ.SetTimeout(0.1);
    BoolS timedOut6_0_1 = SEQ.Wait();
    CHECK(timedOut6_0_1 == false);
    SEQ.SetTimeout(0.2);
    BoolS timedOut6_0_2 = SEQ.Wait();
    CHECK(timedOut6_0_2 == false);
    SEQ.Stop();

    SEQ.DeleteAll();
}
#endif

#if _SeqQueueWaitWithoutHW
TEST(SeqQueueWaitWithoutHW)
{
    // OK in sim and tester
    DumpDebug0("SeqQueueWaitWithoutHW");

    // Exercise a problem with SEQ.QueueDelay 
    // seen in /vobs/idrivers/tmu/qtmp/unit_test/tmuQtmpLIB.cpp
    //
    const double delay1 = 0.01;
    const double delay2 = 0.02;

    SEQ.SetTimeout(0.5);
    SEQ.BeginRecording ("SeqQueueWaitWithoutHW1");
    SEQ.QueueDelay("MyDelay", delay1);
    for (int k=0; k<2; k++) {
        for(int j=0; j<2; ++j) {
            SEQ.Wait("MyDelay");
            SEQ.QueueDelay("MyDelay", delay1);
        }
        SEQ.QueueDelay("MyDelay", delay2); // Before SPR149484: "Attempt to use more than 2 timers: MyDelay"
    }
    SEQ.EndRecording();

    SEQ.SetTimeout(5.0);
    SEQ.Start("SeqQueueWaitWithoutHW1");
    SEQ.Wait();
    SEQ.Stop();

    SEQ.DeleteAll();

    SEQ.SetTimeout(0.5);
    SEQ.BeginRecording ("SeqQueueWaitWithoutHW2");
    SEQ.QueueDelay("MyDelay", 0.1);
    SEQ.QueueDelay("MyDelay", 0.2);
    SEQ.QueueDelay("MyDelay", 0.3); // Before SPR149484: "Attempt to use more than 2 timers: MyDelay"
    SEQ.QueueDelay("MyDelay", 0.1);
    SEQ.QueueDelay("MyDelay", 0.1);
    SEQ.QueueDelay("MyDelay", 0.1);
    SEQ.QueueDelay("MyDelay", 0.1);
    SEQ.Wait("MyDelay");
    SEQ.EndRecording();

    SEQ.SetTimeout(5.0);
    SEQ.Start("SeqQueueWaitWithoutHW2");
    SEQ.Wait();
    SEQ.Stop();

    SEQ.DeleteAll();
}
#endif

#if _SeqQueueWaitWithHW
TEST(SeqQueueWaitWithHW)
{
    // OK in sim and tester
    DumpDebug0("SeqQueueWaitWithHW");

    // Exercise a problem with SEQ.QueueDelay 
    // seen in /vobs/idrivers/tmu/qtmp/unit_test/tmuQtmpLIB.cpp
    //
    PinML vis16PinML = "vis16Pin"; // simply used to identify an instrument sequencer.
    CHECK(vis16PinML.Valid());

    const double delay1 = 0.01;
    const double delay2 = 0.02;

    SEQ.SetTimeout(0.5);
    SEQ.BeginRecording ("SeqQueueWaitWithHW1");
    SEQ.QueueDelay("MyDelay", delay1);
    for (int k=0; k<2; k++) {
        for(int j=0; j<2; ++j) {
            VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
            SEQ.Wait("MyDelay");
            SEQ.QueueDelay("MyDelay", delay1);
        }
        SEQ.QueueDelay("MyDelay", delay2);
    }
    SEQ.EndRecording();

    SEQ.SetTimeout(5.0);
    SEQ.Start("SeqQueueWaitWithHW1");
    SEQ.Wait();
    SEQ.Stop();

    SEQ.DeleteAll();

    SEQ.SetTimeout(0.5);
    SEQ.BeginRecording ("SeqQueueWaitWithHW2");
    VI.SetClampsI (vis16PinML, 10 mA, -20 mA);
    SEQ.QueueDelay("MyDelay", 0.1);
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.QueueDelay("MyDelay", 0.2);
    VI.SetClampsI (vis16PinML, 10 mA, -20 mA);
    SEQ.QueueDelay("MyDelay", 0.3);
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.QueueDelay("MyDelay", 0.1);
    VI.SetClampsI (vis16PinML, 10 mA, -20 mA);
    SEQ.QueueDelay("MyDelay", 0.1);
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.QueueDelay("MyDelay", 0.1);
    VI.SetClampsI (vis16PinML, 10 mA, -20 mA);
    SEQ.QueueDelay("MyDelay", 0.1);
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.Wait("MyDelay");
    VI.SetClampsI (vis16PinML, 10 mA, -20 mA);
    SEQ.EndRecording();

    SEQ.SetTimeout(5.0);
    SEQ.Start("SeqQueueWaitWithHW2");
    SEQ.Wait();
    SEQ.Stop();

    SEQ.DeleteAll();
}
#endif

#if _SeqFlowWithoutHW
TEST(SeqFlowWithoutHW)
{
    // OK in sim and tester
    DumpDebug0("SeqFlowWithoutHW");

    SEQ.SetTimeout(0.5);

    SEQ.BeginRecording("SeqFlow1");
    SEQ.QueueDelay("SeqFlow1Delay1", 0.0011);
    SEQ.EndRecording();

    SEQ.SetTimeout(5.0);
    SEQ.Start("SeqFlow1");
    BoolS timedOut1 = SEQ.Wait();
    CHECK (timedOut1 == false);
    SEQ.Stop();

    SEQ.SetTimeout(0.5);
    SEQ.BeginRecording("SeqFlow1");            // Verify OK to re-use SEQ name
    SEQ.QueueDelay("SeqFlow1Delay1", 0.0099);  // Verify OK to reuse delay name with new value
    SEQ.EndRecording();

    SEQ.SetTimeout(5.0);
    SEQ.Start("SeqFlow1");
    BoolS timedOut2 = SEQ.Wait();
    CHECK (timedOut2 == false);
    SEQ.Stop();

    SEQ.DeleteAll();
}
#endif

#if _SeqFlowWithHW
TEST(SeqFlowWithHW)
{
    // OK in sim and tester
    DumpDebug0("SeqFlowWithHW");

    PinML vis16PinML = "vis16Pin"; // simply used to identify an instrument sequencer.
    CHECK(vis16PinML.Valid());

    SEQ.SetTimeout(0.5);

    SEQ.BeginRecording("SeqFlow1");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.QueueDelay("SeqFlow1Delay1", 0.0011);
    SEQ.EndRecording();

    SEQ.SetTimeout(5.0);
    SEQ.Start("SeqFlow1");
    BoolS timedOut1 = SEQ.Wait();
    CHECK (timedOut1 == false);
    SEQ.Stop();

    SEQ.SetTimeout(0.5);
    SEQ.BeginRecording("SeqFlow1");            // Verify OK to re-use SEQ name
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.QueueDelay("SeqFlow1Delay1", 0.0099);  // Verify OK to reuse delay name with new value
    SEQ.EndRecording();

    SEQ.SetTimeout(5.0);
    SEQ.Start("SeqFlow1");
    BoolS timedOut2 = SEQ.Wait();
    CHECK (timedOut2 == false);
    SEQ.Stop();

    SEQ.DeleteAll();
}
#endif

#if _SeqCachedTime
TEST(SeqCachedTime)
{
    // OK in sim and tester
    DumpDebug0("SeqCachedTime");

    // The single X sequencer is present on every X tester but the
    // Phoenix data sequencers are located in the individual instruments.
    // For this reason they must handle recorded QueueDelay and Wait statements differently: 
    // - The instrument must be identified before the statements can be recorded.
    // If the statement is given before the instrument is identified then it is cached
    // and recorded once the instrument is identified.
    // If the instrument is never identified then the CPU will generate a 
    // Cosmos::MicroSecDelay::wait for the delay amount(s) during SEQ.Start().
    // For these tests the VI.SetClampsI command is used to "identify the instrument"
    // but any statement that ultimately calls setRegisterBus can be used.

    PinML vis16PinML = "vis16Pin"; // simply used to identify an instrument sequencer.
    CHECK(vis16PinML.Valid());

    SEQ.SetTimeout(0.5);

    // QueueDelay/Wait(string) without hardware sequencer
    SEQ.BeginRecording("SeqCachedTime01");
    SEQ.QueueDelay("SeqCachedTime01Delay1", 0.0011);
    SEQ.Wait("SeqCachedTime01Delay1");
    SEQ.EndRecording();
    SEQ.Start("SeqCachedTime01");
    BoolS timedOut1 = SEQ.Wait();
    CHECK (timedOut1 == false);
    SEQ.Stop();

    // QueueDelay/Wait(string) called before hardware sequencer
    SEQ.BeginRecording("SeqCachedTime02");
    SEQ.QueueDelay("SeqCachedTime02Delay1", 0.0021);
    SEQ.Wait("SeqCachedTime02Delay1");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.EndRecording();
    SEQ.Start("SeqCachedTime02");
    BoolS timedOut2 = SEQ.Wait();
    CHECK (timedOut2 == false);
    SEQ.Stop();

    // QueueDelay/Wait(string) called after hardware sequencer
    SEQ.BeginRecording("SeqCachedTime03");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.QueueDelay("SeqCachedTime03Delay1", 0.0031);
    SEQ.Wait("SeqCachedTime03Delay1");
    SEQ.EndRecording();
    SEQ.Start("SeqCachedTime03");
    BoolS timedOut3 = SEQ.Wait();
    CHECK (timedOut3 == false);
    SEQ.Stop();

    // QueueDelay/Wait(string) called before and after hardware sequencer
    SEQ.BeginRecording("SeqCachedTime04");
    SEQ.QueueDelay("SeqCachedTime04Delay1", 0.0041);
    SEQ.Wait("SeqCachedTime04Delay1");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.QueueDelay("SeqCachedTime04Delay2", 0.0042);
    SEQ.Wait("SeqCachedTime04Delay2");
    SEQ.EndRecording();
    SEQ.Start("SeqCachedTime04");
    BoolS timedOut4 = SEQ.Wait();
    CHECK (timedOut4 == false);
    SEQ.Stop();

    // QueueDelay   called before hardware sequencer
    // Wait(string) called after  hardware sequencer
    SEQ.BeginRecording("SeqCachedTime05");
    SEQ.QueueDelay("SeqCachedTime05Delay1", 0.0051);
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.Wait("SeqCachedTime05Delay1");
    SEQ.EndRecording();
    SEQ.Start("SeqCachedTime05");
    BoolS timedOut5 = SEQ.Wait();
    CHECK (timedOut5 == false);
    SEQ.Stop();

    // QueueDelay   called before and after hardware sequencer
    // Wait(string) called before and after hardware sequencer
    SEQ.BeginRecording("SeqCachedTime06");
    SEQ.QueueDelay("SeqCachedTime06Delay1", 0.0061);
    SEQ.Wait("SeqCachedTime06Delay1");
    SEQ.QueueDelay("SeqCachedTime06Delay2", 0.0062);
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.QueueDelay("SeqCachedTime06Delay3", 0.0063);
    SEQ.Wait("SeqCachedTime06Delay2");
    SEQ.Wait("SeqCachedTime06Delay3");
    SEQ.EndRecording();
    SEQ.Start("SeqCachedTime06");
    BoolS timedOut6 = SEQ.Wait();
    CHECK (timedOut6 == false);
    SEQ.Stop();

    // Wait(float) without hardware sequencer
    SEQ.BeginRecording("SeqCachedTime07");
    SEQ.Wait(0.007);
    SEQ.EndRecording();
    SEQ.Start("SeqCachedTime07");
    BoolS timedOut7 = SEQ.Wait();
    CHECK (timedOut7 == false);
    SEQ.Stop();

    // Wait(float) called before hardware sequencer
    SEQ.BeginRecording("SeqCachedTime08");
    SEQ.Wait(0.008);
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.EndRecording();
    SEQ.Start("SeqCachedTime08");
    BoolS timedOut8 = SEQ.Wait();
    CHECK (timedOut8 == false);
    SEQ.Stop();

    // Wait(float) called after hardware sequencer
    SEQ.BeginRecording("SeqCachedTime09");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.Wait(0.009);
    SEQ.EndRecording();
    SEQ.Start("SeqCachedTime09");
    BoolS timedOut9 = SEQ.Wait();
    CHECK (timedOut9 == false);
    SEQ.Stop();

    // Wait(float) called before and after hardware sequencer
    SEQ.BeginRecording("SeqCachedTime10");
    SEQ.Wait(0.0101);
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.Wait(0.0102);
    SEQ.EndRecording();
    SEQ.Start("SeqCachedTime10");
    BoolS timedOut10 = SEQ.Wait();
    CHECK (timedOut10 == false);
    SEQ.Stop();

    SEQ.DeleteAll();
}
#endif

#if _SequenceWait
TEST(SequenceWait)
{
    if(isSim())
        return;

    DumpDebug0("SequenceWait");

    // Verify timeout works correctly
    BoolS timedOut = false;
    PinML  vis16PinML = "vis16Pin"; // simply used to identify an instrument sequencer.

    Sites savedSites = ActiveSites;

    for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter)
    {
        RunTime.SetActiveSites(*siter);

        SEQ.SetTimeout(recordTimeout);
        CHECK(SEQ.GetTimeout() == recordTimeout);

        SEQ.BeginRecording("Seq1");
        VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
        SEQ.Wait(0.4);
        SEQ.EndRecording();

        SEQ.BeginRecording("Seq2");
        VI.SetClampsI (vis16PinML, 15 mA, -15 mA);
        SEQ.QueueDelay("Wait0_4", 0.4);
        SEQ.Wait      ("Wait0_4");
        SEQ.EndRecording();

        SEQ.SetTimeout(0.399);
        CHECK(SEQ.GetTimeout() == 0.399);
    
        SEQ.Start("Seq1");
        timedOut = SEQ.Wait();
        // CHECK(timedOut == true);  // FIXME does not time out as expected
        SEQ.Stop();
        
        SEQ.SetTimeout(0.401);
        CHECK(SEQ.GetTimeout() == 0.401);
        
        SEQ.Start("Seq1");
        timedOut = SEQ.Wait();
        CHECK(timedOut == false);  
        SEQ.Stop();
        
        SEQ.SetTimeout(0.399);
        CHECK(SEQ.GetTimeout() == 0.399);
        
        SEQ.Start("Seq2");
        timedOut = SEQ.Wait();
        // CHECK(timedOut == true); // FIXME does not time out as expected 
        SEQ.Stop();
        
        SEQ.SetTimeout(0.401);
        CHECK(SEQ.GetTimeout() == 0.401);
        
        SEQ.Start("Seq2");
        timedOut = SEQ.Wait();
        CHECK(timedOut == false);  
        SEQ.Stop();

        SEQ.DeleteAll();
    }

    RunTime.SetActiveSites(savedSites);
}
#endif

#if _SeqFVMV
TEST(SeqFVMV)
{
    // run on tester
    if (isSim())
        return;

    DumpDebug0("SeqFVMV");

#define USE_SEQ 1

#if USE_SEQ
    int numSamples = 101;
#else
    int numSamples = 100;
#endif

    // This test runs DISCONNECTED.
    // This test should have no settling delays, i.e should rely on the built-in
    // delay. It varies the current ranges because the posted delays depend on that.  
    PinML  vis16PinML = "vis16Pin";
    FloatM1D measres(vis16PinML.GetNumPins());

    double fv;
    for (fv = 2 V; fv < 6 V; fv += 1.0 V) {

        VI.SetBandwidthV(vis16PinML, VI_COMP_MIN_OVERSHOOT, 0);
        VI.SetMeasureDelay(vis16PinML, MEASURE_DELAY);
        VI.SetMeasureSamples(vis16PinML, numSamples);
        VI.SetClampsI(vis16PinML, 5 mA);
        VI.ForceV (vis16PinML, 0 V);
        VI.SetMeasureIRange(vis16PinML, 5 mA);
        VI.Connect(vis16PinML, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Disconnect (vis16PinML);
        VI.Gate(vis16PinML, VI_GATE_ON);

        VI.ClearMeasurements(vis16PinML);
        Sites saved_sites = ActiveSites;
#if USE_SEQ
        SEQ.SetTimeout(0.5);
        SEQ.BeginRecording ("SeqFVMV");
#endif

        // At command line before running launcher:
        // setenv SIM_TRACE_FILE "mySimTraceFile.txt"
        // setenv SIM_TRACE_ENABLE 0
        //
        // in this file:
        // LTXC::Core::TesterBusIf().enableLog();

        for (int piter = 0; piter < vis16PinML.GetNumPins(); ++piter) {
            for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) {
                RunTime.SetActiveSites (*siter);
                VI.ForceV(vis16PinML[piter], fv);
                VI.SetMeasureVRange(vis16PinML[piter], fv);
#if USE_SEQ
                SEQ.Wait(RANGE_DELAY);
#else
                TIME.Wait(RANGE_DELAY);
#endif
                VI.StartMeasure (vis16PinML[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);
                // Wait for the ADC:
#if USE_SEQ
                SEQ.Wait(MEASURE_DELAY);
#else
                TIME.Wait(MEASURE_DELAY);
#endif
            }
        }
        RunTime.SetActiveSites (saved_sites);  
        // LTXC::Core::TesterBusIf().disableLog();

#if USE_SEQ
        SEQ.EndRecording();

        // Check the force before the execution:
        FloatM1D force = VI.GetForceV (vis16PinML);
        CHECK_EQUAL(0 V, force);

        // Execute the sequence:
        SEQ.SetTimeout(5.0);
        SEQ.Start("SeqFVMV");
        BoolS timedOut = SEQ.Wait();
        CHECK(timedOut == false);
        SEQ.Stop();
        // UTL_DataSeqManager::getInstance().display();
#endif

        VI.ReadMeasureAverage (vis16PinML, measres, fv);
        CHECK_CLOSE (fv, measres, fv * 0.05);
        IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(fv), measres);
    }

    // Clean up:
    SEQ.DeleteAll();
    VI.Gate (vis16PinML, VI_GATE_OFF_LOZ);
    VI.ForceV (vis16PinML, 0 V);

#undef USE_SEQ
}
#endif

#if _SeqDMM
TEST(SeqDMM)
{
    DumpDebug0("SeqDMM");

    PinM pinDmm("pinDmm");
    CHECK(pinDmm.Valid());

    DMMMeasureModeS mode1(DMM_MODE_MEASURE_R2W);
    DMMMeasureModeS mode2(DMM_MODE_MEASURE_V);

    DMM.SetMeasureMode(pinDmm, mode1);
    CHECK_EQUAL(mode1, DMM.GetMeasureMode(pinDmm));

    SEQ.SetTimeout(0.5);
    CHECK_EQUAL(0.5, SEQ.GetTimeout());

    SEQ.BeginRecording("SeqDMM1");
    DMM.SetMeasureMode(pinDmm, mode2);
    SEQ.EndRecording();

    CHECK_EQUAL(mode1, DMM.GetMeasureMode(pinDmm)); // It shouldn't change until we run SEQ.Start

    SEQ.SetTimeout(5.0);
    CHECK_EQUAL(5.0, SEQ.GetTimeout());

    SEQ.Start("SeqDMM1");

    BoolS timedOut = SEQ.Wait();
    CHECK (timedOut == false);
    SEQ.Stop();

    CHECK_EQUAL(mode2, DMM.GetMeasureMode(pinDmm)); // It should change after we run SEQ.Start

    SEQ.DeleteAll();
}
#endif

// All SequenceSync tests have 2 Sequences: 
// - Seq1_0 uses VI.ForceV (vis16PinML, 1.0)
// - Seq0_5 uses VI.ForceV (vis16PinML, 0.5)
    
// Test Matrix
// Test Chns Wait Meas
// ---- ---- ---- ----
//    0    1    F    F
//    1    1    T    F
//    2    1    T    T *
//    3    1    T    T
//    4    2    F    F
//    5    2    T    T *
//    6    2    T    F
//    7    2    T    T
//
// * Original intent was to test measure without wait 
// but measure simply fails without a wait.

#if _SequenceSyncTest0
TEST(SequenceSyncTest0)
{
    if(isSim())
        return;

    DumpDebug0("Sequence Sync Test 0 --- 1 channel no  Wait no  Measure");

    BoolS  timedOut = false;
    PinML  vis16PinML = "vis16Pin";

    double forceV_1_0 = 1.0;
    double forceV_0_5 = 0.5;
    
    VI.Initialize(vis16PinML);
    
    Sites savedSites = ActiveSites;

    for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter)
    {
        RunTime.SetActiveSites(*siter);

        SEQ.SetTimeout(recordTimeout);
        CHECK(SEQ.GetTimeout() == recordTimeout);

        SEQ.BeginRecording("Seq1_0");
        {
            VI.SetClampsI(vis16PinML, 10 mA, -10 mA);
            VI.ForceV    (vis16PinML, forceV_1_0);
        }
        SEQ.EndRecording();
    
        SEQ.BeginRecording("Seq0_5");
        {
            VI.SetClampsI(vis16PinML, 10 mA, -10 mA);
            VI.ForceV    (vis16PinML, forceV_0_5);
        }
        SEQ.EndRecording();
    
        VI.Connect(vis16PinML, VI_TO_DUT, VI_MODE_REMOTE);

        SEQ.SetTimeout(startTimeout);
        CHECK(SEQ.GetTimeout() == startTimeout);
        
        SEQ.Start("Seq1_0");
        timedOut = SEQ.Wait();
        CHECK(timedOut == false);
        SEQ.Stop();
    
        SEQ.Start("Seq0_5");
        timedOut = SEQ.Wait();
        CHECK(timedOut == false);
        SEQ.Stop();
    
        VI.Disconnect(vis16PinML);
    
        SEQ.DeleteAll();
    }
    VI.Gate (vis16PinML, VI_GATE_OFF_LOZ);
    VI.ForceV (vis16PinML, 0 V);

    RunTime.SetActiveSites(savedSites);
}
#endif

#if _SequenceSyncTest1
TEST(SequenceSyncTest1)
{
    if(isSim())
        return;

    DumpDebug0("Sequence Sync Test 1 --- 1 channel has Wait no  Measure");

    BoolS  timedOut = false;
    PinML  vis16PinML = "vis16Pin";

    double forceV_1_0 = 1.0;
    double forceV_0_5 = 0.5;
    
    VI.Initialize(vis16PinML);
    
    Sites savedSites = ActiveSites;

    for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter)
    {
        RunTime.SetActiveSites(*siter);

        SEQ.SetTimeout(recordTimeout);
        CHECK(SEQ.GetTimeout() == recordTimeout);

        SEQ.BeginRecording("Seq1_0");
        {
            SEQ.QueueDelay("Wait0_1", 0.1);
            VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
            VI.ForceV     (vis16PinML, forceV_1_0);
            SEQ.Wait      ("Wait0_1");
        }
        SEQ.EndRecording();
    
        SEQ.BeginRecording("Seq0_5");
        {
            VI.SetClampsI(vis16PinML, 10 mA, -10 mA);
            VI.ForceV    (vis16PinML, forceV_0_5);
            SEQ.Wait     (0.1);
        }
        SEQ.EndRecording();
    
        VI.Connect(vis16PinML, VI_TO_DUT, VI_MODE_REMOTE);
        
        SEQ.SetTimeout(startTimeout);
        CHECK(SEQ.GetTimeout() == startTimeout);
    
        SEQ.Start("Seq1_0");
        timedOut = SEQ.Wait();
        CHECK(timedOut == false);
        SEQ.Stop();
    
        SEQ.Start("Seq0_5");
        timedOut = SEQ.Wait();
        CHECK(timedOut == false);
        SEQ.Stop();
    
        VI.Disconnect(vis16PinML);
    
        SEQ.DeleteAll();
    }
    VI.Gate (vis16PinML, VI_GATE_OFF_LOZ);
    VI.ForceV (vis16PinML, 0 V);

    RunTime.SetActiveSites(savedSites);
}
#endif

#if _SequenceSyncTest2
TEST(SequenceSyncTest2)
{
    if(isSim())
        return;

    DumpDebug0("Sequence Sync Test 2 --- 1 channel has Wait has Measure");

    BoolS  timedOut = false;
    PinML  vis16PinML = "vis16Pin";

    double forceV_1_0 = 1.0;
    double forceV_0_5 = 0.5;
    
    VI.Initialize(vis16PinML);
    
    Sites savedSites = ActiveSites;

    for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter)
    {
        VI.SetBandwidthV(vis16PinML, VI_COMP_MIN_OVERSHOOT, 0);
        VI.SetMeasureDelay(vis16PinML, MEASURE_DELAY);
        VI.SetMeasureSamples(vis16PinML, NUM_SAMPLES);
        VI.SetClampsI(vis16PinML, 5 mA);
        VI.ForceV (vis16PinML, 0 V);
        VI.SetMeasureIRange(vis16PinML, 5 mA);
        VI.Connect(vis16PinML, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Disconnect (vis16PinML);
        VI.Gate(vis16PinML, VI_GATE_ON);
        VI.ClearMeasurements(vis16PinML);

        RunTime.SetActiveSites(*siter);

        SEQ.SetTimeout(recordTimeout);
        CHECK(SEQ.GetTimeout() == recordTimeout);

        SEQ.BeginRecording("Seq1_0");
        {
            VI.ForceV(vis16PinML, forceV_1_0);
            VI.SetMeasureVRange(vis16PinML, forceV_1_0);
            SEQ.Wait(RANGE_DELAY);
            VI.StartMeasure (vis16PinML, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            SEQ.Wait(MEASURE_DELAY);
        }
        SEQ.EndRecording();
    
        SEQ.BeginRecording("Seq0_5");
        {
            VI.ForceV(vis16PinML, forceV_0_5);
            VI.SetMeasureVRange(vis16PinML, forceV_0_5);
            SEQ.Wait(RANGE_DELAY);
            VI.StartMeasure (vis16PinML, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            SEQ.Wait(MEASURE_DELAY);
        }
        SEQ.EndRecording();
    
        FloatM1D SamplesAvg(vis16PinML.GetNumPins(), 0.0 V);
        
        VI.Connect(vis16PinML, VI_TO_DUT, VI_MODE_REMOTE);
        
        SEQ.SetTimeout(startTimeout);
        CHECK(SEQ.GetTimeout() == startTimeout);
    
        SEQ.Start("Seq1_0");
        timedOut = SEQ.Wait();
        CHECK(timedOut == false);
        SEQ.Stop();
    
        VI.ReadMeasureAverage(vis16PinML, SamplesAvg, forceV_1_0);
        CHECK_CLOSE(forceV_1_0, SamplesAvg, 0.1);

        VI.ClearMeasurements(vis16PinML);
        
        SEQ.Start("Seq0_5");
        timedOut = SEQ.Wait();
        CHECK(timedOut == false);
        SEQ.Stop();
    
        VI.ReadMeasureAverage(vis16PinML, SamplesAvg, forceV_0_5);
        CHECK_CLOSE(forceV_0_5, SamplesAvg, 0.1);
    
        VI.Disconnect(vis16PinML);
    
        SEQ.DeleteAll();
    }

    VI.Gate (vis16PinML, VI_GATE_OFF_LOZ);
    VI.ForceV (vis16PinML, 0 V);

    RunTime.SetActiveSites(savedSites);
}
#endif

#if _SequenceSyncTest3
TEST(SequenceSyncTest3)
{
    if(isSim())
        return;

    DumpDebug0("Sequence Sync Test 3 --- 1 channel has Wait has Measure");

    BoolS  timedOut = false;
    PinML  vis16PinML = "vis16Pin";

    double forceV_1_0 = 1.0;
    double forceV_0_5 = 0.5;
    
    VI.Initialize(vis16PinML);
    
    Sites savedSites = ActiveSites;

    for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter)
    {
        VI.SetBandwidthV(vis16PinML, VI_COMP_MIN_OVERSHOOT, 0);
        VI.SetMeasureDelay(vis16PinML, MEASURE_DELAY);
        VI.SetMeasureSamples(vis16PinML, NUM_SAMPLES);
        VI.SetClampsI(vis16PinML, 5 mA);
        VI.ForceV (vis16PinML, 0 V);
        VI.SetMeasureIRange(vis16PinML, 5 mA);
        VI.Connect(vis16PinML, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Disconnect (vis16PinML);
        VI.Gate(vis16PinML, VI_GATE_ON);
        VI.ClearMeasurements(vis16PinML);

        RunTime.SetActiveSites(*siter);

        SEQ.SetTimeout(recordTimeout);
        CHECK(SEQ.GetTimeout() == recordTimeout);

        SEQ.BeginRecording("Seq1_0");
        {
            VI.ForceV(vis16PinML, forceV_1_0);
            VI.SetMeasureVRange(vis16PinML, forceV_1_0);
            SEQ.Wait(RANGE_DELAY);
            VI.StartMeasure (vis16PinML, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            SEQ.Wait(MEASURE_DELAY);
        }
        SEQ.EndRecording();
    
        SEQ.BeginRecording("Seq0_5");
        {
            VI.ForceV(vis16PinML, forceV_0_5);
            VI.SetMeasureVRange(vis16PinML, forceV_0_5);
            SEQ.Wait(RANGE_DELAY);
            VI.StartMeasure (vis16PinML, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            SEQ.Wait(MEASURE_DELAY);
        }
        SEQ.EndRecording();
    
        FloatM1D SamplesAvg(vis16PinML.GetNumPins(), 0.0 V);
        
        VI.Connect(vis16PinML, VI_TO_DUT, VI_MODE_REMOTE);
        
        SEQ.SetTimeout(startTimeout);
        CHECK(SEQ.GetTimeout() == startTimeout);
    
        SEQ.Start("Seq1_0");
        timedOut = SEQ.Wait();
        CHECK(timedOut == false);
        SEQ.Stop();
    
        VI.ReadMeasureAverage(vis16PinML, SamplesAvg, forceV_1_0);
        CHECK_CLOSE(forceV_1_0, SamplesAvg, 0.1);
        
        VI.ClearMeasurements(vis16PinML);
        
        SEQ.Start("Seq0_5");
        timedOut = SEQ.Wait();
        CHECK(timedOut == false);
        SEQ.Stop();
    
        VI.ReadMeasureAverage(vis16PinML, SamplesAvg, forceV_0_5);
        CHECK_CLOSE(forceV_0_5, SamplesAvg, 0.1);
    
        VI.Disconnect(vis16PinML);
    
        SEQ.DeleteAll();
    }

    VI.Gate (vis16PinML, VI_GATE_OFF_LOZ);
    VI.ForceV (vis16PinML, 0 V);

    RunTime.SetActiveSites(savedSites);
}
#endif

#if _SequenceSyncTest4
TEST(SequenceSyncTest4)
{
    if(isSim())
        return;

    DumpDebug0("Sequence Sync Test 4 --- 2 channels (all sites) no  Wait no  Measure");

    BoolS  timedOut = false;
    PinML  vis16PinML = "vis16Pin";

    double forceV_1_0 = 1.0;
    double forceV_0_5 = 0.5;
    
    VI.Initialize(vis16PinML);
    
    SEQ.SetTimeout(recordTimeout);
    CHECK(SEQ.GetTimeout() == recordTimeout);
    
    SEQ.BeginRecording("Seq1_0");
    {
        VI.SetClampsI(vis16PinML, 10 mA, -10 mA);
        VI.ForceV    (vis16PinML, forceV_1_0);      
    }
    SEQ.EndRecording();
    
    SEQ.BeginRecording("Seq0_5");
    {
        VI.SetClampsI(vis16PinML, 10 mA, -10 mA);
        VI.ForceV    (vis16PinML, forceV_0_5);        
    }
    SEQ.EndRecording();
    
    VI.Connect(vis16PinML, VI_TO_DUT, VI_MODE_REMOTE);
    
    SEQ.SetTimeout(startTimeout);
    CHECK(SEQ.GetTimeout() == startTimeout);
    
    SEQ.Start("Seq1_0");
    timedOut = SEQ.Wait();
    CHECK(timedOut == false);
    SEQ.Stop();
    
    SEQ.Start("Seq0_5");
    timedOut = SEQ.Wait();
    CHECK(timedOut == false);
    SEQ.Stop();
    
    VI.Disconnect(vis16PinML);
    VI.Gate (vis16PinML, VI_GATE_OFF_LOZ);
    VI.ForceV (vis16PinML, 0 V);

    SEQ.DeleteAll();
}
#endif

#if _SequenceSyncTest5
TEST(SequenceSyncTest5)
{
    if(isSim())
        return;

    DumpDebug0("Sequence Sync Test 5 --- 2 channels (all sites) has Wait has Measure");

    BoolS  timedOut = false;
    PinML  vis16PinML = "vis16Pin";

    double forceV_1_0 = 1.0;
    double forceV_0_5 = 0.5;
    
    VI.Initialize(vis16PinML);
    VI.SetBandwidthV(vis16PinML, VI_COMP_MIN_OVERSHOOT, 0);
    VI.SetMeasureDelay(vis16PinML, MEASURE_DELAY);
    VI.SetMeasureSamples(vis16PinML, NUM_SAMPLES);
    VI.SetClampsI(vis16PinML, 5 mA);
    VI.ForceV (vis16PinML, 0 V);
    VI.SetMeasureIRange(vis16PinML, 5 mA);
    VI.Connect(vis16PinML, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Disconnect (vis16PinML);
    VI.Gate(vis16PinML, VI_GATE_ON);
    VI.ClearMeasurements(vis16PinML);
    
    SEQ.SetTimeout(recordTimeout);
    CHECK(SEQ.GetTimeout() == recordTimeout);
    
    SEQ.BeginRecording("Seq1_0");
    {
        VI.ForceV(vis16PinML, forceV_1_0);
        VI.SetMeasureVRange(vis16PinML, forceV_1_0);
        SEQ.Wait(RANGE_DELAY);
        VI.StartMeasure (vis16PinML, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        SEQ.Wait(MEASURE_DELAY);
    }
    SEQ.EndRecording();
    
    SEQ.BeginRecording("Seq0_5");
    {
        VI.ForceV(vis16PinML, forceV_0_5);
        VI.SetMeasureVRange(vis16PinML, forceV_0_5);
        SEQ.Wait(RANGE_DELAY);
        VI.StartMeasure (vis16PinML, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        SEQ.Wait(MEASURE_DELAY);
    }
    SEQ.EndRecording();
    
    FloatM1D SamplesAvg(vis16PinML.GetNumPins(), 0.0 V);
    
    VI.Connect(vis16PinML, VI_TO_DUT, VI_MODE_REMOTE);
    
    SEQ.SetTimeout(startTimeout);
    CHECK(SEQ.GetTimeout() == startTimeout);

    SEQ.Start("Seq1_0");
    timedOut = SEQ.Wait();
    CHECK(timedOut == false);
    SEQ.Stop();
    
    VI.ReadMeasureAverage(vis16PinML, SamplesAvg, forceV_1_0);
    CHECK_CLOSE(forceV_1_0, SamplesAvg, 0.1);
    
    VI.ClearMeasurements(vis16PinML);

    SEQ.Start("Seq0_5");
    timedOut = SEQ.Wait();
    CHECK(timedOut == false);
    SEQ.Stop();
    
    VI.ReadMeasureAverage(vis16PinML, SamplesAvg, forceV_0_5);
    CHECK_CLOSE(forceV_0_5, SamplesAvg, 0.1);
    
    VI.Disconnect(vis16PinML);
    VI.Gate (vis16PinML, VI_GATE_OFF_LOZ);
    VI.ForceV (vis16PinML, 0 V);
    
    SEQ.DeleteAll();
}
#endif

#if _SequenceSyncTest6
TEST(SequenceSyncTest6)
{
    if(isSim())
        return;

    DumpDebug0("Sequence Sync Test 6 --- 2 channels (all sites) has Wait no  Measure");

    BoolS  timedOut = false;
    PinML  vis16PinML = "vis16Pin";
    
    double forceV_1_0 = 1.0;
    double forceV_0_5 = 0.5;

    VI.Initialize(vis16PinML);
    
    SEQ.SetTimeout(recordTimeout);
    CHECK(SEQ.GetTimeout() == recordTimeout);
    
    SEQ.BeginRecording("Seq1_0");
    {
        SEQ.QueueDelay("Wait0_1", 0.1);
        VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
        VI.ForceV     (vis16PinML, forceV_1_0);
        SEQ.Wait      ("Wait0_1");        
    }
    SEQ.EndRecording();
    
    SEQ.BeginRecording("Seq0_5");
    {
        VI.SetClampsI(vis16PinML, 10 mA, -10 mA);
        VI.ForceV    (vis16PinML, forceV_0_5);
        SEQ.Wait     (0.1);         
    }
    SEQ.EndRecording();
    
    VI.Connect(vis16PinML, VI_TO_DUT, VI_MODE_REMOTE);
    
    SEQ.SetTimeout(startTimeout);
    CHECK(SEQ.GetTimeout() == startTimeout);

    SEQ.Start("Seq1_0");
    timedOut = SEQ.Wait();
    CHECK(timedOut == false);
    SEQ.Stop();
    
    SEQ.Start("Seq0_5");
    timedOut = SEQ.Wait();
    CHECK(timedOut == false);
    SEQ.Stop();
    
    VI.Disconnect(vis16PinML);
    VI.Gate (vis16PinML, VI_GATE_OFF_LOZ);
    VI.ForceV (vis16PinML, 0 V);
    
    SEQ.DeleteAll();
}
#endif

#if _SequenceSyncTest7
TEST(SequenceSyncTest7)
{
    if(isSim())
        return;

    DumpDebug0("Sequence Sync Test 7 --- 2 channels (all sites) has Wait has Measure");    

    BoolS  timedOut = false;
    PinML  vis16PinML = "vis16Pin";

    double forceV_1_0 = 1.0;
    double forceV_0_5 = 0.5;

    VI.Initialize(vis16PinML);
    VI.SetBandwidthV(vis16PinML, VI_COMP_MIN_OVERSHOOT, 0);
    VI.SetMeasureDelay(vis16PinML, MEASURE_DELAY);
    VI.SetMeasureSamples(vis16PinML, NUM_SAMPLES);
    VI.SetClampsI(vis16PinML, 5 mA);
    VI.ForceV (vis16PinML, 0 V);
    VI.SetMeasureIRange(vis16PinML, 5 mA);
    VI.Connect(vis16PinML, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Disconnect (vis16PinML);
    VI.Gate(vis16PinML, VI_GATE_ON);
    VI.ClearMeasurements(vis16PinML);
    
    SEQ.SetTimeout(recordTimeout);
    CHECK(SEQ.GetTimeout() == recordTimeout);
    
    SEQ.BeginRecording("Seq1_0");
    {
        VI.ForceV(vis16PinML, forceV_1_0);
        VI.SetMeasureVRange(vis16PinML, forceV_1_0);
        SEQ.Wait(RANGE_DELAY);
        VI.StartMeasure (vis16PinML, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        SEQ.Wait(MEASURE_DELAY);
    }
    SEQ.EndRecording();
    
    SEQ.BeginRecording("Seq0_5");
    {
        VI.ForceV(vis16PinML, forceV_0_5);
        VI.SetMeasureVRange(vis16PinML, forceV_0_5);
        SEQ.Wait(RANGE_DELAY);
        VI.StartMeasure (vis16PinML, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        SEQ.Wait(MEASURE_DELAY);
    }
    SEQ.EndRecording();
    
    FloatM1D SamplesAvg(vis16PinML.GetNumPins(), 0.0 V);
    
    VI.Connect(vis16PinML, VI_TO_DUT, VI_MODE_REMOTE);
    
    SEQ.SetTimeout(startTimeout);
    CHECK(SEQ.GetTimeout() == startTimeout);

    SEQ.Start("Seq1_0");
    timedOut = SEQ.Wait();
    CHECK(timedOut == false);
    SEQ.Stop();
    
    VI.ReadMeasureAverage(vis16PinML, SamplesAvg, forceV_1_0);
    CHECK_CLOSE(forceV_1_0, SamplesAvg, 0.1);
     
    VI.ClearMeasurements(vis16PinML);
        
    SEQ.Start("Seq0_5");
    timedOut = SEQ.Wait();
    CHECK(timedOut == false);
    SEQ.Stop();
    
    VI.ReadMeasureAverage(vis16PinML, SamplesAvg, forceV_0_5);
    CHECK_CLOSE(forceV_0_5, SamplesAvg, 0.1);
    
    VI.Disconnect(vis16PinML);
    VI.Gate (vis16PinML, VI_GATE_OFF_LOZ);
    VI.ForceV (vis16PinML, 0 V);
    
    SEQ.DeleteAll();
}
#endif

#if _SeqGetLastEvent
TEST(SeqGetLastEvent)
{
    // OK in sim and tester
    DumpDebug0("SeqGetLastEvent");

    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
    UTL_DRIVER_EVENT last_event = dvrMgr->GetLastEvent();
    CHECK_EQUAL(UTL_DRIVER_EVENT_PROGRAM_START, last_event); // Set last event to a known value

    SEQ.BeginRecording("SeqLastEventTest1");
    SEQ.Wait(0.001);
    SEQ.EndRecording();
    SEQ.Start("SeqLastEventTest1");

    last_event = dvrMgr->GetLastEvent();
    CHECK_EQUAL(UTL_DRIVER_EVENT_PROGRAM_START, last_event); // It shouldn't change until we wait for the sequence to finish or we stop it.

    BoolS timedOut = SEQ.Wait();
    CHECK(timedOut == false);

    last_event = dvrMgr->GetLastEvent();
    CHECK_EQUAL(UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED, last_event); // It will change after waiting for it and it does not timeout

    SEQ.DeleteAll();

    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
    last_event = dvrMgr->GetLastEvent();
    CHECK_EQUAL(UTL_DRIVER_EVENT_PROGRAM_START, last_event); // Set last event to a known value

    SEQ.BeginRecording("SeqLastEventTest2");
    SEQ.Wait(0.001);
    SEQ.EndRecording();
    SEQ.Start("SeqLastEventTest2");

    last_event = dvrMgr->GetLastEvent();
    CHECK_EQUAL(UTL_DRIVER_EVENT_PROGRAM_START, last_event); // It shouldn't change until we wait for the sequence to finish or we stop it.

    SEQ.Stop();

    last_event = dvrMgr->GetLastEvent();
    CHECK_EQUAL(UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED, last_event); // It will change unconditionally after SEQ.Stop

    SEQ.DeleteAll();

    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}
#endif

void WaitForStatusItem(bool isSet, bool doConv, bool waitAftConv, unsigned int getTagVal, 
                       unsigned int toMin, unsigned int toMax, bool expTimeout, unsigned int expAfter,
                       unsigned int loopCnt = 1)
{
    IMPORT_UT_CONTEXT();

    std::stringstream msg;
    msg << "WaitForStatusItem";
    msg << " isSet = "      << isSet;
    msg << " doConv = "     << doConv;
    msg << " waitAftConv = "<< waitAftConv;
    msg << " getTagVal = " << setw(4) << getTagVal;
    msg << " toMin = " << setw(4) << toMin;
    msg << " toMax = " << setw(4) << toMax;
    msg << " expTimeout = " << expTimeout;
    msg << " expAfter = "   << expAfter;
    msg << " loopCnt = "   << loopCnt;

    DumpDebug0(msg.str());

    using namespace LTXC;
    using namespace LTXC::THCTL::SEG2::THC;

    for(unsigned int timeout=toMin; timeout<=toMax; timeout*=2) { // in microseconds

        dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

        if (isDebug())
            std::cout << std::endl << "timeout = " << timeout << std::endl;

        SEQ.SetTimeout(recordTimeout);
        SEQ.BeginRecording("WaitForStatusItemSeq");

        unsigned int beforeWait(0);
        unsigned int afterWait(0);

        IntS imaMod(SYS.GetIMAModuleNumber());
        Core::Resource slotResource((imaMod == 0) ? "Slot30" : "Slot62");        
        Core::RegisterBus &regBus(slotResource.getInstrument().getRegisterBusByIndex(2)); // THC FPGA is in bus seg 2
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::HwStatus::ItemPtr statusItem(regBus.getStatusItem("DCADC_BSY"));
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(regBus);

        for (unsigned int loops(0);loops < loopCnt;loops++) {
          reg.postRead(TH_CSR_FUNC_, beforeWait);
        }

        Core::HwStatus::TagPtr tag;
        if(!waitAftConv) {
            tag = reg.getTag(getTagVal);
            tag->append(Core::HwStatus::Event(statusItem, isSet ? Core::HwStatus::IsSet : Core::HwStatus::IsClear), timeout);
            reg.waitForTag(tag); // Should always timeout if isSet, since ADC has never been started (ADCBSY == IsClear)
        }
        if(doConv) {
            // This should set TH_CSR to TH_CSR_BSY1 (DCCAL ADC Busy = 0x2)
            unsigned int data(0);
            data |= (1 << TH_DC_ADC_CVT_OFFSET);                      // Set ADC configuration: Do a conversion (read adc)
            data |= (1 << TH_DC_ADC_BIN_OFFSET)  | TH_DC_ADC_BIN_WE;  // Set ADC configuration: one's comp (straight binary) output data
            data |= (0 << TH_DC_ADC_PD_OFFSET)   | TH_DC_ADC_PD_WE;   // Set ADC configuration: power on
            data |= (3 << TH_DC_ADC_RNG_OFFSET)  | TH_DC_ADC_RNG_WE;  // Set ADC configuration: +/- 10V range
            data |= (1 << TH_DC_ADC_STRT_OFFSET) | TH_DC_ADC_STRT_WE; // Enable loading of ADC config register with the new data.
            data |= (1 << TH_DC_ADC_CFG_OFFSET)  | TH_DC_ADC_CFG_WE;  // Initiate internal ADC configuration update (this bit is self-clearing).
            reg.write(TH_DC_ADC_FUNC_, data); // Write new config data to ADC control register.
        }

        if(waitAftConv) {
            tag = reg.getTag(getTagVal);
            tag->append(Core::HwStatus::Event(statusItem, isSet ? Core::HwStatus::IsSet : Core::HwStatus::IsClear), timeout);
            reg.waitForTag(tag);
        }

        reg.postRead(TH_CSR_FUNC_, afterWait);

        bool timeoutTestFailed(false);
        UTL_DRIVER_EVENT last_event;
        SEQ.EndRecording();
        SEQ.SetTimeout(startTimeout);
        SEQ.Start("WaitForStatusItemSeq");
        BoolS timedOut = SEQ.Wait();
        if(expTimeout) {
            CHECK(timedOut == true);
            if(timedOut != true)
                timeoutTestFailed = true;
            else {
                last_event = dvrMgr->GetLastEvent();
                CHECK_EQUAL(UTL_DRIVER_EVENT_PROGRAM_START, last_event); // should not change if we timed out
            }
        }
        else {
            CHECK(timedOut == false);
            if(timedOut != false)
                timeoutTestFailed = true;
            else {
                last_event = dvrMgr->GetLastEvent();
                CHECK_EQUAL(UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED, last_event); // It will change after the sequence runs and does not timeout
            }
        }
        Breakpoint("WaitForStatusItemAfterWait");
        SEQ.Stop();
        last_event = dvrMgr->GetLastEvent();
        CHECK_EQUAL(UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED, last_event); // It will change unconditionally after SEQ.Stop

        if (isDebugDisplayDataSeq())
            UTL_DataSeqManager::getInstance().display();
        SEQ.DeleteAll();

        bool regReadFailed(false);
        if(!timeoutTestFailed) {
            CHECK_EQUAL(0x0, beforeWait);
            CHECK_EQUAL(expAfter, afterWait);
            if((0x0 != beforeWait) || (expAfter != afterWait))
                regReadFailed = true;
        }

        if (isDebug() || timeoutTestFailed || regReadFailed) {

            std::cout << "timeout                      = " << timeout << std::endl;
            std::cout << "statusItem->isSet()          = " << statusItem->isSet() << std::endl;

            std::vector<Core::HwStatus::Event>::const_iterator evtTblItr;
            const Core::HwStatus::EventTbl &evTbl(tag->getEvents());
            for (evtTblItr=evTbl.begin(); evtTblItr < evTbl.end(); evtTblItr++) {
                std::cout << "evtTblItr->getName()         = " << evtTblItr->getName()         << std::endl;
                std::cout << "evtTblItr->hasTimedOut()     = " << evtTblItr->hasTimedOut()     << std::endl;
                std::cout << "evtTblItr->getCondition()    = " << evtTblItr->getCondition()    << std::endl;
            }

            std::cout << "beforeWait                   = 0x" << std::hex << beforeWait     << std::dec << std::endl;
            std::cout << "afterWait                    = 0x" << std::hex << afterWait      << std::dec << std::endl;
        }
        if(timeoutTestFailed)
            Breakpoint("AfterTimeoutTestFailed");
    }

    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}

#if _WaitForStatusItem
TEST(WaitForStatusItem)
{
    if(isSim())
        return;

    if (!isVTAP) {
        //-------------------------------------------------------------------------------------------
        // DMDx
        //-------------------------------------------------------------------------------------------
        //                isSet  doConv waitAftConv getTagVal toMin toMax expTimeout expAfter loopCnt
        //                ------ ------ ----------- --------- ----- ----- ---------- -------- -------
        WaitForStatusItem(true , true , true ,      1,        8,    4096, false,     0,       16384); // Test using the MFIFO DMA
        WaitForStatusItem(true , true , true ,      0,        8,    1024, false,     0);
        WaitForStatusItem(true , true , true ,      500,      8,    1024, true,      0); // ADC only takes 50uS to measure so should never see it set (busy)

        WaitForStatusItem(true , false, false,      0,        1,    1024, true,      0);
        WaitForStatusItem(true , false, false,      1,        1,    1024, true,      0);

        WaitForStatusItem(false, true , true ,      0,        8,    1024, false,     0);
        WaitForStatusItem(false, true , true ,      0,        3,       3, true,      0);
        WaitForStatusItem(false, false, true ,      0,        3,       3, false,     0); // Proves the prior ADC test of busy was actually tested.

        WaitForStatusItem(false, true , false,      0,        8,    1024, false,     2);
        WaitForStatusItem(false, true , false,      1,        8,    1024, false,     2);

        WaitForStatusItem(false, false, false,      0,        8,    1024, false,     0);
        WaitForStatusItem(false, false, false,      1,        8,    1024, false,     0);
    }
    else { 
        //-------------------------------------------------------------------------------------------
        // VTAP ADC Busy remains true for a longer amount of time
        //-------------------------------------------------------------------------------------------
        //                isSet  doConv waitAftConv getTagVal toMin toMax expTimeout expAfter loopCnt
        //                ------ ------ ----------- --------- ----- ----- ---------- -------- -------
        WaitForStatusItem(true , true , true ,      1,        8,    4096, false,     2,       16384); // Test using the MFIFO DMA
        WaitForStatusItem(true , true , true ,      0,        8,    1024, false,     2);
        WaitForStatusItem(true , true , true ,      500,      8,    1024, true,      0); // ADC only takes 50uS to measure so should never see it set (busy)

        WaitForStatusItem(true , false, false,      0,        1,    1024, true,      0);
        WaitForStatusItem(true , false, false,      1,        1,    1024, true,      0);

        WaitForStatusItem(false, true , true ,      0,       64,    1024, false,     0);
        WaitForStatusItem(false, true , true ,      0,        3,       3, true,      0);
        WaitForStatusItem(false, false, true ,      0,        3,       3, false,     0); // Proves the prior ADC test of busy was actually tested.

        WaitForStatusItem(false, true , false,      0,        8,    1024, false,     2);
        WaitForStatusItem(false, true , false,      1,        8,    1024, false,     2);

        WaitForStatusItem(false, false, false,      0,        8,    1024, false,     0);
        WaitForStatusItem(false, false, false,      1,        8,    1024, false,     0);
    }
}
#endif

#if _WaitForStatusItem2Seq
TEST(WaitForStatusItem2Seq)
{
    if(isSim())
        return;

    DumpDebug0("WaitForStatusItem2Seq");

    try {
    using namespace LTXC;
    using namespace LTXC::THCTL::SEG2::THC;

    // This should set TH_CSR to TH_CSR_BSY1 (DCCAL ADC Busy = 0x2)
    unsigned int data(0);
    data |= (1 << TH_DC_ADC_CVT_OFFSET);                      // Set ADC configuration: Do a conversion (read adc)
    data |= (1 << TH_DC_ADC_BIN_OFFSET)  | TH_DC_ADC_BIN_WE;  // Set ADC configuration: one's comp (straight binary) output data
    data |= (0 << TH_DC_ADC_PD_OFFSET)   | TH_DC_ADC_PD_WE;   // Set ADC configuration: power on
    data |= (3 << TH_DC_ADC_RNG_OFFSET)  | TH_DC_ADC_RNG_WE;  // Set ADC configuration: +/- 10V range
    data |= (1 << TH_DC_ADC_STRT_OFFSET) | TH_DC_ADC_STRT_WE; // Enable loading of ADC config register with the new data.
    data |= (1 << TH_DC_ADC_CFG_OFFSET)  | TH_DC_ADC_CFG_WE;  // Initiate internal ADC configuration update (this bit is self-clearing).

    SEQ.SetTimeout(recordTimeout);

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    SEQ.BeginRecording("WaitForStatusItemSeq1");
    IntS imaMod(SYS.GetIMAModuleNumber());
    Core::Resource slotResource1((imaMod == 0) ? "Slot30" : "Slot62");        
    
    Core::Register &reg1(hwc.getRegister());
    Core::RegisterBus &regBus1(slotResource1.getInstrument().getRegisterBusByIndex(2)); // THC FPGA is in bus seg 2
    Core::HwStatus::ItemPtr statusItem1(regBus1.getStatusItem("DCADC_BSY"));
    reg1.setRegisterBus(regBus1);
    Core::HwStatus::TagPtr tag1 = reg1.getTag(0);
    tag1->append(Core::HwStatus::Event(statusItem1, Core::HwStatus::IsClear), 0x1212);
    reg1.write(TH_DC_ADC_FUNC_, data); // Write new config data to ADC control register.
    reg1.waitForTag(tag1);
    SEQ.EndRecording();

    if (isDebugDisplayDataSeq())
        UTL_DataSeqManager::getInstance().display();

    // Do not delete sequences here. 
    // We want to verify that CJumpInBrAddr is computed correctly for second sequence.

    SEQ.BeginRecording("WaitForStatusItemSeq2");
    Core::Resource slotResource2((imaMod == 0) ? "Slot30" : "Slot62");        
    Core::Register &reg2(hwc.getRegister());
    Core::RegisterBus &regBus2(slotResource2.getInstrument().getRegisterBusByIndex(2)); // THC FPGA is in bus seg 2
    Core::HwStatus::ItemPtr statusItem2(regBus2.getStatusItem("DCADC_BSY"));
    reg2.setRegisterBus(regBus2);
    Core::HwStatus::TagPtr tag2 = reg2.getTag(0);
    tag2->append(Core::HwStatus::Event(statusItem2, Core::HwStatus::IsClear), 0x34343);
    reg2.write(TH_DC_ADC_FUNC_, data); // Write new config data to ADC control register.
    reg2.waitForTag(tag2);
    SEQ.EndRecording();

    if (isDebugDisplayDataSeq())
        UTL_DataSeqManager::getInstance().display();

    SEQ.SetTimeout(startTimeout);

    SEQ.Start("WaitForStatusItemSeq1");
    BoolS timedOut1 = SEQ.Wait();
    CHECK(timedOut1 == false);
    SEQ.Stop();

    SEQ.Start("WaitForStatusItemSeq2");
    BoolS timedOut2 = SEQ.Wait();
    CHECK(timedOut2 == false);
    SEQ.Stop();
    SEQ.DeleteAll();

    } catch(...) {
        CHECK(false);
    }
}
#endif

#if _WaitForStatusItemUsDelay
TEST(WaitForStatusItemUsDelay)
{
    if(isSim())
        return;

    DumpDebug0("WaitForStatusItemUsDelay");

    try {
    using namespace LTXC;
    using namespace LTXC::THCTL::SEG2::THC;

    // This should set TH_CSR to TH_CSR_BSY1 (DCCAL ADC Busy = 0x2)
    unsigned int data(0);
    data |= (1 << TH_DC_ADC_CVT_OFFSET);                      // Set ADC configuration: Do a conversion (read adc)
    data |= (1 << TH_DC_ADC_BIN_OFFSET)  | TH_DC_ADC_BIN_WE;  // Set ADC configuration: one's comp (straight binary) output data
    data |= (0 << TH_DC_ADC_PD_OFFSET)   | TH_DC_ADC_PD_WE;   // Set ADC configuration: power on
    data |= (3 << TH_DC_ADC_RNG_OFFSET)  | TH_DC_ADC_RNG_WE;  // Set ADC configuration: +/- 10V range
    data |= (1 << TH_DC_ADC_STRT_OFFSET) | TH_DC_ADC_STRT_WE; // Enable loading of ADC config register with the new data.
    data |= (1 << TH_DC_ADC_CFG_OFFSET)  | TH_DC_ADC_CFG_WE;  // Initiate internal ADC configuration update (this bit is self-clearing).

    SEQ.SetTimeout(recordTimeout);

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    SEQ.BeginRecording("WaitForStatusItemSeq1");
    IntS imaMod(SYS.GetIMAModuleNumber());
    Core::Resource slotResource1((imaMod == 0) ? "Slot30" : "Slot62");        
    Core::Register &reg1(hwc.getRegister());
    Core::RegisterBus &regBus1(slotResource1.getInstrument().getRegisterBusByIndex(2)); // THC FPGA is in bus seg 2
    Core::HwStatus::ItemPtr statusItem1(regBus1.getStatusItem("DCADC_BSY"));
    reg1.setRegisterBus(regBus1);
    Core::HwStatus::TagPtr tag1 = reg1.getTag(0);
    tag1->append(Core::HwStatus::Event(statusItem1, Core::HwStatus::IsClear), 0x1212);
    hwc.usDelay() |=tag1.get();
    reg1.write(TH_DC_ADC_FUNC_, data); // Write new config data to ADC control register.
    hwc.usDelay().wait();
    SEQ.EndRecording();

    if (isDebug())
        UTL_DataSeqManager::getInstance().display();

    SEQ.SetTimeout(startTimeout);

    SEQ.Start("WaitForStatusItemSeq1");
    BoolS timedOut = SEQ.Wait();
    CHECK(timedOut == false);
    SEQ.Stop();
    } catch(...) {
        CHECK(false);
    }
}
#endif

#if 0
//
// Debug test for developers only.
//
TEST(RunSeqFromFile)
{
    char *file(getenv("RunSeqFromFile_file"));
    char *slot(getenv("RunSeqFromFile_slot"));
    char *segm(getenv("RunSeqFromFile_segm"));
               
    if((file == 0) || (slot == 0) || (segm == 0))
        return;

    DumpDebug0("RunSeqFromFile");

    using namespace LTXC;
    unsigned int segment(atoi(segm));
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource slotRsrc(slot);
    Core::Instrument &instr(slotRsrc.getInstrument());
    Core::RegisterBus &regBus = instr.getRegisterBusByIndex(segment);
    Core::DataSequencer *dataSeq(regBus.createDataSequencer());
    dataSeq->setRegisterBus(regBus);   
    Phoenix::CpiDataSequencer *cpiDataSeq = dynamic_cast<Phoenix::CpiDataSequencer *>(dataSeq);
    if(!cpiDataSeq) {
        std::cout << "RunSeqFromFile dynamic_cast failed" << std::endl;
        return;
    }
    cpiDataSeq->runFromFile(hwc, file);
}
#endif

#if 0
//
// Run this test if FVMV results fall out of tolerance to see best delay values to use
// 2012-01-13 I found the shortest delays that give expected voltages are:
// measureDelay(4e-6);
// rangeDelay  (2e-2);
//
TEST(SeqFVMV_TEMP)
{
    if(isSim())
        return;

    DumpDebug0("SeqFVMV_TEMP");

    PinML  vis16PinML = "vis16Pin";
    FloatM1D measres(vis16PinML.GetNumPins());

    int Execution(0);
    double fv(2.0);
    double measureDelay(0);
    double rangeDelay  (0);
    for(measureDelay = 4e-06; measureDelay<0.1; measureDelay += 0.02) {
        for(rangeDelay = 1e-06; rangeDelay<0.1; rangeDelay += 0.02) {
            VI.SetBandwidthV(vis16PinML, VI_COMP_MIN_OVERSHOOT, 0);
            VI.SetMeasureDelay(vis16PinML, measureDelay);
            VI.SetMeasureSamples(vis16PinML, NUM_SAMPLES);
            VI.SetClampsI(vis16PinML, 5 mA);
            VI.ForceV (vis16PinML, 0 V);
            VI.SetMeasureIRange(vis16PinML, 5 mA);
            VI.Connect(vis16PinML, VI_TO_DUT, VI_MODE_LOCAL);
            VI.Disconnect (vis16PinML);
            VI.Gate(vis16PinML, VI_GATE_ON);

            VI.ClearMeasurements(vis16PinML);
            Sites saved_sites = ActiveSites;
            SEQ.SetTimeout(0.5);
            SEQ.BeginRecording ("SeqFVMV");
            for (int piter = 0; piter < vis16PinML.GetNumPins(); ++piter) {
                for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) {
                    RunTime.SetActiveSites (*siter);
                    VI.ForceV(vis16PinML[piter], fv);
                    VI.SetMeasureVRange(vis16PinML[piter], fv);
                    SEQ.Wait(rangeDelay);
                    VI.StartMeasure (vis16PinML[piter], VI_MEASURE_V, VI_MEASURE_AVERAGE);
                    // Wait for the ADC:
                    SEQ.Wait(measureDelay);
                }
            }
            RunTime.SetActiveSites (saved_sites);  

            SEQ.EndRecording();

            // Execute the sequence:
            SEQ.SetTimeout(5.0);
            SEQ.Start("SeqFVMV");
            BoolS timedOut = SEQ.Wait();
            CHECK(timedOut == false);
            SEQ.Stop();
            VI.ReadMeasureAverage (vis16PinML, measres, fv);
            IO.Print (IO.Stdout, "measureDelay: %e, rangeDelay: %e, Meas: %5.3fV\n", 
                      FloatS(measureDelay), FloatS(rangeDelay), measres);
        }
    }

    // Clean up:
    SEQ.DeleteAll();
    VI.Gate (vis16PinML, VI_GATE_OFF_LOZ);
    VI.ForceV (vis16PinML, 0 V);
}
#endif

#if _ContextTimeWithHW1
TEST(ContextTimeWithHW1)
{
    using namespace LTXC;
    // OK in sim and tester
    DumpDebug0("ContextTimeWithHW1");

    PinML vis16PinML = "vis16Pin"; // simply used to identify an instrument sequencer.
    CHECK(vis16PinML.Valid());
    const Core::Resource myRsrc(UTL_GetInternalPinML(vis16PinML).GetFilteredTesterBusResource());
    CHECK(!myRsrc.empty());

    SEQ.SetTimeout(0.5);
    CHECK_EQUAL(0.5, SEQ.GetTimeout());

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    hwc.usDelay().clear();
    CHECK(hwc.usDelay().isDone() == true); // verify nothing is in context delay.

    SEQ.BeginRecording("SeqTime1");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.Wait(0.001);
    SEQ.EndRecording();
    SEQ.Start("SeqTime1");
    BoolS timedOut1 = SEQ.Wait();
    CHECK(timedOut1 == false);
    SEQ.Stop();

    //-----------------------------------------------------------------------------
    //POS-Test 1:  Test that doing a dataSequencer delay wait in a dataSequencer (HW)Context passes.
    hwc.usDelay().clear();
    CHECK(hwc.usDelay().isDone() == true); // verify nothing is in context delay.

    SEQ.BeginRecording("SeqTime2");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.Wait(0.001);
    {
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(myRsrc.getFirstResourceItem().getRegisterBus());
        hwc.usDelay() |= reg.getTag(0).get(); // Put a context handshake tag in the context.
    }
    SEQ.EndRecording();  // This extracts accumulated delay items into the sequence.
    CHECK(hwc.usDelay().isDone() == true); // verify nothing is in context delay.
    SEQ.Start("SeqTime2");
    BoolS timedOut2 = SEQ.Wait();
    CHECK(timedOut2 == false);
    SEQ.Stop();

    //-----------------------------------------------------------------------------
    //POS-Test 2:  Test using TIME method which records time into the data-sequencer.
    hwc.usDelay().clear();

    SEQ.BeginRecording("SeqTime5");
    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    SEQ.Wait(0.001);
    TIME.Wait(0.002);
    SEQ.EndRecording();
    SEQ.Start("SeqTime5");
    BoolS timedOut5 = SEQ.Wait();
    CHECK(timedOut5 == false);
    SEQ.Stop();

    CHECK(hwc.usDelay().isDone() == true); // verify nothing is in context delay.

    SEQ.DeleteAll();
}
#endif

#if _DSeqMicroSecDelayWithHW
TEST(DSeqMicroSecDelayWithHW)
{
    DumpDebug0("DSeqMicroSecDelayWithHW");

    PinML vis16PinML = "vis16Pin";
    PinML syncOutPinML = "syncOut";

    CHECK(vis16PinML.Valid());
    CHECK(syncOutPinML.Valid());

    const LTXC::Core::Resource mySduRsrc(UTL_GetInternalPinML(syncOutPinML).GetFilteredTesterBusResource());
    CHECK(!mySduRsrc.empty());

    {
        SEQ.BeginRecording("DSeqMicroSecDelayWithHW");
        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        LTXC::Core::Register &reg(hwc.getRegister());

        VI.SetClampsI (vis16PinML, 4 mA, -4 mA);
        hwc.usDelay() |= 0x123;
        hwc.usDelay() |= reg.getTag(0x321).get(); // tag has largest value
        hwc.usDelay().wait();
        VI.SetClampsI (vis16PinML, 5 mA, -5 mA);
        hwc.usDelay() |= 0x432;
        hwc.usDelay() |= reg.getTag(0x234).get(); // tag has smallest value
        hwc.usDelay().wait();
        VI.SetClampsI (vis16PinML, 6 mA, -6 mA);
        hwc.usDelay() |= 0x456;
        hwc.usDelay() |= 1; // should be ignored
        hwc.usDelay() |= reg.getTag(0x654).get();
        hwc.usDelay() |= 1; // should be ignored
        hwc.usDelay().wait();
        VI.SetClampsI (vis16PinML, 7 mA, -7 mA);
        hwc.usDelay() = 0x567;
        hwc.usDelay() |= 1;
        hwc.usDelay() = 0x678;
        hwc.usDelay() |= reg.getTag(0x876).get();
        hwc.usDelay() |= 2;
        VI.SetClampsI (vis16PinML, 8 mA, -8 mA);
        // Add another instrument to force synchronization between segments.
        reg.setRegisterBus(mySduRsrc.getFirstResourceItem().getRegisterBus());
        reg.write(LTXC::CPIN_ONLY::SEG1::CPIN::SEG_DIAG, 0x12345);
        hwc.usDelay() |= 0x666; // smaller than 0x678 so ignored
        hwc.usDelay() |= reg.getTag(0x987).get();
        hwc.usDelay().wait();
        SEQ.QueueDelay("MyDelay", 0.001357); // 0x54d
        VI.SetClampsI (vis16PinML, 9 mA, -9 mA);
        SEQ.Wait("MyDelay");
        VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
        hwc.usDelay() |= reg.getTag(0x1111).get();
        hwc.usDelay() |= reg.getTag(0x2222).get();
        hwc.usDelay() |= reg.getTag(0x3333).get();
        hwc.usDelay() |= reg.getTag(0x4444).get();
        hwc.usDelay() |= reg.getTag(0x3333).get(); // should be ignored
        hwc.usDelay() |= reg.getTag(0x2222).get(); // should be ignored
        hwc.usDelay() |= reg.getTag(0x1111).get(); // should be ignored
        hwc.usDelay().wait();
        VI.SetClampsI (vis16PinML, 11 mA, -11 mA);
        SEQ.EndRecording();

        SEQ.Start("DSeqMicroSecDelayWithHW");
        BoolS timedOut = SEQ.Wait();
        CHECK (timedOut == false);

        SEQ.Stop();
        Breakpoint("TEST(DSeqMicroSecDelayWithHW)");

        // UTL_DataSeqManager::getInstance().display();
        SEQ.DeleteAll();
    }
}
#endif

#if _DSeqMicroSecDelayWithoutHW
TEST(DSeqMicroSecDelayWithoutHW)
{
    DumpDebug0("DSeqMicroSecDelayWithoutHW");

    {
        SEQ.BeginRecording("DSeqMicroSecDelayWithoutHW");
        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        LTXC::Core::Register &reg(hwc.getRegister());

        hwc.usDelay() |= 0x123;
        hwc.usDelay() |= reg.getTag(0x321).get();
        hwc.usDelay().wait();
        hwc.usDelay() |= 0x456;
        hwc.usDelay() |= 1;
        hwc.usDelay() |= reg.getTag(0x654).get();
        hwc.usDelay() |= 1;
        hwc.usDelay().wait();
        hwc.usDelay() = 0x567;
        hwc.usDelay() |= 1;
        hwc.usDelay() = 0x678;
        hwc.usDelay() |= reg.getTag(0x876).get();
        hwc.usDelay() |= 2;
        hwc.usDelay() |= 0x666; // smaller than 0x678 so ignored
        hwc.usDelay() |= reg.getTag(0x987).get();
        hwc.usDelay().wait();
        SEQ.QueueDelay("MyDelay", 0.001357); // 0x54d
        SEQ.Wait("MyDelay");
        hwc.usDelay() |= reg.getTag(0x1111).get();
        hwc.usDelay() |= reg.getTag(0x2222).get();
        hwc.usDelay() |= reg.getTag(0x3333).get();
        hwc.usDelay() |= reg.getTag(0x4444).get();
        hwc.usDelay() |= reg.getTag(0x3333).get();
        hwc.usDelay() |= reg.getTag(0x2222).get();
        hwc.usDelay() |= reg.getTag(0x1111).get();
        hwc.usDelay().wait();
        SEQ.EndRecording();

        SEQ.Start("DSeqMicroSecDelayWithoutHW");
        BoolS timedOut = SEQ.Wait();
        CHECK (timedOut == false);
        SEQ.Stop();
        Breakpoint("TEST(DSeqMicroSecDelayWithoutHW)");

        // UTL_DataSeqManager::getInstance().display();
        SEQ.DeleteAll();
    }
}
#endif

#if _NegDSeqMicroSecDelay
TEST(NegDSeqMicroSecDelay)
{
    if(!IsEUT())
        return;

    DumpDebug0("NegDSeqMicroSecDelay");

    {
        SEQ.BeginRecording("NegDSeqMicroSecDelay");

        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        LTXC::Cosmos::MicroSecDelay microSecDelay(123);
        bool threwException(false);
        try {
            hwc.usDelay() |= microSecDelay; // throws an exception
        }
        catch (LTXC::Cosmos::BaseException& e) {
            if(isDebug())
                PrintException(e, "hwc.usDelay() |= microSecDelay");
            threwException = true;
        }
        CHECK(threwException == true);
        SEQ.EndRecording();
        SEQ.DeleteAll();
    }

    {
        SEQ.BeginRecording("NegDSeqMicroSecDelay");

        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        LTXC::Cosmos::MicroSecDelay microSecDelay(123);
        bool threwException(false);
        try {
            hwc.usDelay() = microSecDelay; // throws an exception
        }
        catch (LTXC::Cosmos::BaseException& e) {
            if(isDebug())
                PrintException(e, "hwc.usDelay() = microSecDelay");
            threwException = true;
        }
        CHECK(threwException == true);
        SEQ.EndRecording();
        SEQ.DeleteAll();
    }

    {
        SEQ.BeginRecording("NegDSeqMicroSecDelay");

        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        hwc.usDelay() = 123;
        bool threwException(false);
        try {
            hwc.usDelay().isDone(); // throws an exception
        }
        catch (LTXC::Cosmos::BaseException& e) {
            if(isDebug())
                PrintException(e, "hwc.usDelay().isDone()");
            threwException = true;
        }
        CHECK(threwException == true);
        SEQ.EndRecording();
        SEQ.DeleteAll();
    }

    {
        SEQ.BeginRecording("NegDSeqMicroSecDelay");

        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        hwc.usDelay() = 123;
        bool threwException(false);
        try {
            hwc.usDelay().clear(); // throws an exception
        }
        catch (LTXC::Cosmos::BaseException& e) {
            if(isDebug())
                PrintException(e, "hwc.usDelay().clear()");
            threwException = true;
        }
        CHECK(threwException == true);
        SEQ.EndRecording();
        SEQ.DeleteAll();
    }

    {
        SEQ.BeginRecording("NegDSeqMicroSecDelay");

        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        hwc.usDelay() = 123;
        bool threwException(false);
        try {
            unsigned int remaining = hwc.usDelay().remaining(); // throws an exception
        }
        catch (LTXC::Cosmos::BaseException& e) {
            if(isDebug())
                PrintException(e, "hwc.usDelay().remaining()");
            threwException = true;
        }
        CHECK(threwException == true);
        SEQ.EndRecording();
        SEQ.DeleteAll();
    }

    ManagedNotTag managedNotTag = new NotTag(29);

    {
        SEQ.BeginRecording("NegDSeqMicroSecDelay");

        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        bool threwException(false);
        try {
            hwc.usDelay() = managedNotTag.get(); // OK if it is Core::HWStatus::tag otherwise exception.
        }
        catch (LTXC::Cosmos::BaseException& e) {
            if(isDebug())
                PrintException(e, "hwc.usDelay() = managedNotTag.get()");
            threwException = true;
        }
        CHECK(threwException == true);
        SEQ.EndRecording();
        SEQ.DeleteAll();
    }

    {
        SEQ.BeginRecording("NegDSeqMicroSecDelay");

        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        bool threwException(false);
        try {
            hwc.usDelay() |= managedNotTag.get(); // OK if it is Core::HWStatus::tag otherwise exception.
        }
        catch (LTXC::Cosmos::BaseException& e) {
            if(isDebug())
                PrintException(e, "hwc.usDelay() |= managedNotTag.get()");
            threwException = true;
        }
        CHECK(threwException == true);
        SEQ.EndRecording();
        SEQ.DeleteAll();
    }
}
#endif

#if _SeqSequentialWaits
TEST(SeqSequentialWaits)
{
    // This test is a validation for SPR160151
    DumpDebug0("SeqSequentialWaits");

    BoolS timedOut;
    FloatS ElapsedTime;
    PinML vis16PinML = "vis16Pin"; // simply used to identify an instrument sequencer.
    CHECK(vis16PinML.Valid());

    SEQ.SetTimeout(0.5);

    //-------------------------------------
    SEQ.BeginRecording("SeqTime");
    SEQ.Wait(0.013123);
    SEQ.Wait(0.013122);
    SEQ.EndRecording();

    //-------------------------------------
    TIME.StartTimer();
    SEQ.Start("SeqTime");
    timedOut = SEQ.Wait();
    ElapsedTime = TIME.StopTimer();
    std::cout << "Exp: 0.026245, Meas: " << ElapsedTime << std::endl; // should be ~0.013123 + 0.013122 = 0.026245
    CHECK(timedOut == false);
    SEQ.Stop();

    SEQ.DeleteAll();
}
#endif

#if _SeqIsRedundant
TEST(SeqIsRedundant)
{
    //--------------------------------------------------------------------------
    // This test is a validation for SPR161912 "Update UTLPropertyPM1D.h and UTLPropertyM.h IsRedundant 
    // to return false if a sequence is being recorded"

    // run on tester
    if (isSim())
        return;

    DumpDebug0("SeqIsRedundant");

    BoolS timedOut;
    FloatM1D measV;
    double tol(0.1);

    SEQ.SetTimeout(0.5);

    //--------------------------------------------------------------------------
    // Exercise UTLPropertyPM1D IsRedundant without and then with recording a sequence
    PinML vis16PinML = "vis16Pin"; 
    VI.Gate(vis16PinML, VI_GATE_ON);

    VI.ForceV (vis16PinML, 0 V); // Initialize to a known value

    VI.ForceV (vis16PinML, 0 V); // IsRedundant should return true
    TIME.Wait(5 msec);
    VI.MeasureVAverage (vis16PinML, measV, 0 V);
    CHECK_CLOSE(0 V, measV, tol);

    VI.ForceV (vis16PinML, 1.234 V); // IsRedundant should return false
    TIME.Wait(5 msec);
    VI.MeasureVAverage (vis16PinML, measV, 0 V);
    CHECK_CLOSE(1.234 V, measV, tol);

    VI.ForceV (vis16PinML, 1.234 V); // IsRedundant should return true
    TIME.Wait(5 msec);
    VI.MeasureVAverage (vis16PinML, measV, 0 V);
    CHECK_CLOSE(1.234 V, measV, tol);

    SEQ.BeginRecording("Seq1");
    VI.ForceV (vis16PinML, 1.234 V); // IsRedundant should return false since we are recording a sequence
    SEQ.EndRecording();

    VI.ForceV (vis16PinML, 0.111 V); // Initialize to a different value
    TIME.Wait(5 msec);
    VI.MeasureVAverage (vis16PinML, measV, 0 V);
    CHECK_CLOSE(0.111 V, measV, tol);

    SEQ.Start("Seq1"); // the sequence should force V to 1.234 V if IsRedundant worked correctly
    timedOut = SEQ.Wait();
    CHECK (timedOut == false);
    SEQ.Stop();
    TIME.Wait(5 msec);
    VI.MeasureVAverage (vis16PinML, measV, 0 V);
    CHECK_CLOSE(1.234 V, measV, tol); // this proves that the sequence recorded and executed VI.ForceV (vis16PinML, 1.234 V);

    SEQ.DeleteAll();
    VI.Gate (vis16PinML, VI_GATE_OFF_LOZ);
}
#endif

#if _SeqGetRegBus
TEST(SeqGetRegBus)
{
    if(!IsEUT())
        return;

    DumpDebug0("SeqGetRegBus");

    using namespace LTXC;
    PinML vis16PinML = "vis16Pin"; // simply used to identify an instrument sequencer.
    CHECK(vis16PinML.Valid());

    SEQ.BeginRecording("SeqGetRegBus");

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    //--------------------------------------------------------------------------
    // DataSeqCoordinator register bus name is "NullBus" if no instruments are part of the data sequence
    //--------------------------------------------------------------------------

    CHECK_EQUAL("NullBus", reg.getRegisterBusName());

    //--------------------------------------------------------------------------
    // DataSeqCoordinator gets register bus name from current DataSequencer
    //--------------------------------------------------------------------------

    VI.SetClampsI (vis16PinML, 10 mA, -10 mA);
    CHECK_EQUAL("PHX_VIS16:IMA0_Slot3.DmdBus", reg.getRegisterBusName());

    IntS imaMod(SYS.GetIMAModuleNumber());
    Core::Resource resourceSlot30((imaMod == 0) ? "Slot30" : "Slot62");            
    Core::RegisterBus &regBus(resourceSlot30.getInstrument().getRegisterBusByIndex(2));
    reg.setRegisterBus(regBus);
    if (isVTAP)
      CHECK_EQUAL("PHX_VBP:IMA0_Slot30.Seg2", reg.getRegisterBusName());
    else {
        if (reg.getRegisterBusName().substr(0,10) == "PHX_THCTL3")
            CHECK_EQUAL("PHX_THCTL3:IMA0_Slot30.Seg2", reg.getRegisterBusName());
        else
            CHECK_EQUAL("PHX_THCTL:IMA0_Slot30.Seg2", reg.getRegisterBusName());
    }
    VI.ForceV(vis16PinML, 1.234);
    CHECK_EQUAL("PHX_VIS16:IMA0_Slot3.DmdBus", reg.getRegisterBusName());

    SEQ.EndRecording();
}

#endif



#if _DelayManagerTests
TEST (DelayManagerTests)
{

    // run on tester
    if (isSim())
        return;

    DumpDebug0("DelayManagerTests");

    std::cout << " Create DataSequencer sequence for delays" << std::endl;

    PinML syncOutPinML = "syncOut";
    const LTXC::Core::Resource mySduRsrc(UTL_GetInternalPinML(syncOutPinML).GetFilteredTesterBusResource());
    SEQ.DeleteAll();

    int numLoops = 200;



    {

        std::cout << "Record DelayMgrSeq3, revert_sequence_delay_fix=false, delay" << std::endl;
        LTXC::Cosmos::CpuTickTime seqRecStartTime1;

        SEQ.BeginRecording("DelayMgrSeq1");
        
        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        LTXC::Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(mySduRsrc.getFirstResourceItem().getRegisterBus());
        
        for (int loop = 0; loop < numLoops; loop++) {
            
            reg.write(LTXC::CPIN_ONLY::SEG1::CPIN::SEG_DIAG, 0x12345); 
            hwc.usDelay() |= reg.getTag(0x876).get();
            TIME.WaitForAllDelays();
            
            reg.write(LTXC::CPIN_ONLY::SEG1::CPIN::SEG_DIAG, 0x12345);      
            hwc.usDelay() |= reg.getTag(0x321).get();
            TIME.WaitForAllDelays();
            
            reg.write(LTXC::CPIN_ONLY::SEG1::CPIN::SEG_DIAG, 0x12345);      
            hwc.usDelay() |= reg.getTag(0x123).get();
            TIME.WaitForAllDelays();
        }

        SEQ.EndRecording();
        LTXC::Cosmos::CpuTickTime seqRecEndime1;
        double recTime1 = seqRecEndime1.time(seqRecStartTime1);
        cout << "Sequence Rec time " << recTime1/numLoops << endl;
        
    std::cout << " Sequence recorded " << std::endl;

    }
   
    double startTimeout(20.0);
    SEQ.SetTimeout(startTimeout);

    // run the sequence
    SEQ.Start("DelayMgrSeq1");

    // time the Sequencer run time the DataSequencer only contains delays 
    // so measuring the run time measures the delays.
    LTXC::Cosmos::CpuTickTime seqStartTime1;

    BoolS TimedOut = SEQ.Wait();
    CHECK_EQUAL(TimedOut, false);
    LTXC::Cosmos::CpuTickTime seqEndTime1;

    if (isDebug()) {
        std::cout << "----------------------------------------------" << std::endl;
        std::cout << "DataSequencer DelayMgrSeq1 contents = " << std::endl;
        UTL_DataSeqManager::getInstance().display();
        std::cout << "DataSequencer DelayMgrSeq1 End = " << std::endl;
        std::cout << "______________________________________________" << std::endl;
    }
    
    SEQ.Stop();


    double elapsedTime1 = seqEndTime1.time(seqStartTime1);
    cout << "Sequence run time = " << elapsedTime1 << endl;
    double expectedTime = ((0x876 +0x321 + 0x123)*1e-6)*numLoops;
    cout << "Expected time = " << expectedTime << endl;

    // This check is to make sure the delay has occured. If the delay did not occur
    // the elapsedTime1 will be much smaller than the expectedTime. I am using / 10
    // as a margin to make sure the working test passes on all CPUS.
    CHECK(elapsedTime1 > expectedTime / 10);

    std::cout << "End DelayManagerTests" << std::endl;

}
#endif













