//-------------------------------------------------------------------------------
// TestAwghsbLibHUT.cpp
//-------------------------------------------------------------------------------
// 2009-03-03 jfulco
//-------------------------------------------------------------------------------


//-------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <math.h>
#include "UnisonDriver.h"
#include <utl_PinML.h>
#include <unit_test/LtxUtso.h>

//
#include "IDriver.h"
#include "AwgHsb/AwgHsbIDriver.h"
//#include "IDrivers/Core/MathLib/MathLib.h"
#include "fftw/signalGeneration.h"
#include "fftw/dspFunctions.h"

// StepTech Legacy IDrivers


//

#define RUN_TEST_1     // SineWaveforms
#define RUN_TEST_1_1   // Ramp
#define RUN_TEST_1_2   // CommonModeOffset (before prepare)
#define RUN_TEST_1_3   // CommonModeOffset (after prepare - on the fly)
#define RUN_TEST_2     // sequences (SWG ONLY)
#define RUN_TEST_3     // sequencer flag (SWG ONLY)
#define RUN_TEST_4     // upconversion (SWG & AWGHSB_BL3 ONLY)
#define RUN_TEST_5     // sync test  
#define RUN_TEST_7     // staticDC test 
//#define RUN_TEST_8     // LoadWaveform() with EnableInterpolationMode(TRUE) test (aka ExtendedMode)
#define RUN_TEST_9     // Stop() hold last value  (SWG & AWGHSB_BL3 ONLY)
#define RUN_TEST_10    // SetStaticDCOutputOnStop()   (SWG & AWGHSB_BL3 ONLY)
#define RUN_TEST_11    // SPR 159757

#if 0
// may need to enable these marker tests once syncref/marker implementation stablizes 
//#define RUN_TEST_6   // marker test           -- is tested in TestSystemXSyncRefHUT.ut
#endif

//#define RUN_TEST_GDT  // just used for GDT testing

#ifdef RUN_TEST_GDT  // just used for GDT testing
extern void EV_BreakPoint(const char* breakPointName);
#else
#define EV_BreakPoint(str) 
#endif


//#define DEBUG_TEST

#define NUM_POINTS  (10000)

#define USE_ANALOG_BUS

namespace {

  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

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


// Externs
extern double *UTL_GetInternalMemory(FloatM2D &var, int &num_elements);
extern const double *UTL_GetInternalMemory(const FloatM2D &var, int &num_elements);
extern double *UTL_GetInternalMemory(FloatS1D &var, int &num_elements);
extern const double *UTL_GetInternalMemory(const FloatS1D &var, int &num_elements);

//-------------------------------------------------------------------------------
// SUPPORT
//-------------------------------------------------------------------------------
FloatS    S   (double v1)                                   { FloatS    v;      v = v1;                                                                                 return v; }
UnsignedS S   (int v1)                                      { UnsignedS v;      v = v1;                                                                                 return v; }

StringS1D S1D (const char* v1)                              { StringS1D v(1);   v[0] = v1;                                                                              return v; }
StringS1D S1D (const char* v1, const char* v2)              { StringS1D v(2);   v[0] = v1;            v[1] = v2;                                                        return v; }
FloatM    M   (double v1, double v2)                        { FloatM    v;      v[SITE_1] = v1;       v[SITE_2] = v2;                                                   return v; }
BoolM1D   M1D (bool   v1, bool   v2)                        { BoolM1D   v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }
FloatM1D  M1D (double v1, double v2)                        { FloatM1D  v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }
FloatM1D  M1D (double v1, double v2, double v3, double v4)  { FloatM1D  v(2);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    v[SITE_1][1] = v3;    v[SITE_2][1] = v4;    return v; }

UnsignedM1D M1D (unsigned int v1, unsigned int v2)          { UnsignedM1D v(1); v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }


template <typename E> EnumS<E>    ES    (E v1)                    { EnumS<E>    v;    v = v1;                                                                     return v; }
template <typename E> EnumM<E>    EM    (E v1, E v2)              { EnumM<E>    v;    v[SITE_1] = v1; v[SITE_2] = v2;                                             return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2)              { EnumM1D<E>  v(1); v[SITE_1][0] = v1; v[SITE_2][0] = v2;                                       return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2, E v3, E v4)  { EnumM1D<E>  v(2); v[SITE_1][0] = v1; v[SITE_2][0] = v2; v[SITE_1][1] = v3; v[SITE_2][1] = v4; return v; }

BoolS HSBSWG = FALSE;

//-------------------------------------------------------------------------------
// TESTS
//-------------------------------------------------------------------------------
PinML awghsbPinML;
PinML dighsbPinML;



FloatM2D DigitizerStart(const PinML& InputPins, const StringS& WaveformName,
                        const UnsignedS& NumSamples, const FloatS& SampleRate, 
			const FloatS& Range, 
			DSPOffsetModeS cmMode, FloatS cmOffset,
			bool useDownconversion,
			bool useAnalogBus)
{
    // Resolve the number of samples...it's 2x if we are using downconversion
    int numSamples = (useDownconversion ? (unsigned)NumSamples * 2 : (unsigned)NumSamples);

    DSP.Initialize(InputPins);

    // Define a waveform to contain the digitized input signal
    DSP.DisableLowSamplingMode     (InputPins);
    DSP.DefineWaveform             (WaveformName, InputPins);
    DSP.SetSampleRate              (WaveformName, SampleRate);
    DSP.SetPoints                  (WaveformName, numSamples);
    DSP.SetFilter                  (WaveformName, DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange                   (WaveformName, Range);

    if (cmMode == DSP_OFFSET_GROUND)
    {
        DSP.SetOffsetMode          (InputPins, DSP_OFFSET_GROUND);
	DSP.SetCommonModeOffset    (InputPins, 0.0); 
    }
    else if (cmMode == DSP_OFFSET_INTERNAL)
    {
        DSP.SetOffsetMode          (InputPins, DSP_OFFSET_INTERNAL);
	DSP.SetCommonModeOffset    (InputPins, cmOffset);
    }


    DSP.Connect                (InputPins, DSP_TO_DUT, DSP_MODE_SE);

    if (useAnalogBus)
    {
      DSP.Disconnect(awghsbPinML, DSP_TO_DUT);
      DSP.Disconnect(InputPins,   DSP_TO_DUT);
      SYS.Connect (awghsbPinML, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE,
		   InputPins,   SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE);
    }


    // Select and prepare waveform
    DSP.Select(WaveformName, InputPins);
    DSP.Prepare();

    // A delay of at least 50 uS is needed for hardware to settle, why I don't know, but it's needed
    StiIDriver::WaitmSec(100);

    // Start the digitizer and wait for capture to finish
    DSP.SetTimeout(((float)numSamples/(float)SampleRate) * 2);
    DSP.Start(InputPins);
    DSP.Wait(InputPins);

    // Read the waveform
    FloatM2D simData(InputPins.GetNumPins(), numSamples);
    FloatM2D waveData(InputPins.GetNumPins(), numSamples);
    DSP.ReadWaveform(WaveformName, InputPins, waveData, simData);

    if (useAnalogBus)
    {
      SYS.Disconnect (awghsbPinML, InputPins);
    }

    return waveData;
}

BoolS InventoryUnitPresent(StringS InstrumentName )
{
	BoolS		slotValid( false );
	for ( int	slot = 0; slot < 256; slot++ )
	{
		StringS1D	hwType = SYS.GetHardwareType( slot, slotValid );
		if ( slotValid )
		{
			for ( int type = 0; type < hwType.GetSize(); ++type )
			{
				if (hwType[ type ] == InstrumentName)	// if there are multiple types 
				{
					return true;
				}
			}
		}
	}
    return false;
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1505, 0, 100) +  // CCTEST
                                             UT_LoadBoard(974, 1555, 0, 100))); // SQA_xUT
}

//--------------------------------------------------------------------------------
// Board Type Selection Test will not run an pass on anything besides SWGHSB
//--------------------------------------------------------------------------------

TEST(Boardtype)
{
   
   //This HUT only runs completely on the SWG Instrument, if SWG is not present
   //dont execute any tests and notify user of problem
   
   UnsignedS Brdpin(1);
   
   StringS TesterType = SYS.GetTestHeadType();
   
   if (TesterType == "DMDx") {
			if ( InventoryUnitPresent( "SWGHSB" ) )
			{
                HSBSWG = BoolS(TRUE); 
                printf("#### SWGHSB PRESENT ALL TESTS WILL RUN ############################\n");
             } else {
                printf("#### No Testing Performed SWGHSB not detected in system ###########\n");
                printf("#### AWGHSB HUT Reguires SWGHSB Instrument ########################\n");
                CHECK (HSBSWG == BoolS(TRUE));
             }  
   } else {
#if 0
             Brdpin = 27; // X-series configuration for loadboard with specific slot
#else
             Brdpin = 74; // X-series configuration for loadboard with specific slot
#endif
			 BoolS	slotValid( false );
			 StringS1D	hwType = SYS.GetHardwareType( Brdpin, slotValid ); 

             if (slotValid && (hwType[ 0 ] == "SWGHSB" ) ) {
                HSBSWG = BoolS(TRUE); 
                printf("#### SWGHSB PRESENT ALL TESTS WILL RUN ############################\n");
             } else {
                printf("#### No Testing Performed SWGHSB not detected in System ###########\n");
                printf("#### AWGHSB HUT Reguires SWGHSB Instrument ########################\n");
                CHECK (HSBSWG == BoolS(TRUE));
             }
      
   }
   

}


//-------------------------------------------------------------------------------
// Prepare sync table
//-------------------------------------------------------------------------------
TEST(PrepSyncTable)
{
    
   if (HSBSWG){  
    
    // display test
    printf("##### PrepSyncTable ###############################################\n");

    CHECK(PrepSyncTable("MySyncTable"));
    
   }
    
}

//-------------------------------------------------------------------------------
// PINS
//-------------------------------------------------------------------------------
TEST(Pins)
{
   
   if (HSBSWG){ 
    
    // display test
    printf("##### Pins ########################################################\n");

    dighsbPinML = "dighsbPin";
    CHECK(dighsbPinML.Valid());

    awghsbPinML = "awghsbPin";
    CHECK(awghsbPinML.Valid());
    
   } 
}




#ifdef RUN_TEST_1

