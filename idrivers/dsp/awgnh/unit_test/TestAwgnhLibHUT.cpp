//-------------------------------------------------------------------------------
// TestAwgnhLibHUT.cpp
//-------------------------------------------------------------------------------
// 2013-07-19 R Nardi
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
#include "fftw/signalGeneration.h"
#include "fftw/dspFunctions.h"
#include "testerbus/manager/TesterBusIf.h"

//#include <EVO_SyncReference.hxx>

//#define RUN_TEST_GDT   // just used for GDT testing

//#define DEBUG_TEST

#define ARY_SZ (1024*32)
#define NUM_POINTS  (10000)


//#define ENABLE_BREAKPOINTS
#ifdef ENABLE_BREAKPOINTS  // just used for GDT testing
    extern void EV_BreakPoint(const char* breakPointName);
#else
    #define EV_BreakPoint(str) 
#endif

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

BoolS DMDTester = FALSE;
BoolS DMDxTester = FALSE;
BoolS GenericTester = FALSE;
BoolS ValidTester = FALSE;
BoolS DIBU = FALSE;
BoolS InterconnectLoadboard = FALSE;
BoolS SDU = FALSE;

using namespace std ;
using namespace UTL;

/* ****************************
* isDMDTester
*******************************/
bool isDMDTester(void)
{
    StringS headType   = SYS.GetTestHeadType();
    if(headType == "DMD" || headType == "DMDXx")
	    return true;
    else
	    return false;
}

//-------------------------------------------------------------------------------
// TESTS
//-------------------------------------------------------------------------------
PinML awgnhPinML;
PinML dignhPinML;
PinML dutPwrPinsML;
PinML rf13PinML;
PinML rf24PinML;

BoolS InventoryCheck(const StringS ResourceName)
{
    BoolS ResourcePresent = false;
    BoolS ValidSlot;    
	//cout << "InventoryCheck() looking for: "<< ResourceName << endl;
    for (int x=0; x < 223 ; x++) {    
        StringS1D SlotResource = SYS.GetHardwareType(x, ValidSlot);
        //cout << "slot " << x << " resource = " << SlotResource << endl;
        if (ValidSlot) {
            for (int y = 0; y < SlotResource.GetSize(); y++) {             
            //cout << "Slot " << x << " Resource " << y << " is = " << SlotResource[y] << endl;
                if (SlotResource[y] == ResourceName) {     
                    ResourcePresent = true;
                    return ResourcePresent; 
                } //end if		
            } //end for
        } // end ValidSlot		
    } //end for
    return ResourcePresent;
}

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
    DSP.SetFilter                  (WaveformName, DSP_FILTER_LOW_PASS, 0.0);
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
      DSP.Disconnect(awgnhPinML, DSP_TO_DUT);
      DSP.Disconnect(InputPins,  DSP_TO_DUT);
    }


    // Select and prepare waveform
    DSP.Select(WaveformName, InputPins);
    DSP.Prepare();

    // A delay of at least 50 uS is needed for hardware to settle, why I don't know, but it's needed
    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100.0e-3);
    
    // Start the digitizer and wait for capture to finish
    DSP.SetTimeout(((float)numSamples/(float)SampleRate) * 2);

    DSP.Start(InputPins);
    BoolM1D timeout=DSP.Wait(InputPins);

    FloatM2D simData(InputPins.GetNumPins(), numSamples);
    FloatM2D waveData(InputPins.GetNumPins(), numSamples);
	if(timeout != FALSE)
	{
		printf("DigitizerStart function timed out. No data available");
	}
	else
	{
		// Read the waveform
    DSP.ReadWaveform(WaveformName, InputPins, waveData, simData);
	}

    return waveData;
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1554, 0, 100))); // DMDx_Night_Hawk_Loop_Back
}

//-------------------------------------------------------------------------------
// PINS
//-------------------------------------------------------------------------------
TEST(Pins)
{
   
    // display test
    printf("##### Pins ########################################################\n");

    dignhPinML = "dignhPinBrick1";
    CHECK(dignhPinML.Valid());

    awgnhPinML = "awgnhPinBrick1";
    CHECK(awgnhPinML.Valid());

    //  dutPwrPinsML = "DUTPwrPins";
    //  CHECK(dutPwrPinsML.Valid());

    rf13PinML = "rfPins13";
    CHECK(rf13PinML.Valid());
    
    rf24PinML = "rfPins24";
    CHECK(rf24PinML.Valid());
    
}


TEST(TesterType)
{

  if(ValidTester)
    return;
  StringS headType   = SYS.GetTestHeadType();
  if(headType == "DMD"){
    if(InventoryCheck("DIBUP5V")){ 
      if(SYS.DUTBoardPresent())
	  {
		BoardInfoStruct DutBoardInfo;
		DutBoardInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
	
		if(DutBoardInfo.PartNumber == 1553)
		{
	  printf("******************************************************\n");
	  printf("Diamond Nighhawk Interconnect Check Board found....\n");
	  printf(" " + CONV.UnsignedToString(DutBoardInfo.Prefix) + "-" + CONV.UnsignedToString(DutBoardInfo.PartNumber) + "-" + CONV.UnsignedToString(DutBoardInfo.Variation) + " " + DutBoardInfo.Revision + " SN " + DutBoardInfo.SerialNumber);// + " Date "+ DutBoardInfo.Date);
	  printf("\n******************************************************\n");
	  printf(" \n");
	  //IOCheckAssignResourcesDMD();        
	  //SYS.EnableDUTPower(dutPwrPinsML);     
	  //SYS.EnableDUTPower("DIBUP5V1");     
	  //SYS.EnableDUTPower("DIBUR5V1");
	  DMDTester=true;
	  ValidTester = true;
	  DIBU = true;
	  InterconnectLoadboard = true;
	  return;	
	}else{
	  printf("******************************************************\n");
	  printf("Diamond Nighhawk Interconnect Check Board Not found....\n"); 
	  printf("******************************************************\n");
	  CHECK (InterconnectLoadboard == BoolS(TRUE));
	  return;
	}
      }else{
	printf("******************************************************\n");
	printf("DUT Board Not found....\n"); 
	printf("******************************************************\n");
	CHECK (InterconnectLoadboard == BoolS(TRUE));
	return;
      }
    }else{
      printf("******************************************************\n");
      printf("DIBU Board Not found....\n"); 
      printf("******************************************************\n");
      CHECK (DIBU == BoolS(TRUE));
      return;
    }
  } else if(headType == "DMDx"){
    //SYS.TestHeadPowered()
    if(InventoryCheck("SDUCBIT")){ 
      if(SYS.DUTBoardPresent()){
	BoardInfoStruct DutBoardInfo;
	DutBoardInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
	
	if(DutBoardInfo.PartNumber == 1554){
	  printf("******************************************************\n");
	  printf("Diamondx Nighhawk Interconnect Check Board found....\n");
	  printf(" " + CONV.UnsignedToString(DutBoardInfo.Prefix) + "-" + CONV.UnsignedToString(DutBoardInfo.PartNumber) + "-" + CONV.UnsignedToString(DutBoardInfo.Variation) + " " + DutBoardInfo.Revision + " SN " + DutBoardInfo.SerialNumber + " Date "+ DutBoardInfo.Date);
	  printf("\n******************************************************\n");
	  //IOCheckAssignResourcesDMDx();
	  DMDxTester=true;
	  ValidTester = true;
	  DIBU = true;
	  return;	
	}else{
	  printf("******************************************************\n");
	  printf("Diamondx Nighhawk Interconnect Check Board Not found....\n");    
	  printf("******************************************************\n");
	  CHECK (InterconnectLoadboard == BoolS(true));
	  return;;
	}
      }else{
	  printf("******************************************************\n");
	  printf("Diamondx Nighhawk Interconnect Check Board Not found....\n");    
	  printf("******************************************************\n");
	  CHECK (InterconnectLoadboard == BoolS(true));
	  return;
      }
    }else{
      printf("******************************************************\n");
      printf("Diamondx Nighhawk SDU Board Not found....\n");    
      printf("******************************************************\n");
      CHECK (SDU == BoolS(true));
      return;
    }
  }else{
    if (InventoryCheck("awgnh") && InventoryCheck("dignh") && InventoryCheck("rfnh") ) {
      printf("******************************************************\n");
      printf("Generic tester found....\n");    
      printf("******************************************************\n");
      GenericTester = true;
      ValidTester = true;
      return;
    }else{
      printf("******************************************************\n");
      printf("GenericTester Not found....\n");    
      printf("******************************************************\n");
      CHECK (GenericTester == BoolS(true));
    }
  }
  
  return ;
}

