///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// TestSystemXLibHUT.cpp
//
// HUT for SystemX (requires real hardware, cannot be used with simulated tester)
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Include Files
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

using namespace std;

// StepTech Legacy IDrivers
//#include "IDrivers/IDrivers/IDriver.h"

//#define DEBUG_GDT

#ifdef DEBUG_GDT
extern void EV_BreakPoint(const char* breakPointName);
#else
#define EV_BreakPoint(str) 
#endif



#define   NUM_SAMPLES            (100)

FloatS    S   (double v1)                                   { FloatS    v;      v = v1;   return v; }

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

TEST(Sequence)                     
{
    cout << "##### Sequence ####################################################\n";

    BoolS    timedOut = false;
    
    PinML    oviPin = "OviPin";
    
    VI.Initialize(oviPin);
    
    SEQ.SetTimeout(5.0);
    CHECK(SEQ.GetTimeout() == S(5.0));
    
    Sites       savedSites = ActiveSites;

    for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter)
    {
        RunTime.SetActiveSites(*siter);

	cout << "---- site " << *siter << "\n";;
		VI.SetMeasureMethod  (MEASURE_SERIAL);
	SEQ.BeginRecording("Seq1_0");
	{
	    SEQ.QueueDelay  ("Wait1_0", 1.0);
	    VI.SetClampsI        (oviPin, 10 mA, -10 mA);
	    VI.ForceV            (oviPin, 1.0);
	    
	    VI.SetMeasureVRange  (oviPin, 1.25);
	    VI.SetMeasureSamples (oviPin, NUM_SAMPLES);
	    VI.SetMeasureDelay   (oviPin, 10.0e-6);
	    
	    SEQ.Wait        ("Wait1_0");
        
	    VI.StartMeasure      (oviPin, VI_MEASURE_V, VI_MEASURE_AVERAGE);
	}
	SEQ.EndRecording();
	EV_BreakPoint("defined seq1_0");

		VI.SetMeasureMethod  (MEASURE_SERIAL);
	SEQ.BeginRecording("Seq0_5");
	{
	    VI.SetClampsI        (oviPin, 10 mA, -10 mA);
	    VI.ForceV            (oviPin, 0.5);
        
	    VI.SetMeasureVRange  (oviPin, 1.25);
	    VI.SetMeasureSamples (oviPin, NUM_SAMPLES);
	    VI.SetMeasureDelay   (oviPin, 10.0e-6);
        
	    SEQ.Wait        (1.0);
	    
	    VI.StartMeasure      (oviPin, VI_MEASURE_V, VI_MEASURE_AVERAGE);
	}
	SEQ.EndRecording();
	EV_BreakPoint("defined seq0_5");
    
	FloatM1D SamplesAvg(oviPin.GetNumPins(), 0.0 V);
	FloatM2D Samples   (oviPin.GetNumPins(), NUM_SAMPLES, 0.0 V);
	FloatM2D simData   (oviPin.GetNumPins(), NUM_SAMPLES, 0.31415926 V);
	
	VI.Connect         (oviPin, VI_TO_DUT, VI_MODE_REMOTE);
	
	SEQ.Start("Seq1_0");
	timedOut = SEQ.Wait();
	if (timedOut) cout <<"sequence timed out\n";
	SEQ.Stop();
    
    
	VI.ReadMeasureAverage(oviPin, SamplesAvg, 0.321);
	CHECK_CLOSE(1.0, SamplesAvg, 0.1);
	
	VI.ClearMeasurements(oviPin);
	
	SEQ.Start("Seq0_5");
	timedOut = SEQ.Wait();
	if (timedOut) cout <<"sequence timed out\n";
	SEQ.Stop();
    
	VI.ReadMeasureAverage(oviPin, SamplesAvg, 0.123);
	CHECK_CLOSE(0.5, SamplesAvg, 0.1);
    
	//    VI.Disconnect(oviPin);
    
	SEQ.DeleteAll();
    
	EV_BreakPoint("delete all sequence");

	FloatS timeOutVal = SEQ.GetTimeout();
	CHECK(timeOutVal==5.0);
    }

    RunTime.SetActiveSites(savedSites);
}


TEST(SequenceWait)
{
    cout << "##### Sequence - Wait #############################################\n";

    BoolS    timedOut = false;
    
    PinML    oviPin = "OviPin";
    
    VI.Initialize(oviPin);
    
    Sites       savedSites = ActiveSites;

    for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter)
    {
        RunTime.SetActiveSites(*siter);

	cout << "---- site " << *siter << "\n";;
	SEQ.BeginRecording("Seq1");
	{
	    SEQ.Wait             (0.7);
	}
	SEQ.EndRecording();

	EV_BreakPoint("defined Seq1");

	SEQ.BeginRecording("Seq2");
	{
	    SEQ.QueueDelay       ("Wait0_7", 0.7);
	    SEQ.Wait             ("Wait0_7");
	}
	SEQ.EndRecording();

	EV_BreakPoint("defined Seq2");

	SEQ.SetTimeout(0.699);
	CHECK(SEQ.GetTimeout() == S(0.699));
    
	SEQ.Start("Seq1");
	printf("EXPECTED MSG => ");
	timedOut = SEQ.Wait();
	CHECK(timedOut == BoolS(true));  
	if (timedOut)
	{
	    SEQ.Stop();
	}
	
	SEQ.SetTimeout(0.701);
	CHECK(SEQ.GetTimeout() == S(0.701));
	
	SEQ.Start("Seq1");
	timedOut = SEQ.Wait();
	CHECK(timedOut == BoolS(false));  
	if (timedOut)
	{
	    SEQ.Stop();
	}
	
	SEQ.SetTimeout(0.699);
	CHECK(SEQ.GetTimeout() == S(0.699));
	
	SEQ.Start("Seq2");
	printf("EXPECTED MSG => ");
	timedOut = SEQ.Wait();
	CHECK(timedOut == BoolS(true));  
	if (timedOut)
	{
	    SEQ.Stop();
	}

	
	SEQ.SetTimeout(0.701);
	CHECK(SEQ.GetTimeout() == S(0.701));
	
	SEQ.Start("Seq1");
	timedOut = SEQ.Wait();
	CHECK(timedOut == BoolS(false));  
	if (timedOut)
	{
	    SEQ.Stop();
	}
    }

    SEQ.DeleteAll();

    RunTime.SetActiveSites(savedSites);   
}

TEST(SeqGetLastEvent)
{
    // OK in sim and tester
    cout << "##### Sequence GetLastEvent #######################################\n";

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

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