//-------------------------------------------------------------------------------
// Waveforms
//-------------------------------------------------------------------------------
TEST(SineWaveform)
{

   if (HSBSWG){ 

    printf("##### SineWaveforms ###############################################\n");

    DSP.Initialize( awghsbPinML );

    // test data structure
    struct TEST
    {
        double            amplitude;
        double            toneFrequency;
        signed int              numPoints;
        double            range;
        double            offset;
        DSP_FILTER_TYPE   filterType;
        double            peak;
        const char*       description;
    }

    //           src   Tone   num             
    //           amp   Freq   Pts    range    offset      filter            peak    description                                                    100MOhms    50Ohm   SineGen(internally)
    //			                                       
    test[] = { //{ 1.0,   10e6,   8,   0.1563,    0.0,   DSP_FILTER_LOW_PASS, 0.1563,"Source Range = 0.15625V 100%" },                     // 10MHz 0.541V        1V     0.550V
	       { 1.0,    1e6,  48,   0.25,      0.0,   DSP_FILTER_BYPASS,   0.25,  "Source Range = 0.25V    100%" },                     //  1MHz     1V        2V         1V
	       { 1.0,    1e6,  40,   0.5,       0.0,   DSP_FILTER_LOW_PASS, 0.5,   "Source Range = 0.5V     100%" },                     //  1MHz     2V        4V         2V
	       { 1.0,    1e6,  32,   1.0,       0.0,   DSP_FILTER_LOW_PASS, 1.0,   "Source Range = 1.0V     100%" },                     //  1MHz     4V        8V         4V
	       { 1.0,    1e6,  24,   2.0,       0.0,   DSP_FILTER_LOW_PASS, 2.0,   "Source Range = 2.0V     100%" },                     //  1MHz     8V                   8V
	       { 0.5,    1e6,  16,   2.0,       0.0,   DSP_FILTER_LOW_PASS, 1.0,   "Source Range = 2.0V      50%" },                     //  1MHz     4V                   4V
	       { 0.25,   1e5,  48,   2.0,       0.0,   DSP_FILTER_BYPASS,   0.5,   "Source Range = 2.0V      25%" },                     //100KHz     2V                   2V
	       { 0.2,    1e5,  40,   2.0,       0.0,   DSP_FILTER_BYPASS,   0.4,   "Source Range = 2.0V      20%" },                     //100KHz   1.7V                 1.6V  
	       { 0.1,    1e5,  32,   2.0,       0.0,   DSP_FILTER_BYPASS,   0.2,   "Source Range = 2.0V      10%" },                     //100KHz 0.800V               0.830V
	       { 0.5,    1e5,  16,   0.1563,    0.0,   DSP_FILTER_BYPASS,   0.078, "Source Range = 0.15625V  50%" },                     //100KHz 0.325V    0.675V     0.324V
             };

    short tests = sizeof(test) / sizeof(TEST);

    // loop tests
    for (short i = 0; i < tests ; i++)
    {
        // awghsb waveform

        DSP.DefineSineWaveform ("SourceWave", awghsbPinML, test[i].amplitude, 0.0, test[i].toneFrequency, test[i].offset, test[i].numPoints);
        DSP.SetLoopCount       ("SourceWave", 0);
        DSP.SetRange           ("SourceWave", test[i].range);
        DSP.SetFilter          ("SourceWave", test[i].filterType, 50.0e6);
        DSP.LoadWaveform       ("SourceWave");

        // sample rate is calculated using toneFreq*numPoints in the waveform manager
        FloatM1D srcSampleRate = DSP.GetSampleRate("SourceWave", awghsbPinML);
	
	DSP.SetOffsetMode       (awghsbPinML, DSP_OFFSET_GROUND);
        
        DSP.Connect  (awghsbPinML, DSP_TO_DUT, DSP_MODE_SE);
	DSP.SetGain  (awghsbPinML, 1.0, DSP_DIGITAL_GAIN);
	DSP.SetGain  (awghsbPinML, 1.0, DSP_ANALOG_GAIN);

        DSP.Select   ("SourceWave", awghsbPinML);
        DSP.Prepare  ();
        DSP.Start    (awghsbPinML);

	// wait for delay to start
	(UTL_DELAY_MANAGER::GetDelayManager())->Wait(100e-3);

	EV_BreakPoint("use scope to verify source");

	unsigned msrSamples = 10000;
        double   msrSampleRate = test[i].toneFrequency * test[i].numPoints * 2;

	FloatM2D waveData =  DigitizerStart(dighsbPinML, StringS("MeasureWave"), 
					    UnsignedS(msrSamples), FloatS(msrSampleRate), FloatS(test[i].range),       // waveform info
					    DSPOffsetModeS(DSP_OFFSET_GROUND), FloatS(0.0),                            // common Mode offset
					    false,                                                                     // down conversion
					    false);                                                                    // use analog bus

	DSP.Stop(awghsbPinML);
	DSP.Stop(dighsbPinML);
	
	DSP.DeleteAllWaveforms();
	DSP.DeleteAllSequences();


	// check results
	printf("----- %s\n", test[i].description);

	float minVal=0;
	float maxVal=0;

	for (utl_IPinMLIter iter = utl_PinML::GetInternal(dighsbPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
	{
	    int             pinIndex  = (*iter).GetPinIndex();
	    SITE            siteIndex = (*iter).GetSite();
	    const FloatS1D& data1     = waveData[siteIndex][pinIndex];
	    float           minVal    = MATH.Min(data1);
	    float           maxVal    = MATH.Max(data1);
	    FloatS1D        magfft    = MATH.MagFFT(data1);

	    double     binWidth = msrSampleRate/msrSamples;
	    unsigned   bin      = (unsigned)(floor((test[i].toneFrequency/binWidth)));
        
	    // Find the total magnitude of the signal and then determine the average magnitude of the signal. 
	    float 	totalMagnitude = 0.0, maxMagnitude = 0.0; 
#ifdef DEBUG_TEST
	    int		maxMagIndex = 0; 
#endif

	    for (int idx=0; idx<magfft.GetSize(); idx++)  
	    { 
	        float	mag = magfft[idx]; 
		totalMagnitude += mag; 
		if (mag > maxMagnitude) 
		{ 
		    maxMagnitude = mag; 
#ifdef DEBUG_TEST
		    maxMagIndex = idx; 
#endif
		} 
	    } 

	    float  averageMagnitude = totalMagnitude / msrSamples;
            bool   toneDetected = ( ((double)magfft[bin]/(double)averageMagnitude) > 900 ) ? true : false;

#ifdef DEBUG_TEST
	    unsigned dataSize = data1.GetSize();
	    float    debugData[dataSize];
            for (int idx=0; idx<dataSize; idx++)
	    {
	        debugData[idx]=(float)data1[idx];
	    }

            printf("minVal=%f  maxVal=%f\n", minVal, maxVal);
	    printf("sampleRate=%f  samples=%d  binWidth=%f\n", msrSampleRate, msrSamples, binWidth);
	    printf("bin=%d  magfft[%d]=%f\n", bin, bin, magfft[bin]);
	    printf("max fft=%f at %d \n", maxMagnitude, maxMagIndex);
	    printf("average magfft=%f\n", averageMagnitude);
	    printf("noise to signal ratio = %f\n", (double)magfft[bin]/(double)averageMagnitude);
	    printf("\n");
#endif
	    // check min, max and frequency of the captured data
	    CHECK_CLOSE( -test[i].peak, minVal, (0.2*(test[i].peak)));
	    CHECK_CLOSE(  test[i].peak, maxVal, (0.2*(test[i].peak)));
            CHECK      ( toneDetected == true );
	}

	// delete waveform
	DSP.Stop(awghsbPinML);
	DSP.Disconnect(awghsbPinML, DSP_TO_DUT);
	DSP.Disconnect(dighsbPinML, DSP_TO_DUT);
	DSP.DeleteAllWaveforms();
	DSP.DeleteAllSequences();
	
    }
    
  }  
}
#endif  // TEST_1

#ifdef RUN_TEST_1_1    
TEST(Ramp)
{

  if (HSBSWG){ 

    printf("##### RampWaveforms  ##############################################\n");

    DSP.Initialize( awghsbPinML );

    // test data structure
    struct TEST
    {
        double            start;
        double            stop;
        signed int              numPoints;
        double            sampleRate;
        const char*       description;
    }

    //            start   stop   
    //            level   level  Points   sampleRate  description
    //			                                       
    test[] = { {   -1.0,   1.0,   1000,     200e6,     "Ramp -1.0V to 1.0V"   },
	       {   -0.5,   0.5,   1000,     100e6,     "Ramp -0.5V to 0.5V"   },
             };

    short tests = sizeof(test) / sizeof(TEST);

    // loop tests
    for (short i = 0; i < tests ; i++)
    {
        // awghsb waveform

        DSP.DefineRampWaveform ("Ramp", awghsbPinML, test[i].start, test[i].stop, test[i].numPoints);
        DSP.SetLoopCount       ("Ramp", 0);
        DSP.SetRange           ("Ramp", 1.0);
        DSP.SetFilter          ("Ramp", DSP_FILTER_BYPASS, 0.0);
        DSP.LoadWaveform       ("Ramp");

	DSP.SetSampleRate      ("Ramp", test[i].sampleRate);
	
	DSP.SetOffsetMode       (awghsbPinML, DSP_OFFSET_GROUND);
        
        DSP.Connect  (awghsbPinML, DSP_TO_DUT, DSP_MODE_SE);
	DSP.SetGain  (awghsbPinML, 1.0, DSP_DIGITAL_GAIN);
	DSP.SetGain  (awghsbPinML, 1.0, DSP_ANALOG_GAIN);

        DSP.Select   ("Ramp", awghsbPinML);
        DSP.Prepare  ();
        DSP.Start    (awghsbPinML);

	// wait for delay to start
	(UTL_DELAY_MANAGER::GetDelayManager())->Wait(100e-3);

	//EV_BreakPoint("use scope to verify source");

	unsigned msrSamples = 10000;
        double   msrSampleRate = 100.0e6;

	FloatM2D waveData =  DigitizerStart(dighsbPinML, StringS("MeasureWave"), 
					    UnsignedS(msrSamples), FloatS(msrSampleRate), FloatS(1.0), 
					    DSPOffsetModeS(DSP_OFFSET_GROUND), FloatS(0.0),    // common Mode offset
					    false,
					    false);                                            // do not use analog bus

	DSP.Stop(awghsbPinML);
	DSP.Stop(dighsbPinML);
	
	DSP.DeleteAllWaveforms();
	DSP.DeleteAllSequences();


	// check results
	printf("----- %s\n", test[i].description);

	float minVal=0;
	float maxVal=0;

	for (utl_IPinMLIter iter = utl_PinML::GetInternal(dighsbPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
	{
	    int             pinIndex  = (*iter).GetPinIndex();
	    SITE            siteIndex = (*iter).GetSite();
	    const FloatS1D& data1     = waveData[siteIndex][pinIndex];
	    float           minVal    = MATH.Min(data1);
	    float           maxVal    = MATH.Max(data1);
	    float           avgVal    = MATH.Average(data1);
	    FloatS1D        magfft    = MATH.MagFFT(data1);

	    double          toneFrequency = test[i].sampleRate/test[i].numPoints;
	    double          binWidth      = msrSampleRate/msrSamples;
	    unsigned        bin           = (unsigned)(floor(toneFrequency/binWidth));
        
	    // Find the total magnitude of the signal and then determine the average magnitude of the signal. 
	    float 	totalMagnitude = 0.0, maxMagnitude = 0.0; 
#ifdef DEBUG_TEST
	    int		maxMagIndex = 0; 
#endif

	    for (int idx=0; idx<magfft.GetSize(); idx++)  
	    { 
	        float	mag = magfft[idx]; 
		totalMagnitude += mag; 
		if (mag > maxMagnitude) 
		{ 
		    maxMagnitude = mag; 
#ifdef DEBUG_TEST
		    maxMagIndex = idx; 
#endif
		} 
	    } 

	    float  averageMagnitude = totalMagnitude / msrSamples;
	    bool   toneDetected = ( ((double)magfft[bin]/(double)averageMagnitude) > 900 ) ? true : false;

#ifdef DEBUG_TEST
	    unsigned dataSize = data1.GetSize();
	    float    debugData[dataSize];
            for (int idx=0; idx<dataSize; idx++)
	    {
	        debugData[idx]=(float)data1[idx];
	    }

            printf("minVal=%f  maxVal=%f  avg=%f\n", minVal, maxVal, avgVal);
	    printf("sampleRate=%f  samples=%d  binWidth=%f\n", msrSampleRate, msrSamples, binWidth);
	    printf("bin=%d  magfft[%d]=%f\n", bin, bin, magfft[bin]);
	    printf("max fft=%f at %d \n", maxMagnitude, maxMagIndex);
	    printf("average magfft=%f\n", averageMagnitude);
	    printf("noise to signal ratio = %f\n", (double)magfft[bin]/(double)averageMagnitude);
#endif
	    // check min, max and frequency of the captured data
	    CHECK_CLOSE ( test[i].start, minVal, (0.2*fabs(test[i].start)+0.2) );
	    CHECK_CLOSE ( test[i].stop,  maxVal, (0.2*fabs(test[i].stop) +0.2) );
	    CHECK       ( toneDetected == true                        );
	}

	// delete waveform
	DSP.Stop(awghsbPinML);
	DSP.Disconnect(awghsbPinML, DSP_TO_DUT);
	DSP.Disconnect(dighsbPinML, DSP_TO_DUT);
	DSP.DeleteAllWaveforms();
	DSP.DeleteAllSequences();
	
    }
  }
}
#endif  // TEST_1_1

#ifdef RUN_TEST_1_2
TEST(CommonModeOffset)
{

   if (HSBSWG){ 
   
    printf("##### CommonModeOffset  ###########################################\n");

    DSP.Initialize( awghsbPinML );

    // test data structure
    struct TEST
    {
        double            offset;
        DSP_OFFSET_MODE   mode;
        const char*       description;
    }

    //               
    //           offset           mode           description
    //			                                       
    test[] = { {  0.0,     DSP_OFFSET_INTERNAL,  "offset INTERNAL  0.0"  },
	       {  1.0,     DSP_OFFSET_INTERNAL,  "offset INTERNAL  1.0"  },
	       { -1.0,     DSP_OFFSET_INTERNAL,  "offset INTERNAL -1.0"  },
             };

    short tests = sizeof(test) / sizeof(TEST);

    // loop tests
    for (short i = 0; i < tests ; i++)
    {
        DSP.DefineRampWaveform ("Ramp", awghsbPinML, -0.5, 0.5, 1000);
	DSP.SetLoopCount       ("Ramp", 0);
	DSP.SetRange           ("Ramp", 1.0);
	DSP.SetFilter          ("Ramp", DSP_FILTER_BYPASS, 0.0);
	DSP.LoadWaveform       ("Ramp");
	
	DSP.SetSampleRate      ("Ramp", 100.0e6);

        DSP.SetOffsetMode       (awghsbPinML, test[i].mode);
	DSP.SetCommonModeOffset (awghsbPinML, test[i].offset);

	DSP.Connect  (awghsbPinML, DSP_TO_DUT, DSP_MODE_SE);	
	DSP.SetGain  (awghsbPinML, 1.0, DSP_DIGITAL_GAIN);
	DSP.SetGain  (awghsbPinML, 1.0, DSP_ANALOG_GAIN);

	DSP.Select   ("Ramp", awghsbPinML);
	DSP.Prepare  ();
	DSP.Start    (awghsbPinML);

	// wait for delay to start
	(UTL_DELAY_MANAGER::GetDelayManager())->Wait(100e-3);

	printf("----- %s\n", test[i].description);
	//	EV_BreakPoint("use scope to verify source");

	unsigned msrSamples = 10000;
        double   msrSampleRate = 100.0e6;

#if 0
	FloatM2D waveData =  DigitizerStart(dighsbPinML, StringS("MeasureWave"), 
					    UnsignedS(msrSamples), FloatS(msrSampleRate), FloatS(2.5),
					    DSPOffsetModeS(DSP_OFFSET_GROUND), FloatS(0.0),   // common Mode offset
					    false,
					    false);                         // do not use anaglog bus
#else
        DSP.Initialize (dighsbPinML);
        DSP.DisableLowSamplingMode     (dighsbPinML);
        DSP.DefineWaveform             ("MeasureWave", dighsbPinML);
        DSP.SetSampleRate              ("MeasureWave", msrSampleRate);
        DSP.SetPoints                  ("MeasureWave", msrSamples);
        DSP.SetFilter                  ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
        DSP.SetRange                   ("MeasureWave", 2.5);
        
        DSP.Connect                (dighsbPinML, DSP_TO_DUT, DSP_MODE_SE);	
        DSP.SetOffsetMode          (dighsbPinML, DSP_OFFSET_GROUND);
        DSP.SetCommonModeOffset    (dighsbPinML, 0.0); 
	// Select and prepare waveform
	DSP.Select   ("MeasureWave", dighsbPinML);
	DSP.Prepare();

	// wait for delay to start
	(UTL_DELAY_MANAGER::GetDelayManager())->Wait(100.0e-3);

	// Start the digitizer and wait for capture to finish
	DSP.SetTimeout(((float)msrSamples/(float)msrSampleRate) * 2);
	DSP.Start(dighsbPinML);
	DSP.Wait (dighsbPinML);

	// Read the waveform
	FloatM2D simData(dighsbPinML.GetNumPins(), msrSamples);
	FloatM2D waveData(dighsbPinML.GetNumPins(), msrSamples);
	DSP.ReadWaveform("MeasureWave", dighsbPinML, waveData, simData);
#endif       
	DSP.Stop(awghsbPinML);
	DSP.Stop(dighsbPinML);
	
	DSP.DeleteAllWaveforms();
	DSP.DeleteAllSequences();

	float minVal=0;
	float maxVal=0;

	for (utl_IPinMLIter iter = utl_PinML::GetInternal(dighsbPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
	{
	    int             pinIndex  = (*iter).GetPinIndex();
	    SITE            siteIndex = (*iter).GetSite();
	    const FloatS1D& data1     = waveData[siteIndex][pinIndex];
	    float           minVal    = MATH.Min(data1);
	    float           maxVal    = MATH.Max(data1);
	    float           avgVal    = MATH.Average(data1);

#ifdef DEBUG_TEST
	    //	    unsigned dataSize = data1.GetSize();
	    //	    float    debugData[dataSize];
	    //            for (int idx=0; idx<dataSize; idx++)
	    //	    {
	    //	        debugData[idx]=(float)data1[idx];
	    //	    }
            printf("minVal=%f  maxVal=%f  avg=%f\n", minVal, maxVal, avgVal);
#endif

	    // check min, max and frequency of the captured data
	    CHECK_CLOSE ( -0.5+test[i].offset, minVal, (0.3*fabs(0.5+test[i].offset)) );
	    CHECK_CLOSE (  0.5+test[i].offset, maxVal, (0.3*fabs(0.5+test[i].offset)) );
	}

	// delete waveform
	DSP.Stop(awghsbPinML);
	DSP.Disconnect(awghsbPinML, DSP_TO_DUT);
	DSP.Disconnect(dighsbPinML, DSP_TO_DUT);

	//	EV_BreakPoint("here");   // <----------------------------------- break here to view the waveform

    }

  }
}
#endif  //RUN_TEST_1_2


#ifdef RUN_TEST_1_3

TEST(CommonModeOffset2)
{

   if (HSBSWG){ 

    printf("##### CommonModeOffset2  ##########################################\n");

    DSP.Initialize( awghsbPinML );

    // test data structure
    struct TEST
    {
        double            offset;
        DSP_OFFSET_MODE   mode;
        const char*       description;
    }

    //               
    //           offset           mode           description
    //			                                       
    test[] = { {  0.0,     DSP_OFFSET_INTERNAL,  "offset INTERNAL  0.0"  },
	       {  1.0,     DSP_OFFSET_INTERNAL,  "offset INTERNAL  1.0"  },
	       { -1.0,     DSP_OFFSET_INTERNAL,  "offset INTERNAL -1.0"  },
             };

    short tests = sizeof(test) / sizeof(TEST);

    DSP.DefineRampWaveform ("Ramp", awghsbPinML, -0.5, 0.5, 1000);
    DSP.SetLoopCount       ("Ramp", 0);
    DSP.SetRange           ("Ramp", 1.0);
    DSP.SetFilter          ("Ramp", DSP_FILTER_BYPASS, 0.0);
    DSP.LoadWaveform       ("Ramp");
    
    DSP.SetSampleRate      ("Ramp", 100.0e6);
	
    DSP.Connect             (awghsbPinML, DSP_TO_DUT, DSP_MODE_SE);	
    DSP.SetOffsetMode       (awghsbPinML, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset (awghsbPinML, 0.0);

    DSP.SetGain  (awghsbPinML, 1.0, DSP_DIGITAL_GAIN);
    DSP.SetGain  (awghsbPinML, 1.0, DSP_ANALOG_GAIN);

    DSP.Select   ("Ramp", awghsbPinML);
    DSP.Prepare  ();
    DSP.Start    (awghsbPinML);

    // wait for delay to start
    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100e-3);


    unsigned msrSamples = 10000;
    double   msrSampleRate = 100.0e6;

    DSP.DisableLowSamplingMode     (dighsbPinML);
    DSP.DefineWaveform             ("MeasureWave", dighsbPinML);
    DSP.SetSampleRate              ("MeasureWave", msrSampleRate);
    DSP.SetPoints                  ("MeasureWave", msrSamples);
    DSP.SetFilter                  ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange                   ("MeasureWave", 2.5);
    
    DSP.Connect                (dighsbPinML, DSP_TO_DUT, DSP_MODE_SE);	
    DSP.SetOffsetMode          (dighsbPinML, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset    (dighsbPinML, 0.0); 
    
    // loop tests
    for (short i = 0; i < tests ; i++)
    {
	printf("----- %s\n", test[i].description);
	//EV_BreakPoint("use scope to verify source");

	// change awghsb offset 
	DSP.SetOffsetMode       (awghsbPinML, test[i].mode);
	DSP.SetCommonModeOffset (awghsbPinML, test[i].offset);

	// Select and prepare waveform
	DSP.Select   ("MeasureWave", dighsbPinML);
	DSP.Prepare();

	// wait for delay to start
	(UTL_DELAY_MANAGER::GetDelayManager())->Wait(100.0e-3);

	// Start the digitizer and wait for capture to finish
	DSP.SetTimeout(((float)msrSamples/(float)msrSampleRate) * 2);
	DSP.Start(dighsbPinML);
	DSP.Wait (dighsbPinML);

	// Read the waveform
	FloatM2D simData(dighsbPinML.GetNumPins(), msrSamples);
	FloatM2D waveData(dighsbPinML.GetNumPins(), msrSamples);
	DSP.ReadWaveform("MeasureWave", dighsbPinML, waveData, simData);
       
	DSP.Stop(dighsbPinML);
	
	float minVal=0;
	float maxVal=0;

	for (utl_IPinMLIter iter = utl_PinML::GetInternal(dighsbPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
	{
	    int             pinIndex  = (*iter).GetPinIndex();
	    SITE            siteIndex = (*iter).GetSite();
	    const FloatS1D& data1     = waveData[siteIndex][pinIndex];
	    float           minVal    = MATH.Min(data1);
	    float           maxVal    = MATH.Max(data1);
	    float           avgVal    = MATH.Average(data1);

#ifdef DEBUG_TEST
	    //	    unsigned dataSize = data1.GetSize();
	    //	    float    debugData[dataSize];
	    //            for (int idx=0; idx<dataSize; idx++)
	    //	    {
	    //	        debugData[idx]=(float)data1[idx];
	    //	    }
            printf("minVal=%f  maxVal=%f  avg=%f\n", minVal, maxVal, avgVal);
#endif

	    // check min, max and frequency of the captured data
	    CHECK_CLOSE ( -0.5+test[i].offset, minVal, (0.3*fabs(0.5+test[i].offset)) );
	    CHECK_CLOSE (  0.5+test[i].offset, maxVal, (0.3*fabs(0.5+test[i].offset)) );
	}


    }

  }
}

#endif  // RUN_TEST_1_3



#ifdef RUN_TEST_2
//------------------------------------------------------------------------------
// Sequence
//------------------------------------------------------------------------------
TEST(Sequence)
{

  if (HSBSWG) {    


    struct DSPSequenceSetupStruct WaveletSetup;

    DSP.Initialize(awghsbPinML);
    DSP.DeleteAllWaveforms();
    DSP.DeleteAllSequences();
    
    // display test
    printf("##### Sequence ####################################################\n");
    
    // sequencer flags are not set
    UnsignedM1D seqFlags = DSP.ReadAllSequencerFlags(awghsbPinML);
    CHECK(seqFlags == UnsignedM1D(awghsbPinML.GetNumPins(),0x00000000));

    // define sequence
    DSP.DefineSequence("Seq1", awghsbPinML);
    DSP.DefineSineWaveform("Wave", awghsbPinML, 0.2, 0.0, 200.0E6, 0.0, 1000);
    DSP.DefineRampWaveform("Ramp1", awghsbPinML, -1.0, -1.0, 1000);
    DSP.DefineRampWaveform("Ramp2", awghsbPinML, 1.0, 1.0, 1000);
    DSP.DefineTriangleWaveform("Tri", awghsbPinML, -1.0, 1.0, 1000);
    DSP.LoadWaveform("Tri");
    DSP.LoadWaveform("Ramp2");
    DSP.LoadWaveform("Ramp1");
    DSP.LoadWaveform("Wave");
    
    // load awghsb seq with pattern "Ramp1" as "Label_Ramp1" repeat 1 set flags to 0xFF
    WaveletSetup.WaveformName      = "Ramp1";   	    
    WaveletSetup.WaveletName       = "Label_Ramp1";          // ... as <JumpToWave>			       
    WaveletSetup.RepeatCount       = 1;                      // ... repeat <RepeatCount> plus <ExtraSamples>   
    WaveletSetup.ExtraSamples      = 0;                      // ... repeat <RepeatCount> plus <ExtraSamples>   
    WaveletSetup.LoopToWavelet     = NULL;                   // ... loop to <LoopToWavelet> 
    WaveletSetup.LoopCount         = 0;                      // ........for <LoopCount>    
    WaveletSetup.EnableMarkers     = true;                   // ... enable marker 
    WaveletSetup.SingleShotMarkers = false;                  // ......... single shot		       
    WaveletSetup.NotInPhase        = true;                   // ... start <not> in phase
    WaveletSetup.EndTriggerType    = DSP_TRIGGER_NEXT;       // ... end on trigger <JumpMode>		       
    WaveletSetup.JumpMode          = DSP_JUMP_IMMEDIATE;     // ......... <JumpMode>		       
    WaveletSetup.EnableJump        = false;                  // ... sequencer jump			       
    WaveletSetup.Flag              = DSP_SEQUENCER_FLAG_ALL; // ... set flags to <AllFlagsValue>		       
    WaveletSetup.AllFlagsValue     = 0x000000FF;             // ... set flags to <AllFlagsValue>                 
    DSP.AddWavelet("Seq1", WaveletSetup);
    CHECK(DSP.GetWaveletCount("Seq1") == S(1));
    
    // load awghsb seq with pattern "Ramp2" repeat forever as "MyRamp2"
    WaveletSetup.WaveformName      = "Ramp2";   	    
    WaveletSetup.WaveletName       = "MyRamp2";
    WaveletSetup.RepeatCount       = 1;
    WaveletSetup.ExtraSamples      = 0;                   
    WaveletSetup.LoopCount         = 0; 
    WaveletSetup.LoopToWavelet     = NULL;                  
    WaveletSetup.EnableMarkers     = false;                 
    WaveletSetup.SingleShotMarkers = false;
    WaveletSetup.NotInPhase        = false;
    WaveletSetup.EndTriggerType    = DSP_TRIGGER_NONE;
    WaveletSetup.JumpMode          = DSP_JUMP_SEAMLESS;
    WaveletSetup.EnableJump        = false;                  
    WaveletSetup.Flag              = DSP_SEQUENCER_FLAG_ALL;
    WaveletSetup.AllFlagsValue     = 0x00000011;            
    DSP.AddWavelet("Seq1", WaveletSetup);
    CHECK(DSP.GetWaveletCount("Seq1") == S(2));
    
    // load awghsb seq with pattern "Tri" repeat 4 set flag to 0 as "MyTri"
    WaveletSetup.WaveformName      = "Tri";   	    
    WaveletSetup.WaveletName       = "MyTri";
    WaveletSetup.RepeatCount       = 0;
    WaveletSetup.ExtraSamples      = 0;                   
    WaveletSetup.LoopCount         = 0;                   
    WaveletSetup.LoopToWavelet     = NULL;                  
    WaveletSetup.EnableMarkers     = true;
    WaveletSetup.SingleShotMarkers = false;                  
    WaveletSetup.NotInPhase        = true;
    WaveletSetup.EndTriggerType    = DSP_TRIGGER_NONE;
    WaveletSetup.JumpMode          = DSP_JUMP_IMMEDIATE;
    WaveletSetup.EnableJump        = false;
    WaveletSetup.Flag              = DSP_SEQUENCER_FLAG_1;
    WaveletSetup.FlagValue         = true;
    DSP.AddWavelet("Seq1", WaveletSetup);
    CHECK(DSP.GetWaveletCount("Seq1") == S(3));
    
    DSP.Connect(awghsbPinML, DSP_TO_DUT, DSP_MODE_SE);
    DSP.DisableLowSamplingMode(awghsbPinML);
    DSP.SetSampleRate("Seq1", 100e6);
    DSP.SetFilter("Seq1", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetOffsetMode      (awghsbPinML, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset(awghsbPinML, 0.0);              
    DSP.SetRange("Seq1", 1.0);
    FloatM1D gain(awghsbPinML.GetNumPins(), 1.0);
    DSP.SetGain(awghsbPinML, gain, DSP_ANALOG_GAIN);
    DSP.SetGain(awghsbPinML, gain, DSP_DIGITAL_GAIN);
    DSP.Select("Seq1", awghsbPinML);
    DSP.Prepare(); 

    DSP.Start(awghsbPinML);

    //EV_BreakPoint("started sequence");
   
    DSP.Connect(dighsbPinML, DSP_TO_DUT, DSP_MODE_SE);

    // Define a waveform to contain the digitized input signal
    DSP.DisableLowSamplingMode(dighsbPinML);               
    DSP.DefineWaveform("MeasureWave", dighsbPinML);
    DSP.SetSampleRate("MeasureWave", 100e6);
    DSP.SetRange("MeasureWave", 1);
    DSP.SetPoints("MeasureWave", 10000);
    DSP.SetFilter("MeasureWave", DSP_FILTER_BYPASS, 0.0);
    DSP.SetOffsetMode      (dighsbPinML, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset(dighsbPinML, 0.0);              
    
    // Select and prepare waveform
    DSP.Select("MeasureWave", dighsbPinML);
    DSP.Prepare();
         
    // wait for hardware to settle
    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100.0e-3);
    
    // Start the digitizer and wait for capture to finish
    DSP.SetTimeout((10000/100e6) * 2.0);
    DSP.Start(dighsbPinML);
    DSP.Wait(dighsbPinML);
    
    // Read the waveform
    FloatM2D simData(dighsbPinML.GetNumPins(), 10000);
    FloatM2D waveData(dighsbPinML.GetNumPins(), 10000);
    DSP.ReadWaveform("MeasureWave", dighsbPinML, waveData, simData);

    for (utl_IPinMLIter iter = utl_PinML::GetInternal(dighsbPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
    {
        int             pinIndex  = (*iter).GetPinIndex();
        SITE            siteIndex = (*iter).GetSite();
        const FloatS1D& data1     = waveData[siteIndex][pinIndex];
	float           minVal    = MATH.Min(data1);
	float           maxVal    = MATH.Max(data1);
	float           avgVal    = MATH.Average(data1);

#ifdef DEBUG_TEST
	printf("site %d  pin %d  minVal %f  maxVal %f avgVal %f\n", siteIndex, pinIndex, minVal, maxVal, avgVal);
#endif

        CHECK_CLOSE(-1.0, minVal, 0.25*1.0);
        CHECK_CLOSE( 1.0, maxVal, 0.25*1.0);
        CHECK_CLOSE( 0.0, avgVal, 0.05);
    }

#if 0
    seqFlags = DSP.ReadAllSequencerFlags(awghsbPinML);
    seqFlags.Print();
    CHECK(seqFlags == UnsignedM1D(awghsbPinML.GetNumPins(), (unsigned int)0x000000FF));

    flag = DSP.ReadSequencerFlag(awghsbPinML, seqFlag1);
    CHECK(flag == M1D(true, true));	              
    flag = DSP.ReadSequencerFlag(awghsbPinML, seqFlag2);
    CHECK(flag == M1D(true, true));	              
    flag = DSP.ReadSequencerFlag(awghsbPinML, seqFlag3);
    CHECK(flag == M1D(true, true));	              
    flag = DSP.ReadSequencerFlag(awghsbPinML, seqFlag4);
    CHECK(flag == M1D(true, true));	              
    flag = DSP.ReadSequencerFlag(awghsbPinML, seqFlag5);
    CHECK(flag == M1D(true, true));	              
    flag = DSP.ReadSequencerFlag(awghsbPinML, seqFlag6);
    CHECK(flag == M1D(true, true));	              
    flag = DSP.ReadSequencerFlag(awghsbPinML, seqFlag7);
    CHECK(flag == M1D(true, true));	              
    flag = DSP.ReadSequencerFlag(awghsbPinML, seqFlag8);
    CHECK(flag == M1D(true, true));
#endif    

#if 0
    StringM1D label1(awghsbPinML.GetNumPins(), "MyRamp2");
    DSP.SetSequencerJump(awghsbPinML, label1);

    StringM1D label2(awghsbPinML.GetNumPins(), "MyTri");
    DSP.SetSequencerJump(awghsbPinML, label2);
#endif
    
    DSP.Stop(awghsbPinML);

    // test done !!!    disconnect and clear all waveforms
    DSP.Disconnect(awghsbPinML, DSP_TO_DUT);
    DSP.Disconnect(dighsbPinML, DSP_TO_DUT);
    DSP.DeleteAllWaveforms();
    DSP.DeleteAllSequences();
  
  }
}
#endif



#ifdef RUN_TEST_3
TEST(SequencerFlags)
{
 if (HSBSWG) {
 
    // display test
    printf("##### SequencerFlags ##############################################\n");
    DSP.Initialize(awghsbPinML);

    DSPSequencerFlagS sequencerFlag;
    BoolM1D           dspFlagOn (awghsbPinML.GetNumPins(), true);
    BoolM1D           dspFlagOff(awghsbPinML.GetNumPins(), false);
    UnsignedM1D       seqFlags;
    unsigned int      expectedFlagValue;

    for (unsigned int flag = (unsigned int)DSP_SEQUENCER_FLAG_1; 
         flag <= (unsigned int)DSP_SEQUENCER_FLAG_8; 
         flag++)
    { 
        sequencerFlag = DSPSequencerFlagS(flag);

        printf("----- Sequencer Flag %d \n", flag+1);

        // set sequencer flag x
        DSP.SetSequencerFlag(awghsbPinML, sequencerFlag, dspFlagOn);
        expectedFlagValue = 0x00000001 << flag;
        seqFlags = DSP.ReadAllSequencerFlags(awghsbPinML);
        CHECK(seqFlags == M1D(expectedFlagValue, expectedFlagValue));

        // unset sequencer flag x
        DSP.SetSequencerFlag(awghsbPinML, sequencerFlag, dspFlagOff);
        expectedFlagValue = 0x00000000;
        seqFlags = DSP.ReadAllSequencerFlags(awghsbPinML);
        CHECK(seqFlags == M1D(expectedFlagValue, expectedFlagValue));
    }
  
  }
}
#endif


#ifdef RUN_TEST_4

TEST(Upconversion)
{
 
 if (HSBSWG){
 
    // display test
    printf("##### Upconversion ################################################\n");

    unsigned numSamples  = 4096;
    double   sampleRate  = 40.96e6;
    double   carrierFreq = sampleRate/4.0;

    DSP.Initialize(awghsbPinML);

#if 0 //def USE_ANALOG_BUS
    SYS.Connect             (awghsbPinML, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE,
			     dighsbPinML, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE);
#else
    DSP.Connect             (awghsbPinML, DSP_TO_DUT, DSP_MODE_SE); // connect awghsb SWGHSB_PIN to output a single ended pos
    DSP.Connect             (dighsbPinML, DSP_TO_DUT, DSP_MODE_SE);
#endif   

    // define complex arbitrary waveform
    FloatM1D dcData          (awghsbPinML.GetNumPins(), 1.0);
    dcData.Resize(1000);
    dcData = 1.0;

    DSP.DefineComplexWaveform("DC_0_5V", awghsbPinML);
    DSP.SetSampleRate      ("DC_0_5V", sampleRate); 
    DSP.SetRange           ("DC_0_5V", 1.0);
    DSP.SetFilter          ("DC_0_5V", DSP_FILTER_LOW_PASS, 40.0e6);
    DSP.SetLoopCount       ("DC_0_5V", 0);
    DSP.LoadWaveform       ("DC_0_5V", dcData);

    DSP.SetGain             (awghsbPinML, 1.0, DSP_DIGITAL_GAIN);
    DSP.SetGain             (awghsbPinML, 1.0, DSP_ANALOG_GAIN);
    DSP.SetOffsetMode       (awghsbPinML, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset (awghsbPinML, 0.0);              

    DSPQInversionM1D  qInvertM1D     (awghsbPinML.GetNumPins(), DSP_Q_NORMAL);
    FloatM1D          carrierFreqM1D (awghsbPinML.GetNumPins(), carrierFreq );
    DSP.EnableUpconversionMode(awghsbPinML, carrierFreqM1D, qInvertM1D); 

    DSP.Select  ("DC_0_5V", awghsbPinML);
    DSP.Prepare ();

    DSP.Start   (awghsbPinML);

#if 0
    // Define a waveform to contain the digitized input signal
    DSP.DefineWaveform ("MeasureWave", dighsbPinML);
    DSP.SetSampleRate  ("MeasureWave", sampleRate*2);
    DSP.SetRange       ("MeasureWave", 2.0);
    DSP.SetPoints      ("MeasureWave", numSamples*2);
    DSP.SetFilter      ("MeasureWave", DSP_FILTER_BYPASS, 0.0);
    
    DSP.DisableLowSamplingMode(dighsbPinML);               
    //    DSP.SetOffsetMode         (dighsbPinML, DSP_OFFSET_GROUND);
    //    DSP.SetCommonModeOffset   (dighsbPinML, 0.0);              

    // Select and prepare waveform
    DSP.Select("MeasureWave", dighsbPinML);
    DSP.Prepare();
    
    // A delay to allow for source to start
    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100.0e-3);

    // Start the digitizer and wait for capture to finish
    DSP.SetTimeout(2.0 * numSamples/sampleRate);
    DSP.Start(dighsbPinML);
    DSP.Wait(dighsbPinML);
    
    // Read the waveform
    FloatM2D simData(dighsbPinML.GetNumPins(), numSamples*2);
    FloatM2D waveData(dighsbPinML.GetNumPins(), numSamples*2);
    DSP.ReadWaveform("MeasureWave", dighsbPinML, waveData, simData);
#else
    FloatM2D waveData =  DigitizerStart(dighsbPinML, StringS("MeasureWave"), 
					UnsignedS(numSamples*2), 
					FloatS(sampleRate*2), 
					FloatS(2.0), 
					DSPOffsetModeS(DSP_OFFSET_GROUND), 
					FloatS(0.0),                               // common Mode offset
					false,                                                     // down conversion
					false);

#endif
    
    //EV_BreakPoint("here");    <----------------------------------- break here to view the waveform

#if 0 //def USE_ANALOG_BUS
    SYS.Disconnect(awghsbPinML, dighsbPinML);
#else
    DSP.Disconnect(awghsbPinML, DSP_TO_DUT);
    DSP.Disconnect(dighsbPinML, DSP_TO_DUT);
#endif

    float minVal=0;
    float maxVal=0;
    for (utl_IPinMLIter iter = utl_PinML::GetInternal(dighsbPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
    {
        int             pinIndex  = (*iter).GetPinIndex();
	SITE            siteIndex = (*iter).GetSite();
	const FloatS1D& data1     = waveData[siteIndex][pinIndex];
	float           minVal    = MATH.Min(data1);
	float           maxVal    = MATH.Max(data1);
	FloatS1D        magfft    = MATH.MagFFT(data1);

	double     binWidth = sampleRate/numSamples;
        unsigned   bin      = (unsigned)(floor((carrierFreq/binWidth)));
        
	// Find the total magnitude of the signal and then determine the average magnitude of the signal. 
	float 		totalMagnitude = 0.0, maxMagnitude = 0.0; 
#ifdef DEBUG_TEST
	int		maxMagIndex = -1; 
#endif
	for (int i=0; i<magfft.GetSize(); i++)  
	{ 
	    float	mag = magfft[i]; 
	    totalMagnitude += mag; 
	    if (mag > maxMagnitude) 
	    { 
	        maxMagnitude = mag; 
#ifdef DEBUG_TEST
		maxMagIndex = i; 
#endif
	    } 
	} 
	float averageMagnitude = totalMagnitude / numSamples; 
	float peakLevel        = magfft[bin]/averageMagnitude;
	bool  toneDetected     = (peakLevel > 1000) ? true : false;

#ifdef DEBUG_TEST
	printf("binWidth=%f\n", binWidth);
	printf("magfft[%d]=%f\n", bin, magfft[bin]);
	printf("max fft=%f at %d \n", maxMagnitude, maxMagIndex);
	printf("average magfft=%f\n", averageMagnitude);

	unsigned dataSize = data1.GetSize();
	float debugData[dataSize];
        for (int idx=0; idx<dataSize; idx++)
	{
	    debugData[idx]=(float)data1[idx];
	}

	printf("peakLevel=%f  toneDetected=%s\n", peakLevel, toneDetected?"true":"false");
        printf("max = %f   min = %f\n", maxVal, minVal);
#endif

	CHECK      (toneDetected == true);
        CHECK_CLOSE(-1.0, minVal, 1.0*0.40);
        CHECK_CLOSE( 1.0, maxVal, 1.0*0.40);
    }

    DSP.Stop(awghsbPinML);

    DSP.Disconnect(awghsbPinML, DSP_TO_DUT);
    DSP.Disconnect(dighsbPinML, DSP_TO_DUT);

    // delete waveform
    DSP.DeleteAllWaveforms();
    DSP.DeleteAllSequences();


  }
}
#endif  // RUN_TEST_4


#ifdef RUN_TEST_5


TEST(SyncTriggers)
{

   if (HSBSWG){ 

    // display test
    printf("##### SyncTriggers ################################################\n");

    PinML triggerPins = "TriggerPins";

    // set up synref
    SYS.ConnectSyncRef    (triggerPins, "MySyncRef");

    // set up awghsb
    DSP.Initialize(awghsbPinML);
    
    DSP.ConnectTrigger    (awghsbPinML, DSP_TRIGGER_START, "MySyncRef");
#ifdef DEBUG_TEST
    DSP.Connect           (awghsbPinML, DSP_TO_COAX1, DSP_MODE_SE);
#endif
    DSP.Connect           (awghsbPinML, DSP_TO_DUT, DSP_MODE_SE);   
    DSP.SetOffsetMode     (awghsbPinML, DSP_OFFSET_GROUND);

    DSP.DefineSineWaveform("SourceWave", awghsbPinML, 1.0, 0.0, 1e6, 0.0, 128);
    DSP.LoadWaveform      ("SourceWave");
    DSP.SetRange          ("SourceWave", 1.0);
    DSP.SetLoopCount      ("SourceWave", 0);
    DSP.SetFilter         ("SourceWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.Select            ("SourceWave", awghsbPinML);  
    DSP.Prepare           ();
    DSP.Start             (awghsbPinML);    

    StiIDriver::WaitmSec(1);

    unsigned msrSamples = 10000;
    double   msrSampleRate = 100.0e6;

    EV_BreakPoint("see scope - no sync yet, so no output");

    FloatM2D waveData =  DigitizerStart(dighsbPinML, StringS("MeasureWave"), 
					UnsignedS(msrSamples), FloatS(msrSampleRate), FloatS(1.0), // waveform info
					DSPOffsetModeS(DSP_OFFSET_GROUND), FloatS(0.0),                               // common Mode offset
					false,                                                     // down conversion
					false);

    for (utl_IPinMLIter iter = utl_PinML::GetInternal(dighsbPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
    {
        int             pinIndex  = (*iter).GetPinIndex();
        SITE            siteIndex = (*iter).GetSite();
	const FloatS1D& data1     = waveData[siteIndex][pinIndex];
        float           minVal = MATH.Min(data1);
        float           maxVal = MATH.Max(data1);
        float           avgVal = MATH.Average(data1);
        
        #ifdef DEBUG_TEST
	printf("pin=%d  site=%d  min=%f  max=%f  avg=%f\n", pinIndex, siteIndex, minVal, maxVal, avgVal);
       	#endif

        // measured without triggering the soure wave;
        // should just measure noise
        CHECK_CLOSE(0.0, fabs(minVal), 0.05);
        CHECK_CLOSE(0.0, fabs(maxVal), 0.05);
        CHECK_CLOSE(0.0, avgVal,       0.05);
    }

    ///////////////////////////////////////////////////////////
    //   FORCE TRIGGER HERE
    ///////////////////////////////////////////////////////////

    SYS.GenerateTrigger(triggerPins);

    EV_BreakPoint("triggered sync - should have a sinewave on scope"); 

    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100.0e-3);

    waveData =  DigitizerStart(dighsbPinML, StringS("MeasureWave"), 
			       UnsignedS(msrSamples), FloatS(msrSampleRate), FloatS(1.0), // waveform info
			       DSPOffsetModeS(DSP_OFFSET_GROUND), FloatS(0.0),                               // common Mode offset
			       false,                                                     // down conversion
			       false);
    
    for (utl_IPinMLIter iter = utl_PinML::GetInternal(dighsbPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
    {
        int             pinIndex  = (*iter).GetPinIndex();
        SITE            siteIndex = (*iter).GetSite();
	const FloatS1D& data1     = waveData[siteIndex][pinIndex];
        float           minVal = MATH.Min(data1);
        float           maxVal = MATH.Max(data1);
        float           avgVal = MATH.Average(data1);
        
        #ifdef DEBUG_TEST
	printf("pin=%d  site=%d  min=%f  max=%f  avg=%f\n", pinIndex, siteIndex, minVal, maxVal, avgVal);
       	#endif

        // measured after triggering the soure wave;
        // should measure a sinewave
        CHECK_CLOSE(1.0, fabs(minVal), 0.2);
        CHECK_CLOSE(1.0, fabs(maxVal), 0.2);
        CHECK_CLOSE(0.0, avgVal,       0.02);
    }

    DSP.Stop(awghsbPinML);

    DSP.Disconnect(awghsbPinML, DSP_TO_DUT);
    DSP.Disconnect(dighsbPinML, DSP_TO_DUT);

    DSP.DeleteAllWaveforms();
    DSP.DeleteAllSequences();
 }
}

#endif //RUNT_TEST_5


#ifdef RUN_TEST_6
TEST(Markers_SINGLESHOT)
{

   if (HSBSWG){ 

    // display test
    printf("##### Markers SINGLESHOT #########################################\n");
    FloatM2D simData (dighsbPinML.GetNumPins(), NUM_POINTS);
    FloatM2D waveData(dighsbPinML.GetNumPins(), NUM_POINTS);

    

    // Source is looped with single shot marker at the beginning 
    // of the source waveform

    // set up awghsb
    DSP.DisconnectTrigger (awghsbPinML, DSP_TRIGGER_START);
    DSP.Connect           (awghsbPinML, DSP_TO_DUT, DSP_MODE_SE);   
    DSP.SetOffsetMode     (awghsbPinML, DSP_OFFSET_GROUND);
    DSP.DefineSineWaveform("SourceWave", awghsbPinML, 1.0, 0.0, 10e6, 0.0, NUM_POINTS);
    DSP.LoadWaveform      ("SourceWave");

    DSP.LoadMarkers       ("SourceWave", awghsbPinML, UnsignedM2D(0x00000002), BoolS(true));
    DSP.ConnectTrigger    (awghsbPinML,  DSP_TRIGGER_MARKER_1, "MySyncRef");

    DSP.SetSampleRate     ("SourceWave", 10e6);
    DSP.SetRange          ("SourceWave", 1.0);
    DSP.SetLoopCount      ("SourceWave", 0);

    DSP.Select            ("SourceWave", awghsbPinML);  
    DSP.Prepare           ();

    DSP.Start             (awghsbPinML);    

    // wait here long enough to for the marker trigger to happen
    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(1);

    // digitizer is tied to the trigger,
    // but should have missed the trigger by now

    // set up dighsb
    DSP.ConnectTrigger        (dighsbPinML, DSP_TRIGGER_START, "MySyncRef");
    DSP.Connect               (dighsbPinML, DSP_TO_DUT, DSP_MODE_SE);
    DSP.DisableLowSamplingMode(dighsbPinML);
    DSP.SetOffsetMode         (dighsbPinML, DSP_OFFSET_GROUND);

    DSP.DefineWaveform        ("MeasureWave", dighsbPinML);
    DSP.SetSampleRate         ("MeasureWave", 10e6);
    DSP.SetPoints             ("MeasureWave", NUM_POINTS);
    DSP.SetFilter             ("MeasureWave", DSP_FILTER_LOW_PASS, DSP_FILTER_BYPASS);
    DSP.SetRange              ("MeasureWave", 1.0);
    DSP.Select                ("MeasureWave", dighsbPinML);
    DSP.Prepare               ();
    
    DSP.Start                 (dighsbPinML);

    DSP.SetTimeout(2*NUM_POINTS/10e6);

    DSP.Wait(dighsbPinML);
    
    DSP.ReadWaveform("MeasureWave", dighsbPinML, waveData, simData);
    
    for (int pinIndex=0; pinIndex<dighsbPinML.GetNumPins(); pinIndex++)
    {
        for (int site=0; site<ActiveSites.GetNumSites(); site++)
        {
            SITE            siteIndex = (SITE)(site+1);
            const FloatS1D& data1     = waveData[siteIndex][pinIndex];
	    float           maxVal    = MATH.Max(data1);
	    float           minVal    = MATH.Min(data1);

#ifdef DEBUG_TEST
            for (unsigned idx=0; idx<100; idx++)
            {
	      printf("%f ", data1[idx]);
	      if (idx % 10 == 9) printf("\n");
	    }
            printf("site %d  pin %d  minVal %f  maxVal %f\n", siteIndex, pinIndex, minVal, maxVal);
#endif

	    // measured without triggering the soure wave;
	    // should just measure noise
	    CHECK_CLOSE(0.0, fabs(minVal), 0.2);
	    CHECK_CLOSE(0.0, fabs(maxVal), 0.2);
        }
    }

    DSP.Stop(awghsbPinML);
    DSP.Stop(dighsbPinML);

    DSP.DeleteAllWaveforms();
    DSP.DeleteAllSequences();
}


TEST(Markers)
{
    // display test
    printf("##### Markers ####################################################\n");

    FloatM2D simData (dighsbPinML.GetNumPins(), NUM_POINTS);
    FloatM2D waveData(dighsbPinML.GetNumPins(), NUM_POINTS);

    UnitTestSetupObjects setupObjects("FlowNode_38", "FlowNode_41", "DefaultPatternMap", "MyTimeSet",
                                      "MySyncTable", "MyLevels");
    CHECK(setupObjects.Valid());

    // Source is looped with NOT single shot marker at the beginning 
    // of the source waveform

    // set up awghsb
    DSP.DisconnectTrigger (awghsbPinML, DSP_TRIGGER_START);
    DSP.Connect           (awghsbPinML, DSP_TO_DUT, DSP_MODE_SE);   
    DSP.SetOffsetMode     (awghsbPinML, DSP_OFFSET_GROUND);
    DSP.DefineSineWaveform("SourceWave", awghsbPinML, 1.0, 0.0, 10e6, 0.0, NUM_POINTS);
    DSP.LoadWaveform      ("SourceWave");

    DSP.LoadMarkers       ("SourceWave", awghsbPinML, UnsignedM2D(0x00000002), BoolS(false));

    DSP.SetSampleRate     ("SourceWave", 10e6);
    DSP.SetRange          ("SourceWave", 1.0);
    DSP.SetLoopCount      ("SourceWave", 0);

    DSP.Select            ("SourceWave", awghsbPinML);  
    DSP.Prepare           ();
    DSP.ConnectTrigger    (awghsbPinML,  DSP_TRIGGER_MARKER_1, "MySyncRef");

    DSP.Start             (awghsbPinML);    

    // wait here long enough to for the marker trigger to happen
    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(1);

    // digitizer is tied to the trigger,
    // but should have missed the trigger

    // set up dighsb
    DSP.ConnectTrigger        (dighsbPinML, DSP_TRIGGER_START, "MySyncRef");
    DSP.Connect               (dighsbPinML, DSP_TO_DUT, DSP_MODE_SE);
    DSP.DisableLowSamplingMode(dighsbPinML);
    DSP.SetOffsetMode         (dighsbPinML, DSP_OFFSET_GROUND);
    DSP.DefineWaveform        ("MeasureWave", dighsbPinML);
    DSP.SetSampleRate         ("MeasureWave", 10e6);
    DSP.SetPoints             ("MeasureWave", NUM_POINTS);
    DSP.SetFilter             ("MeasureWave", DSP_FILTER_LOW_PASS, DSP_FILTER_BYPASS);
    DSP.SetRange              ("MeasureWave", 1.0);
    DSP.Select                ("MeasureWave", dighsbPinML);
    DSP.Prepare               ();
    
    DSP.Start                 (dighsbPinML);

    DSP.SetTimeout(2*NUM_POINTS/10e6);

    DSP.Wait(dighsbPinML);
    
    DSP.ReadWaveform("MeasureWave", dighsbPinML, waveData, simData);
    
    for (utl_IPinMLIter iter = utl_PinML::GetInternal(dighsbPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
    {
        int             pinIndex  = (*iter).GetPinIndex();
        SITE            siteIndex = (*iter).GetSite();
	const FloatS1D& data1     = waveData[siteIndex][pinIndex];
	float           maxVal    = MATH.Max(data1);
	float           minVal    = MATH.Min(data1);
        float           avgVal    = MATH.Average(data1);

#ifdef DEBUG_TEST
	float data2[NUM_POINTS];
	for (unsigned idx=0; idx<NUM_POINTS; idx++)
	  {
	    data2[idx] = data1[idx];
	  }

	for (unsigned idx=0; idx<100; idx++)
	{
	    printf("%f ", data1[idx]);
	    if (idx % 10 == 9) printf("\n");
	}
	printf("site %d  pin %d  minVal %f  maxVal %f avgVal %f\n", siteIndex, pinIndex, minVal, maxVal, avgVal);
#endif

	CHECK_CLOSE(1.0, fabs(minVal), 0.2);
	CHECK_CLOSE(1.0, fabs(maxVal), 0.2);
	CHECK_CLOSE(0.0, avgVal,       0.01);

    }

    DSP.Stop(awghsbPinML);
    DSP.Stop(dighsbPinML);

    DSP.DeleteAllWaveforms();
    DSP.DeleteAllSequences();
  }
}

#endif



#ifdef RUN_TEST_7


FloatM RunStaticDCTest(float staticDC)
{
    DSP.Initialize(awghsbPinML);

    ////////////////////////////////////
    // CONNECTION
    ///////////////////////////////////
#if 1
    DSP.Connect(awghsbPinML, DSP_TO_DUT, DSP_MODE_SE);
    DSP.Connect(dighsbPinML, DSP_TO_DUT, DSP_MODE_SE);
#else
    SYS.Connect (awghsbPinML, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE,
		 dighsbPinML, SYS_PATH_INSTRUMENT, SYS_DSP_MODE_SE);
#endif

    DSP.SetStaticDCOutput (awghsbPinML, FloatM(staticDC));

    // wait 100ms
    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100.0e-3);

    ///////////////////////////////////
    // set up dighsb
    ///////////////////////////////////
    DSP.DisableLowSamplingMode(dighsbPinML);
    DSP.DefineWaveform        ("MeasureWave", dighsbPinML);
    DSP.SetSampleRate         ("MeasureWave", 10e6);
    DSP.SetPoints             ("MeasureWave", NUM_POINTS);
    DSP.SetFilter             ("MeasureWave", DSP_FILTER_LOW_PASS, 50e6);
    DSP.SetRange              ("MeasureWave", 1.5);
    DSP.Select                ("MeasureWave", dighsbPinML);

    DSP.SetOffsetMode         (dighsbPinML, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset   (dighsbPinML, 0.0);

    DSP.Prepare               ();
    DSP.Start                 (dighsbPinML);

    DSP.SetTimeout(10);
    DSP.Wait(dighsbPinML);
    
    ////////////////////////////////////
    // Read back measure
    ////////////////////////////////////
    FloatM2D simData (dighsbPinML.GetNumPins(), NUM_POINTS);
    FloatM2D waveData(dighsbPinML.GetNumPins(), NUM_POINTS);

    DSP.ReadWaveform("MeasureWave", dighsbPinML, waveData, simData);
    
    FloatM averageM;
    for (int pinIndex=0; pinIndex<dighsbPinML.GetNumPins(); pinIndex++)
    {
        for (int site=0; site<ActiveSites.GetNumSites(); site++)
        {
            SITE            siteIndex = (SITE)(site+1);
            const FloatS1D& data1     = waveData[siteIndex][pinIndex];

#ifdef DEBUG_TEST
	    printf("minVal %f   maxVal %f   avgVal %f\n", (float)MATH.Min(data1), (float)MATH.Max(data1), (float)MATH.Average(data1));
#endif
	    averageM[siteIndex] = MATH.Average(data1);
            
	}
    }

    /////////////////////////////////////
    // house cleaning
    /////////////////////////////////////
    DSP.Stop(awghsbPinML+dighsbPinML);

#if 1
    DSP.Disconnect(awghsbPinML, DSP_TO_DUT);
    DSP.Disconnect(dighsbPinML, DSP_TO_DUT);
#else
    SYS.Disconnect (awghsbPinML, dighsbPinML);
#endif

    DSP.DeleteAllWaveforms();
    DSP.DeleteAllSequences();

    return averageM;
}



TEST(StaticDC)
{

   if (HSBSWG){ 

    // display test
    printf("##### StaticDC  ###################################################\n");
    
    FloatM averageM;
    float  errMargin = 0.10;    

    printf("----- static DC:0.5V \n");
    averageM = RunStaticDCTest(0.5);
    CHECK_CLOSE(0.5, averageM, 0.5*errMargin);

    // static DC:0.6V  offset:0.2V   AN
    printf("----- static DC:0.6V \n");
    averageM = RunStaticDCTest(0.6);
    CHECK_CLOSE(0.6, averageM, 0.6*errMargin);

    // static DC:0.7V  offset:0.3V   BP
    printf("----- static DC:0.7V \n");
    averageM = RunStaticDCTest(0.7);
    CHECK_CLOSE(0.7, averageM, 0.7*errMargin);

    // static DC:0.8V  offset:0.4V   BN
    printf("----- static DC:0.8V \n");
    averageM = RunStaticDCTest(0.8);
    CHECK_CLOSE(0.8, averageM, 0.8*errMargin);

  }

}
#endif



#ifdef RUN_TEST_8
// TestEnableInterpolationMode (a.k.a. ExtendedMode)
// only good for baseline 3 or swghsb
TEST(EnableInterpolationMode)
{
   
   if (HSBSWG){    
   
    // display test
    printf("##### LoadWaveform w/ EnableInterpolationMode(TRUE)  ##############\n");
    DSP.Initialize(awghsbPinML);
    DSP.DeleteAllWaveforms();
    
    // create a ramp
    DSP.DefineRampWaveform("ramp1", awghsbPinML, -1.0, 1.0, 65536);
    CHECK(DSP.GetPoints("ramp1") == M(65536, 65536));
    DSP.SetSampleRate("ramp1", 46296.2962962963);
    DSP.SetRange("ramp1", 2.0);
    DSP.EnableInterpolationMode(awghsbPinML);

    // if EnableInterpolationMode is not enabled, LoadWaveform would have failed.
    // would have try to allocate 32M (too many) samples 64K*512 where 512 is sw interpolation

    DSP.LoadWaveform("ramp1");
    
    DSP.DeleteAllWaveforms();
  }
}
#endif




#ifdef RUN_TEST_9
TEST(StopHoldLastValue)
{
 
 if (HSBSWG){
 
    printf("##### Stop() with HoldLastValue  ##################################\n");

		PinML TRIG = "TriggerPins";

    DSP.Initialize( awghsbPinML );

    // test data structure
    struct TEST
    {
        double            start;
        double            stop;
        signed int              numPoints;
        double            sampleRate;
        bool              holdLastValue;
				DSP_TRIGGER_TYPE	trigger;
        const char*       description;
    }

    //  start   stop   
    //  level   level   Points   sampleRate  holdLastValue  trigger            description
    //			                                       
		test[] = 
		{ 
			{ 0.345, 	 0.345, 1000,    200e6,      false,         DSP_TRIGGER_NONE,  "HoldLastValue=false at   0.345" },
			{ -0.345, -0.345, 1000,    200e6,      true, 	        DSP_TRIGGER_NONE,  "HoldLastValue=true  at  -0.345" },
			{ 0.777, 	 0.777, 1000,    200e6,      false,         DSP_TRIGGER_NONE,  "HoldLastValue=false at   0.777" },
			{ -0.777, -0.777, 1000,    200e6,      true, 	        DSP_TRIGGER_NONE,  "HoldLastValue=true  at  -0.777" },
			{ 0.345, 	 0.345, 1000,    200e6,      false,         DSP_TRIGGER_START, "HoldLastValue=false with start trigger at   0.345" },
			{ -0.345, -0.345, 1000,    200e6,      true, 	        DSP_TRIGGER_START, "HoldLastValue=true  with start trigger at  -0.345" },
			{ 0.777, 	 0.777, 1000,    200e6,      false,         DSP_TRIGGER_START, "HoldLastValue=false with start trigger at   0.777" },
			{ -0.777, -0.777, 1000,    200e6,      true, 	        DSP_TRIGGER_START, "HoldLastValue=true  with start trigger at  -0.777" },
			{ 0.345, 	 0.345, 1000,    200e6,      false,         DSP_TRIGGER_STEP,  "HoldLastValue=false with step trigger at   0.345" },
			{ -0.345, -0.345, 1000,    200e6,      true, 	        DSP_TRIGGER_STEP,  "HoldLastValue=true  with step trigger at  -0.345" },
			{ 0.777, 	 0.777, 1000,    200e6,      false,         DSP_TRIGGER_STEP,  "HoldLastValue=false with step trigger at   0.777" },
			{ -0.777, -0.777, 1000,    200e6,      true, 	        DSP_TRIGGER_STEP,  "HoldLastValue=true  with step trigger at  -0.777" },
		};

    short tests = sizeof(test) / sizeof(TEST);

    // loop tests
    for (short i = 0; i < tests ; i++)
    {
        // awghsb waveform

        DSP.DefineRampWaveform ("Ramp", awghsbPinML, test[i].start, test[i].stop, test[i].numPoints);
        DSP.SetLoopCount       ("Ramp", 0);
        DSP.SetRange           ("Ramp", 1.0);
        DSP.SetFilter          ("Ramp", DSP_FILTER_BYPASS, 0.0);
        DSP.LoadWaveform       ("Ramp");

	DSP.SetSampleRate      ("Ramp", test[i].sampleRate);
	
	DSP.SetOffsetMode       (awghsbPinML, DSP_OFFSET_GROUND);
        
        DSP.Connect  (awghsbPinML, DSP_TO_DUT, DSP_MODE_SE);
	DSP.SetGain  (awghsbPinML, 1.0, DSP_DIGITAL_GAIN);
	DSP.SetGain  (awghsbPinML, 1.0, DSP_ANALOG_GAIN);

				if (test[i].trigger != DSP_TRIGGER_NONE)
				{
					SYS.ConnectSyncRef(TRIG, "MySyncRef");
					DSP.ConnectTrigger(awghsbPinML, test[i].trigger, "MySyncRef");
				}

        DSP.Select   ("Ramp", awghsbPinML);
        DSP.Prepare  ();
        DSP.Start    (awghsbPinML);

				if (test[i].trigger == DSP_TRIGGER_START)
					SYS.GenerateTrigger(TRIG);
				else if (test[i].trigger == DSP_TRIGGER_STEP)
					for (short t = 0; t < test[i].numPoints ; t++)
						SYS.GenerateTrigger(TRIG);

	DSP.Stop(awghsbPinML, BoolM1D(awghsbPinML.GetNumPins(), test[i].holdLastValue));

	// wait for delay to start
	(UTL_DELAY_MANAGER::GetDelayManager())->Wait(100e-3);

	//EV_BreakPoint("use scope to verify source");

	unsigned msrSamples = 64;
        double   msrSampleRate = 100.0e6;

	FloatM2D waveData =  DigitizerStart(dighsbPinML, StringS("MeasureWave"), 
					    UnsignedS(msrSamples), FloatS(msrSampleRate), FloatS(1.0), 
					    DSPOffsetModeS(DSP_OFFSET_GROUND), FloatS(0.0),    // common Mode offset
					    false,
					    false);                                            // do not use analog bus

	DSP.Stop(awghsbPinML);
	DSP.Stop(dighsbPinML);
	
	DSP.DeleteAllWaveforms();
	DSP.DeleteAllSequences();


	// check results
	printf("----- %s V\n", test[i].description);

	float minVal=0;
	float maxVal=0;

	for (utl_IPinMLIter iter = utl_PinML::GetInternal(dighsbPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
	{
	    int             pinIndex  = (*iter).GetPinIndex();
	    SITE            siteIndex = (*iter).GetSite();
	    const FloatS1D& data1     = waveData[siteIndex][pinIndex];
	    float           minVal    = MATH.Min(data1);
	    float           maxVal    = MATH.Max(data1);
	    float           avgVal    = MATH.Average(data1);

#ifdef DEBUG_TEST
            printf("minVal=%f  maxVal=%f  avg=%f\n", minVal, maxVal, avgVal);
#endif
	    // check min, max and frequency of the captured data
	    if (test[i].holdLastValue)
	    {
		CHECK_CLOSE ( test[i].stop, minVal, 0.1*fabs(test[i].stop) );
		CHECK_CLOSE ( test[i].stop, maxVal, 0.1*fabs(test[i].stop) );
		CHECK_CLOSE ( test[i].stop, avgVal, 0.1*fabs(test[i].stop) );
	    }
	    else
	    {
		CHECK_CLOSE ( 0.0, minVal, 0.01 );
		CHECK_CLOSE ( 0.0, maxVal, 0.01 );
		CHECK_CLOSE ( 0.0, avgVal, 0.01 );
	    }
	}

	if (test[i].trigger != DSP_TRIGGER_NONE)
		DSP.DisconnectTrigger(awghsbPinML, test[i].trigger);

	// delete waveform
	DSP.Disconnect(awghsbPinML, DSP_TO_DUT);
	DSP.Disconnect(dighsbPinML, DSP_TO_DUT);
	DSP.DeleteAllWaveforms();
	DSP.DeleteAllSequences();
	
    }
  
 
 } 
 
}
#endif  // TEST_9


#ifdef RUN_TEST_10
TEST(SetStaticDCOutputOnStop)
{
	if (HSBSWG)
	{
		printf("##### SetStaticDCOutputOnStop()  ##################################\n");

		PinML TRIG = "TriggerPins";

		DSP.Initialize(awghsbPinML);

		// test data structure
		struct TEST
		{
			double start;
			double stop;
			signed int loopCount;
			float dcVal;
			bool holdLastValue;
			DSP_TRIGGER_TYPE trigger;
		}
		//  start  stop   loop	 stop
		//  level  level  count  value  hold   trigger
		test[] =
		{
			{  0.3,  0.3,   0,     -0.2,  true,  DSP_TRIGGER_NONE  },
			{ -0.5, -0.5,   0,      0.4,  false, DSP_TRIGGER_NONE  },
			{ -0.6, -0.6,   1,      0.3,  true,  DSP_TRIGGER_NONE  },
			{  0.1,  0.1,   1,     -0.5,  false, DSP_TRIGGER_NONE  },
			{  0.3,  0.3,   0,     -0.2,  true,  DSP_TRIGGER_START },
			{ -0.5, -0.5,   0,      0.4,  false, DSP_TRIGGER_START },
			{ -0.6, -0.6,   1,      0.3,  true,  DSP_TRIGGER_START },
			{  0.1,  0.1,   1,     -0.5,  false, DSP_TRIGGER_START },
			{  0.3,  0.3,   0,     -0.2,  true,  DSP_TRIGGER_STEP  },
			{ -0.5, -0.5,   0,      0.4,  false, DSP_TRIGGER_STEP  },
			//{ -0.6, -0.6,   1,      0.3,  true,  DSP_TRIGGER_STEP  },
			//{  0.1,  0.1,   1,     -0.5,  false, DSP_TRIGGER_STEP  },
		};

		short tests = sizeof(test) / sizeof(TEST);

		// loop tests
		for (short i = 0; i < tests; i++)
		{
			// awghsb waveform

			DSP.SetStaticDCOutputOnStop(awghsbPinML, test[i].dcVal);

			DSP.DefineRampWaveform("Ramp", awghsbPinML, test[i].start, test[i].stop, 1000);
			DSP.SetLoopCount("Ramp", test[i].loopCount);
			DSP.SetRange("Ramp", 1.0);
			DSP.SetFilter("Ramp", DSP_FILTER_BYPASS, 0.0);
			DSP.LoadWaveform("Ramp");

			DSP.SetSampleRate("Ramp", 200e6);

			DSP.SetOffsetMode(awghsbPinML, DSP_OFFSET_GROUND);

			DSP.Connect(awghsbPinML, DSP_TO_DUT, DSP_MODE_SE);
			DSP.SetGain(awghsbPinML, 1.0, DSP_DIGITAL_GAIN);
			DSP.SetGain(awghsbPinML, 1.0, DSP_ANALOG_GAIN);

			if (test[i].trigger != DSP_TRIGGER_NONE)
			{
				SYS.ConnectSyncRef(TRIG, "MySyncRef");
				DSP.ConnectTrigger(awghsbPinML, test[i].trigger, "MySyncRef");
			}

			DSP.Select("Ramp", awghsbPinML);
			DSP.Prepare();

			DSP.Start(awghsbPinML);

			if (test[i].trigger == DSP_TRIGGER_START)
				SYS.GenerateTrigger(TRIG);
			else if (test[i].trigger == DSP_TRIGGER_STEP)
				for (short t = 0; t <= 1000; t++)
					SYS.GenerateTrigger(TRIG);

			// wait for delay to start
			// with LoopCount of 1, source should be done after the wait
			(UTL_DELAY_MANAGER::GetDelayManager())->Wait(100e-3);

			if (test[i].loopCount == 0)
			{
				DSP.Stop(awghsbPinML, BoolM1D(awghsbPinML.GetNumPins(), test[i].holdLastValue));
			}

			//EV_BreakPoint("use scope to verify source");

			unsigned msrSamples = 64;
			double msrSampleRate = 100.0e6;

			FloatM2D waveData = DigitizerStart(dighsbPinML, StringS("MeasureWave"),
																				 UnsignedS(msrSamples), FloatS(msrSampleRate), FloatS(1.0),
																				 DSPOffsetModeS(DSP_OFFSET_GROUND), FloatS(0.0),    // common Mode offset
																				 false,
																				 false);                                            // do not use analog bus

			DSP.Stop(awghsbPinML);
			DSP.Stop(dighsbPinML);

			DSP.DeleteAllWaveforms();
			DSP.DeleteAllSequences();


			// check results
			printf("----- %4.1fV to %4.1fV STOP=%4.1f HOLD=%s LOOPS=%d using %s TRIGGER\n", test[i].start, test[i].stop, test[i].dcVal, test[i].holdLastValue ? "YES" : "NO ", test[i].loopCount,
						 test[i].trigger == DSP_TRIGGER_START ? "START" : test[i].trigger == DSP_TRIGGER_STEP ? "STEP" : "IMMEDIATE");

			float minVal = 0;
			float maxVal = 0;

			for (utl_IPinMLIter iter = utl_PinML::GetInternal(dighsbPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
			{
				int pinIndex = (*iter).GetPinIndex();
				SITE siteIndex = (*iter).GetSite();
				const FloatS1D& data1 = waveData[siteIndex][pinIndex];
				float minVal = MATH.Min(data1);
				float maxVal = MATH.Max(data1);
				float avgVal = MATH.Average(data1);

#ifdef DEBUG_TEST
				printf("minVal=%f  maxVal=%f  avg=%f\n", minVal, maxVal, avgVal);
#endif
				if ((test[i].holdLastValue) && (test[i].loopCount == 0))   // Stop(HoldLastValue=true) last value of the patternis sourced
				{
					CHECK_CLOSE(test[i].stop, minVal, 0.05);
					CHECK_CLOSE(test[i].stop, maxVal, 0.05);
					CHECK_CLOSE(test[i].stop, avgVal, 0.05);
				}
				else  // other case dcVal (SetStaticDCOutputOnStop())  is sourced
				{
					CHECK_CLOSE(test[i].dcVal, minVal, 0.05);
					CHECK_CLOSE(test[i].dcVal, maxVal, 0.05);
					CHECK_CLOSE(test[i].dcVal, avgVal, 0.05);
				}
			}

			if (test[i].trigger != DSP_TRIGGER_NONE)
				DSP.DisconnectTrigger(awghsbPinML, test[i].trigger);

			// delete waveform
			DSP.Disconnect(awghsbPinML, DSP_TO_DUT);
			DSP.Disconnect(dighsbPinML, DSP_TO_DUT);
			DSP.DeleteAllWaveforms();
			DSP.DeleteAllSequences();
		}
	}
}
#endif  // TEST_10

#ifdef RUN_TEST_11
TEST(SPR159757)
{
	// display test
	printf("##### SPR 159757 ##################################################\n");

	// pins
	PinM SWG = "awghsbAP";
	PinM DIG = "dighsbAP";

	// parameters
	//int periods = 2;
	int points = 65536;
	int period = points/2;
	int position = period+period/4;
	double full_scale = 0.5;
	double rate = 80e6;

  // init
  DSP.Initialize(SWG);
  DSP.Initialize(DIG);
	DSP.Connect(SWG, DSP_TO_DUT, DSP_MODE_SE);
	DSP.Connect(DIG, DSP_TO_DUT, DSP_MODE_SE);
  
	FloatM1D wave(points);
	for (int i = 0 ; i < points ; i++)
	{
		wave[SITE_1][i] = MATH.Sin(((double)(i % period))/period*2.0*3.1415926539)*full_scale;
		wave[SITE_2][i] = wave[SITE_1][i];
	}

	// loop
	DSP.SetTimeout(1.0);
	for (int i = 1 ; i <= 64  ; i *= 2)
	{
		// title
		printf("----- %5.2f MHz\n", rate/((double)i)/1e6);

		// swg
		DSP.DefineWaveform("sine", SWG);
		DSP.SetSampleRate ("sine", rate/((double)i));
		DSP.SetRange("sine", full_scale*2.0);
		DSP.LoadWaveform ("sine", wave);
		FloatM2D marker(1,1);
		marker[SITE_1][0][0] = position;
		marker[SITE_2][0][0] = position;
		DSP.LoadMarkers("sine", SWG, marker, true);
		DSP.EnableMarker(SWG, DSP_MARKER_1);
		DSP.Select("sine", SWG);
		DSP.ConnectTrigger(SWG,  DSP_TRIGGER_MARKER_1, "SWG_MRK_TO_DIG");
		
		// dig
		DSP.DefineWaveform("wave", DIG);
		DSP.SetPoints("wave", period);
		DSP.SetSampleRate("wave", rate/((double)i));
		DSP.SetRange("wave", full_scale*2.0);
		DSP.Select("wave", DIG);
		DSP.ConnectTrigger(DIG,  DSP_TRIGGER_START, "SWG_MRK_TO_DIG");
		
		// run
		DSP.Prepare ();
		TIME.Wait(200e-3);
		DSP.Start(DIG);
		TIME.Wait(100e-3);
		DSP.Start(SWG);
		TIME.Wait(10e-3);
		
		// read data
		BoolM1D timeout = DSP.Wait(DIG);
		CHECK_EQUAL(false, timeout);
		if (!(timeout.AnyEqual(true)))
		{
			FloatM1D data, data_sim(1, points);
			DSP.ReadWaveform("wave", DIG, data, data_sim);
			CHECK(MATH.Max(data) > 0.25);
			CHECK(MATH.Min(data) < -0.25);
			CHECK_CLOSE(-MATH.Min(data), MATH.Max(data), 0.1);
			CHECK_CLOSE(0.0, MATH.Average(data.Slice(0, period/2-1)), 0.05);
			CHECK_CLOSE(0.0, MATH.Average(data.Slice(period/2, period-1)), 0.05);
		}
	}
	DSP.Disconnect(SWG, DSP_TO_DUT);
	DSP.Disconnect(DIG, DSP_TO_DUT);

}
#endif



////////////////////////////////////////////////////////////////////////////////////////////////////////////
// below not used for normal testing
///////////////////////////////////////////////////////////////////////////////////////////////////////////











#ifdef RUN_TEST_GDT
TEST(GDT)
{
  // display test
  printf("##### GDT       ###################################################\n");
  DSP.Initialize( awghsbPinML );

  EV_BreakPoint("just initialized");

  // test data structure
  struct TEST
  {
    double            amplitude;
    double            frequency;

    DSP_CONNECT_PATH  path;
    DSP_CONNECT_MODE  mode;
    double            range;
    double            sampleRate;
    signed int              samples;
    double            offset;
    DSP_FILTER_TYPE   br_filter;
    double            peak;
    const char*       description;
  }

  //           src                                         sample  samp  off
  //           amp   freq     path        mode      range   rate   les   set      filter         peak    description
  //					   
  test[] = { { 1.0,  100e6, DSP_TO_DUT, DSP_MODE_SE,  0.1563,100e6, 10000, 0.0, DSP_FILTER_BYPASS, 0.1563,"Source Range = 0.15625V 100%" },
             { 1.0,  100e6, DSP_TO_DUT, DSP_MODE_SE,  0.25,  100e6, 10000, 0.0, DSP_FILTER_BYPASS, 0.25,  "Source Range = 0.25V 100%"  },
             { 1.0,  100e6, DSP_TO_DUT, DSP_MODE_SE,  0.5,   100e6, 10000, 0.0, DSP_FILTER_BYPASS, 0.5,   "Source Range = 0.5V 100%"   },
             { 1.0,  100e6, DSP_TO_DUT, DSP_MODE_SE,  1.0,   100e6, 10000, 0.0, DSP_FILTER_BYPASS, 1.0,   "Source Range = 1.0V 100%"   },
             { 1.0,  100e6, DSP_TO_DUT, DSP_MODE_SE,  2.0,   100e6, 10000, 0.0, DSP_FILTER_BYPASS, 2.0,   "Source Range = 2.0V 100%"   },
             { 0.5,  10e6,  DSP_TO_DUT, DSP_MODE_SE,  2.0,   100e6, 10000, 0.0, DSP_FILTER_BYPASS, 1.0,   "Source Range = 2.0V 50%"   },
             { 0.25, 10e6,  DSP_TO_DUT, DSP_MODE_SE,  2.0,   100e6, 10000, 0.0, DSP_FILTER_BYPASS, 0.5,   "Source Range = 2.0V 25%"   },
             { 0.2,  10e6,  DSP_TO_DUT, DSP_MODE_SE,  2.0,   100e6, 10000, 0.0, DSP_FILTER_BYPASS, 0.4,   "Source Range = 2.0V 20%"   },
             { 0.1,  10e6,  DSP_TO_DUT, DSP_MODE_SE,  2.0,   100e6, 10000, 0.0, DSP_FILTER_BYPASS, 0.2,   "Source Range = 2.0V 10%"   },
             { 0.5,  10e6,  DSP_TO_DUT, DSP_MODE_SE,  0.1563,100e6, 10000, 0.0, DSP_FILTER_BYPASS, 0.078, "Source Range = 0.15625V 50%" },
#if 0
             { 0.5,  10e6, DSP_TO_DUT, DSP_MODE_SE,  0.1563,10e6, 10000, 0.5, DSP_FILTER_BYPASS, 0.078, "Source Offset = 0.5" },
             { 0.5,  10e6, DSP_TO_DUT, DSP_MODE_SE,  0.1563,10e6, 10000, 1.0, DSP_FILTER_BYPASS, 0.078, "Source Offset = 1.0" },
             { 0.5,  10e6, DSP_TO_DUT, DSP_MODE_SE,  0.1563,10e6, 100f00, 1.5, DSP_FILTER_BYPASS, 0.078, "Source Offset = 1.5" },
             { 0.5,  10e6, DSP_TO_DUT, DSP_MODE_SE,  0.1563,10e6, 10000, 2.0, DSP_FILTER_BYPASS, 0.078, "Source Offset = 2.0" },
#endif
           };

  short tests = sizeof(test) / sizeof(TEST);

  // sim data
  FloatM2D sim_data(dighsbPinML.GetNumPins(), 100, 1.23);

  // loop tests
  for (short i = 0; i < 1; i++)
  {
    // awghsb waveform

    DSP.DisconnectTrigger(awghsbPinML, DSP_TRIGGER_START);
    DSP.DisconnectTrigger(awghsbPinML, DSP_TRIGGER_STEP);
    DSP.DisconnectTrigger(awghsbPinML, DSP_TRIGGER_STOP);
    DSP.DisconnectTrigger(awghsbPinML, DSP_TRIGGER_NEXT);
    DSP.DisconnectTrigger(awghsbPinML, DSP_TRIGGER_MARKER_1);

    DSP.DefineSineWaveform("SourceWave", awghsbPinML, test[i].amplitude, 0.0, test[i].frequency, test[i].offset, test[i].samples);
//    DSP.Connect(awghsbPinML, DSP_TO_COAX1, DSP_MODE_SE);
    DSP.SetSampleRate("SourceWave", test[i].sampleRate);
    DSP.LoadWaveform("SourceWave");
    DSP.SetRange("SourceWave", test[i].range);
    DSP.Connect(awghsbPinML, test[i].path, test[i].mode);
    DSP.SetLoopCount("SourceWave", 0);
    if (test[i].offset > 0.0)  
    {
        DSP.SetOffsetMode(awghsbPinML, DSP_OFFSET_INTERNAL);
        DSP.SetCommonModeOffset(awghsbPinML, test[i].offset);
    }
    else
    {
        DSP.SetOffsetMode(awghsbPinML, DSP_OFFSET_GROUND);
    }
    DSP.DefineSineWaveform("Wave", awghsbPinML, 0.2, 0.0, 200.0E6, 0.0, 1000);
    DSP.DefineRampWaveform("Ramp1", awghsbPinML, -1.0, 1.0, 1000);
    DSP.DefineRampWaveform("Ramp2", awghsbPinML, 0.0, 1.0, 1000);
    DSP.DefineTriangleWaveform("Tri", awghsbPinML, -1.0, 1.0, 1000);
    DSP.LoadWaveform("Tri");
    DSP.LoadWaveform("Ramp2");
    DSP.LoadWaveform("Ramp1");
    DSP.LoadWaveform("Wave");

    struct DSPSequenceSetupStruct WaveletSetup;

    // define sequence
    DSP.DefineSequence("Seq1", awghsbPinML);
    
    WaveletSetup.WaveformName      = "Ramp1";   	    
    WaveletSetup.WaveletName       = "MyRamp1";              // ... as <JumpToWave>			       
    WaveletSetup.RepeatCount       = 2;                      // ... repeat <RepeatCount> plus <ExtraSamples>   
    WaveletSetup.ExtraSamples      = 3;                      // ... repeat <RepeatCount> plus <ExtraSamples>   
    WaveletSetup.LoopCount         = 1000;                   // ... loop to <LoopToWavelet> for <LoopCount>    
    WaveletSetup.LoopToWavelet     = NULL;                   // ... loop to <LoopToWavelet> for <LoopCount>    
    WaveletSetup.EnableMarkers     = false;                  // ... enable marker single shot		       
    WaveletSetup.SingleShotMarkers = false;                  // ... enable marker single shot		       
    WaveletSetup.NotInPhase        = false;                  // ... start <not> in phase
    WaveletSetup.EndTriggerType    = DSP_TRIGGER_NEXT;       // ... end on trigger <JumpMode>		       
    WaveletSetup.JumpMode          = DSP_JUMP_IMMEDIATE;     // ... end on trigger <JumpMode>		       
    WaveletSetup.EnableJump        = false;                  // ... sequencer jump			       
    WaveletSetup.Flag              = DSP_SEQUENCER_FLAG_ALL; // ... set flags to <AllFlagsValue>		       
    WaveletSetup.AllFlagsValue     = 0x000000FF;             // ... set flags to <AllFlagsValue>                 
    DSP.AddWavelet("Seq1", WaveletSetup);
    CHECK(DSP.GetWaveletCount("Seq1") == S(1));
    
    // load awghsb seq with pattern "Tri" repeat 8 as "MyTri"
    WaveletSetup.WaveformName      = "Tri";   	    
    WaveletSetup.WaveletName       = "MyTri";
    WaveletSetup.RepeatCount       = 8;
    WaveletSetup.ExtraSamples      = 2;                   
    WaveletSetup.LoopCount         = 10;                   
    WaveletSetup.LoopToWavelet     = "MyRamp1";
    WaveletSetup.EnableMarkers     = false;                 
    WaveletSetup.SingleShotMarkers = false;
    WaveletSetup.NotInPhase        = false;
    WaveletSetup.EndTriggerType    = DSP_TRIGGER_NONE;
    WaveletSetup.JumpMode          = DSP_JUMP_SEAMLESS;
    WaveletSetup.EnableJump        = false;                  
    WaveletSetup.Flag              = DSP_SEQUENCER_FLAG_ALL;
    WaveletSetup.AllFlagsValue     = 0x00000000;            
    DSP.AddWavelet("Seq1", WaveletSetup);
    CHECK(DSP.GetWaveletCount("Seq1") == S(2));
    
    // load awghsb seq with pattern "Ramp" repeat 4 set flag to 0 as "MyRamp"
    WaveletSetup.WaveformName      = "Ramp2";   	    
    WaveletSetup.WaveletName       = "MyRamp2";
    WaveletSetup.RepeatCount       = 4;
    WaveletSetup.ExtraSamples      = 1;                   
    WaveletSetup.LoopCount         = 5;                   
    WaveletSetup.LoopToWavelet     = NULL;                  
    WaveletSetup.EnableMarkers     = false;                 
    WaveletSetup.SingleShotMarkers = false;                  
    WaveletSetup.EndTriggerType    = DSP_TRIGGER_NONE;
    WaveletSetup.JumpMode          = DSP_JUMP_IMMEDIATE;
    WaveletSetup.EnableJump        = false;
    WaveletSetup.Flag              = DSP_SEQUENCER_FLAG_1;
    WaveletSetup.FlagValue         = true;
    DSP.AddWavelet("Seq1", WaveletSetup);
    CHECK(DSP.GetWaveletCount("Seq1") == S(3));

    DSP.SetRange("Ramp1", 1.234);
    DSP.SetSampleRate("Ramp1", 100e6);

    DSP.SetRange("Seq1", 1.222);
    DSP.SetSampleRate("Seq1", 100e6);

    DSP.Select("SourceWave", awghsbPinML);
    DSP.Prepare();

    //    EV_BreakPoint("after source");

    DSP.EnableUpconversionMode(awghsbPinML, FloatM(100e6), DSPQInversionM(DSP_Q_NORMAL));
    EV_BreakPoint("just enabled upconversion");
    DSP.DisableUpconversionMode(awghsbPinML);
    EV_BreakPoint("just disabled upconversion");
    DSP.EnableUpconversionMode(awghsbPinML, FloatM(100e6), DSPQInversionM(DSP_Q_NORMAL));
    EV_BreakPoint("just enabled upconversion");
    DSP.DisableUpconversionMode(awghsbPinML);
    EV_BreakPoint("just disabled upconversion");

    DSP.EnableLowSamplingMode(awghsbPinML);
    EV_BreakPoint("just enabled Low Sampling Mode");
    DSP.DisableLowSamplingMode(awghsbPinML);
    EV_BreakPoint("just enabled Low Sampling Mode");
    DSP.EnableLowSamplingMode(awghsbPinML);
    EV_BreakPoint("just enabled Low Sampling Mode");
    DSP.DisableLowSamplingMode(awghsbPinML);
    EV_BreakPoint("just enabled Low Sampling Mode");

    DSP.SetInterpolationRatio(awghsbPinML, UnsignedM1D(32, awghsbPinML.GetNumPins()));
    DSP.EnableInterpolationMode(awghsbPinML);
    EV_BreakPoint("just enabled interpolation");
    DSP.DisableInterpolationMode(awghsbPinML);
    EV_BreakPoint("just disabled interpolation");
    DSP.EnableInterpolationMode(awghsbPinML);
    EV_BreakPoint("just enabled interpolation");
    DSP.DisableInterpolationMode(awghsbPinML);
    EV_BreakPoint("just disabled interpolation");
    DSP.EnableInterpolationMode(awghsbPinML);
    EV_BreakPoint("just enabled interpolation");
    DSP.DisableInterpolationMode(awghsbPinML);
    EV_BreakPoint("just disabled interpolation");
    DSP.EnableInterpolationMode(awghsbPinML);
    EV_BreakPoint("just enabled interpolation");
    DSP.DisableInterpolationMode(awghsbPinML);
    EV_BreakPoint("just disabled interpolation");
    DSP.EnableInterpolationMode(awghsbPinML);
    EV_BreakPoint("just enabled interpolation");
    DSP.DisableInterpolationMode(awghsbPinML);
    EV_BreakPoint("just disabled interpolation");

    DSP.Start(awghsbPinML);

    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100.0e-3);

#if 1
    // connect DIGHSB to coax
    DSP.Connect(dighsbPinML, DSP_TO_DUT, DSP_MODE_SE);
	
    // Define a waveform to contain the digitized input signal
    DSP.DisableLowSamplingMode(dighsbPinML);               
    DSP.DefineWaveform("MeasureWave", dighsbPinML);
    DSP.SetSampleRate("MeasureWave", test[i].sampleRate);
    DSP.SetRange("MeasureWave", test[i].range);                    
    DSP.SetPoints("MeasureWave", 1024);
    DSP.SetFilter("MeasureWave", DSP_FILTER_LOW_PASS, DSP_FILTER_BYPASS);

    // Select and prepare waveform
    DSP.Select("MeasureWave", dighsbPinML);
    DSP.Prepare();
	
    // A delay of at least 50 uS is needed for hardware to settle, why I don't know, but it's needed
    StiIDriver::WaitmSec(1);														                                  

    // Start the digitizer and wait for capture to finish
    DSP.SetTimeout(((1024)/test[i].sampleRate) * 1.2);

    EV_BreakPoint("after measure");


    DSP.Start(dighsbPinML);
    DSP.Wait(dighsbPinML);

    // Read the waveform
    FloatM2D simData(dighsbPinML.GetNumPins(), 1024);
    FloatM2D waveData(dighsbPinML.GetNumPins(), 1024);
    DSP.ReadWaveform("MeasureWave", dighsbPinML, waveData, simData);

#else
    FloatM2D waveData(dighsbPinML.GetNumPins(), test[i].samples);
   
//    waveData =  DigitizerStart(dighsbPinML, StringS("MeasureWave"), 
//                               UnsignedS(test[i].samples), FloatS(test[i].sampleRate), FloatS(test[i].range), FloatS(test[i].offset), false);
    waveData =  DigitizerStart(dighsbPinML, StringS("MeasureWave"), 
                               UnsignedS(8192), FloatS(81.92e6), FloatS(5.0), FloatS(0.0), false, true);
#endif

    // check results
    printf("----- %s\n", test[i].description);

    float data2[10000];
    float minVal=0;
    float maxVal=0;

    for (utl_IPinMLIter iter = utl_PinML::GetInternal(dighsbPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
    {
      int  pinIndex = (*iter).GetPinIndex();
      SITE siteIndex = (*iter).GetSite();
      const FloatS1D& data1 = waveData[siteIndex][pinIndex];

      for (unsigned idx=0; idx < 10 ; idx++)
      {
        data2[idx] = data1[idx];
	printf("%f\n", data2[idx]);
      }

    }

    // test DSP_ABUS_TO_DUT
    EV_BreakPoint(" DSP.Connect DSP_ABUS_TO_DUT DSP_MODE_SE");
    DSP.Connect(awghsbPinML, DSP_ABUS_TO_DUT, DSP_MODE_SE);    
    EV_BreakPoint(" DSP.Disconnect DSP_ABUS_TO_DUT DSP_MODE_SE");
    DSP.Disconnect(awghsbPinML, DSP_ABUS_TO_DUT);    

    EV_BreakPoint(" DSP.Connect DSP_ABUS_TO_DUT DSP_MODE_DIFF");
    DSP.Connect(awghsbPinML, DSP_ABUS_TO_DUT, DSP_MODE_DIFF);
    EV_BreakPoint(" DSP.Disconnect DSP_ABUS_TO_DUT DSP_MODE_DIFF");
    DSP.Disconnect(awghsbPinML, DSP_ABUS_TO_DUT);
    EV_BreakPoint(" done");

    EV_BreakPoint(" DSP.Connect DSP_ABUS_TO_DUT DSP_MODE_SE");
    DSP.Connect(dighsbPinML, DSP_ABUS_TO_DUT, DSP_MODE_SE);    
    EV_BreakPoint(" DSP.Disconnect DSP_ABUS_TO_DUT DSP_MODE_SE");
    DSP.Disconnect(dighsbPinML, DSP_ABUS_TO_DUT);    

    EV_BreakPoint(" DSP.Connect DSP_ABUS_TO_DUT DSP_MODE_DIFF");
    DSP.Connect(dighsbPinML, DSP_ABUS_TO_DUT, DSP_MODE_DIFF);
    EV_BreakPoint(" DSP.Disconnect DSP_ABUS_TO_DUT DSP_MODE_DIFF");
    DSP.Disconnect(dighsbPinML, DSP_ABUS_TO_DUT);
    EV_BreakPoint(" done");

    // delete waveform
    DSP.Stop(awghsbPinML);
    DSP.Disconnect(awghsbPinML, DSP_TO_DUT);
    DSP.Disconnect(dighsbPinML, test[i].path);
    DSP.DeleteAllWaveforms();
    DSP.DeleteAllSequences();

  }
}
#endif