//-------------------------------------------------------------------------------
// Waveforms
//-------------------------------------------------------------------------------
TEST(SineWaveform)
{
  if (ValidTester){ 
    printf("##### SineWaveforms ###############################################\n");
    DSP.Initialize( awgnhPinML );

	bool testerDMD=false;
	float scaleFactor =1;
	testerDMD=isDMDTester();
	if(!testerDMD)
	{
		scaleFactor = 2;
	}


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

    #define SRC_SAMPLE_RATE 200e6
    #define SRC_NUM_SAMPLES_PER_CYCLE 8192
    #define SRC_BASE_WAVE_FREQ SRC_SAMPLE_RATE/SRC_NUM_SAMPLES_PER_CYCLE
    
    //       src   Tone   num             
    //       amp   Freq   Pts    range    offset      filter            peak    description                  100MOhms    50Ohm   SineGen(internally)
    //			                                       
    test[] = { 
	       { 0.33,  SRC_BASE_WAVE_FREQ, 48,   0.33,    0.0,   DSP_FILTER_BYPASS,   0.33,  "Source Range = 0.33V     100%" }, //  1MHz     1V        2V         1V
	       { 0.33,  SRC_BASE_WAVE_FREQ, 40,   0.33,    0.0,   DSP_FILTER_LOW_PASS, 0.33,  "Source Range = 0.33V     100%" }, //  1MHz     2V        4V         2V
	       { 0.30,  SRC_BASE_WAVE_FREQ, 16,   0.30,    0.0,   DSP_FILTER_LOW_PASS, 0.30,  "Source Range = 0.30V      50%" }, //  1MHz     4V                   4V
	       { 0.25,  SRC_BASE_WAVE_FREQ, 48,   0.25,    0.0,   DSP_FILTER_BYPASS,   0.25,  "Source Range = 0.25V      25%" }, //100KHz     2V                   2V
	       { 0.20,  SRC_BASE_WAVE_FREQ, 40,   0.20,    0.0,   DSP_FILTER_BYPASS,   0.20,  "Source Range = 0.20V      20%" }, //100KHz   1.7V                 1.6V  
	       { 0.10,  SRC_BASE_WAVE_FREQ, 32,   0.10,    0.0,   DSP_FILTER_BYPASS,   0.10,  "Source Range = 0.10V      10%" }, //100KHz 0.800V               0.830V
	       { 0.09,  SRC_BASE_WAVE_FREQ, 16,   0.09,    0.0,   DSP_FILTER_BYPASS,   0.09,  "Source Range = 0.09V      50%" }, //100KHz 0.325V    0.675V     0.324V
             };

    short tests = sizeof(test) / sizeof(TEST);

    // loop tests
    for (short i = 0; i < tests ; i++)
    {
        // awgnh waveform
        FloatM1D  waveSourceData = MATH.SineBin(SRC_NUM_SAMPLES_PER_CYCLE, test[i].amplitude, 1);

        DSP.DefineWaveform     ("SourceWave", awgnhPinML);
        DSP.SetLoopCount       ("SourceWave", 0);
        DSP.SetRange           ("SourceWave", test[i].range);
        DSP.SetFilter          ("SourceWave", test[i].filterType, 0.0);
	    DSP.SetSampleRate      ("SourceWave", SRC_SAMPLE_RATE);
        DSP.LoadWaveform       ("SourceWave", waveSourceData, true);
	    DSP.SetOffsetMode       (awgnhPinML, DSP_OFFSET_INTERNAL);
        DSP.Connect  (awgnhPinML, DSP_TO_DUT, DSP_MODE_SE);
	    DSP.SetGain  (awgnhPinML, 1.0, DSP_DIGITAL_GAIN);
	    DSP.SetGain  (awgnhPinML, 1.0, DSP_ANALOG_GAIN);
        DSP.Select   ("SourceWave", awgnhPinML);
        DSP.Prepare  ();
        DSP.Start    (awgnhPinML);

	    // wait for delay to start
	    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100e-3);

//	    EV_BreakPoint("use scope to verify source");

	    unsigned msrSamples = 10000;
        double   msrSampleRate = test[i].toneFrequency * test[i].numPoints * 2;
        printf("MeasureSampleRate: %f",msrSampleRate);

	    FloatM2D waveSampleData =  DigitizerStart(dignhPinML, StringS("MeasureWave"), 
					    UnsignedS(msrSamples), FloatS(msrSampleRate), FloatS(test[i].range/scaleFactor),       // waveform info
					    DSPOffsetModeS(DSP_OFFSET_INTERNAL), FloatS(0.0),                            // common Mode offset
					    false,                                                                     // down conversion
					    false);                                                                    // use analog bus

	    DSP.Stop(awgnhPinML);

	    DSP.DeleteAllWaveforms();

	    // check results
	    printf("----- %s\n", test[i].description);

	    float minVal=0;
	    float maxVal=0;       
       
	    for (utl_IPinMLIter iter = utl_PinML::GetInternal(dignhPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
	    {
	        int             pinIndex  = (*iter).GetPinIndex();
	        SITE            siteIndex = (*iter).GetSite();
	        const FloatS1D& data1     = waveSampleData[siteIndex][pinIndex];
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
	            printf("signal to noise ratio = %f\n", (double)magfft[bin]/(double)averageMagnitude);
	            printf("\n");
            #endif
	        // check min, max and frequency of the captured data
	        CHECK_CLOSE( -test[i].peak/scaleFactor, minVal, (0.3*(test[i].peak)));
	        CHECK_CLOSE(  test[i].peak/scaleFactor, maxVal, (0.3*(test[i].peak)));
            CHECK      ( toneDetected == true );
	    } //for pin iter

	    // delete waveform
	    DSP.Stop(awgnhPinML);
	    DSP.Disconnect(awgnhPinML, DSP_TO_DUT);
	    DSP.Disconnect(dignhPinML, DSP_TO_DUT);
	    DSP.DeleteAllWaveforms();
    } // for tests
  }  // valid tester
}


TEST(CommonModeOffset)
{

  if(ValidTester){
    printf("##### CommonModeOffset  ###########################################\n");
 
    awgnhPinML.Print();
    float scaleFactor =1;
//    if(DMDTester || DMDxTester)
//      scaleFactor = 2; //Interconnect loadboard has 6db pad from output of AWG to digitizer inputs
    printf("scaleFactor=%f\n",scaleFactor);
    DSP.Initialize( awgnhPinML );
    DSP.Initialize (dignhPinML);
    awgnhPinML.Print();
    // test data structure
    struct TEST
    {
      double            offset;
      DSP_OFFSET_MODE   mode;
      const char*       description;
    }
    
    //               
    //           offset           mode              description
    //			                                       
    test[] = { {  0.0,       DSP_OFFSET_INTERNAL,  "offset INTERNAL  0.0"    },
	           {  0.063,     DSP_OFFSET_INTERNAL,  "offset INTERNAL  0.063"  },//Max offset allowed
	           { -0.063,     DSP_OFFSET_INTERNAL,  "offset INTERNAL -0.063"  },//Max offset allowed
    };
    
    short tests = sizeof(test) / sizeof(TEST);
    
    //Create Sinewave
    FloatS1D awgData(ARY_SZ);
    FloatS radd=2*3.14159/ARY_SZ;
    for(int  i =0; i<ARY_SZ; i++){
      awgData[i] =0.5*sin(i*radd);
    }
    DSP.SetDUTImpedance(awgnhPinML,10e6);
    DSP.SetDUTImpedance(dignhPinML,10e6);
    // loop tests
    for (short i = 0; i < tests ; i++)
    {
	    DSP.DefineWaveform     ("Sine", awgnhPinML);
	    DSP.SetLoopCount       ("Sine", 0);
	    DSP.SetFilter          ("Sine", DSP_FILTER_BYPASS, 0.0);

	    DSP.LoadWaveform       ("Sine",awgData);

	    DSP.SetSampleRate      ("Sine", 100.0e6);
	    DSP.SetRange           ("Sine", 0.5);

	    DSP.SetOffsetMode       (awgnhPinML, test[i].mode);
	    DSP.SetCommonModeOffset (awgnhPinML, test[i].offset);

	    DSP.Connect  (awgnhPinML, DSP_TO_DUT, DSP_MODE_SE);	
	    DSP.SetGain  (awgnhPinML, 0, DSP_DIGITAL_GAIN);
	    DSP.SetGain  (awgnhPinML, 1, DSP_ANALOG_GAIN);

	    DSP.Select   ("Sine", awgnhPinML);
	    DSP.Prepare  ();
	    DSP.Start    (awgnhPinML);

	    // wait for delay to start
	    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100e-3);

	    printf("----- %s\n", test[i].description);
	    
        //EV_BreakPoint("use scope to verify source");

	    unsigned msrSamples = ARY_SZ;
	    double   msrSampleRate = 100.0e6;
	
	    DSP.DisableLowSamplingMode     (dignhPinML);
	    DSP.DefineWaveform             ("MeasureWave", dignhPinML);
	    DSP.SetSampleRate              ("MeasureWave", msrSampleRate);
	    DSP.SetPoints                  ("MeasureWave", msrSamples);
	    DSP.SetFilter                  ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
	    DSP.SetRange                   ("MeasureWave", 0.5/scaleFactor);

	    DSP.Connect                (dignhPinML, DSP_TO_DUT, DSP_MODE_SE);	
	    DSP.SetOffsetMode          (dignhPinML, DSP_OFFSET_GROUND);
	    DSP.SetCommonModeOffset    (dignhPinML, 0.0); 
	    // Select and prepare waveform
	    DSP.Select   ("MeasureWave", dignhPinML);
	    DSP.Prepare();

	    // wait for delay to start
	    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100.0e-3);

	    // Start the digitizer and wait for capture to finish
	    DSP.SetTimeout(((float)msrSamples/(float)msrSampleRate) * 2);
	    //DSP.DriverCommand("DUMP_STATUS");
	    DSP.Start(dignhPinML);
        BoolM1D timeout = DSP.Wait(dignhPinML);
        CHECK(false==timeout);

	    // Read the waveform
	    FloatM2D simData(dignhPinML.GetNumPins(), msrSamples);
	    FloatM2D waveData(dignhPinML.GetNumPins(), msrSamples);
	    DSP.ReadWaveform("MeasureWave", dignhPinML, waveData, simData);
             
	    DSP.Stop(awgnhPinML);

	    DSP.DeleteAllWaveforms();
	    DSP.DeleteAllSequences();

	    float minVal=0;
	    float maxVal=0;

	    for (utl_IPinMLIter iter = utl_PinML::GetInternal(dignhPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
	    {
	        int             pinIndex  = (*iter).GetPinIndex();
	        printf("pinIndex=%d \n",pinIndex);
	        SITE            siteIndex = (*iter).GetSite();
	        const FloatS1D& data1     = waveData[siteIndex][pinIndex];
	        float           minVal    = MATH.Min(data1);
	        float           maxVal    = MATH.Max(data1);
	        float           avgVal    = MATH.Average(data1);

	        float offsetN = (-0.5 + test[i].offset)/scaleFactor;
	        float offsetP = (0.5 + test[i].offset)/scaleFactor;
	        float limit = 0.1*offsetP;

            #ifdef DEBUG_TEST
	            printf("minVal=%f  maxVal=%f  avg=%f\n", minVal, maxVal, avgVal);
	            printf("offsetN=%f offsetP=%f limit=%f\n",offsetN,offsetP,limit);
            #endif
	        // check min, max and frequency of the captured data
	        CHECK_CLOSE (offsetN, minVal, limit);
	        CHECK_CLOSE (offsetP, maxVal, limit);

	    }
	
	    //EV_BreakPoint("here");   // <----------------------------------- break here to view the waveform
	    // delete waveform
	    DSP.Stop(awgnhPinML);
	    DSP.Disconnect(awgnhPinML, DSP_TO_DUT);
	    DSP.Disconnect(dignhPinML, DSP_TO_DUT);    
    } // for tests
  } //if valid tester
}


TEST(CommonModeOffset2)
{
    if (ValidTester){ 
        printf("##### CommonModeOffset2  ##########################################\n");
        DSP.Initialize( awgnhPinML );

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
        test[] = { {  0.0,       DSP_OFFSET_INTERNAL,  "offset INTERNAL  0.0"    },
	               {  0.063,     DSP_OFFSET_INTERNAL,  "offset INTERNAL  0.063"  },
	               { -0.063,     DSP_OFFSET_INTERNAL,  "offset INTERNAL -0.063"  },
                 };

        short tests = sizeof(test) / sizeof(TEST);
        
        //Create Sinewave
        FloatS1D awgData(ARY_SZ);
        FloatS radd=2*3.14159/ARY_SZ;
        for(int  i =0; i<ARY_SZ; i++){
          awgData[i] =0.3*sin(i*radd);
        }

 	    DSP.DefineWaveform     ("Sine", awgnhPinML);
        DSP.SetLoopCount       ("Sine", 0);
        DSP.SetFilter          ("Sine", DSP_FILTER_BYPASS, 0.0);
	    DSP.LoadWaveform       ("Sine",awgData);

        DSP.SetSampleRate      ("Sine", 100.0e6);
        DSP.SetRange           ("Sine", 0.3);

        DSP.Connect             (awgnhPinML, DSP_TO_DUT, DSP_MODE_SE);	
        DSP.SetOffsetMode       (awgnhPinML, DSP_OFFSET_INTERNAL);
        DSP.SetCommonModeOffset (awgnhPinML, 0.0);

        DSP.SetGain  (awgnhPinML, 1.0, DSP_DIGITAL_GAIN);
        DSP.SetGain  (awgnhPinML, 1.0, DSP_ANALOG_GAIN);

        DSP.Select   ("Sine", awgnhPinML);
        DSP.Prepare  ();
        DSP.Start    (awgnhPinML);

        // wait for delay to start
        (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100e-3);


        unsigned msrSamples = ARY_SZ;
        double   msrSampleRate = 100.0e6;

        DSP.DisableLowSamplingMode     (dignhPinML);
        DSP.DefineWaveform             ("MeasureWave", dignhPinML);
        DSP.SetSampleRate              ("MeasureWave", msrSampleRate);
        DSP.SetPoints                  ("MeasureWave", msrSamples);
        DSP.SetFilter                  ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
        DSP.SetRange                   ("MeasureWave", 0.6);

        DSP.Connect                (dignhPinML, DSP_TO_DUT, DSP_MODE_SE);	
        DSP.SetOffsetMode          (dignhPinML, DSP_OFFSET_GROUND);
        DSP.SetCommonModeOffset    (dignhPinML, 0.0); 

        // loop tests
        for (short i = 0; i < tests ; i++)
        {
	        printf("----- %s\n", test[i].description);
	        //EV_BreakPoint("use scope to verify source");

	        // change awghsb offset 
	        DSP.SetOffsetMode       (awgnhPinML, test[i].mode);
	        DSP.SetCommonModeOffset (awgnhPinML, test[i].offset);

	        // Select and prepare waveform
	        DSP.Select   ("MeasureWave", dignhPinML);
	        DSP.Prepare();

	        // wait for delay to start
	        (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100.0e-3);

	        // Start the digitizer and wait for capture to finish
	        DSP.SetTimeout(((float)msrSamples/(float)msrSampleRate) * 2);
	        DSP.Start(dignhPinML);
			BoolM1D timeout = DSP.Wait(dignhPinML);
			CHECK(false==timeout);

	        // Read the waveform
	        FloatM2D simData(dignhPinML.GetNumPins(), msrSamples);
	        FloatM2D waveData(dignhPinML.GetNumPins(), msrSamples);
	        DSP.ReadWaveform("MeasureWave", dignhPinML, waveData, simData);

            //	DSP.Stop(dignhPinML);

	        float minVal=0;
	        float maxVal=0;

	        for (utl_IPinMLIter iter = utl_PinML::GetInternal(dignhPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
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
	            CHECK_CLOSE ( -0.6+test[i].offset, minVal, (0.2*fabs(0.6+test[i].offset)) );
	            CHECK_CLOSE (  0.6+test[i].offset, maxVal, (0.2*fabs(0.6+test[i].offset)) );
	        } // for pin iter
        } // for tests

        DSP.Disconnect(awgnhPinML, DSP_TO_DUT);
        DSP.Disconnect(dignhPinML, DSP_TO_DUT);

        DSP.DeleteAllWaveforms();
        DSP.DeleteAllSequences();
    } // valid tester
}


TEST(Upconversion)
{
 if (ValidTester){
    // display test
    printf("##### Upconversion ################################################\n");

    unsigned numSamples  = 4096;
    double   sampleRate  = 40.96e6;
    double   carrierFreq = sampleRate/4.0;

    DSP.Initialize(awgnhPinML);

    DSP.Connect             (awgnhPinML, DSP_TO_DUT, DSP_MODE_SE); 
    DSP.Connect             (dignhPinML, DSP_TO_DUT, DSP_MODE_SE);

    //Create Sinewave
    FloatS1D awgData(ARY_SZ);
    FloatS radd=2*3.14159/ARY_SZ;
    for(int  i =0; i<ARY_SZ; i++){
      awgData[i] =0.3*sin(i*radd);
    }
    
    
    DSP.DefineWaveform     ("DC_0_5V", awgnhPinML);
    DSP.SetLoopCount       ("DC_0_5V", 0);
    DSP.SetFilter          ("DC_0_5V", DSP_FILTER_BYPASS, 0.0);
    DSP.LoadWaveform       ("DC_0_5V", awgData);

    DSP.SetSampleRate      ("DC_0_5V", sampleRate); 
    DSP.SetRange           ("DC_0_5V", 0.3);

    DSP.Connect             (awgnhPinML, DSP_TO_DUT, DSP_MODE_SE);	
    DSP.SetGain             (awgnhPinML, 1.0, DSP_DIGITAL_GAIN);
    DSP.SetGain             (awgnhPinML, 1.0, DSP_ANALOG_GAIN);
    DSP.SetOffsetMode       (awgnhPinML, DSP_OFFSET_INTERNAL);
    DSP.SetCommonModeOffset (awgnhPinML, 0.0);              

    DSPQInversionM1D  qInvertM1D     (awgnhPinML.GetNumPins(), DSP_Q_NORMAL);
    FloatM1D          carrierFreqM1D (awgnhPinML.GetNumPins(), carrierFreq );
    DSP.EnableUpconversionMode(awgnhPinML, carrierFreqM1D, qInvertM1D); 

    DSP.Select  ("DC_0_5V", awgnhPinML);
    DSP.Prepare ();

    DSP.Start   (awgnhPinML);

    // Define a waveform to contain the digitized input signal
    DSP.DefineWaveform ("MeasureWave", dignhPinML);
    DSP.SetSampleRate  ("MeasureWave", sampleRate*2);
    DSP.SetRange       ("MeasureWave", 0.3);
    DSP.SetPoints      ("MeasureWave", numSamples*2);
    DSP.SetFilter      ("MeasureWave", DSP_FILTER_BYPASS, 0.0);
    
    DSP.DisableLowSamplingMode(dignhPinML);               
    //    DSP.SetOffsetMode         (dignhPinML, DSP_OFFSET_GROUND);
    //    DSP.SetCommonModeOffset   (dignhPinML, 0.0);              

    // Select and prepare waveform
    DSP.Select("MeasureWave", dignhPinML);
    DSP.Prepare();
    
    // A delay to allow for source to start
    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100.0e-3);

    // Start the digitizer and wait for capture to finish
    DSP.SetTimeout(2.0 * numSamples/sampleRate);
    DSP.Start(dignhPinML);
	BoolM1D timeout = DSP.Wait(dignhPinML);
	CHECK(false==timeout);
    
    // Read the waveform
    FloatM2D simData(dignhPinML.GetNumPins(), numSamples*2);
    FloatM2D waveData(dignhPinML.GetNumPins(), numSamples*2);
    DSP.ReadWaveform("MeasureWave", dignhPinML, waveData, simData);
    
    //EV_BreakPoint("here");    //<----------------------------------- break here to view the waveform

    DSP.Disconnect(awgnhPinML, DSP_TO_DUT);
    DSP.Disconnect(dignhPinML, DSP_TO_DUT);

    float minVal=0;
    float maxVal=0;
    for (utl_IPinMLIter iter = utl_PinML::GetInternal(dignhPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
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
	    float   totalMagnitude = 0.0, maxMagnitude = 0.0; 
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
	    bool  toneDetected     = (peakLevel > 0.01000) ? true : false;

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
        printf("       Checking tone detected\n");
	    CHECK      (toneDetected == true);
        //CHECK_CLOSE(-0.60, minVal, 0.60*0.40);
        //CHECK_CLOSE( 0.60, maxVal, 0.60*0.40);
    } // for pin iter

    DSP.Stop(awgnhPinML);

    DSP.Disconnect(awgnhPinML, DSP_TO_DUT);
    DSP.Disconnect(dignhPinML, DSP_TO_DUT);

    // delete waveform
    DSP.DeleteAllWaveforms();
    DSP.DeleteAllSequences();


  }
}

TEST(Markers)
{
    if (ValidTester)
    { 
        // display test
        printf("##### Markers #########################################\n");
        FloatM2D simData (dignhPinML.GetNumPins(), NUM_POINTS);
        FloatM2D waveData(dignhPinML.GetNumPins(), NUM_POINTS);

        DSP.Initialize(awgnhPinML);
        DSP.Initialize(dignhPinML);

		float scaleFactor =1;
		bool testerDMD=false;
		testerDMD=isDMDTester();
		if(!testerDMD)
		{
			//printf("  Diamond Tester Detected. Setting scale factor and impedence accordingly\n");
			scaleFactor = 2; //Interconnect loadboard has 6db pad from output of AWG to digitizer inputs
		}

        // Source is looped with marker at the beginning 
        // of the source waveform

        //Create Sinewave
        FloatS1D awgData(NUM_POINTS);
        FloatS radd=200*3.14159/NUM_POINTS;
        for(int  i =0; i<NUM_POINTS; i++){
          awgData[i] =0.3*sin(i*radd);
        }
        
        //Marker arrays
        UnsignedM1D mCount(1);
        mCount.SetValue(0, NUM_POINTS/4);      // 1/4 waveform delay
        
        // set up awgnh
        DSP.Connect           (awgnhPinML, DSP_TO_DUT, DSP_MODE_SE);   
        DSP.SetOffsetMode     (awgnhPinML, DSP_OFFSET_INTERNAL);

        DSP.DefineWaveform    ("SourceWave", awgnhPinML);
        DSP.SetLoopCount      ("SourceWave", 1);
        DSP.SetFilter         ("SourceWave", DSP_FILTER_BYPASS, 0.0);
        DSP.LoadWaveform      ("SourceWave",awgData);

        DSP.SetSampleRate     ("SourceWave", 10e6);
        DSP.SetRange          ("SourceWave", 0.3);

        DSP.EnableMarker      (awgnhPinML, DSP_MARKER_ALL);
	    DSP.ClearMarker       ("SourceWave", awgnhPinML);
        DSP.LoadMarkers       ("SourceWave", awgnhPinML, DSP_MARKER_ALL, mCount, false);


        DSP.Select            ("SourceWave", awgnhPinML);  
        DSP.Prepare           ();
        
        // set up dignh
        DSP.Connect               (dignhPinML, DSP_TO_DUT, DSP_MODE_SE);
        DSP.DisableLowSamplingMode(dignhPinML);

        DSP.DefineWaveform        ("MeasureWave", dignhPinML);
        DSP.SetSampleRate         ("MeasureWave", 10e6);
        DSP.SetPoints             ("MeasureWave", NUM_POINTS);
        DSP.SetFilter             ("MeasureWave", DSP_FILTER_LOW_PASS, 50e6);
        DSP.SetRange              ("MeasureWave", 0.3/scaleFactor);
        DSP.Select                ("MeasureWave", dignhPinML);
        DSP.Prepare               ();

        DSP.SetOffsetMode         (dignhPinML, DSP_OFFSET_GROUND);
        DSP.SetCommonModeOffset   (dignhPinML, 0.0);

//        DSP.ConnectTrigger        (dignhPinML, DSP_TRIGGER_MARKER_1); 
        DSP.ConnectTrigger(dignhPinML,DSP_TRIGGER_AWG_START);
        DSP.Start             (dignhPinML);
        // wait 2s
        (UTL_DELAY_MANAGER::GetDelayManager())->Wait(2);
        
        DSP.Start             (awgnhPinML);    

        DSP.SetTimeout(2*NUM_POINTS/10e6);
        BoolM1D timeout = DSP.Wait(dignhPinML);
        CHECK(false==timeout);
        
        DSP.ReadWaveform("MeasureWave", dignhPinML, waveData, simData);

        for (int pinIndex=0; pinIndex<dignhPinML.GetNumPins(); pinIndex++)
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

	            // measured with triggering the DIG from the source wave;
	            // should measure waveform
	            CHECK_CLOSE(0.3/scaleFactor,  fabs(minVal), 0.1);
	            CHECK_CLOSE(0.3/scaleFactor,  fabs(maxVal), 0.1);
            }
        }

        DSP.Stop(awgnhPinML);
        DSP.Disconnect(awgnhPinML, DSP_TO_DUT);
        DSP.Disconnect(dignhPinML, DSP_TO_DUT);

        DSP.DeleteAllWaveforms();
        DSP.DeleteAllSequences();
    } //Valid_tester
}

