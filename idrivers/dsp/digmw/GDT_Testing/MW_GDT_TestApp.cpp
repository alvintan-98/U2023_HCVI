#include <Unison.h>

//#define TRACE_GDT_TEST

void GDT_TestFunction(const PinML& MwDigPins, const PinML& MwAwgPins, const PinML& DigitalPins)
{
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Entering GDT_TestFunction\n");
#endif
	
	static const char * digWaveform1 = "MyDigWaveform1";
	static const char * digWaveform2 = "MyDigWaveform2";
	static const char * awgWaveform1 = "MyAwgWaveform1";
	static const char * awgWaveform2 = "MyAwgWaveform2";
	static const char * awgWaveform3 = "MyAwgWaveform3";
	
	// Define DIGMW waveforms for testing
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Defining waveform \"%s\"...\n", digWaveform1);
#endif
    DSP.DefineWaveform(digWaveform1, MwDigPins);
    DSP.SetSamplesPerPoint(digWaveform1, 1, DSP_MEASURE_SAMPLES);
   	DSP.SetUTPAveraging(digWaveform1, 1);
    DSP.SetBandRejectFilter(digWaveform1, DSP_FILTER_BYPASS);
   	DSP.SetFilter(digWaveform1, DSP_FILTER_LOW_PASS, 20e3); 
    DSP.SetRange(digWaveform1, 1.0);
   	DSP.SetPoints(digWaveform1, 250);
    DSP.SetSampleRate(digWaveform1, 1.5e6);
    DSP.SetLoopCount(digWaveform1, 1);
		
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Defining waveform \"%s\"...\n", digWaveform2);
#endif
    DSP.DefineWaveform(digWaveform2, MwDigPins);
    DSP.SetSamplesPerPoint(digWaveform2, 8, DSP_MEASURE_SAMPLES);
   	DSP.SetUTPAveraging(digWaveform2, 3);
    DSP.SetBandRejectFilter(digWaveform2, DSP_FILTER_BAND_REJECT);
   	DSP.SetFilter(digWaveform2, DSP_FILTER_LOW_PASS, 13.4e3);     
    DSP.SetRange(digWaveform2, 3.15);                           
   	DSP.SetPoints(digWaveform2, 100);
    DSP.SetSampleRate(digWaveform2, 1e6);
    DSP.SetLoopCount(digWaveform2, 5);
	
	// Define AWGMW waveforms for testing	
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Defining waveform \"%s\"...\n", awgWaveform1);
#endif
    DSP.DefineWaveform(awgWaveform1, MwAwgPins);
    DSP.SetSamplesPerPoint(awgWaveform1, 2, DSP_MEASURE_SAMPLES);
   	DSP.SetUTPAveraging(awgWaveform1, 5);
    DSP.SetBandRejectFilter(awgWaveform1, DSP_FILTER_BYPASS);
   	DSP.SetFilter(awgWaveform1, DSP_FILTER_LOW_PASS, 13e3);     
    DSP.SetRange(awgWaveform1, 1.05);                           
   	DSP.SetPoints(awgWaveform1, 400);
    DSP.SetSampleRate(awgWaveform1, 2.23e6);
    DSP.SetLoopCount(awgWaveform1, 10);
	
	// We must load the waveform (and data) prior to selecting or preparing for any AWG instrument
	FloatS1D	pattern1 = UTL_MATH::SineFrequency(FloatS(2.23e6), UnsignedS(400), FloatS(0.025), FloatS(500.0e3));
	DSP.LoadWaveform(awgWaveform1, FloatM1D(pattern1));
		
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Defining waveform \"%s\"...\n", awgWaveform2);
#endif
    DSP.DefineWaveform(awgWaveform2, MwAwgPins);
    DSP.SetSamplesPerPoint(awgWaveform2, 1, DSP_MEASURE_SAMPLES);
   	DSP.SetUTPAveraging(awgWaveform2, 1);
    DSP.SetBandRejectFilter(awgWaveform2, DSP_FILTER_BYPASS);
   	DSP.SetFilter(awgWaveform2, DSP_FILTER_LOW_PASS, 1.27e3);     
    DSP.SetRange(awgWaveform2, 1.35);                           
   	DSP.SetPoints(awgWaveform2, 250);
    DSP.SetSampleRate(awgWaveform2, 666.6e3);
    DSP.SetLoopCount(awgWaveform2, 10);
	
	// We must load the waveform (and data) prior to selecting or preparing for any AWG instrument
	FloatS1D	pattern2 = UTL_MATH::SineFrequency(FloatS(666.6e3), UnsignedS(250), FloatS(0.025), FloatS(100.0e3));
	DSP.LoadWaveform(awgWaveform2, FloatM1D(pattern2));
		
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Defining waveform \"%s\"...\n", awgWaveform3);
#endif
    DSP.DefineWaveform(awgWaveform3, MwAwgPins);
    DSP.SetSamplesPerPoint(awgWaveform3, 16, DSP_MEASURE_SAMPLES);
   	DSP.SetUTPAveraging(awgWaveform3, 8);
    DSP.SetBandRejectFilter(awgWaveform3, DSP_FILTER_BAND_REJECT);
   	DSP.SetFilter(awgWaveform3, DSP_FILTER_LOW_PASS, 9.75e3);   
    DSP.SetRange(awgWaveform3, 0.85);                          
   	DSP.SetPoints(awgWaveform3, 1200);
    DSP.SetSampleRate(awgWaveform3, 939.9e3);
    DSP.SetLoopCount(awgWaveform3, 10);
	
	// We must load the waveform (and data) prior to selecting or preparing for any AWG instrument
	FloatS1D	pattern3 = UTL_MATH::SineFrequency(FloatS(939.9e3), UnsignedS(1200), FloatS(0.025), FloatS(185.0e3));
	DSP.LoadWaveform(awgWaveform3, FloatM1D(pattern3));
	
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Connecting SyncRefs\n");
#endif
		
	// Sync refs (you MUST first connect the sync ref lines from digital)
    DIGITAL.Connect(DigitalPins, DIGITAL_DCL_TO_DUT);
	
    // IMPORTANT: Following line is commented out until Diamond ConnectSyncRefs is working.
	// This is a known problem at this time (1-13-2010)
	// DIGITAL.ConnectSyncRefs(Pattern("MyPattern"));
	
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Modifying DSP instrument settings for MwDigPins...\n");
#endif
	
   	DSP.Connect(MwDigPins, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(DSP_MODE_DIFF));
	DSP.ConnectDUTTrigger(MwDigPins, DSP_TRIGGER_START, DSP_TRIGGER_LOW);
	DSP.SetResolution(MwDigPins, DSPResolutionS(DSP_RESOLUTION_HR));
	DSP.EnableLowSamplingMode(MwDigPins);
   	DSP.SetClockSource(MwDigPins, DSPClockSourceS(DSP_CLOCK_INTERNAL));
   	DSP.SetClockReference(MwDigPins, DSPClockRefS(DSP_CLOCK_REF_DDS1));
	DSP.SetOffsetMode(MwDigPins, DSP_OFFSET_GROUND);
	
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Modifying DSP instrument settings for MwAwgPins...\n");
#endif
	
   	DSP.Connect(MwAwgPins, DSPConnectPathS(DSP_LOOPBACK), DSPConnectModeS(DSP_MODE_SE));
    // IMPORTANT: Following line is commented out until Diamond ConnectSyncRefs is working.
	// DSP.ConnectTrigger(MwAwgPins, DSP_TRIGGER_START, "MySyncRef", DSP_TRIGGER_FALLING);
	DSP.SetResolution(MwAwgPins, DSPResolutionS(DSP_RESOLUTION_HS));
   	DSP.SetClockSource(MwAwgPins, DSPClockSourceS(DSP_CLOCK_INTERNAL));
   	DSP.SetClockReference(MwAwgPins, DSPClockRefS(DSP_CLOCK_REF_DDS2));
	
	DSP.SetOffsetMode(MwAwgPins, DSP_OFFSET_DUT);
	FloatM1D	offset2(MwAwgPins.GetNumPins(), 0.25);
	DSP.SetCommonModeOffset(MwAwgPins, offset2);
	DSP.SetOffsetMode(MwAwgPins, DSP_OFFSET_GROUND);
	
	DSP.SetDUTImpedance(MwAwgPins, 50.0);
	
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Selecting and preparing waveforms \"%s\" and \"%s\"...\n", digWaveform1, awgWaveform2);
#endif

    DSP.Select(digWaveform1, MwDigPins);
    DSP.Select(awgWaveform2, MwAwgPins);
    DSP.Prepare();
	
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Leaving GDT_TestFunction...\n");
#endif
}

