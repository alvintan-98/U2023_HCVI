#include <Unison.h>

//#define TRACE_GDT_TEST

void GDT_TestFunction(const PinML& InputPins, const PinML& AuxPins, const PinML& DigitalPins)
{
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Entering GDT_TestFunction\n");
#endif
	
	static const char * testWaveformName1 = "MyInputWaveform (For COAX use)";
	static const char * testWaveformName2 = "MyInputWaveform (For DUT use)";
	static const char * testWaveformName3 = "MyAuxWaveform1 (For COAX use)";
	static const char * testWaveformName4 = "MyAuxWaveform2 (For DUT use)";
	static const char * testWaveformName5 = "MyAuxWaveform3 (For DUT use)";
	
	// Define three waveforms for testing
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Defining waveform \"%s\"...\n", testWaveformName1);
#endif
    DSP.DefineWaveform(testWaveformName1, InputPins);
    DSP.SetSamplesPerPoint(testWaveformName1, 1, DSP_MEASURE_SAMPLES);
   	DSP.SetUTPAveraging(testWaveformName1, 1);
    DSP.SetBandRejectFilter(testWaveformName1, DSP_FILTER_BYPASS);
   	DSP.SetFilter(testWaveformName1, DSP_FILTER_LOW_PASS, 20e6);     // Should resolve to 22MHz
    DSP.SetRange(testWaveformName1, 1.0);                           	// Must resolve to 1.25 volt for COAX usage
   	DSP.SetPoints(testWaveformName1, 250);
    DSP.SetSampleRate(testWaveformName1, 65e6);
    DSP.SetLoopCount(testWaveformName1, 1);
		
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Defining waveform \"%s\"...\n", testWaveformName2);
#endif
    DSP.DefineWaveform(testWaveformName2, InputPins);
    DSP.SetSamplesPerPoint(testWaveformName2, 8, DSP_MEASURE_SAMPLES);
   	DSP.SetUTPAveraging(testWaveformName2, 3);
    DSP.SetBandRejectFilter(testWaveformName2, DSP_FILTER_BAND_REJECT);
   	DSP.SetFilter(testWaveformName2, DSP_FILTER_LOW_PASS, 37e6);     // Should resolve to 40MHz
    DSP.SetRange(testWaveformName2, 3.15);                           // Should resolve to 3.5 volts
   	DSP.SetPoints(testWaveformName2, 100);
    DSP.SetSampleRate(testWaveformName2, 100e6);
    DSP.SetLoopCount(testWaveformName2, 5);
		
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Defining waveform \"%s\"...\n", testWaveformName3);
#endif
    DSP.DefineWaveform(testWaveformName3, AuxPins);
    DSP.SetSamplesPerPoint(testWaveformName3, 2, DSP_MEASURE_SAMPLES);
   	DSP.SetUTPAveraging(testWaveformName3, 5);
    DSP.SetBandRejectFilter(testWaveformName3, DSP_FILTER_BYPASS);
   	DSP.SetFilter(testWaveformName3, DSP_FILTER_LOW_PASS, 13e6);     // Should resolve to 22MHz
    DSP.SetRange(testWaveformName3, 1.05);                           // Must resolve to 1.25 volts for COAX usage
   	DSP.SetPoints(testWaveformName3, 400);
    DSP.SetSampleRate(testWaveformName3, 87e6);
    DSP.SetLoopCount(testWaveformName3, 10);
		
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Defining waveform \"%s\"...\n", testWaveformName4);
#endif
    DSP.DefineWaveform(testWaveformName4, AuxPins);
    DSP.SetSamplesPerPoint(testWaveformName4, 1, DSP_MEASURE_SAMPLES);
   	DSP.SetUTPAveraging(testWaveformName4, 6);
    DSP.SetBandRejectFilter(testWaveformName4, DSP_FILTER_BYPASS);
   	DSP.SetFilter(testWaveformName4, DSP_FILTER_LOW_PASS, 27e6);     // Should resolve to 28MHz
    DSP.SetRange(testWaveformName4, 2.35);                           // Should resolve to 2.5 volts
   	DSP.SetPoints(testWaveformName4, 250);
    DSP.SetSampleRate(testWaveformName4, 66.6e6);
    DSP.SetLoopCount(testWaveformName4, 10);
		
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Defining waveform \"%s\"...\n", testWaveformName5);
#endif
    DSP.DefineWaveform(testWaveformName5, AuxPins);
    DSP.SetSamplesPerPoint(testWaveformName5, 16, DSP_MEASURE_SAMPLES);
   	DSP.SetUTPAveraging(testWaveformName5, 8);
    DSP.SetBandRejectFilter(testWaveformName5, DSP_FILTER_BAND_REJECT);
   	DSP.SetFilter(testWaveformName5, DSP_FILTER_LOW_PASS, 36e6);     	// Should resolve to 40MHz
    DSP.SetRange(testWaveformName5, 4.55);                           // Should resolve to 5 volts
   	DSP.SetPoints(testWaveformName5, 1200);
    DSP.SetSampleRate(testWaveformName5, 93.9e6);
    DSP.SetLoopCount(testWaveformName5, 10);
		
	// Sync refs (you MUST first connect the sync ref lines from digital)
    DIGITAL.Connect(DigitalPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.ConnectSyncRefs(Pattern("MyPattern"));
	
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Modifying DSP instrument settings for InputPins...\n");
#endif
	
   	DSP.Connect(InputPins, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(DSP_MODE_DIFF_AC));
	DSP.ConnectTrigger(InputPins, DSP_TRIGGER_START, "MySyncRef", DSP_TRIGGER_RISING);
    DSP.EnableMarker(InputPins, DSPMarkerS(DSP_MARKER_1));
	DSP.EnableLowSamplingMode(InputPins);
   	DSP.SetClockSource(InputPins, DSPClockSourceS(DSP_CLOCK_DUT));
	FloatM1D	carrier1(InputPins.GetNumPins(), 20000000.0);
	FloatM1D	IF1(InputPins.GetNumPins(), 1000000.0);
	DSP.EnableDownconversionMode(InputPins, carrier1, IF1);
	DSP.SetResolution(InputPins, DSPResolutionS(DSP_RESOLUTION_HR));
	DSP.SetConfiguration(InputPins, DSPConfigS(DSP_CONFIG_NULL));
	DSP.SetOffsetMode(InputPins, DSP_OFFSET_INTERNAL);
	FloatM1D	offset1(InputPins.GetNumPins(), 1.23);
	DSP.SetCommonModeOffset(InputPins, offset1);
	
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Modifying DSP instrument settings for AuxPins...\n");
#endif
	
   	DSP.SetClockSource(AuxPins, DSPClockSourceS(DSP_CLOCK_EXTERNAL));
   	DSP.Connect(AuxPins, DSPConnectPathS(DSP_TO_DUT), DSPConnectModeS(DSP_MODE_SE));
	DSP.ConnectTrigger(AuxPins, DSP_TRIGGER_START, "MySyncRef", DSP_TRIGGER_RISING);
	DSP.EnableLowPrecisionMode(AuxPins);
	FloatM1D	carrier2(AuxPins.GetNumPins(), 18500000.0);
	FloatM1D	IF2(AuxPins.GetNumPins(), 700000.0);
	DSP.EnableDownconversionMode(AuxPins, carrier2, IF2);
	DSP.SetOffsetMode(AuxPins, DSP_OFFSET_GROUND);
	FloatM1D	offset2(AuxPins.GetNumPins(), 3.75);
	DSP.SetCommonModeOffset(AuxPins, offset2);
	
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Selecting waveform \"MyInputWaveform1\" and \"MyAuxWaveform2\"...\n");
#endif
    DSP.Select(testWaveformName1, InputPins);
    DSP.Select(testWaveformName4, InputPins);

#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Preparing waveform \"MyWaveform1\" and \"MyAuxWaveform2\"...\n");
#endif
    DSP.Prepare();
	
#ifdef TRACE_GDT_TEST
    printf("TRACE[GDT_TestFunction]=> Leaving GDT_TestFunction...\n");
#endif
}