FloatM RunStaticDCTest(float staticDC)
{
    DSP.Initialize(awgnhPinML);
    DSP.Initialize(dignhPinML);

    ////////////////////////////////////
    // CONNECTION
    ///////////////////////////////////
    DSP.Connect(awgnhPinML, DSP_TO_DUT, DSP_MODE_SE);
    DSP.Connect(dignhPinML, DSP_TO_DUT, DSP_MODE_SE);

    DSP.SetDUTImpedance(awgnhPinML,10e6);
    DSP.SetDUTImpedance(dignhPinML,10e6);

    DSP.SetOffsetMode      (awgnhPinML, DSP_OFFSET_INTERNAL);
    DSP.SetCommonModeOffset(awgnhPinML, 0.0);

    DSP.SetStaticDCOutput (awgnhPinML, FloatM(staticDC));

    // wait 100ms
    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100.0e-3);

    ///////////////////////////////////
    // set up dighsb
    ///////////////////////////////////
    DSP.DisableLowSamplingMode(dignhPinML);
    DSP.DefineWaveform        ("MeasureWave", dignhPinML);
    DSP.SetSampleRate         ("MeasureWave", 10e6);
    DSP.SetPoints             ("MeasureWave", NUM_POINTS);
    DSP.SetFilter             ("MeasureWave", DSP_FILTER_LOW_PASS, 50e6);
    DSP.SetRange              ("MeasureWave", 0.3);
    DSP.Select                ("MeasureWave", dignhPinML);

    DSP.SetOffsetMode         (dignhPinML, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset   (dignhPinML, 0.0);

    DSP.Prepare               ();
    DSP.Start                 (dignhPinML);

    DSP.SetTimeout(10);
	FloatM2D simData (dignhPinML.GetNumPins(), NUM_POINTS);
	FloatM2D waveData(dignhPinML.GetNumPins(), NUM_POINTS);
	BoolM1D timeout = DSP.Wait(dignhPinML);
	if(false != timeout)
	{
		printf("RunStaticDCTest: Digitizer timed out. No data available");
	}
	else
	{
		////////////////////////////////////
		// Read back measure
		////////////////////////////////////

		DSP.ReadWaveform("MeasureWave", dignhPinML, waveData, simData);
	}
    
    FloatM averageM;
    for (int pinIndex=0; pinIndex<dignhPinML.GetNumPins(); pinIndex++)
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
    DSP.Stop(awgnhPinML);

    DSP.Disconnect(awgnhPinML, DSP_TO_DUT);
    DSP.Disconnect(dignhPinML, DSP_TO_DUT);

    DSP.DeleteAllWaveforms();
    DSP.DeleteAllSequences();
    return averageM;
}



TEST(StaticDC)
{
   if (ValidTester){ 

    // display test
    printf("##### StaticDC  ###################################################\n");
    
    FloatM averageM;
    float  errMargin = 0.10;    

    printf("----- static DC: 0.3V \n");
    averageM = RunStaticDCTest(0.3);
    CHECK_CLOSE(0.3, averageM, 0.3*errMargin);

    // static DC:0.2V  
    printf("----- static DC: 0.2V \n");
    averageM = RunStaticDCTest(0.2);
    CHECK_CLOSE(0.2, averageM, 0.2*errMargin);

    // static DC:-0.3V  
    printf("----- static DC:-0.3V \n");
    averageM = RunStaticDCTest(-0.3);
    CHECK_CLOSE(-0.3, averageM, 0.3*errMargin);

    // static DC:-0.2V  
    printf("----- static DC:-0.2V \n");
    averageM = RunStaticDCTest(-0.2);
    CHECK_CLOSE(-0.2, averageM, 0.2*errMargin);

  }
}


TEST(EnableInterpolationMode)
{
   if (ValidTester)
   {    
   
        // display test
        printf("##### LoadWaveform w/ EnableInterpolationMode(TRUE)  ##############\n");
        DSP.Initialize(awgnhPinML);
        DSP.Initialize(dignhPinML);
        DSP.DeleteAllWaveforms();

        //Create Sinewave
        FloatS1D awgData(NUM_POINTS);
        FloatS radd=2*3.14159/NUM_POINTS;
        for(int  i =0; i<NUM_POINTS; i++){
          awgData[i] =0.3*sin(i*radd);
        }
        
        // set up awgnh
        DSP.Connect           (awgnhPinML, DSP_TO_DUT, DSP_MODE_SE);   
        DSP.SetOffsetMode     (awgnhPinML, DSP_OFFSET_INTERNAL);
        DSP.EnableInterpolationMode(awgnhPinML);

        DSP.DefineWaveform    ("SourceWave", awgnhPinML);
        DSP.SetLoopCount      ("SourceWave", 0);
        DSP.SetFilter         ("SourceWave", DSP_FILTER_BYPASS, 0.0);
        DSP.LoadWaveform      ("SourceWave", awgData);

        DSP.SetSampleRate     ("SourceWave", 46296296.2962962963);
        DSP.SetRange          ("SourceWave", 0.3);


        CHECK(DSP.GetPoints   ("SourceWave") == NUM_POINTS);
        DSP.Select            ("SourceWave", awgnhPinML);  
        DSP.Prepare();
        
	    DSP.Disconnect(awgnhPinML, DSP_TO_DUT);
	    DSP.Disconnect(dignhPinML, DSP_TO_DUT);
	    DSP.DeleteAllWaveforms();
	    DSP.DeleteAllSequences();
    }
}


FloatM RunStopDCTest(float stopDC, BoolS holdEnabled, BoolS holdModeLast)
{
    DSP.Initialize(awgnhPinML);
    DSP.Initialize(dignhPinML);

    ////////////////////////////////////
    // CONNECTION
    ///////////////////////////////////
    DSP.Connect(awgnhPinML, DSP_TO_DUT, DSP_MODE_SE);
    DSP.Connect(dignhPinML, DSP_TO_DUT, DSP_MODE_SE);

    //Create  DC wave
    FloatS1D awgData(NUM_POINTS, stopDC);

    // set up awgnh
    DSP.DefineWaveform    ("SourceWave", awgnhPinML);

    DSP.SetLoopCount      ("SourceWave", 1);
    
    DSP.SetFilter         ("SourceWave", DSP_FILTER_BYPASS, 0.0);
    DSP.LoadWaveform      ("SourceWave", awgData);

    DSP.SetOffsetMode     (awgnhPinML, DSP_OFFSET_INTERNAL);
    DSP.SetCommonModeOffset (awgnhPinML, 0.0);
    DSP.SetRange           ("SourceWave", 0.3);
	DSP.SetSampleRate      ("SourceWave", 1e6);
	DSP.SetGain  (awgnhPinML, 1.0, DSP_DIGITAL_GAIN);
	DSP.SetGain  (awgnhPinML, 1.0, DSP_ANALOG_GAIN);

//    DSP.SetDUTImpedance(awgnhPinML, 1e7);

	DSP.SetDUTImpedance(awgnhPinML,50);
	DSP.SetDUTImpedance(dignhPinML,50);

    if(holdEnabled && !holdModeLast)
    	DSP.SetStaticDCOutputOnStop (awgnhPinML, (FloatM)stopDC);

    DSP.Select   ("SourceWave", awgnhPinML);
    DSP.Prepare  ();


    ///////////////////////////////////
    // set up dighsb
    ///////////////////////////////////
    DSP.DisableLowSamplingMode(dignhPinML);
    DSP.DefineWaveform        ("MeasureWave", dignhPinML);
    DSP.SetSampleRate         ("MeasureWave", 10e6);
    DSP.SetPoints             ("MeasureWave", NUM_POINTS);
    DSP.SetFilter             ("MeasureWave", DSP_FILTER_LOW_PASS, 50e6);
    DSP.SetRange              ("MeasureWave", 0.3);

    DSP.SetOffsetMode         (dignhPinML, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset   (dignhPinML, 0.0);

    DSP.Select                ("MeasureWave", dignhPinML);
    DSP.Prepare               ();

    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(20.0e-3);

    DSP.ConnectTrigger(dignhPinML,DSP_TRIGGER_AWG_START);

    DSP.Start    (dignhPinML);
     // wait 100ms
    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100.0e-3);
    DSP.Start    (awgnhPinML);

    if(holdEnabled && holdModeLast)
    {
         // wait 10ms
        (UTL_DELAY_MANAGER::GetDelayManager())->Wait(10.0e-3);
        DSP.Stop(awgnhPinML, BoolM1D(awgnhPinML.GetNumPins(), true));
    }
    
    if(!holdEnabled)
        DSP.Stop(awgnhPinML);
    

    DSP.SetTimeout(1);

	BoolM1D timeOut=DSP.Wait (dignhPinML);
	if (timeOut == TRUE)
	{
		printf("Test FAIL: dignh capture timeout\n");
		DSP.Stop(awgnhPinML);

		DSP.Disconnect(awgnhPinML, DSP_TO_DUT);
		DSP.Disconnect(dignhPinML, DSP_TO_DUT);

		DSP.DeleteAllWaveforms();
		DSP.DeleteAllSequences();
		return (FloatM(-10.0e-33));
	}
	BoolM1D timeout = DSP.Wait(dignhPinML);
	FloatM2D simData (dignhPinML.GetNumPins(), NUM_POINTS);
	FloatM2D waveData(dignhPinML.GetNumPins(), NUM_POINTS);
	if(false != timeout)
	{
		printf("RunStopDCTest: Digitizer timed out. No data available");
	}
	else
	{
		////////////////////////////////////
		// Read back measure
		////////////////////////////////////

		DSP.ReadWaveform("MeasureWave", dignhPinML, waveData, simData);
	}
    
    FloatM averageM;
    for (int pinIndex=0; pinIndex<dignhPinML.GetNumPins(); pinIndex++)
    {
        for (int site=0; site<ActiveSites.GetNumSites(); site++)
        {
            SITE            siteIndex = (SITE)(site+1);
            const FloatS1D& data1     = waveData[siteIndex][pinIndex];
            FloatS1D data2(NUM_POINTS/4);
            int offset = 3*NUM_POINTS/4;
            for(int i = 0; i<NUM_POINTS/4; i++)
            {
                data2[i]= data1[offset+i];
            }

            //#ifdef DEBUG_TEST
	                printf("data1 - Full Capture: minVal %f   maxVal %f   avgVal %f\n", (float)MATH.Min(data1), (float)MATH.Max(data1), (float)MATH.Average(data1));
	                printf("data2 - last 25%%:     minVal %f   maxVal %f   avgVal %f\n", (float)MATH.Min(data2), (float)MATH.Max(data2), (float)MATH.Average(data2));
            //#endif
	        averageM[siteIndex] = MATH.Average(data2);
	    }
    }

    /////////////////////////////////////
    // house cleaning
    /////////////////////////////////////
    DSP.Stop(awgnhPinML);

    DSP.Disconnect(awgnhPinML, DSP_TO_DUT);
    DSP.Disconnect(dignhPinML, DSP_TO_DUT);

    DSP.DeleteAllWaveforms();
    DSP.DeleteAllSequences();
    return averageM;
}

TEST(StopHoldLastValue)
{

 if (ValidTester){
 
    printf("##### Stop() with HoldLastValue  ##################################\n");

	float scaleFactor =1;
	bool testerDMD=false;

	testerDMD=isDMDTester();
	if(!testerDMD)
	{
		scaleFactor = 2; //Interconnect loadboard has 6db pad from output of AWG to digitizer inputs
	}

    // test data structure
    struct TEST
    {
        double            stop;
        bool              holdEnabled;
        bool              holdLastValue;
        const char*      description;
    }

    //            DC level   holdEnabled    holdLastValue  description
    //			                                       
    test[] = { {  0.300,    true,          true,          "HoldLastValue  at   0.3v"  },
	           { -0.300,    true,          true,          "HoldLastValue  at  -0.3v"  },
	           {  0.300,    true,          false,         "SetDC on Stop  at   0.3v"  },
	           { -0.300,    true,          false,         "SetDC on Stop  at  -0.3v"  },
	//           {  0.300,    false,         false,         "Hold disabled  expect 0v"  },
	//           { -0.300,    false,         true,          "Hold disabled  expect 0v"  },
             };

    short tests = sizeof(test) / sizeof(TEST);

    // loop tests
    for (short i = 0; i < tests ; i++)
    {
	    // check results
	    printf("----- %s V\n", test[i].description);

        FloatM avgVal = RunStopDCTest(test[i].stop, (BoolS)test[i].holdEnabled, (BoolS)test[i].holdLastValue);

	    // check min, max and frequency of the captured data
	    if (test[i].holdEnabled)
	    {
		    CHECK_CLOSE ( test[i].stop/scaleFactor, avgVal, 0.5*fabs(test[i].stop) );
	    }
	    else
	    {
		    CHECK_CLOSE ( 0.0, avgVal, 0.01 );
	    }
	    //EV_BreakPoint("before Disconnect");
    } //for
 } //valid tester
}


bool CHECK_GLITCH(FloatM1D measVal,unsigned arySz,const char * text,unsigned deltaMultiplier)
{
	FloatM    maxVal    = MATH.Max(measVal);
	FloatM    minVal    = MATH.Min(measVal);
	double delta;
    //double max;
	Sites SavedSites = ActiveSites;
    bool testResult = false; // no glitch detected
    
    
 	for(SiteIter site = SavedSites.Begin(); !site.End(); ++site)
	{

		SITE siteIndex= (site).GetValue();
#if 0
		delta = (maxVal[siteIndex]/arySz)*deltaMultiplier;
		max = fabs(maxVal[siteIndex]) > fabs(minVal[siteIndex]) ? fabs(maxVal[siteIndex]): fabs(minVal[siteIndex]);
        
		double lastVal = measVal[siteIndex][0];
		double diff;
		for(int i=0; i<arySz; i++)
        {
			diff= measVal[siteIndex][i] -lastVal;
			if(fabs(diff)>fabs(delta))
            {
				if(text==NULL)
                {
					printf("\nCHECK_GLITCH ***ERROR***: waveformVal=%f lastValVal=%f site=%d i=%d diff=%f delta=%f\n",
								measVal[siteIndex][i], lastVal, siteIndex, i, fabs(diff), fabs(delta));
				}else
					printf("\nCHECK_GLITCH ***ERROR*** %s: waveformVal=%f lastValVal=%f site=%d i=%d diff=%f delta=%f\n",
								text, measVal[siteIndex][i], lastVal, siteIndex, i, fabs(diff), fabs(delta));
		        testResult=true;
				break;
			}else
				lastVal=measVal[siteIndex][i];
		}
#else
		//max = fabs(maxVal[siteIndex]) > fabs(minVal[siteIndex]) ? fabs(maxVal[siteIndex]): fabs(minVal[siteIndex]);        
		double diff;
        double limit;
		double lastVal = measVal[siteIndex][0];
        double movingAvg = 0.0;
		for(int i=0; i<10; i++)
        {
            movingAvg += fabs(measVal[siteIndex][i]-lastVal)/10;
			lastVal    = measVal[siteIndex][i];
        }
                
        lastVal = measVal[siteIndex][0];
		for(int i=0; i<arySz; i++)
        {
			diff = fabs(measVal[siteIndex][i] - lastVal);
            limit = movingAvg*4;
			if(diff>limit)
            {
				if(text==NULL)
                {
					printf("\nCHECK_GLITCH ***ERROR***: waveformVal=%f lastValVal=%f mvgAvg of diffs=%f site=%d i=%d diff=%f limit=%f\n",
								measVal[siteIndex][i], lastVal, movingAvg, siteIndex, i, diff, limit);
				}else
					printf("\nCHECK_GLITCH ***ERROR*** %s: waveformVal=%f lastValVal=%f mvgAvg of diffs=%f site=%d i=%d diff=%f limit=%f\n",
								text, measVal[siteIndex][i], lastVal, movingAvg, siteIndex, i, diff, movingAvg*4);
		        testResult=true;
				break;
			}else {
                movingAvg += (movingAvg *0.9) + (diff * 0.1);
				lastVal=measVal[siteIndex][i];
            }
		}

#endif
    }
    
    return testResult;
}

/*****************************************************************
******************************************************************
*       SetupAwgWaveform
******************************************************************
********************* ********************************************/
void SetupAwgWaveform(StringS waveName,PinML awgPin,UnsignedS loopCount, DSPFilterTypeS filter, FloatM filterFreq, 
										FloatM range, UnsignedS points, FloatM sampleRate)
{
	DSP.DefineWaveform     (waveName, awgPin);
	DSP.SetLoopCount       (waveName, loopCount);
	DSP.SetFilter          (waveName, DSP_FILTER_BYPASS, filterFreq);
	DSP.SetRange           (waveName, range);
	DSP.SetPoints          (waveName,points);	  
	DSP.SetSampleRate      ("AwgWave", sampleRate);
}

