///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// TestSystemXSyncRefLibHUT.cpp
//
// HUT for SystemX SyncRefs/Triggers(requires real hardware, cannot be used with simulated tester)
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Include Files
#include "testerbus/manager/TesterBusIf.h"
#include "UnisonDriver.h"
#include <utl_PinML.h>
#include <unit_test/LtxUtso.h>

// StepTech Legacy IDrivers
//#include "IDrivers/IDrivers/IDriver.h"

#define   NUM_SAMPLES            (100)


using namespace std;

namespace {

    bool PrepSyncTable(const char *Name)
    {
        bool ret = false;
        BaseSymbol *symb = TR_FindSymbol(Name);
	if (symb != NULL) 
	{
	    //          ev_RunTime.RegisterSyncRef((EVO_SyncReference *) symb);
            ret = ((EVO_SyncReference *) symb) -> Execute();
	}
	return ret;
    }
}


#ifdef DEBUG_GDT
extern void EV_BreakPoint(const char* breakPointName);
#else
#define EV_BreakPoint(str)
#endif

FloatS    S   (double v1)                                   { FloatS    v;      v = v1;   return v; }

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1555, 0, 0))); // no load board
}

TEST(Global)
{
    CHECK(PrepSyncTable("MySyncTable"));
}

#if 1
TEST(CpuTriggerOutMultiple)                     
{
    cout << "##### CPU Trigger OUT <Single DIGHSB measure x 4>\n";

    PinML trigOut2Pin = "TrigOut1";
    CHECK (trigOut2Pin.Valid());

    // SyncRefs connection
    SYS.ConnectSyncRef(trigOut2Pin, "SysTrigOut1ToDig1");
    PinML   digitizerPin = "DigitizerPin1";

    BoolM1D timedOut   (digitizerPin.GetNumPins(), true);
    BoolM1D notTimedOut(digitizerPin.GetNumPins(), false);

    // measure
    DSP.ConnectTrigger            (digitizerPin, DSP_TRIGGER_START, "SysTrigOut1ToDig1");
    DSP.Connect                   (digitizerPin, DSP_TO_DUT, DSP_MODE_SE);
    DSP.DisableLowSamplingMode    (digitizerPin);
    DSP.DisableDownconversionMode (digitizerPin);
    DSP.SetOffsetMode             (digitizerPin, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset       (digitizerPin, 0.0);              

    DSP.DefineWaveform        ("MeasureWave", digitizerPin);
    DSP.SetLoopCount          ("MeasureWave", 1);
    DSP.SetSampleRate         ("MeasureWave", 50e6);
    DSP.SetPoints             ("MeasureWave", 16);
    DSP.SetFilter             ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange              ("MeasureWave", 1.0);
    DSP.Select                ("MeasureWave", digitizerPin);
    DSP.Prepare               ();

    for (int idx=0; idx<4; idx++)
    {
	DSP.Start                 (digitizerPin);

	// should time out here; no trigger
	DSP.SetTimeout(1.0);
	CHECK(DSP.Wait(digitizerPin) == timedOut);

	// force a trigger
	SYS.GenerateTrigger(trigOut2Pin);
	TIME.Wait(0.5);

	// should NOT time out; trigger was forced in previous stmt
	BoolM1D waitStatus = DSP.Wait(digitizerPin);
	CHECK(waitStatus == notTimedOut);
	
	// read the digitized data
	if (waitStatus == notTimedOut);
	{
	    // Read the waveform 
	    FloatM2D simData(digitizerPin.GetNumPins(), 16);
	    FloatM2D waveData(digitizerPin.GetNumPins(), 16);
	    simData  = -0.1234;
	    waveData =  0.1234;
	    DSP.ReadWaveform("MeasureWave", digitizerPin, waveData, simData);

	    for (utl_IPinMLIter iter = utl_PinML::GetInternal(digitizerPin)->GetInternalPinML().Begin(); !iter.End(); iter++)
	    {
		const FloatS1D& data1     = waveData[(*iter).GetSite()][(*iter).GetPinIndex()];
		float           avgVal    = MATH.Average(data1);
		
		CHECK_CLOSE( 0.0, fabs(avgVal), 0.005 );
	    }
	}

	DSP.Stop(digitizerPin);
    }

    SYS.DisconnectSyncRef(trigOut2Pin);
}
#endif

#if 1
TEST(TriggerOutFromSequence)                     
{
   
    cout << "##### SEQ Trigger OUT <from a sequence>\n";

    PinML trigOutPin = "TrigOut1";
    CHECK(trigOutPin.Valid());

    BoolM1D simBoolM1D(trigOutPin.GetNumPins());

    // SyncRefs connection
    SYS.ConnectSyncRef(trigOutPin, "SysTrigOut1ToDig1", SYNC_REF_SOURCE_SEQUENCE);

    // define a sequence to generate trigger
    SEQ.SetTimeout(0.999);
    SEQ.BeginRecording("SeqGenTrig");
        SEQ.Wait(0.5);
        SYS.GenerateTrigger  (trigOutPin);
    SEQ.EndRecording();

#if 0  // use ovi
    PinML oviPin     = "OviPin";
    CHECK(oviPin.Valid());

    VI.Initialize(oviPin);    

    FloatM1D forceVal(oviPin.GetNumPins(), 1.0);

    // SyncRef connection
    VI.ConnectMeasureTrigger(oviPin, VI_TRIGGER_START, "SysTrigOut1ToDig1");

    BoolM1D timedOut   (oviPin.GetNumPins(), true);
    BoolM1D notTimedOut(oviPin.GetNumPins(), false);

    VI.ForceV            (oviPin, forceVal);
    VI.SetClampsI        (oviPin, 5e-6, -5e-6);
    VI.SetMeasureSamples (oviPin, NUM_SAMPLES);
    VI.SetMeasureDelay   (oviPin, 10.0e-6);
    VI.Gate              (oviPin, VI_GATE_ON);
    VI.StartMeasure      (oviPin, VI_MEASURE_V, VI_MEASURE_AVERAGE);

    VI.SetTimeout    (1.0);

    // waiting for trigger; should time out here
    cout << "---Trigger has NOT happen yet; EXPECT 'Timeout while waiting for FIFO count ...' msg\n";
    CHECK(VI.Wait(oviPin) == timedOut);
    cout << "---Expected error message displayed\n";
    
    // generate trigger
    cout << "Triggered using CPUTrigger; TIMEOUT should NOT occur\n";
#if 1
    SEQ.Start("SeqGenTrig");
    SEQ.Wait();
    SEQ.Stop();
#else
    SYS.GenerateTrigger(trigOutPin);
#endif
    

    // forced a trigger; should NOT time out
    VI.SetTimeout(NUM_SAMPLES * 10.0e-6 * 2.0);
    CHECK(VI.Wait(oviPin) == notTimedOut);

    VI.ClearMeasurements(oviPin);
    
    FloatM1D SamplesAvg(oviPin.GetNumPins(), 0.0 V);
    VI.ReadMeasureAverage(oviPin, SamplesAvg, 0.321);
    CHECK_CLOSE (forceVal, SamplesAvg, forceVal*0.1);

#else   // use dighsb 

    PinML   digitizerPin = "DigitizerPin1";

    BoolM1D timedOut   (digitizerPin.GetNumPins(), true);
    BoolM1D notTimedOut(digitizerPin.GetNumPins(), false);

    // measure
    DSP.ConnectTrigger            (digitizerPin, DSP_TRIGGER_START, "SysTrigOut1ToDig1");
    DSP.Connect                   (digitizerPin, DSP_TO_DUT, DSP_MODE_SE);
    DSP.DisableLowSamplingMode    (digitizerPin);
    DSP.DisableDownconversionMode (digitizerPin);
    DSP.SetOffsetMode             (digitizerPin, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset       (digitizerPin, 0.0);              

    DSP.DefineWaveform        ("MeasureWave", digitizerPin);
    DSP.SetSampleRate         ("MeasureWave", 100e6);
    DSP.SetPoints             ("MeasureWave", 1046);
    DSP.SetFilter             ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange              ("MeasureWave", 1.0);
    DSP.Select                ("MeasureWave", digitizerPin);

    DSP.Prepare               ();
    DSP.Start                 (digitizerPin);

    // should time out here; no trigger
    DSP.SetTimeout(1.0);
    CHECK(DSP.Wait(digitizerPin) == timedOut);

    // force a trigger
    //    SYS.GenerateTrigger(trigOutPin);
    SEQ.Start("SeqGenTrig");
    SEQ.Wait();
    SEQ.Stop();

    // should NOT time out; trigger was forced in previous stmt
    BoolM1D waitStatus = DSP.Wait(digitizerPin);
    CHECK(waitStatus == notTimedOut);

    if ( waitStatus == notTimedOut )
    {
        // Read the waveform 
        FloatM2D simData(digitizerPin.GetNumPins(), 10000);
	FloatM2D waveData(digitizerPin.GetNumPins(), 10000);
	simData  = 0.0;
	waveData = 0.0;
	DSP.ReadWaveform("MeasureWave", digitizerPin, waveData, simData); 
    }

    SYS.DisconnectSyncRef(trigOutPin);
    return;

#endif

}
#endif



#if 1
TEST(TriggerIn)                     
{
    cout << "##### CPU Trigger IN  <from awghsb-marker>\n";

    PinML trigInPin    = "TrigIn1";
    PinML awghsbPin    = "AwghsbPins";
    PinML dighsbPin    = "DigitizerPin1";

    BoolM1D simBoolM1D   (trigInPin.GetNumPins(), false);
    BoolM1D TRIGGERED    (trigInPin.GetNumPins(), true);
    BoolM1D NOT_TRIGGERED(trigInPin.GetNumPins(), false);

    CHECK( trigInPin.Valid() );
    CHECK( awghsbPin.Valid() );

    DSP.DeleteAllWaveforms();

    DSP.Initialize(awghsbPin);
    DSP.Initialize(dighsbPin);

    // generate trigger using the awghsb marker
    // set up awghsb
    DSP.SetOffsetMode     (awghsbPin, DSP_OFFSET_GROUND);

    DSP.DefineRampWaveform("Wave", awghsbPin, -1.0, 1.0, 4096);
    DSP.LoadWaveform      ("Wave");

    DSP.SetSampleRate     ("Wave", 30e6);
    DSP.SetRange          ("Wave", 1.0);
    DSP.SetLoopCount      ("Wave", 0);

    UnsignedM2D           markerData(awghsbPin.GetNumPins(), 1);
    for (utl_IPinMLIter iter = utl_PinML::GetInternal(awghsbPin)->GetInternalPinML().Begin(); !iter.End(); iter++)
      markerData[(*iter).GetSite()][(*iter).GetPinIndex()][0] = 1;
    DSP.LoadMarkers       ("Wave", awghsbPin, markerData, BoolS(false));

#if 0
    DSP.Connect           (awghsbPin, DSP_TO_DUT, DSP_MODE_SE);   
#endif

    DSP.Select            ("Wave", awghsbPin);  
    DSP.Prepare           ();

    // connect syncrefs
    SYS.ConnectSyncRef(trigInPin,  "Awg1ToSysTrigIn1");

    // make sure ReadTriggerState() returns 'false' after ClearTrigger()
    SYS.ClearTrigger(trigInPin);
    CHECK(SYS.ReadTriggerState(trigInPin, simBoolM1D) == NOT_TRIGGERED);

    DSP.ConnectTrigger(awghsbPin,  DSP_TRIGGER_MARKER_1, "Awg1ToSysTrigIn1");

    DSP.Start             (awghsbPin);  
    EV_BreakPoint("AWG started in TEST:TriggerIn");

#if 0   // enble to verify that awghsb is running
    // set up dighsb
    DSP.DisableLowSamplingMode     (dighsbPin);
    DSP.DefineWaveform             ("msr_wfm", dighsbPin);
    DSP.SetSampleRate              ("msr_wfm", 75e6);
    DSP.SetPoints                  ("msr_wfm", 4096);
    DSP.SetFilter                  ("msr_wfm", DSP_FILTER_BYPASS, 0.0e6);
    DSP.SetRange                   ("msr_wfm", 2.0);

    DSP.SetOffsetMode              (dighsbPin, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset        (dighsbPin, 0.0); 

    SYS.Connect (awghsbPin, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE,
		 dighsbPin, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE);

    DSP.Select("msr_wfm", dighsbPin);
    DSP.Prepare();

    // Start the digitizer and wait for capture to finish
    TIME.Wait(0.5);
    DSP.SetTimeout(1);
    DSP.Start(dighsbPin);
    BoolM1D timeoutM1D = DSP.Wait(dighsbPin);

    CHECK_EQUAL ( BoolM1D(dighsbPin.GetNumPins(), false), timeoutM1D );

    if ( timeoutM1D == BoolM1D(dighsbPin.GetNumPins(), false) )
    {

        FloatM2D  simData (dighsbPin.GetNumPins(), 4096);
	FloatM2D  waveData(dighsbPin.GetNumPins(), 4096);
	DSP.ReadWaveform("msr_wfm", dighsbPin, waveData, simData);
    
	for (utl_IPinMLIter iter = utl_PinML::GetInternal(dighsbPin)->GetInternalPinML().Begin(); !iter.End(); iter++)
	{
	    const FloatS1D& data1     = waveData[(*iter).GetSite()][(*iter).GetPinIndex()];
	    float           minVal    = MATH.Min(data1);
	    float           maxVal    = MATH.Max(data1);

	    printf("======== min %f   max %f\n", minVal, maxVal);
	}
    }
#endif

    // Read TriggerState() after awghsb Marker; make sure it returns 'true'
    TIME.Wait(0.1);
    CHECK_EQUAL(BoolM1D(trigInPin.GetNumPins(), true), SYS.ReadTriggerState(trigInPin, simBoolM1D));

    // clear trigger status and read again should return 'true' - awghsb is still producing marker
    SYS.ClearTrigger(trigInPin);
    TIME.Wait(0.1);
    CHECK_EQUAL(BoolM1D(trigInPin.GetNumPins(), true), SYS.ReadTriggerState(trigInPin, simBoolM1D));

    // clear trigger status and read again should return 'true' - awghsb is still producing marker
    SYS.ClearTrigger(trigInPin);
    TIME.Wait(0.1);
    CHECK_EQUAL(BoolM1D(trigInPin.GetNumPins(), true), SYS.ReadTriggerState(trigInPin, simBoolM1D));

    // clear trigger status and read again should return 'true' - awghsb is still producing marker
    SYS.ClearTrigger(trigInPin);
    TIME.Wait(0.1);
    CHECK_EQUAL(BoolM1D(trigInPin.GetNumPins(), true), SYS.ReadTriggerState(trigInPin, simBoolM1D));

    // no more awghsb markers
    DSP.Stop(awghsbPin);

    // clear trigger status
    SYS.ClearTrigger(trigInPin);

    // Read TriggerState() after ClearTrigger(); make sure it returns 'false'
    CHECK_EQUAL(BoolM1D(trigInPin.GetNumPins(), false), SYS.ReadTriggerState(trigInPin, simBoolM1D));

    SYS.DisconnectSyncRef(trigInPin);

    DSP.DisconnectTrigger(awghsbPin, DSP_TRIGGER_MARKER_1);
    DSP.Disconnect(awghsbPin, DSP_TO_DUT);

    DSP.DeleteAllWaveforms();

    return;
}
#endif


#if 1
TEST(TriggerIntoSequence)                     
{
    cout << "##### SEQ Trigger IN  <to a Sequence>\n";

    PinM  trigInPin    = "TrigIn1";
    PinML awghsbPin    = "AwghsbPins";
    PinML dighsbPin    = "DigitizerPin1";

    int  num_pin = PinML(trigInPin).GetNumPins();

    BoolM1D simBoolM1D   (num_pin, false);
    BoolM1D TRIGGERED    (num_pin, true);
    BoolM1D NOT_TRIGGERED(num_pin, false);

    CHECK( trigInPin.Valid() );
    CHECK( awghsbPin.Valid() );

    DSP.Initialize(awghsbPin);
    DSP.Initialize(dighsbPin);

    // connect syncrefs
    SYS.ConnectSyncRef(trigInPin,  "Awg1ToSysTrigIn1");

    // make sure ReadTriggerState() returns 'false' after ClearTrigger()
    SYS.ClearTrigger(trigInPin);
    CHECK(SYS.ReadTriggerState(trigInPin, simBoolM1D) == NOT_TRIGGERED);

    SEQ.SetTimeout(0.9);
    SEQ.BeginRecording("SeqWaitForTrig");
         SEQ.Wait(0.1);
         SEQ.WaitForTrigger  (trigInPin);
    SEQ.EndRecording();

    SEQ.Start             ("SeqWaitForTrig");    

    // SEQ should have timed out
    printf("Expected TIMEOUT message => ");
    CHECK(SEQ.Wait() == BoolS(true));     

    SEQ.Stop();

    // trigger should have not occured
    CHECK(SYS.ReadTriggerState(trigInPin, simBoolM1D) == NOT_TRIGGERED);

    // generate trigger using the awghsb marker
    // set up awghsb
    DSP.SetOffsetMode     (awghsbPin, DSP_OFFSET_GROUND);

    DSP.DefineRampWaveform("Wave", awghsbPin, -1.0, 1.0, 4096);
    DSP.LoadWaveform      ("Wave");

    DSP.SetSampleRate     ("Wave", 10e6);
    DSP.SetRange          ("Wave", 1.0);
    DSP.SetLoopCount      ("Wave", 0);

    UnsignedM2D           markerData(awghsbPin.GetNumPins(), 1);
    for (utl_IPinMLIter iter = utl_PinML::GetInternal(awghsbPin)->GetInternalPinML().Begin(); !iter.End(); iter++)
	markerData[(*iter).GetSite()][(*iter).GetPinIndex()][0] = 100;

    DSP.LoadMarkers       ("Wave", awghsbPin, markerData, BoolS(false));
    DSP.Connect           (awghsbPin, DSP_TO_DUT, DSP_MODE_SE);   

    DSP.Select            ("Wave", awghsbPin);  
    DSP.Prepare           ();

    DSP.ConnectTrigger    (awghsbPin, DSP_TRIGGER_MARKER_1, "Awg1ToSysTrigIn1");

    DSP.Start             (awghsbPin);  

    SYS.ClearTrigger      (trigInPin);
    SEQ.Start             ("SeqWaitForTrig");    

    // SEQ should not timed out
    CHECK(SEQ.Wait() == BoolS(false));     

    SEQ.Stop();

    // trigger should have occurred
    CHECK_EQUAL(BoolM1D(num_pin, true), SYS.ReadTriggerState(trigInPin, simBoolM1D));

    DSP.Stop(awghsbPin);

    // clear trigger status
    SYS.ClearTrigger(trigInPin);

    // Read TriggerState() after ClearTrigger(); make sure it returns 'false'
    CHECK(SYS.ReadTriggerState(trigInPin, simBoolM1D) == NOT_TRIGGERED);

    SYS.DisconnectSyncRef(trigInPin);
    DSP.Disconnect(awghsbPin, DSP_TO_DUT);

    return;
}
#endif

TEST(FX1SendSsba)
{
    cout << "##### Trigger IN  to SSBA\n";
    UnitTestSetupObjects setupObjects("DPatternSetup", "basicLevel", "DpinSsbaTrigger");
    PinML oviPin("OviPin1");
    PinML DutTrigPin("DUT_TRIGGER");
    PinML DPinP("P00"), DPinN("P01"), DPins;
    DPins += DPinP;
    DPins += DPinN;

    DIGITAL.Connect(DPins,DIGITAL_DCL_TO_DUT);

    VI.SetMeasureVRange(oviPin, 5_V);
    VI.SetClampsV(oviPin, 5_V, 0_V);
    VI.Connect(oviPin, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceV(oviPin, 0_V);
    VI.Gate(oviPin, VI_GATE_ON);
    VI.ForceV(oviPin, 1_V);

    VI.ConnectMeasureTrigger(oviPin,VI_TRIGGER_START,"DPIN_TRIG");
    SYS.ConnectSyncRef(DutTrigPin, "DPIN_TRIG");  // Trigger from DUT board
    //  Arm the Measurement HERE
    VI.ClearMeasurements(oviPin);
    VI.StartMeasure(oviPin, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    
    TIME.Wait(100_ms);

    DIGITAL.StartPattern("DPattern");  // send digital signal P00/P01 to SSBA input

    CHECK_EQUAL(true, VI.Wait(oviPin).AnyEqual(false));

    DIGITAL.AbortPattern();
    DIGITAL.Disconnect(DPins, DIGITAL_DCL_TO_DUT);

    // Negative test
    VI.SetMeasureVRange(oviPin, 5_V);
    VI.SetClampsV(oviPin, 5_V, 0_V);
    VI.Connect(oviPin, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceV(oviPin, 0_V);
    VI.Gate(oviPin, VI_GATE_ON);
    VI.ForceV(oviPin, 1_V);

    VI.ConnectMeasureTrigger(oviPin,VI_TRIGGER_START,"DPIN_TRIG");
    SYS.ConnectSyncRef(DutTrigPin, "DPIN_TRIG");  // Trigger from DUT board
    //  Arm the Measurement HERE
    VI.ClearMeasurements(oviPin);
    VI.StartMeasure(oviPin, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    
    TIME.Wait(100_ms);

    DIGITAL.StartPattern("DPattern");  // send digital signal P00/P01 to SSBA input

    cout << "Expected TIMEOUT message => ";
    CHECK_EQUAL(false, VI.Wait(oviPin).AnyEqual(false));

    VI.ForceV(oviPin, 0_V);

    // Disconnect
    VI.Disconnect(oviPin);    

    SYS.DisconnectSyncRef(DutTrigPin);

    VI.DisconnectMeasureTrigger(oviPin, VI_TRIGGER_START);
}

TEST(SsbaSendFX1)
{
    cout << "##### Trigger OUT  from SSBA\n";

    UnitTestSetupObjects syncRefPatternSetupAndLevels("DPatternSetup", "basicLevel", "SsbaDpinTrigger");
    PinML TrigPin("TrigOut1");
    PinML DutTrigPin("DUT_TRIGGER");
    PinML DPinP("P00"), DPinN("P01"), DPins;
    DPins += DPinP;
    DPins += DPinN;

    DIGITAL.Connect(DPins,DIGITAL_DCL_TO_DUT);

    // Connect
    TMU.Connect(DPins,TMU_DIGITAL_TO_DUT);
    SYS.ConnectSyncRef(TrigPin, "SSBA_TRIG", SYNC_REF_SOURCE_CPU);  // CPU Trigger pin
    
    TMU.SetTriggerTimeDelay(DPins, 1_ms);
    TMU.SetTriggerEventDelay(DPins,2);
    TMU.SetTrigger(DPins, TrigPin, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);   // x-series SYNCREF
    TMU.SetTimeout(0.5);

    DIGITAL.StartPattern("DPattern");

    for(unsigned int j=0; j < DPins.GetNumPins(); j++) {
        TMU.SetPulseWidthMeasure(DPins[j], TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 1);
        TMU.Start (DPins[j]);
        SYS.GenerateTrigger(TrigPin);  // CPU Trigger
        CHECK_EQUAL(true, TMU.Wait(DPins[j]).AnyEqual(false));
    } // per pin

    DIGITAL.AbortPattern();

    // Disconnect
    DIGITAL.Disconnect(DPins, DIGITAL_DCL_TO_DUT);
    TMU.Disconnect(DPins);
    SYS.DisconnectSyncRef(TrigPin);
}

TEST(SyncRefSimilarSrcDstPins)
{
    cout << "##### Trigger Similar SyncRef Source/Destination Pins\n";
    // Test SYS.ConnectSyncRef() and SYS.GenerateTrigger() by connecting different
    // SyncRefs with similar source pin but different destination pin (SPR187799).

    // trigger lines:
    //  SYSTRIGOUT1 >--bckpln line 1 --> @DIG_1_AP
    //  SYSTRIGOUT1 >--bckpln line 2 --> @DIG_2_AP
    //  SYSTRIGOUT2 >--bckpln line 3 --> @DIG_2_AP

    UnitTestSetupObjects setupObjects("MySyncTable");
    CHECK_EQUAL(true, setupObjects.Valid());

    PinML trigOut1("TrigOut1");
    PinML trigOut2("TrigOut2");
    PinML digitizerPin1("DigitizerPin1");
    PinML digitizerPin2("DigitizerPin2");
    PinML digitizerPins(digitizerPin1);
    digitizerPins += digitizerPin2;

    for (int i=0; i<2; ++i) {
        DSP.ConnectTrigger            (digitizerPin1, DSP_TRIGGER_START, "SysTrigOut1ToDig1");
        //DSP.ConnectTrigger            (digitizerPin2, DSP_TRIGGER_START, "SysTrigOut1ToDig2"); // TODO - false triggering on DSP pin, see SPR188068 - uncomment this line
        DSP.Connect                   (digitizerPins, DSP_TO_DUT, DSP_MODE_SE);
        DSP.DisableLowSamplingMode    (digitizerPins);
        DSP.DisableDownconversionMode (digitizerPins);
        DSP.SetOffsetMode             (digitizerPins, DSP_OFFSET_GROUND);
        DSP.SetCommonModeOffset       (digitizerPins, 0.0);              
        DSP.SetTimeout(0.1);

        DSP.DefineWaveform("MeasureWave", digitizerPins);
        DSP.SetLoopCount  ("MeasureWave", 1);
        DSP.SetSampleRate ("MeasureWave", 50e6);
        DSP.SetPoints     ("MeasureWave", 16);
        DSP.SetFilter     ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
        DSP.SetRange      ("MeasureWave", 1.0);
        DSP.Select        ("MeasureWave", digitizerPins);
        DSP.Prepare       ();

        // test SYSTRIGOUT_1 -> DIG_1_AP
        SYS.ConnectSyncRef(trigOut1, "SysTrigOut1ToDig1");
        DSP.Start(digitizerPins);
        CHECK_EQUAL(true, DSP.Wait(digitizerPins));

        SYS.GenerateTrigger(trigOut1); // SYSTRIGOUT_1 -> DIG_1_AP
        TIME.Wait(0.01);
        CHECK_EQUAL(false, DSP.Wait(digitizerPin1));
        CHECK_EQUAL(true, DSP.Wait(digitizerPin2));
        
        DSP.Stop(digitizerPins);

        // test SYSTRIGOUT_1 -> DIG_2_AP
        SYS.ConnectSyncRef(trigOut1, "SysTrigOut1ToDig2");
        DSP.ConnectTrigger(digitizerPin2, DSP_TRIGGER_START, "SysTrigOut1ToDig2"); // TODO - false triggering on DSP pin, see SPR188068 - comment out this line
        DSP.Start(digitizerPins);
        CHECK_EQUAL(true, DSP.Wait(digitizerPins));

        SYS.GenerateTrigger(trigOut1); // SYSTRIGOUT_1 -> DIG_2_AP
        TIME.Wait(0.01);
        CHECK_EQUAL(true, DSP.Wait(digitizerPin1));
        CHECK_EQUAL(false, DSP.Wait(digitizerPin2));
        
        DSP.Stop(digitizerPins);

        // test SYSTRIGOUT_2 -> DIG_2_AP
        SYS.ConnectSyncRef(trigOut2, "SysTrigOut2ToDig2");
        DSP.ConnectTrigger(digitizerPin2, DSP_TRIGGER_START, "SysTrigOut2ToDig2");
        DSP.Start(digitizerPins);
        CHECK_EQUAL(true, DSP.Wait(digitizerPins));

        SYS.GenerateTrigger(trigOut1); // SYSTRIGOUT_1 -> no destination (DIG_2_AP reconnected to SYSTRIGOUT_2)
        TIME.Wait(0.01);
        CHECK_EQUAL(true, DSP.Wait(digitizerPins));

        SYS.GenerateTrigger(trigOut2); // SYSTRIGOUT_2 -> DIG_2_AP
        TIME.Wait(0.01);
        CHECK_EQUAL(true, DSP.Wait(digitizerPin1));
        CHECK_EQUAL(false, DSP.Wait(digitizerPin2));

        DSP.Stop(digitizerPins);

        DSP.DisconnectTrigger(digitizerPins, DSP_TRIGGER_START);
        SYS.DisconnectSyncRef(trigOut1);
        SYS.DisconnectSyncRef(trigOut2);
    }
}