/******************************************************************
*******************************************************************
*                BasicBBLoopbackTest
*******************************************************************
******************************************************************/

TEST(BasicBBLoopback)
{

    PinML awgPin = awgnhPinML[0];   //AWG 1
    PinML digPin = dignhPinML[0];   //DIG 2
    PinML allDigPins = dignhPinML;

    UnsignedS awgArySz;
    UnsignedS digArySz;
	FloatS awgSampleRate;
	BoolS decimation;
    
    FloatS digSampleRate = 102.4e6;
	BoolS lowPrecision = FALSE;
    BoolS lowSampling = TRUE;

          
    // test data structure
    struct TEST
    {
        UnsignedS         awgArySz;
        UnsignedS         digArySz;
        FloatS            awgSampleRate;
        BoolS             decimation;
        const char*      description;
    }

    //            awgArySz   digArySz AwgSampleRate decimation
    //			                                       
    test[] = { 
	            { 1024/64,  16*64,    102.4e6/64,   FALSE, "No Decimation"}, 
	            { 1024/32,  33,       102.4e6/32,   TRUE,  "Decimation"}, 
             };

    short tests = sizeof(test) / sizeof(TEST);

    Sites SavedSites = ActiveSites;
    FloatS Z =10e6;

    printf("##### BasicBBLoopbackTest  #############  \n");

    float scaleFactor =1;
    bool testerDMD = isDMDTester();
    if(testerDMD){
	    scaleFactor = 2; //Interconnect loadboard has 6db pad from output of AWG to digitizer inputs
	    Z=50; //Interconnect must have all digititers terminated in 50 ohms
    }

    // loop tests
    for(int testNum=0; testNum<tests; testNum++)
    {
        awgArySz = test[testNum].awgArySz;
        digArySz = test[testNum].digArySz;
	    awgSampleRate = test[testNum].awgSampleRate;
        decimation = test[testNum].decimation;
        printf("    %s\n",test[testNum].description);
          
	    DSP.Initialize(awgPin);
	    DSP.Initialize(digPin);

	    DSP.SetDUTImpedance(awgPin,Z);
	    if(testerDMD)
		    DSP.SetDUTImpedance(allDigPins,Z);  //Need to terminate all dig pins
	    else
		    DSP.SetDUTImpedance(digPin,Z);

        FloatS awgRange = 0.5/((Z==50) ?2:1);
        FloatS digRange = awgRange/((testerDMD == true)?2 :1);//because of 6dBm splitter in Interconnect Board

        //Create Sinewave
        FloatM1D awgData(awgArySz);
        FloatS radd=2*3.14159/awgArySz;
        FloatS  radd2=2*3.14159/(awgArySz/2);
        for(SiteIter siteIter = SavedSites.Begin(); !siteIter.End(); ++siteIter)
	    {
		    SITE            site= (siteIter).GetValue();; 		
		    for(int  i =0; i<awgArySz; i++)
		    {
			    if(site==SITE_1)
				    awgData[site][i] =sin(i*radd);
			    else if(site == SITE_2)
				    awgData[site][i] =-sin(i*radd);
		    }
	    }

	    if(lowSampling)
		    DSP.EnableLowSamplingMode(awgPin);
	    else
		    DSP.DisableLowSamplingMode(awgPin);

	    if(lowPrecision)
		    DSP.EnableLowPrecisionMode(digPin);
	    else
		    DSP.DisableLowPrecisionMode(digPin);

	    //Setup AWG
	    SetupAwgWaveform("AwgWave",awgPin,0,DSP_FILTER_BYPASS,0.0,awgRange,awgArySz,awgSampleRate);
	    DSP.LoadNormalizedWaveform("AwgWave",awgData);

	    DSP.SetOffsetMode       (awgPin, DSP_OFFSET_INTERNAL);
	    DSP.SetCommonModeOffset (awgPin, 0.0);
	    DSP.Connect             (awgPin, DSP_TO_DUT, DSP_MODE_SE);	
	    DSP.SetGain             (awgPin, 1, DSP_DIGITAL_GAIN);
	    DSP.SetGain             (awgPin, 1, DSP_ANALOG_GAIN);
	    DSP.Select ("AwgWave", awgPin);
	    DSP.Prepare  ();
	    TIME.Wait(0.005);
	    DSP.Start    (awgPin);

	    //DumpFPGARegisters(1);
	    UnsignedM1D ir=DSP.GetInterpolationRatio(awgPin);
	    UnsignedS interpolationRatio=ir[SITE_1][0]; //All sites the same

	    //Setup DIG
	    DSP.DisableLowSamplingMode     (digPin);
	    DSP.DefineWaveform             ("MeasureWave", digPin);
	    DSP.SetSampleRate              ("MeasureWave", digSampleRate);
	    DSP.SetPoints                  ("MeasureWave", digArySz);
	    DSP.SetFilter                  ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
	    DSP.SetRange                   ("MeasureWave", digRange);

	    if(decimation){
		    if(interpolationRatio>1)
			    DSP.SetDecimationRatio         ("MeasureWave", interpolationRatio);
		    else
			    DSP.SetDecimationRatio         ("MeasureWave", 1);
	    }else
		    DSP.SetDecimationRatio         ("MeasureWave", 1);

	    if(testerDMD)
		    DSP.Connect                (allDigPins, DSP_TO_DUT, DSP_MODE_SE);	
	    else
		    DSP.Connect                (digPin, DSP_TO_DUT, DSP_MODE_SE);	

	    DSP.SetOffsetMode          (digPin, DSP_OFFSET_GROUND);
	    DSP.SetCommonModeOffset    (digPin, 0.0); 
	    // Select and prepare waveform
	    DSP.Select   ("MeasureWave", digPin);

	    DSP.Prepare();
        TIME.Wait(0.002); 

	    // Start the digitizer and wait for capture to finish
	    DSP.SetTimeout(((float)digArySz/(float)digSampleRate) * 2);

	    DSP.Start(digPin);
	    TIME.Wait(.02);

	    BoolM1D timeOut=DSP.Wait (digPin);
	    CHECK(timeOut == FALSE);

	    // Read the waveform
	    const FloatM1D simData( digArySz);
	    FloatM1D waveData( digArySz);

        int numPins=digPin.GetNumPins();
	    DSP.ReadWaveform("MeasureWave", digPin[0], waveData, simData);

	    if(interpolationRatio ==1)
        {
            bool glitch = CHECK_GLITCH(waveData,digArySz,"Offset",20);
		    CHECK(glitch == false);  
        }

	    DSP.SetStaticDCOutputOnStop(awgPin,.5);
	    DSP.Stop(awgPin);      

	    float minVal=0;
	    float maxVal=0;

	    for(SiteIter site = SavedSites.Begin(); !site.End(); ++site)
	    {
		    SITE            siteIndex= (site).GetValue();; 
		    float           minVal    = MATH.Min(waveData[siteIndex]);
		    float           maxVal    = MATH.Max(waveData[siteIndex]);
		    float           avgVal    = MATH.Average(waveData[siteIndex]);

		    float offsetN = ((awgRange*-1) + 0.0/scaleFactor);
		    float offsetP = (awgRange + 0.0/scaleFactor);

		    if(0){
			    printf("minVal=%f  maxVal=%f  avg=%f\n", minVal, maxVal, avgVal);
			    printf("offsetN=%f offsetP=%f limit=%f\n",offsetN,offsetP,0.040);
		    }

		    // check min, max and frequency of the captured data
		    CHECK_CLOSE (offsetN, minVal, 0.080);
		    CHECK_CLOSE (offsetP, maxVal, 0.080);

	    }//for site
	    DSP.Stop(awgPin);

	    DSP.Disconnect(awgPin, DSP_TO_DUT);
	    DSP.Disconnect(digPin, DSP_TO_DUT);    
	    DSP.DeleteWaveform("AwgWave");
	    DSP.DeleteWaveform("MeasureWave");

	    if(lowPrecision)
	      DSP.DisableLowPrecisionMode(digPin);
	    if(lowSampling)
	      DSP.DisableLowSamplingMode(awgPin);
    } //end of test loop
    
}

/****************************************************************
*****************************************************************
*****************************************************************
*           InterpolationTest
*****************************************************************
*****************************************************************
*****************************************************************/
TEST(InterpolationTest)
{

 	printf("##### InterpolationTest ##########   \n");
   
    PinM awgPin = awgnhPinML[0];
    PinM digPin = dignhPinML[0];
    PinML allDigPins = dignhPinML;

	int arySize = ARY_SZ/4;
	FloatM Z=50;//10e6;
    float scaleFactor =1;
    bool testerDMD=false;

    testerDMD=isDMDTester();
    if(testerDMD)
    {
        //printf("  Diamond Tester Detected. Setting scale factor and impedence accordingly\n");
 	    scaleFactor = 2; //Interconnect loadboard has 6db pad from output of AWG to digitizer inputs
	    Z=50; //NBeed to be in 50 ohm mode on Diamond with interconnect load board
    }
	
    DSP.SetDUTImpedance(awgPin,Z);
    if(testerDMD)
	    DSP.SetDUTImpedance(allDigPins,Z);
    else
	    DSP.SetDUTImpedance(digPin,Z);

    //Create Sinewaves
    FloatS  radd  =2*3.14159/arySize;
    FloatS  radd2 =2*3.14159/(arySize/2);
    FloatS  radd8 =2*3.14159/(arySize/8);
    FloatS  radd32=2*3.14159/(arySize/32);

    FloatM1D PinData(arySize);
	for(int  i =0; i<arySize; i++){
		PinData[SITE_1][i]=sin(i*radd32);    //I data
	}
        
	FloatM OffsetVoltage = 0.0;
	FloatM AwgRange = 0.3;
	FloatM digRange = AwgRange/scaleFactor;
	FloatS awgSampleRate =102.4e6;
	
	SetupAwgWaveform("AwgWave",awgPin,0,DSP_FILTER_LOW_PASS,0.0,AwgRange,ARY_SZ,awgSampleRate);
	DSP.LoadNormalizedWaveform       ("AwgWave", PinData);
 	DSP.SetOffsetMode      (awgPin, DSP_OFFSET_INTERNAL);
	DSP.SetCommonModeOffset(awgPin, OffsetVoltage);
	
	DSP.Connect            (awgPin, DSP_TO_DUT, DSP_MODE_SE);	
	DSP.SetGain            (awgPin, 1, DSP_DIGITAL_GAIN);
	DSP.SetGain            (awgPin, 1, DSP_ANALOG_GAIN);
	DSP.DisableUpconversionMode(awgPin);
    
    double   msrSampleRate = 102.4e6;

    DSP.DisableLowSamplingMode     (digPin);
    DSP.DefineWaveform             ("MeasureWave", digPin);
    DSP.SetSampleRate              ("MeasureWave", msrSampleRate);
    DSP.SetFilter                  ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
    DSP.SetRange                   ("MeasureWave", digRange);
      
	if(scaleFactor==2)
		DSP.Connect                (allDigPins,DSP_TO_DUT,DSP_MODE_SE);
	else
		DSP.Connect                (digPin, DSP_TO_DUT, DSP_MODE_SE);	

    DSP.SetOffsetMode          (digPin, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset    (digPin, 0.0); 
    DSP.Select   ("MeasureWave", digPin);

	for(unsigned interpolationRatio=1; interpolationRatio <=128; interpolationRatio<<=1)
    {
		unsigned msrSamples = arySize*4;
		DSP.SetSampleRate      ("AwgWave", awgSampleRate/interpolationRatio);
		DSP.Select             ("AwgWave", awgPin);
		DSP.Prepare  ();
		
		FloatM g;
		DSP.Start               (awgPin);
		TIME.Wait(0.01);
		
		DSP.SetPoints ("MeasureWave", msrSamples);
		DSP.Select    ("MeasureWave", digPin);
 
		DSP.Prepare();
		TIME.Wait(0.002);
		// Start the digitizer and wait for capture to finish
		DSP.SetTimeout(((float)msrSamples/(float)msrSampleRate) * 2);
		DSP.Start(digPin);
		BoolM1D timeout=DSP.Wait (digPin);
		CHECK(timeout == FALSE);
     
		// Read the waveform
		FloatM1D simData( msrSamples);
		FloatM1D waveData( msrSamples);
		DSP.ReadWaveform("MeasureWave", digPin, waveData, simData);

		FloatM1D spectrum (waveData.GetSize()/2+1);
  
		spectrum=MATH.Sqrt((MATH.PowerFFT(waveData)+1e-18)/2.0);
		spectrum=CONV.VoltsTodBm(spectrum,10e6);

		IntS ir=interpolationRatio;
		
		FloatS target = scaleFactor ==2 ? 59.2 :60.2;
		FloatS variation = target * 0.25;
        
        printf("    Interpolation Ratio %d\n", interpolationRatio);

		CHECK_CLOSE(target, -1.0*spectrum[SITE_1][128/ir], variation);//ir = 1 should be in bin 128	
		DSP.Stop(awgPin);
	}	

	DSP.Stop(awgPin);
      
    DSP.DeleteWaveform("AwgWave");
    DSP.DeleteWaveform("MeasureWave");
    DSP.Disconnect(awgPin, DSP_TO_DUT);
    DSP.Disconnect(digPin, DSP_TO_DUT);   

}

/****************************************************************
*****************************************************************
*****************************************************************
*           IQ_CORR_WAVEFORM_Test
*****************************************************************
*****************************************************************
*****************************************************************/
TEST(IQ_CORR_WAVEFORM_TEST)
{
    
    PinML awgPin = "awgPins13";
    PinM  digPin = "digPin2";
    PinML allDigPins = "digPins23";
    
    unsigned array_size = 1024;

	bool testerDMD=false;
    float scaleFactor =1;
    FloatM awgGain = 0.3;
    	
    // test data structure
    struct TEST
    {
        FloatS         impedence;
        const char*   description;
    }

    test[] = { 
	            { 10e6, "High Impedence"}, 
	            { 50,   "50 ohm Impedence"}, 
             };

    short tests = sizeof(test) / sizeof(TEST);
    printf("##### IQ_CORR_WAVEFORM_Test ########  \n");

    // loop tests
    for(int testNum=0; testNum<tests; testNum++)
    {
        printf("      %s SubTest\n", test[testNum].description);
        FloatS Z= test[testNum].impedence;

	    if( (testerDMD=isDMDTester()) ){
		    scaleFactor = 2; //Interconnect loadboard has 6db pad from output of AWG to digitizer inputs
		    Z=50; //Interconnect must have all digititers terminated in 50 ohms
	    }

	    if(scaleFactor ==2 && Z !=50){
		    printf("--------Z not equal 50 ohms on DMD/DMDx. Forcing it to 50 ohms\n");
		    Z=50;
	    }

        DSP.SetDUTImpedance(awgPin,Z);
        if(testerDMD)
	        DSP.SetDUTImpedance(allDigPins,Z);
        else
	        DSP.SetDUTImpedance(digPin,Z);

        //Create Sinewaves

	    FloatS  radd=2*3.14159/array_size;
	    FloatS  radd2=2*3.14159/(array_size/2);
	    FloatS  radd8=2*3.14159/(array_size/8);
	    FloatS  radd16=2*3.14159/(array_size/16);

        FloatM1D awgData(array_size);

	    for(int  i =0; i<array_size; i++){
		    awgData[SITE_1][i]=sin(i*radd);    //IQ data
		    awgData[SITE_2][i]=sin(i*radd8);   //Corr data
	    }

	    //Setup AWG
	    FloatM OffsetVoltage = 0.0;
	    FloatM AwgRange = 0.3;
	    FloatM digRange = AwgRange/scaleFactor;
	    FloatS awgSampleRate =102.4e6;

	    SetupAwgWaveform("AwgWave",awgPin,0,DSP_FILTER_LOW_PASS,0.0,AwgRange,array_size,awgSampleRate);
	    DSP.LoadNormalizedWaveform       	("AwgWave",awgData);	  
 	    DSP.SetOffsetMode      (awgPin, DSP_OFFSET_INTERNAL);
	    DSP.SetCommonModeOffset(awgPin, OffsetVoltage);

	    DSP.Connect            (awgPin, DSP_TO_DUT, DSP_MODE_SE);	
        DSP.SetGain            (awgPin, 0, DSP_DIGITAL_GAIN);
        FloatM AwgGain;

        AwgGain[SITE_1]=1;
        AwgGain[SITE_2]=0.3;
        DSP.SetGain            (awgPin, AwgGain, DSP_ANALOG_GAIN);
        DSP.Select             ("AwgWave", awgPin);
        DSP.Prepare  ();
        TIME.Wait(0.002);

        DSP.Start               (awgPin);

	    //Setup DIG
        unsigned msrSamples = array_size;
        double   msrSampleRate = 102.4e6;

        DSP.DisableLowSamplingMode     (digPin);
        DSP.DefineWaveform             ("MeasureWave", digPin);
        DSP.SetSampleRate              ("MeasureWave", msrSampleRate);
        DSP.SetPoints                  ("MeasureWave", msrSamples);
        DSP.SetFilter                  ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
        DSP.SetRange                   ("MeasureWave", digRange);

        if(testerDMD)
	        DSP.Connect                (allDigPins, DSP_TO_DUT, DSP_MODE_SE);
        else
	        DSP.Connect                (digPin, DSP_TO_DUT, DSP_MODE_SE);

        DSP.SetOffsetMode          		(digPin, DSP_OFFSET_GROUND);
        DSP.SetCommonModeOffset    		(digPin, 0.0); 
        DSP.Select   ("MeasureWave", digPin);
        DSP.Prepare();
        TIME.Wait(0.002);

        // Start the digitizer and wait for capture to finish
        DSP.SetTimeout(((float)msrSamples/(float)msrSampleRate) * 2);
        DSP.Start(digPin);
        BoolM1D timeout=DSP.Wait (digPin);
        CHECK(timeout == FALSE);

	    //DSP.DriverCommand("DUMP_STATUS");
        // Read the waveform
        FloatM1D simData(msrSamples);
        FloatM1D waveData( msrSamples);
        DSP.ReadWaveform("MeasureWave", digPin, waveData, simData);
                
        FloatM1D spectrum (waveData.GetSize()/2+1);
	    spectrum=MATH.Sqrt((MATH.PowerFFT(waveData)+1e-18)/2.0);
	    spectrum=CONV.VoltsTodBm(spectrum,10e6);

        //for(int i=0; i<20; i++) printf("Spectrum bin %d : %f\n", i, spectrum[SITE_1][i]);
        
	    FloatS target = (scaleFactor ==1 ? 53.220 : 59.220) ;//6dBm splitter in DMD loadboard
	    FloatS variation = target*0.1;//10%
        printf("      Checking spectrum bin 1 = 0.1MHz\n");
	    CHECK_CLOSE(target, -1.0*spectrum[SITE_1][1],variation);//Pin 1, bin 1

	    if(Z == 50)
		    target =  66.638;
	    else
		    target =  63.64;

        variation = target*0.1;//10%
        printf("      Checking spectrum bin 8 = 0.8MHz\n");
 	    CHECK_CLOSE(target, -1.0*spectrum[SITE_1][8], variation);//Pin 1, bin 8

        DSP.Stop(awgPin);

	    FloatM           minVal    = MATH.Min(waveData);
	    FloatM           maxVal    = MATH.Max(waveData);
	    FloatM           avgVal    = MATH.Average(waveData);

	    FloatS minTarget, minVariation;
	    FloatS maxTarget, maxVariation;
	    FloatS avgTarget, avgVariation;

	    if(Z==50){
		    minTarget = -.5/scaleFactor;
		    minVariation = minTarget*.1;//10%
		    maxTarget = .5/scaleFactor;
		    maxVariation = maxTarget* .1;
		    avgTarget = .0003;
		    avgVariation = .002;
	    }else{
		    minTarget = -.5;
		    minVariation = minTarget*.20;//20%
		    maxTarget = .5;
		    maxVariation = maxTarget* .20;
		    avgTarget = .0004;
		    avgVariation = .003;
	    } 
        //printf("      Checking min value\n");
	    //CHECK_CLOSE(-1*minTarget, -1*minVal, -1*minVariation);

        //printf("      Checking max value\n");
	    //CHECK_CLOSE(maxTarget, maxVal, maxVariation);

        printf("      Checking avg value\n");
	    CHECK_CLOSE(avgTarget, avgVal, avgVariation);

	    // delete waveform
	    DSP.Stop(awgPin);
	    DSP.Disconnect(awgPin, DSP_TO_DUT);
	    DSP.Disconnect(digPin, DSP_TO_DUT);  
        DSP.DeleteWaveform("AwgWave");
        DSP.DeleteWaveform("MeasureWave");

    } //end test loop

}

/******************************************************************
*******************************************************************
*                LoadWaveformTest
*******************************************************************
******************************************************************/
TEST(LoadWaveformTest)
{
    PinML awgPin = "awgPins12";
    PinML digPin  = "digPins24";
    PinML allDigPins = digPin;

	bool debugTest=false;
    Sites SavedSites = ActiveSites;

    // test data structure
    struct TEST
    {
        FloatS         impedence;
        const char*      description;
    }

    test[] = { 
	            { 10e6, "High Impedence"}, 
	            { 50,   "50 ohm Impedence"}, 
             };

    short tests = sizeof(test) / sizeof(TEST);

    printf("##### LoadWaveformTest  ############# \n");

    // loop tests
    for(int testNum=0; testNum<tests; testNum++)
    {
        FloatS Z= test[testNum].impedence;
 

        float scaleFactor =1;
        bool testerDMD = isDMDTester();
        if(testerDMD){
	        scaleFactor = 2; //Interconnect loadboard has 6db pad from output of AWG to digitizer inputs
	        Z=50; //Interconnect must have all digititers terminated in 50 ohms
        }
	
        //Create Sinewave
        FloatM1D awgData(ARY_SZ);
        FloatS   radd=2*3.14159/ARY_SZ;
        FloatS   radd2=2*3.14159/(ARY_SZ/2);
        FloatS   awgRange = 0.5/(Z==50 ? 2 : 1);
        FloatS   digRange = awgRange/((testerDMD == true)?2 :1);//because of 6dBm splitter in Interconnect Board
        FloatS   awgSampleRate = 100e6;

        for(SiteIter siteIter = SavedSites.Begin(); !siteIter.End(); ++siteIter)
        {
	        SITE site= (siteIter).GetValue();; 		
	        for(int  i =0; i<ARY_SZ; i++)
	        {
		        if(site==SITE_1)
			        awgData[site][i] =sin(i*radd)*awgRange;
		        else
			        awgData[site][i] =-sin(i*radd)*awgRange;
	        }
        }

        DSP.Initialize( awgPin );
        DSP.Initialize (digPin);

        DSP.SetDUTImpedance(awgPin,Z);
        if(testerDMD)
	        DSP.SetDUTImpedance(allDigPins,Z);  //Need to terminate all dig pins
        else
	        DSP.SetDUTImpedance(digPin,Z);

        SetupAwgWaveform("AwgWave",awgPin,0,DSP_FILTER_BYPASS,0.0, UTL_VOID/*awgRange*/,ARY_SZ,awgSampleRate);
        DSP.LoadWaveform("AwgWave",awgData);
        DSP.SetOffsetMode       (awgPin, DSP_OFFSET_INTERNAL);
        DSP.SetCommonModeOffset (awgPin, 0);
        DSP.Connect             (awgPin, DSP_TO_DUT, DSP_MODE_SE);	
        DSP.Select ("AwgWave", awgPin);
        DSP.Prepare  ();
        DSP.Start    (awgPin);
        TIME.Wait(0.002);

        unsigned msrSamples = ARY_SZ;
        double   msrSampleRate = 100.0e6;

        DSP.DisableLowSamplingMode     (digPin);
        DSP.DefineWaveform             ("MeasureWave", digPin);
        DSP.SetSampleRate              ("MeasureWave", msrSampleRate);
        DSP.SetPoints                  ("MeasureWave", msrSamples);
        DSP.SetFilter                  ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
        DSP.SetRange                   ("MeasureWave", digRange);

        if(testerDMD)
	        DSP.Connect                (allDigPins, DSP_TO_DUT, DSP_MODE_SE);	
        else
	        DSP.Connect                (digPin, DSP_TO_DUT, DSP_MODE_SE);	

        DSP.SetOffsetMode          (digPin, DSP_OFFSET_GROUND);
        DSP.SetCommonModeOffset    (digPin, 0.0); 
        // Select and prepare waveform
        DSP.Select   ("MeasureWave", digPin);

        DSP.Prepare();
        TIME.Wait(0.002);
        // Start the digitizer and wait for capture to finish
        DSP.SetTimeout(((float)msrSamples/(float)msrSampleRate) * 2);
        //DSP.DriverCommand("DUMP_STATUS");
        DSP.Start(digPin);
        BoolM1D timeout=DSP.Wait (digPin);
        CHECK(timeout == FALSE);

        // Read the waveform
        const FloatM1D simData(msrSamples);
        FloatM1D waveData( msrSamples);

        DSP.ReadWaveform("MeasureWave", digPin[0], waveData, simData);
        CHECK_GLITCH(waveData, ARY_SZ, "LoadWaveform", 20);
        DSP.Stop(awgPin);

        float minVal=0;
        float maxVal=0;

        for(SiteIter site = SavedSites.Begin(); !site.End(); ++site)
        {
	        SITE            siteIndex= (site).GetValue();; 
	        float           minVal    = MATH.Min(waveData[siteIndex]);
	        float           maxVal    = MATH.Max(waveData[siteIndex]);
	        float           avgVal    = MATH.Average(waveData[siteIndex]);

	        float target = awgRange/scaleFactor;


	        if(debugTest){
		        printf("minVal=%f  maxVal=%f  avg=%f  target=%f\n", minVal, maxVal, avgVal, target);
	        }

	        // check min, max of the captured data
	        CHECK_CLOSE (target, fabs(minVal), 0.1);
	        CHECK_CLOSE (target, maxVal, 0.1);

        }//for site
        DSP.Stop(awgPin);
        DSP.Disconnect(awgPin, DSP_TO_DUT);
        DSP.Disconnect(digPin, DSP_TO_DUT);    

        DSP.DeleteWaveform("AwgWave");
        DSP.DeleteWaveform("MeasureWave");
    } //end test loop
}

/******************************************************************
*******************************************************************
*                MarkerTest
*******************************************************************
******************************************************************/
TEST(MarkerTest)
{
    PinML awgPin = "awgPins12";
    PinML digPin = "digPins24";
    PinML allDigPins = digPin;

	bool debugTest=false;
    Sites SavedSites = ActiveSites;
    FloatS Z=10e6;
    float stopLevel=.5;
   
	printf("##### MarkerTest       ############# \n");

    float scaleFactor =1;
    bool testerDMD = isDMDTester();
    if(testerDMD){
	    scaleFactor = 2; //Interconnect loadboard has 6db pad from output of AWG to digitizer inputs
	    Z=50; //Interconnect must have all digititers terminated in 50 ohms
    }

    //Create Sinewave
    FloatM1D awgData(ARY_SZ);
    FloatS radd=2*3.14159/ARY_SZ;
    FloatS  radd2=2*3.14159/(ARY_SZ/2);
    FloatS awgRange = 0.5/(Z==50 ? 2 : 1);
    FloatS digRange = awgRange/((testerDMD == true)?2 :1);//because of 6dBm splitter in Interconnect Board
    FloatS awgSampleRate = 125e6;
  
	int inc = 1/ARY_SZ;
	for(int  i =0; i<ARY_SZ; i++)
	{
		awgData[SITE_1][i] =sin(i*radd)*awgRange;
		awgData[SITE_2][i] =-sin(i*radd)*awgRange;
	}
 
	DSP.SetDUTImpedance(awgPin,Z);

	if(testerDMD)
		DSP.SetDUTImpedance(allDigPins,Z);  //Need to terminate all dig pins
	else
		DSP.SetDUTImpedance(digPin,Z);
 
    SetupAwgWaveform("AwgWave",awgPin,1,DSP_FILTER_BYPASS,0.0, UTL_VOID/*awgRange*/,ARY_SZ,awgSampleRate);
    DSP.LoadWaveform("AwgWave",awgData);
    DSP.SetOffsetMode       (awgPin, DSP_OFFSET_INTERNAL);
    DSP.SetCommonModeOffset (awgPin, 0);
    DSP.Connect             (awgPin, DSP_TO_DUT, DSP_MODE_SE);	
    DSP.SetStaticDCOutputOnStop(awgPin,0);

	//Marker Setup
	//Marker 1 goes to DUT trigger for Digitizer chan's 1 & 2
	//Marker 2 goes to DUT trigger for Digitizer chan's 3 & 4
	//Since AWG1 goes to DIG2 and AWG2 goes to DIG4, we need both markers on
	
    UnsignedM1D mCount(1);
    mCount.SetValue(0,0);//(ARY_SZ/2));//Marker appears to come out 24 samples before start of waveform Xiojun looking into it
    //mCount.SetValue(1,100);
    DSP.EnableMarker(awgPin,DSP_MARKER_ALL);
    DSP.ClearMarker("AwgWave",awgPin);
    DSP.LoadMarkers("AwgWave",awgPin,DSP_MARKER_ALL,mCount,true);

    DSP.Select ("AwgWave", awgPin);
    FloatS IR=1;
    FloatS sr=125e6/IR;
    DSP.SetSampleRate("AwgWave",sr);//125e6);

    DSP.Prepare();
    UnsignedM1D ir =DSP.GetInterpolationRatio(awgPin);

	TIME.Wait(0.02);

	unsigned msrSamples = ARY_SZ*IR; //Because of delay
	double   msrSampleRate = 125e6;
      
	DSP.DisableLowSamplingMode     (digPin);
	DSP.DefineWaveform             ("MeasureWave", digPin);
	DSP.SetSampleRate              ("MeasureWave", msrSampleRate);
	DSP.SetPoints                  ("MeasureWave", msrSamples);
	DSP.SetFilter                  ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
	DSP.SetRange                   ("MeasureWave", digRange);

	if(testerDMD)
		DSP.Connect                (allDigPins, DSP_TO_DUT, DSP_MODE_SE);	
	else
		DSP.Connect                (digPin, DSP_TO_DUT, DSP_MODE_SE);	

	DSP.SetOffsetMode          (digPin, DSP_OFFSET_GROUND);
	DSP.SetCommonModeOffset    (digPin, 0.0); 
	// Select and prepare waveform
	DSP.Select   ("MeasureWave", digPin);
	DSP.Prepare();
	TIME.Wait(0.005);
	
	// Start the digitizer and wait for capture to finish
	DSP.SetTimeout(((float)msrSamples/(float)msrSampleRate) * 4);

    DSP.ConnectDUTTrigger(digPin,DSP_TRIGGER_START,DSP_TRIGGER_RISING);

	DSP.SetTimeout(1);
	DSP.Start(digPin);
	DSP.Start(awgPin);
	
	BoolM1D timeout=DSP.Wait (digPin);
	CHECK(timeout == FALSE);
	
	// Read the waveform
	const FloatM1D simData(msrSamples);
	FloatM1D waveData( msrSamples);

	DSP.ReadWaveform("MeasureWave", digPin[0], waveData, simData);
    CHECK_GLITCH(waveData, msrSamples, "MarkerTest", 40);
	  
	FloatM min = MATH.Min(waveData);
	FloatM max = MATH.Max(waveData);
	FloatM limit = awgRange/scaleFactor;
	
	CHECK_CLOSE (limit,    max, 0.08);
	CHECK_CLOSE (limit, -1*min, 0.08);
	
	DSP.Disconnect(awgPin, DSP_TO_DUT);
	DSP.Disconnect(digPin, DSP_TO_DUT);    
  
	DSP.DeleteWaveform("AwgWave");
	DSP.DeleteWaveform("MeasureWave");

}

/******************************************************************
*******************************************************************
*                CommonModeOffset
*******************************************************************
******************************************************************/
TEST(CommonModeOffsetTest)
{
    bool debugTest=true;
    Sites SavedSites = ActiveSites;

    PinML awgPin = "awgPins12";
    PinML digPin = "digPins24";
    PinML allDigPins = "digPins24";

    BoolS lowPrecision;
    FloatS Z =10e6;
    unsigned ary_sz = 1024/8;
  
    // test data structure
    struct TEST
    {
	    double            offset;
	    double            limit;
	    DSP_OFFSET_MODE    mode;
        BoolS              lowP;
	    const char*       description;
    }

    test[] = { {  0.0,   0.040,    DSP_OFFSET_INTERNAL, FALSE,  "offset INTERNAL  0.0"  },
			   {  0.0,   0.040,    DSP_OFFSET_INTERNAL, TRUE,   "offset INTERNAL LowP  0.0"  },//Max offset allowed
			   {  0.063, 0.040,    DSP_OFFSET_INTERNAL, FALSE,  "offset INTERNAL  0.063"  },//Max offset allowed
			   { -0.063, 0.040,    DSP_OFFSET_INTERNAL, FALSE,  "offset INTERNAL -0.063"  },//Max offset allowed
             };

 
	printf("##### CommonModeOffsetTest  #############  \n");
	//awgPin.Print();

    float scaleFactor =1;
	bool testerDMD = isDMDTester();
	if(testerDMD){
		scaleFactor = 2; //Interconnect loadboard has 6db pad from output of AWG to digitizer inputs
		Z=50; //Interconnect must have all digititers terminated in 50 ohms
	}
	
	DSP.Initialize(awgPin);
	DSP.Initialize(digPin);
	
    //Create Sinewave
    FloatM1D awgData(ary_sz);
    FloatS radd=2*3.14159/ary_sz;
    FloatS  radd2=2*3.14159/(ary_sz/2);
    for(SiteIter siteIter = SavedSites.Begin(); !siteIter.End(); ++siteIter)
    {
	    SITE site= (siteIter).GetValue();; 		
	    for(int  i =0; i<ary_sz; i++)
	    {
		    if(site==SITE_1)
			    awgData[site][i] =sin(i*radd);
		    else if(site == SITE_2)
			    awgData[site][i] =-sin(i*radd);
	    }
    }

    short tests = sizeof(test) / sizeof(TEST);
  
	DSP.SetDUTImpedance(awgPin,Z);

	if(testerDMD)
		DSP.SetDUTImpedance(allDigPins,Z);  //Need to terminate all dig pins
	else
		DSP.SetDUTImpedance(digPin,Z);
	
    // loop tests
    FloatS awgRange = 0.5/((Z==50) ?2:1);
    FloatS digRange = awgRange/((testerDMD == true)?2 :1);//because of 6dBm splitter in Interconnect Board
    printf("    Digital Range: ");
    digRange.Print();
    FloatS awgSampleRate = 100e6;
    for (short i = 0; i < tests ; i++)
    {
        printf("    %s \n", test[i].description);
        lowPrecision = test[i].lowP;
	    //Setup AWG
	    SetupAwgWaveform("AwgWave",awgPin,0,DSP_FILTER_BYPASS,0.0,awgRange,ary_sz,awgSampleRate);
	    DSP.LoadNormalizedWaveform("AwgWave",awgData);

	    DSP.SetOffsetMode       (awgPin, test[i].mode);
	    DSP.SetCommonModeOffset (awgPin, test[i].offset);
	    DSP.Connect             (awgPin, DSP_TO_DUT, DSP_MODE_SE);	
	    DSP.SetGain             (awgPin, 1, DSP_DIGITAL_GAIN);
	    DSP.SetGain             (awgPin, 1, DSP_ANALOG_GAIN);
	    DSP.Select ("AwgWave", awgPin);
	    DSP.Prepare  ();
	    TIME.Wait(0.005);
	    UnsignedM1D ir=DSP.GetInterpolationRatio(awgPin);
	    //printf("Interpolation Ratio: "); ir.Print();
	    DSP.Start    (awgPin);

	    //Setup DIG
	    unsigned msrSamples = ary_sz*8;
	    double   msrSampleRate = 100.0e6;

	    DSP.DisableLowSamplingMode     (digPin);
	    DSP.DefineWaveform             ("MeasureWave", digPin);
	    DSP.SetSampleRate              ("MeasureWave", msrSampleRate);
	    DSP.SetPoints                  ("MeasureWave", msrSamples);
	    DSP.SetFilter                  ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
	    DSP.SetRange                   ("MeasureWave", digRange);
        
        if(testerDMD)
		    DSP.Connect                (allDigPins, DSP_TO_DUT, DSP_MODE_SE);	
	    else
		    DSP.Connect                (digPin, DSP_TO_DUT, DSP_MODE_SE);	

	    DSP.SetOffsetMode          (digPin, DSP_OFFSET_GROUND);
	    DSP.SetCommonModeOffset    (digPin, 0.0); 
	    // Select and prepare waveform
	    DSP.Select   ("MeasureWave", digPin);
	    
        if(lowPrecision)
		    DSP.EnableLowPrecisionMode(digPin);
	    else
		    DSP.DisableLowPrecisionMode(digPin);

	    DSP.Prepare();
        TIME.Wait(0.002); 


	    // Start the digitizer and wait for capture to finish
	    DSP.SetTimeout(((float)msrSamples/(float)msrSampleRate) * 2);

	    DSP.Start(digPin);
	    TIME.Wait(.02);
	    BoolM1D timeout=DSP.Wait (digPin);
	    CHECK(timeout == FALSE);

	    // Read the waveform
	    const FloatM1D simData( msrSamples);
	    FloatM1D waveData( msrSamples);

        int numPins=digPin.GetNumPins();
	    DSP.ReadWaveform("MeasureWave", digPin[0], waveData, simData);
	    CHECK_GLITCH(waveData, ary_sz, "Offset", 20);  

	    DSP.SetStaticDCOutputOnStop(awgPin, 0.5);
	    DSP.Stop(awgPin);

	    float minVal=0;
	    float maxVal=0;

	    for(SiteIter site = SavedSites.Begin(); !site.End(); ++site)
	    {
		    SITE            siteIndex= (site).GetValue(); 
		    float           avgVal    = MATH.Average(waveData[siteIndex]);

		    float offset = test[i].offset/scaleFactor;

		    if(debugTest) printf("    offset=%f avg=%f limit=%f\n", offset, avgVal, test[i].limit);

		    // check avg of the captured data against offset
		    CHECK_CLOSE (fabs(offset), fabs(avgVal), test[i].limit);

	    }//for site

	    DSP.Stop(awgPin);
        if(lowPrecision)
          DSP.DisableLowPrecisionMode(digPin);
    }//for i

	DSP.Disconnect(awgPin, DSP_TO_DUT);
	DSP.Disconnect(digPin, DSP_TO_DUT);    
	DSP.DeleteWaveform("AwgWave");
	DSP.DeleteWaveform("MeasureWave");

}


FloatS1D i_ary_load( ARY_SZ );
FloatS1D q_ary_load( ARY_SZ );
FloatS Tone_over_ff;
enum SbType{ USB, LSB, CW};

FloatS CreateModulationWaveform(SbType which_sideband, FloatS Sideband_freq, FloatS Fsamp, IntS tone_bin)
{
    IntS i_bin;
    IntS q_bin;
    IntS if_bin2;
    FloatS if_sign;
    FloatS1D i_ary( ARY_SZ );
    FloatS1D q_ary( ARY_SZ );

    switch (which_sideband)
    {
      case USB:
         i_bin     = 1;
         q_bin     = 0;
         if_bin2   = 0;
         if_sign   = 1.0;
         break;
      case LSB:
         i_bin     = 0;
         q_bin     = 1;
         if_bin2   = 0;
         if_sign   = -1.0;
         break;
      case CW:
         i_bin     = 0;
         q_bin     = 0;
         if_sign   = 0.0;
         break;
     default:
         i_bin     = 1;
         q_bin     = 1;
         if_sign   = 1.0;
         break;
    }

    Tone_over_ff = MATH.Round(MATH.Abs(Sideband_freq) / (Fsamp / ARY_SZ)) ;
    tone_bin = (int)Tone_over_ff ;


    if ( which_sideband == CW )
    {
      i_ary_load = 1.0;
      q_ary_load = 1.0;
    }
    else {
      i_ary = 0.0;
      i_ary[ 2*tone_bin+ i_bin ] = 1.0;

      q_ary = 0.0;
      q_ary[ 2*tone_bin+ q_bin ] = 1.0;
      //q_ary[ tone_bin+ 0 ] = 1.0;

      i_ary_load = MATH.InverseFFT( i_ary );
      q_ary_load = MATH.InverseFFT( q_ary );

      i_ary = MATH.FFT( i_ary_load );
      q_ary = MATH.FFT( q_ary_load );
    }
    return if_sign;
}

/* *****************************************************
* RfModulationLoopback
********************************************************/
TEST( RfModulationLoopback )
{ 

    PinM SrcPin = "rfPins13";
    PinM MsrPin = "rfPins24";

    SbType which_sideband = LSB;//USB;
    BoolS lowPrecision = FALSE;
    BoolS log = FALSE;
    
    FloatS test_freq = 2.45e9;
    FloatS test_level = -20.0;
    IntS UTP_AVGS = 1;
    FloatS samplerate=102.4e6;
    FloatS loOffset = -1.0*(samplerate/ARY_SZ)*MATH.Round(41e6 / (samplerate/ARY_SZ));
    FloatS if_filter=1.5* MATH.Abs(loOffset);
    FloatS dig_filter=100e6;
    IntS if_bin = MATH.Round(MATH.Abs(loOffset) / (samplerate/ARY_SZ));

    FloatM1D rdData(ARY_SZ);
    FloatM1D simData(ARY_SZ);

    FloatS Fsamp = 102.4e6/1.0;
    FloatS BBFilter = 50e6;
    FloatS ffreq = Fsamp / ARY_SZ;
//    printf("Fsamp=");Fsamp.Print();
//    printf("ARY_SZ=%d\n", ARY_SZ);
//    printf("ffreq=");ffreq.Print();

    FloatS Sideband_freq = ffreq*320.0;
//    printf("Sideband_freq=");Sideband_freq.Print();
    
    IntS tone_bin=2;
    IntS if_bin2=0;
    FloatS if_sign;
	
	printf("##### RfModulationLoopbackTest  #############  \n");
	//SrcPin.Print();
	
	RF.DefineSetup( "MOD_SETUP" , SrcPin, RF_SOURCE_MOD  ); 
	RF.DefineSetup( "MOD_SETUP" , MsrPin, RF_MEASURE);
	RF.ResolveSetup( "MOD_SETUP" );

	if_sign =CreateModulationWaveform(which_sideband,Sideband_freq, Fsamp, tone_bin);
    
    RF.DefineWaveform( "MySine", SrcPin , Fsamp , BBFilter, RF_MODULATION_I_Q , RF_TONE_1 );
    RF.LoadWaveform  ( "MySine", i_ary_load , q_ary_load , RF_TONE_1 );

    //i_ary_load = 0.0;

    RF.SelectSetup( "MOD_SETUP" );
    RF.SetMeasureUser( MsrPin , RF_SCALAR , test_level , test_freq , loOffset , RF_FILTER_LOW_PASS , if_filter ,
			                UTL_VOID,RF_PERFORMANCE_HIGH_LINEARITY,RF_SYNC_MODE_ASYNCHRONOUS);
    if(lowPrecision)
	    RF.SetDigitizer( MsrPin , samplerate , ARY_SZ , dig_filter , RF_LOW_PRECISION, UTP_AVGS ,RF_AVERAGE_UTP,1,false);
    else
		RF.SetDigitizer( MsrPin , samplerate , ARY_SZ , dig_filter , RF_HIGH_PRECISION, UTP_AVGS ,RF_AVERAGE_UTP,1,false);
        
    RF.SetSource   ( SrcPin , test_level , test_freq , RF_PERFORMANCE_HIGH_LINEARITY );

    RF.EnableModulation( SrcPin );
    RF.ConnectAWG( SrcPin, RF_MODULATION_I_Q, RF_TONE_1 );

    RF.SelectWaveform             ( "MySine", SrcPin  , RF_MODULATION_I_Q, RF_TONE_1);
    RF.SetWaveformSampleRate      ( "MySine", Fsamp   , RF_MODULATION_I_Q);
    RF.SetWaveformFilterFrequency ( "MySine", BBFilter, RF_MODULATION_I_Q);
    RF.SetWaveformLoopCount("MySine",0,RF_MODULATION_I_Q,RF_TONE_1);

    RF.Prepare();
    RF.StartAWG( SrcPin , RF_MODULATION_I_Q, RF_TONE_1 );
    TIME.Wait(0.02);

    RF.SetTimeout( ARY_SZ * 1/Fsamp * 2 );

    RF.StartMeasure(MsrPin);
    BoolM rf_wait = RF.Wait(MsrPin);
    CHECK(rf_wait == FALSE);

    RF.ReadTimeDomain( MsrPin , RF_DATA_RAW ,rdData , simData );

    FloatM msr_pwr;
    FloatM rf_msr_cf;
    FloatM if_msr_cf;
    FloatM1D msr_pwr_m1d;
    FloatM1D rf_msr_cf_m1d;
    FloatS meas_tone;

    if_msr_cf = 0.0;
    RF.ReadCalFactorsRF( MsrPin , rf_msr_cf );

    meas_tone = if_sign*Sideband_freq - loOffset;
    Tone_over_ff = MATH.Round(MATH.Abs(meas_tone) / (samplerate / ARY_SZ)) ;
    if_bin = (int)Tone_over_ff ;

//    printf("meas_tone=");meas_tone.Print();
//    printf("if_sign=");if_sign.Print();
//    printf("Sideband_freq=");Sideband_freq.Print();
//    printf("loOffset=");loOffset.Print();
//    printf("samplerate=");samplerate.Print();
//    printf("if_bin=");if_bin.Print();

    FloatS unwanted_tone = -1.0*if_sign*Sideband_freq - loOffset;
    Tone_over_ff = MATH.Round(MATH.Abs(unwanted_tone) / (samplerate / ARY_SZ)) ;
    if_bin2 = (int)Tone_over_ff ;

    FloatM1D spectrum(rdData.GetSize()/2+1);
    spectrum = MATH.Sqrt((MATH.PowerFFT(rdData)+1e-18)/2.0);
    spectrum = CONV.VoltsTodBm( spectrum, 50. ) + rf_msr_cf + if_msr_cf;

//    for(int i=1; i< if_bin2; i++){printf("   Spectrum Bin %d: ",i); spectrum[i].Print();}

    rf_msr_cf_m1d = rf_msr_cf;
    msr_pwr = spectrum[ if_bin ];  
//    printf("msr_pwr=");msr_pwr.Print();
//    printf("if_bin=");if_bin.Print();

    FloatM msr_pwr_unwanted = spectrum[ if_bin2 ];
    float pwr_target;
    float pwr_unwanted_target;
    if(which_sideband == CW){
	    pwr_target = -18.0;
	    pwr_unwanted_target = -18.0;
    }else if(which_sideband == LSB){
	    pwr_target = -20.8;
	    pwr_unwanted_target = -90.0;
    }else if(which_sideband == USB){
	    pwr_target = -20.8;
	    pwr_unwanted_target = -90.0;
    }

    CHECK_CLOSE(pwr_target, msr_pwr,3.0);

    if(MATH.Abs(msr_pwr_unwanted) < MATH.Abs(pwr_unwanted_target))
        CHECK_CLOSE(pwr_unwanted_target, msr_pwr_unwanted,15.0);

    //printf("if_bin=");if_bin.Print();
    //printf("unwanted bin=");if_bin2.Print();
    //printf("msr_pwr=");msr_pwr.Print();
    //printf("msr_pwr_unwanted=");msr_pwr_unwanted.Print(); 

    //RF.DisableModulation( SrcPin );
    RF.StopAWG( SrcPin, RF_MODULATION_I_Q, RF_TONE_1 );
    //RF.SetSource   ( SrcPin , -100.0dBm , 80MHz , RF_PERFORMANCE_HIGH_LINEARITY ); 
    //RF.Terminate( SrcPin );
    //RF.Terminate( MsrPin );

    RF.DeleteWaveform( "MySine" );
}

/*******************************************************
* RfModulationLoopback
********************************************************/
TEST(RfModLB_withBB)
{

    unsigned ary_sz = ARY_SZ;

    PinM rfSrcPin = "rfPins13";
    PinM rfMsrPin = "rfPins24";
    
    PinM awgPin = "awgPins12";
    PinM digPin = "digPins24";
    
    SbType which_sideband = LSB;//USB;

    FloatS test_freq = 2.45e9;
    FloatS test_level = -20.0;
    IntS UTP_AVGS = 1;
    FloatS samplerate=102.4e6;
    FloatS loOffset = -1.0*(samplerate/ary_sz)*MATH.Round(41e6 / (samplerate/ary_sz));
    FloatS if_filter=1.5* MATH.Abs(loOffset);
    FloatS dig_filter=100e6;
    IntS if_bin = MATH.Round(MATH.Abs(loOffset) / (samplerate/ary_sz));

    FloatM1D rdData(ary_sz);
    FloatM1D simData(ary_sz);

    IntM1D rdIData(ary_sz);
    IntM1D simIData(ary_sz);

    FloatS Fsamp = 102.4e6;
    FloatS BBFilter = 50e6;
    FloatS ffreq = Fsamp / ary_sz;
    FloatS Sideband_freq = ffreq*320.0;
    IntS tone_bin=2;
    IntS if_bin2=0;

    FloatS if_sign=999; //Some number so we can decide if we need to re-calculate the waveform info after a compile
	
	printf("##### RfModulation_withBB_Test  #############  \n");
	//rfSrcPin.Print();

	
	FloatM msr_pwr;
	FloatM rf_msr_cf;
	FloatM if_msr_cf;
	FloatM1D msr_pwr_m1d;
	FloatM1D rf_msr_cf_m1d;
	FloatS meas_tone;
	FloatS unwanted_tone;
	FloatM1D spectrum(rdData.GetSize()/2+1);
	float pwr_target;
	float pwr_unwanted_target;
	FloatM msr_pwr_unwanted;
	
	/****************************************************************************
	*****************************************************************************
	* Do RF Modulation test
	*****************************************************************************
	*****************************************************************************/
	
	//Create Setup and Waveforms based on slot number and pin name
	//so this function can be called with several variations and
	//DefineSetup & DefinWaveform ar
	IntM slot=rfSrcPin.GetSlotNumber();
	int slotI=slot[SITE_1];
	char buf[1000];

	StringS pname=rfSrcPin.GetName();
    
	sprintf(buf,"SETUP_SLOT_%d_PINS_%s",slotI,(const char *)pname);
	StringS modSetupName =buf;

	sprintf(buf,"MyModSine_%d",slotI);
	StringS MyModSine = buf;
        
	CreateModulationWaveform(which_sideband,Sideband_freq, Fsamp, tone_bin);
		
    RF.DefineSetup( modSetupName , rfSrcPin, RF_SOURCE_MOD  ); 
    RF.DefineSetup( modSetupName , rfMsrPin, RF_MEASURE);
    RF.ResolveSetup( modSetupName );
    RF.SelectSetup(modSetupName);

    if_sign =CreateModulationWaveform(which_sideband,Sideband_freq, Fsamp, tone_bin);
    RF.DefineWaveform( MyModSine, rfSrcPin , Fsamp , BBFilter, RF_MODULATION_I_Q , RF_TONE_1 );

    RF.LoadWaveform  ( MyModSine, i_ary_load , q_ary_load , RF_TONE_1 );
    RF.SelectWaveform(MyModSine,rfSrcPin,RF_MODULATION_I_Q,RF_TONE_1);
    RF.SetWaveformSampleRate      ( MyModSine, Fsamp   , RF_MODULATION_I_Q);
    RF.SetWaveformFilterFrequency ( MyModSine, BBFilter, RF_MODULATION_I_Q);
    RF.SetWaveformLoopCount(MyModSine,0,RF_MODULATION_I_Q,RF_TONE_1);
    RF.Prepare();

	bool doModTest=true;
	if(doModTest){
	    printf("#####     RfModulation Subtest  #############  \n");
	
		RF.SelectSetup( modSetupName );
		RF.StopAWG( rfSrcPin, RF_MODULATION_I_Q, RF_TONE_1 );
		RF.SelectWaveform(MyModSine, rfSrcPin, RF_MODULATION_I_Q, RF_TONE_1);

		RF.SetSource   ( rfSrcPin , test_level , test_freq , RF_PERFORMANCE_HIGH_LINEARITY );
		RF.SetMeasureUser( rfMsrPin , RF_SCALAR , test_level , test_freq , loOffset , RF_FILTER_LOW_PASS , if_filter ,
			                UTL_VOID,RF_PERFORMANCE_HIGH_LINEARITY,RF_SYNC_MODE_ASYNCHRONOUS);
		RF.SetDigitizer( rfMsrPin , samplerate , ary_sz , dig_filter , RF_HIGH_PRECISION, UTP_AVGS ,RF_AVERAGE_UTP,1,false);
		RF.EnableModulation( rfSrcPin );
		RF.ConnectAWG( rfSrcPin, RF_MODULATION_I_Q, RF_TONE_1 );
		RF.Prepare();
		RF.StartAWG( rfSrcPin , RF_MODULATION_I_Q, RF_TONE_1 );

		TIME.Wait(0.002);


		RF.SetTimeout( ary_sz * 1/Fsamp * 2 );
		RF.StartMeasure(rfMsrPin);
		BoolM rf_wait = RF.Wait(rfMsrPin);
		CHECK(rf_wait == FALSE);
   
		RF.ReadTimeDomain( rfMsrPin , RF_DATA_RAW ,rdData , simData );
		IntS scaleFactor=33;
		
		if_msr_cf = 0.0;
		RF.ReadCalFactorsRF( rfMsrPin , rf_msr_cf );

		meas_tone = if_sign*Sideband_freq - loOffset;
		Tone_over_ff = MATH.Round(MATH.Abs(meas_tone) / (samplerate / ary_sz)) ;
		if_bin = (int)Tone_over_ff ;

		unwanted_tone = -1.0*if_sign*Sideband_freq - loOffset;
		Tone_over_ff = MATH.Round(MATH.Abs(unwanted_tone) / (samplerate / ary_sz)) ;
		if_bin2 = (int)Tone_over_ff ;

		spectrum = MATH.Sqrt((MATH.PowerFFT(rdData)+1e-18)/2.0);
		spectrum = CONV.VoltsTodBm( spectrum, 50. ) + rf_msr_cf + if_msr_cf;
   
		rf_msr_cf_m1d = rf_msr_cf;
		msr_pwr = spectrum[ if_bin ];  
		msr_pwr_unwanted = spectrum[ if_bin2 ];
		
        if(which_sideband == CW){
			pwr_target = -18.0;
			pwr_unwanted_target = -18.0;
		}else if(which_sideband == LSB){
			pwr_target = -20.8;
			pwr_unwanted_target = -90.0;
		}else if(which_sideband == USB){
			pwr_target = -20.8;
			pwr_unwanted_target = -90.0;
		}

		CHECK_CLOSE(pwr_target, msr_pwr,3.0);
		if(test_level == -20.0)
        {
            if(MATH.Abs(msr_pwr_unwanted) < MATH.Abs(pwr_unwanted_target))
			    CHECK_CLOSE(pwr_unwanted_target, msr_pwr_unwanted,15.0);
        }

		RF.StopAWG( rfSrcPin, RF_MODULATION_I_Q, RF_TONE_1 );
	}

	/****************************************************************************
	*****************************************************************************
	* Do CW test
	*****************************************************************************
	*****************************************************************************/
	bool doCW=true;
	if(doCW){
	    printf("#####     CW Subtest            #############  \n");
		RF.DefineSetup( "CW_MEAS_SETUP" , rfMsrPin, RF_MEASURE);
		RF.ResolveSetup( "CW_MEAS_SETUP" );
		RF.SelectSetup("CW_MEAS_SETUP");
		RF.SetMeasureUser( rfMsrPin , RF_SCALAR , test_level , test_freq , loOffset , RF_FILTER_LOW_PASS , if_filter ,
			                UTL_VOID,RF_PERFORMANCE_HIGH_LINEARITY,RF_SYNC_MODE_ASYNCHRONOUS);
		RF.SetDigitizer( rfMsrPin , samplerate , ary_sz , dig_filter , RF_HIGH_PRECISION, UTP_AVGS ,RF_AVERAGE_UTP,1,false);
		RF.Prepare();
		
		RF.DefineSetup( "CW_SRC_SETUP" , rfSrcPin, RF_SOURCE_CW  ); 
		RF.ResolveSetup( "CW_SRC_SETUP" );
		RF.SelectSetup("CW_SRC_SETUP");
		RF.SetSource   ( rfSrcPin , test_level , test_freq , RF_PERFORMANCE_HIGH_LINEARITY );
		RF.StartAWG( rfSrcPin , RF_MODULATION_I_Q, RF_TONE_1 );
		TIME.Wait(0.002);

		RF.SelectSetup("CW_MEAS_SETUP");
		RF.SetTimeout( ary_sz * 1/Fsamp * 2 );
		RF.StartMeasure(rfMsrPin);
		BoolM rf_wait = RF.Wait(rfMsrPin);
		CHECK(rf_wait == FALSE);
		RF.ReadTimeDomain( rfMsrPin , RF_DATA_RAW ,rdData , simData );
		
		if_msr_cf = 0.0;
		RF.ReadCalFactorsRF( rfMsrPin , rf_msr_cf );
		meas_tone = loOffset;
		Tone_over_ff = MATH.Round(MATH.Abs(meas_tone) / (samplerate / ary_sz)) ;
		if_bin = (int)Tone_over_ff ;

		spectrum = MATH.Sqrt((MATH.PowerFFT(rdData)+1e-18)/2.0);
		spectrum = CONV.VoltsTodBm( spectrum, 50.0 ) + rf_msr_cf + if_msr_cf;
   
		msr_pwr = spectrum[ if_bin ];  
		pwr_target = -20.8;
		CHECK_CLOSE(pwr_target, msr_pwr,3.0);
		RF.SelectSetup("CW_SRC_SETUP");
		RF.StopAWG( rfSrcPin, RF_MODULATION_I_Q, RF_TONE_1 );
	}
}


/******************************************************************
*******************************************************************
*                StaticDCTest
*******************************************************************
******************************************************************/
TEST (StaticDCTest)
{
    PinML awgPin = "awgPins12";
    PinML digPin = "digPins24";
    PinML allDigPins = dignhPinML;

	bool debugTest=false;
    Sites SavedSites = ActiveSites;

    FloatS Z=10e6;
    float stopLevel=.5;
  
	printf("##### StaticDCTest            #############\n");
	//awgPin.Print();

    float scaleFactor =1;
	bool testerDMD = isDMDTester();
	if(testerDMD){
		scaleFactor = 2; //Interconnect loadboard has 6db pad from output of AWG to digitizer inputs
		Z=50; //Interconnect must have all digititers terminated in 50 ohms
	}
	
    //Create Sinewave
    FloatM1D awgData(ARY_SZ);
    FloatS radd =2*3.14159/ARY_SZ;
    FloatS radd2=2*3.14159/(ARY_SZ/2);
    FloatS awgRange = 0.5/(Z==50 ? 2 : 1);
    FloatS digRange = awgRange/((testerDMD == true)?2 :1);//because of 6dBm splitter in Interconnect Board
    FloatS awgSampleRate = 125e6;

    for(SiteIter siteIter = SavedSites.Begin(); !siteIter.End(); ++siteIter)
    {
	    SITE            site= (siteIter).GetValue();; 		
	    for(int  i =0; i<ARY_SZ; i++)
	    {
		    bool doSine=true;
		    if(doSine){
			    if(site==SITE_1)
				    awgData[site][i] =sin(i*radd)*awgRange;
			    else
				    awgData[site][i] =-sin(i*radd)*awgRange;
		    }else{
			    if(i<ARY_SZ/2){
				    if(site==SITE_1)
					    awgData[site][i] =awgRange;
				    else
					    awgData[site][i] =-awgRange;
			    }else{
				    if(site==SITE_1)
					    awgData[site][i] =0;
				    else
					    awgData[site][i] =0;
			    }
		    }
	    }
    }

 
	DSP.SetDUTImpedance(awgPin,Z);

	if(testerDMD)
		DSP.SetDUTImpedance(allDigPins,Z);  //Need to terminate all dig pins
	else
		DSP.SetDUTImpedance(digPin,Z);
 
    SetupAwgWaveform("AwgWave",awgPin,1,DSP_FILTER_BYPASS,0.0, UTL_VOID/*awgRange*/,ARY_SZ,awgSampleRate);
    DSP.LoadWaveform("AwgWave",awgData);
    DSP.SetOffsetMode       (awgPin, DSP_OFFSET_INTERNAL);
    DSP.SetCommonModeOffset (awgPin, 0);
    DSP.Connect             (awgPin, DSP_TO_DUT, DSP_MODE_SE);	
    DSP.Select ("AwgWave", awgPin);
    UnsignedM1D mCount(1);
    mCount.SetValue(0,0); //Marker appears to come out 28 samples before start of waveform Xiojun looking into it
    DSP.EnableMarker(awgPin,DSP_MARKER_ALL);
    DSP.ClearMarker("AwgWave",awgPin);
    DSP.LoadMarkers("AwgWave",awgPin,DSP_MARKER_ALL,mCount,false);
    DSP.Prepare  ();
    TIME.Wait(0.002);
    DSP.SetStaticDCOutputOnStop(awgPin,stopLevel);
	
	unsigned msrSamples = ARY_SZ*2;
	double   msrSampleRate = 125.0e6;
      
	DSP.DisableLowSamplingMode     (digPin);
	DSP.DefineWaveform             ("MeasureWave", digPin);
	DSP.SetSampleRate              ("MeasureWave", msrSampleRate);
	DSP.SetPoints                  ("MeasureWave", msrSamples);
	DSP.SetFilter                  ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
	DSP.SetRange                   ("MeasureWave", digRange);

	if(testerDMD)
		DSP.Connect                (allDigPins, DSP_TO_DUT, DSP_MODE_SE);	
	else
		DSP.Connect                (digPin, DSP_TO_DUT, DSP_MODE_SE);	
	
    DSP.SetOffsetMode          (digPin, DSP_OFFSET_GROUND);
	DSP.SetCommonModeOffset    (digPin, 0.0); 
	// Select and prepare waveform
	DSP.Select   ("MeasureWave", digPin);
	
	DSP.SetDecimationRatio("MeasureWave",1);
   	
	DSP.Prepare();
	TIME.Wait(0.002);
	// Start the digitizer and wait for capture to finish
	DSP.SetTimeout(((float)msrSamples/(float)msrSampleRate) * 4);
	
	DSP.ConnectTrigger(digPin,DSP_TRIGGER_AWG_START);
  
	DSP.Start(digPin);
	DSP.Start(awgPin);
	BoolM1D timeout=DSP.Wait (digPin);
	CHECK(timeout == FALSE);
	DSP.Stop(awgPin);

	// Read the waveform
	const FloatM1D simData(msrSamples);
	FloatM1D waveDataP( msrSamples);
	FloatM1D waveDataM( msrSamples);

	DSP.ReadWaveform("MeasureWave", digPin[0], waveDataP, simData);
     
	CHECK_GLITCH(waveDataP, ARY_SZ, "waveDataP",40);
	
	DSP.Stop(awgPin);
	DSP.SetStaticDCOutputOnStop(awgPin,stopLevel*-1);
	DSP.Start(digPin);
	DSP.Start(awgPin);
	
    timeout=DSP.Wait (digPin);
	CHECK(timeout == FALSE);
	
	DSP.Stop(awgPin);	

	DSP.ReadWaveform("MeasureWave", digPin[0], waveDataM, simData);
	CHECK_GLITCH(waveDataM, ARY_SZ, "waveDataM",40);
      
      
	float minVal=0;
	float maxVal=0;
	for(SiteIter site = SavedSites.Begin(); !site.End(); ++site)
	{
		SITE            siteIndex= (site).GetValue();; 
		float           minVal    = MATH.Min(waveDataP[siteIndex]);
		float           maxVal    = MATH.Max(waveDataP[siteIndex]);
		float           avgVal    = MATH.Average(waveDataP[siteIndex]);
	  
        FloatM1D stopLevelP(msrSamples/4) ;
        FloatM1D stopLevelM(msrSamples/4) ;
        stopLevelP[siteIndex]=waveDataP[siteIndex][/*msrSamples-257,*/msrSamples-1]; //Pick area near end of digitized data to get stop level
        stopLevelM[siteIndex]=waveDataM[siteIndex][/*msrSamples-257,*/msrSamples-1];

        float stopP   = MATH.Max(stopLevelP[siteIndex]);
        float stopM   = MATH.Max(stopLevelM[siteIndex]);
	  
		float offset = awgRange/scaleFactor;
	     
   
		if(debugTest){
			printf("minVal=%f  maxVal=%f  avg=%f\n", minVal, maxVal, avgVal);
			printf("offset=%f, stopLevel=%f \n",offset, stopLevel);
			printf("stopP=%f\n",stopP);
			printf("stopM=%f\n",stopM);
			}

		// check min, max and of the captured data
		if(debugTest) printf("minVal Check\n");
        CHECK_CLOSE (offset, fabs(minVal), 0.08);
		
        if(debugTest) printf("maxVal Check\n");
		CHECK_CLOSE (offset, fabs(maxVal), 0.08);
		
        if(debugTest) printf("stopP Check\n");
		CHECK_CLOSE (offset*stopLevel, fabs(stopP), 0.08); 
		
        if(debugTest) printf("stopM Check\n");
		CHECK_CLOSE (offset*stopLevel, fabs(stopM), 0.08);
	  
	}//for site

	DSP.Stop(awgPin);
	DSP.Disconnect(awgPin, DSP_TO_DUT);
	DSP.Disconnect(digPin, DSP_TO_DUT);    
  
	DSP.DeleteWaveform("AwgWave");
	DSP.DeleteWaveform("MeasureWave");

	DSP.DisconnectTrigger(digPin,DSP_TRIGGER_START);
 
}

/* *************************************************************
*****************************************************************
******************************************************************
*           UpconversionTest
*****************************************************************
*****************************************************************
*****************************************************************/
TEST (UpconversionTest)
{

    printf("##### UpconversionTest        ########\n");
    
    PinM awgPin = "awgPins12";
    PinM digPin = "digPins24";
    PinML allDigPins = "digPins24";

    bool testerDMD =false;

    DSPQInversionM mode;
    FloatS carrier;
    FloatS AwgRange;
    FloatS AwgAnalogGain;
    FloatS AwgDigGain;
    FloatS Z;
    
    unsigned array_size = 1024;
    
    Sites SavedSites = ActiveSites;

    float scaleFactor =1;
    StringS headType   = SYS.GetTestHeadType();
    if(headType == "DMD" || headType == "DMDXx"){
	    scaleFactor = 2; //Interconnect loadboard has 6db pad from output of AWG to digitizer inputs
	    testerDMD=true;
    }
	
    // test data structure
    struct TEST
    {
        DSPQInversionM  mode;
        FloatS          carrier;
        FloatS          AwgRange;
        FloatS          AwgAnalogGain;
        FloatS          AwgDigGain;
        FloatS          Z;
	    const char*    description;
    }

    test[] = { 
             {  DSP_Q_NORMAL,           10e6, 0.3, 1, 1, 10e6,  "DSP Q Normal"  },
             {  DSP_POS_UPPER_SIDEBAND, 10e6, 0.3, 1, 1, 10e6,  "DSP POS Upper Sideband"  },
             };
    
    short tests = sizeof(test) / sizeof(TEST);

    for (short i = 0; i < tests ; i++)
    {

        mode = test[i].mode;
        carrier = test[i].carrier;
        AwgRange = test[i].AwgRange;
        AwgAnalogGain = test[i].AwgAnalogGain;
        AwgDigGain = test[i].AwgDigGain;
        Z = test[i].Z;

        printf("#####     %s SubTest  #########\n", test[i].description);
	    if(testerDMD && Z !=50){
		    printf("            --------Z not equal 50 ohms on DMD/DMDx. Forcing it to 50 ohms\n");
		    Z=50;
	    }	

 	    printf("            -------- Carrier Freq=%f AwgRange=%f AnalogGain=%f DigGain=%f Z=%f mode=%d \n",
						    carrier.GetScalarValue(), AwgRange.GetScalarValue(), AwgAnalogGain.GetScalarValue(), 
                            AwgDigGain.GetScalarValue(), Z.GetScalarValue(), mode.GetScalarValue());
                            
        DSP.SetDUTImpedance(awgPin,Z);
        if(scaleFactor == 2)
	        DSP.SetDUTImpedance(allDigPins,Z);
        else
	        DSP.SetDUTImpedance(digPin,Z);

        //Create Sinewaves

        FloatS radd=2*3.14159/array_size;
        FloatS  radd2=2*3.14159/(array_size/2);
        FloatS  radd8=2*3.14159/(array_size/8);
        FloatS  radd16=2*3.14159/(array_size/16);

        FloatM1D awgData(array_size);

        for(int  i =0; i<array_size; i++){
	        awgData[SITE_1][i]=  sin(i*radd); 
	        awgData[SITE_2][i]= -sin(i*radd); 
        }

        //Setup AWG
        FloatM OffsetVoltage = 0.0;
        FloatM digRange = AwgRange/scaleFactor/(AwgDigGain*AwgAnalogGain);
        FloatS awgSampleRate =102.4e6;

        DSP.DefineWaveform     ("AwgWave", awgPin);
        DSP.SetLoopCount       ("AwgWave", 0);
        DSP.SetFilter          ("AwgWave", DSP_FILTER_BYPASS, 0.0);
        DSP.LoadNormalizedWaveform       ("AwgWave", awgData);
        DSP.SetSampleRate      ("AwgWave", awgSampleRate);
        DSP.SetRange           ("AwgWave", AwgRange);
        DSP.SetPoints          ("AwgWave",array_size);

        DSP.SetOffsetMode      (awgPin, DSP_OFFSET_INTERNAL);
        DSP.SetCommonModeOffset(awgPin, OffsetVoltage);

        if(mode != DSP_Q_NORMAL)
	        DSP.EnableUpconversionMode(awgPin,carrier,mode);

        DSP.Connect            (awgPin, DSP_TO_DUT, DSP_MODE_SE);	
        DSP.SetGain            (awgPin, AwgDigGain, DSP_DIGITAL_GAIN);
        DSP.SetGain            (awgPin, AwgAnalogGain, DSP_ANALOG_GAIN);
        DSP.Select             ("AwgWave", awgPin);
        DSP.Prepare  ();
        TIME.Wait(0.002);

        DSP.Start               (awgPin);

        //Setup DIG
        unsigned msrSamples = array_size;
        double   msrSampleRate = 102.4e6;

        DSP.DisableLowSamplingMode     (digPin);
        DSP.DefineWaveform             ("MeasureWave", digPin);
        DSP.SetSampleRate              ("MeasureWave", msrSampleRate);
        DSP.SetPoints                  ("MeasureWave", msrSamples);
        DSP.SetFilter                  ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
        DSP.SetRange                   ("MeasureWave", digRange);

        if(scaleFactor ==2)
	        DSP.Connect                (allDigPins,DSP_TO_DUT,DSP_MODE_SE);
        else
	        DSP.Connect                (digPin, DSP_TO_DUT, DSP_MODE_SE);	

        DSP.SetOffsetMode          (digPin, DSP_OFFSET_GROUND);
        DSP.SetCommonModeOffset    (digPin, 0.0); 
        DSP.Select   ("MeasureWave", digPin);
        DSP.Prepare();
        TIME.Wait(0.002);

        // Start the digitizer and wait for capture to finish
        DSP.SetTimeout(((float)msrSamples/(float)msrSampleRate) * 2);
        DSP.Start(digPin);
        BoolM1D timeout=DSP.Wait (digPin);
        CHECK(timeout == FALSE);

        // Read the waveform
        FloatM1D simData( msrSamples);
        FloatM1D waveData( msrSamples);
        DSP.ReadWaveform("MeasureWave", digPin, waveData, simData);

        FloatM1D spectrum (msrSamples/2+1);

        spectrum=MATH.Sqrt((MATH.PowerFFT(waveData)+1e-18)/2.0);
        spectrum=CONV.VoltsTodBm(spectrum,Z);

        //Basic tone is 100Khz. Carrier is 10Mhz so we get 10Mhz +- 100Khz (9.9Mhz & 10.1Mhz)
        //bins 99 & 101
        //If mode == DSP_Q_NORMAL, we only see 100Khz (bin1)
        FloatS target;

        if(testerDMD)
	        target = (mode == DSP_Q_NORMAL) ? -5.0 : -10.0;
        else
	        target = mode==DSP_Q_NORMAL ? -53.2 :-59.3;

        FloatS variation = target*0.5;//50%

        for(SiteIter site = SavedSites.Begin(); !site.End(); ++site)
        {
	        SITE            siteIndex= (site).GetValue();; 
            
            if(SITE_1 == siteIndex) printf("         Site 1:\n");
            if(SITE_2 == siteIndex) printf("         Site 2:\n");

            //for(int i=0; i<110; i++)
            //{
            //    if(0 == i%10) printf("\nSpectrum bin %d: ", i);
            //    printf("%f ", spectrum[siteIndex][i]);
            //}
            //printf("\n");
        
            printf("         Checking Spectrum\n");
	        if(mode == DSP_Q_NORMAL){
		        CHECK_CLOSE(fabs(target), fabs(spectrum[siteIndex][1]), fabs(variation)); //bin 1 (.1Mhz)
	        }else{
		        CHECK_CLOSE(fabs(target), fabs(spectrum[siteIndex][99]), fabs(variation));// bin 99	(9.9Mhz)
		        CHECK_CLOSE(fabs(target), fabs(spectrum[siteIndex][101]),fabs(variation));//bin 101 (10.1Mhz)
	        }

	        FloatM           minVal    = MATH.Min(waveData);
	        FloatM           maxVal    = MATH.Max(waveData);
	        FloatM           avgVal    = MATH.Average(waveData);

	        FloatS minTarget=-0.32/scaleFactor;
	        FloatS maxTarget=0.32/scaleFactor;
	        FloatS avgTarget= 0.0;
	        FloatS var =maxTarget*0.5;
	        FloatS avgVariation = .005;

            //printf("         Checking minValue\n");
	        //CHECK_CLOSE(minTarget, minVal[siteIndex], var);
            //printf("         Checking maxValue\n");
	        //CHECK_CLOSE(maxTarget, maxVal[siteIndex], var);

            printf("         Checking avgValue\n");
	        CHECK_CLOSE(avgTarget, avgVal[siteIndex], avgVariation);
        }
        DSP.Stop(awgPin);
        DSP.DeleteWaveform("AwgWave");
        DSP.DeleteWaveform("MeasureWave");
        DSP.Disconnect(awgPin, DSP_TO_DUT);
    } // end test loop
    
    if(scaleFactor ==2)
	    DSP.Disconnect(allDigPins, DSP_TO_DUT);   
    else
	    DSP.Disconnect(digPin, DSP_TO_DUT);   

}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// below not used for normal testing
///////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef RUN_TEST_GDT
TEST(GDT)
{
  printf("GDT\n");
  // display test
  printf("##### GDT       ###################################################\n");
  DSP.Initialize( awgnhPinML );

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
  FloatM2D sim_data(dignhPinML.GetNumPins(), 100, 1.23);

  // loop tests
  for (short i = 0; i < 1; i++)
  {
    // awghsb waveform

    DSP.DisconnectTrigger(awgnhPinML, DSP_TRIGGER_START);
    DSP.DisconnectTrigger(awgnhPinML, DSP_TRIGGER_STEP);
    DSP.DisconnectTrigger(awgnhPinML, DSP_TRIGGER_STOP);
    DSP.DisconnectTrigger(awgnhPinML, DSP_TRIGGER_NEXT);
    DSP.DisconnectTrigger(awgnhPinML, DSP_TRIGGER_MARKER_1);

    DSP.DefineSineWaveform("SourceWave", awgnhPinML, test[i].amplitude, 0.0, test[i].frequency, test[i].offset, test[i].samples);
//    DSP.Connect(awgnhPinML, DSP_TO_COAX1, DSP_MODE_SE);
    DSP.SetSampleRate("SourceWave", test[i].sampleRate);
    DSP.LoadWaveform("SourceWave");
    DSP.SetRange("SourceWave", test[i].range);
    DSP.Connect(awgnhPinML, test[i].path, test[i].mode);
    DSP.SetLoopCount("SourceWave", 0);
    if (test[i].offset > 0.0)  
    {
        DSP.SetOffsetMode(awgnhPinML, DSP_OFFSET_INTERNAL);
        DSP.SetCommonModeOffset(awgnhPinML, test[i].offset);
    }
    else
    {
        DSP.SetOffsetMode(awgnhPinML, DSP_OFFSET_GROUND);
    }
    DSP.DefineSineWaveform("Wave", awgnhPinML, 0.2, 0.0, 200.0E6, 0.0, 1000);
    DSP.DefineRampWaveform("Ramp1", awgnhPinML, -1.0, 1.0, 1000);
    DSP.DefineRampWaveform("Ramp2", awgnhPinML, 0.0, 1.0, 1000);
    DSP.DefineTriangleWaveform("Tri", awgnhPinML, -1.0, 1.0, 1000);
    DSP.LoadWaveform("Tri");
    DSP.LoadWaveform("Ramp2");
    DSP.LoadWaveform("Ramp1");
    DSP.LoadWaveform("Wave");

    struct DSPSequenceSetupStruct WaveletSetup;

    // define sequence
    DSP.DefineSequence("Seq1", awgnhPinML);
    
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

    DSP.Select("SourceWave", awgnhPinML);
    DSP.Prepare();

    //    EV_BreakPoint("after source");

    DSP.EnableUpconversionMode(awgnhPinML, FloatM(100e6), DSPQInversionM(DSP_Q_NORMAL));
    EV_BreakPoint("just enabled upconversion");
    DSP.DisableUpconversionMode(awgnhPinML);
    EV_BreakPoint("just disabled upconversion");

    DSP.EnableLowSamplingMode(awgnhPinML);
    EV_BreakPoint("just enabled Low Sampling Mode");
    DSP.DisableLowSamplingMode(awgnhPinML);
    EV_BreakPoint("just disabled Low Sampling Mode");

    DSP.SetInterpolationRatio("SourceWave", 32);
    DSP.EnableInterpolationMode(awgnhPinML);
    EV_BreakPoint("just enabled interpolation");
    DSP.DisableInterpolationMode(awgnhPinML);
    EV_BreakPoint("just disabled interpolation");

    DSP.Start(awgnhPinML);

    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100.0e-3);

#if 1
    // connect DIGHSB to coax
    DSP.Connect(dignhPinML, DSP_TO_DUT, DSP_MODE_SE);
	
    // Define a waveform to contain the digitized input signal
    DSP.DisableLowSamplingMode(dignhPinML);               
    DSP.DefineWaveform("MeasureWave", dignhPinML);
    DSP.SetSampleRate("MeasureWave", test[i].sampleRate);
    DSP.SetRange("MeasureWave", test[i].range);                    
    DSP.SetPoints("MeasureWave", 1024);
    DSP.SetFilter("MeasureWave", DSP_FILTER_LOW_PASS, DSP_FILTER_BYPASS);

    // Select and prepare waveform
    DSP.Select("MeasureWave", dignhPinML);
    DSP.Prepare();
	
    // A delay of at least 50 uS is needed for hardware to settle, why I don't know, but it's needed
    (UTL_DELAY_MANAGER::GetDelayManager())->Wait(100.0e-3);

    // Start the digitizer and wait for capture to finish
    DSP.SetTimeout(((1024)/test[i].sampleRate) * 1.2);

    EV_BreakPoint("after measure");


    DSP.Start(dignhPinML);
	BoolM1D timeout=DSP.Wait (dignhPinML);
	CHECK(timeout == FALSE);
    // Read the waveform
    FloatM2D simData(dignhPinML.GetNumPins(), 1024);
    FloatM2D waveData(dignhPinML.GetNumPins(), 1024);
    DSP.ReadWaveform("MeasureWave", dignhPinML, waveData, simData);

#else
    FloatM2D waveData(dignhPinML.GetNumPins(), test[i].samples);
   
//    waveData =  DigitizerStart(dignhPinML, StringS("MeasureWave"), 
//                               UnsignedS(test[i].samples), FloatS(test[i].sampleRate), FloatS(test[i].range), FloatS(test[i].offset), false);
    waveData =  DigitizerStart(dignhPinML, StringS("MeasureWave"), 
                               UnsignedS(8192), FloatS(81.92e6), FloatS(5.0), FloatS(0.0), false, true);
#endif

    // check results
    printf("----- %s\n", test[i].description);

    float data2[10000];
    float minVal=0;
    float maxVal=0;

    for (utl_IPinMLIter iter = utl_PinML::GetInternal(dignhPinML)->GetInternalPinML().Begin(); !iter.End(); iter++)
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
    DSP.Connect(awgnhPinML, DSP_ABUS_TO_DUT, DSP_MODE_SE);    
    EV_BreakPoint(" DSP.Disconnect DSP_ABUS_TO_DUT DSP_MODE_SE");
    DSP.Disconnect(awgnhPinML, DSP_ABUS_TO_DUT);    

    EV_BreakPoint(" DSP.Connect DSP_ABUS_TO_DUT DSP_MODE_DIFF");
    DSP.Connect(awgnhPinML, DSP_ABUS_TO_DUT, DSP_MODE_DIFF);
    EV_BreakPoint(" DSP.Disconnect DSP_ABUS_TO_DUT DSP_MODE_DIFF");
    DSP.Disconnect(awgnhPinML, DSP_ABUS_TO_DUT);
    EV_BreakPoint(" done");

    EV_BreakPoint(" DSP.Connect DSP_ABUS_TO_DUT DSP_MODE_SE");
    DSP.Connect(dignhPinML, DSP_ABUS_TO_DUT, DSP_MODE_SE);    
    EV_BreakPoint(" DSP.Disconnect DSP_ABUS_TO_DUT DSP_MODE_SE");
    DSP.Disconnect(dignhPinML, DSP_ABUS_TO_DUT);    

    EV_BreakPoint(" DSP.Connect DSP_ABUS_TO_DUT DSP_MODE_DIFF");
    DSP.Connect(dignhPinML, DSP_ABUS_TO_DUT, DSP_MODE_DIFF);
    EV_BreakPoint(" DSP.Disconnect DSP_ABUS_TO_DUT DSP_MODE_DIFF");
    DSP.Disconnect(dignhPinML, DSP_ABUS_TO_DUT);
    EV_BreakPoint(" done");

    // delete waveform
    DSP.Stop(awgnhPinML);
    DSP.Disconnect(awgnhPinML, DSP_TO_DUT);
    DSP.Disconnect(dignhPinML, test[i].path);
    DSP.DeleteAllWaveforms();
    DSP.DeleteAllSequences();

  }
}
#endif //RUN_TEST_GDT


