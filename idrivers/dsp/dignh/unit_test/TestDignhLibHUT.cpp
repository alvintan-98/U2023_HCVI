///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// TestDignhLibHUT.cpp
//
// HUT for DIGNH (requires real hardware, cannot be used with simulated tester)
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif


// Include Files
#include "IDriver.h"
#include <utl_PinML.h>
#include "UnisonDriver.h"

// StepTech Legacy IDrivers

#include <unit_test/LtxUtso.h>
#include "testerbus/manager/TesterBusIf.h"
 
// Definitions
//#define HUT_TRACE
#define POWER_AT_A_POINT_TEST
#define DOWNCONVERSION_TEST
#define TRIGGER_STATEMENTS_LOOPBACK_TEST


#ifdef HUT_TRACE
extern void EV_BreakPoint(const char* breakPointName);
#else
#define EV_BreakPoint(str)
#endif

namespace {

  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true if on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

}

// Externs
extern double *UTL_GetInternalMemory(FloatM2D &var, int &num_elements);
extern const double *UTL_GetInternalMemory(const FloatM2D &var, int &num_elements);
extern double *UTL_GetInternalMemory(FloatS1D &var, int &num_elements);
extern const double *UTL_GetInternalMemory(const FloatS1D &var, int &num_elements);

//--------------------------------------------------------------------------------------------------------------------------
// Helper methods that return an appropriately typed SV for non pin related values.
//--------------------------------------------------------------------------------------------------------------------------
FloatS    S(double v1)                              { FloatS    v;  v = v1;  return v; }

template <typename E> EnumS<E> ES(E v1)             { EnumS<E>  v;  v = v1;  return v; }

//--------------------------------------------------------------------------------------------------------------------------
// Helper methods that return an initialized SV for a single pin (index of zero) with two sites having distinct values per site.
//--------------------------------------------------------------------------------------------------------------------------
FloatM    M(double v1, double v2)                   { FloatM      v;      v[SITE_1] = v1;       v[SITE_2] = v2;       return v; }
template <typename E> EnumM<E> EM(E v1, E v2)       { EnumM<E>    v;      v[SITE_1] = v1;       v[SITE_2] = v2;       return v; }
UnsignedM1D M1D(unsigned v1, unsigned v2)           { UnsignedM1D v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    return v; }
BoolM1D     M1D(bool v1, bool v2)                   { BoolM1D     v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    return v; }
FloatM1D    M1D(double v1, double v2)               { FloatM1D    v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    return v; }
StringM1D   S1D(const char* v1, const char* v2)     { StringS1D   v(1);   v[0] = v1;    v[0] = v2;    return v; }

template <typename E> EnumM1D<E>  EM1D(E v1, E v2)  { EnumM1D<E>  v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    return v; }

//--------------------------------------------------------------------------------------------------------------------------
// Helper methods that return an initialized SV for a single pin with two sites having the same values per site.
//--------------------------------------------------------------------------------------------------------------------------
/*
FloatM    M(double v)                               { return M(v, v); }
template <typename E> EnumM<E> EM(E v)              { return EnumM<E>(v, v); }
BoolM1D   M1D(bool v)                               { return M1D(v, v); }
FloatM1D  M1D(double v)                             { return M1D(v, v); }
StringM1D M1D(const char* v)                        { return M1D(v, v); }
template <typename E> EnumM1D<E> EM1D(E v)          { return EnumM1D<E>(v, v); }
*/

//--------------------------------------------------------------------------------------------------------------------------
// Helper methods that return an appropriately typed SV for a two pins with two sites with all combinations having distinct values.
//--------------------------------------------------------------------------------------------------------------------------
FloatM1D  M1D(double v1, double v2, double v3, double v4)     { FloatM1D  v(2);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    v[SITE_1][1] = v3;    v[SITE_2][1] = v4;    return v; }

template <typename E> EnumM1D<E> EM1D(E v1, E v2, E v3, E v4) { EnumM1D<E>  v(2); v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    v[SITE_1][1] = v3;    v[SITE_2][1] = v4;    return v; }

//--------------------------------------------------------------------------------------------------------------------------
// Helper method enumerate pin names
//--------------------------------------------------------------------------------------------------------------------------
StringS EnumerateNamesOfPins(const PinML& Pins)
{
	char		pinNames[8192];
	
	pinNames[0] = 0;
	
	for (PinMLIter iter = Pins.Begin(); !iter.End(); ++iter) 
	{
		if (pinNames[0] != 0) strcat(pinNames, ":");
		strcat(pinNames, (*iter).GetName());
	}
	
	return StringS(pinNames);
}

//--------------------------------------------------------------------------------------------------------------------------
// Uses the AWGNH instrument to generate pure sinusoidal waves to test the digitizing capability of DIGNH.  
//
//--------------------------------------------------------------------------------------------------------------------------
void GeneratorStart(const char* TestName, const PinML& OutputPins, const FloatM& TestFrequencies)
{
    FloatM          peakAmplitude = 0.6;                    	
	FloatM			sampleRate = 100e6;
	UnsignedS    	numPoints = 10000;
    FloatM          offset = 0.0;
	
	// Generate sinusoids on one or more pins
			
    #ifdef HUT_TRACE	 
	printf("\n===================GeneratorStart================================\n\n"); 
	printf("HUT => GeneratorStart %s, TestFrequencies: ", TestName);  
    TestFrequencies.Print();
    #endif 

    //Create Multi-Site Sinewave
    FloatM1D awgData = MATH.SineFrequency(sampleRate, numPoints, peakAmplitude, TestFrequencies);
    
    DSP.DefineWaveform     ("Sine", OutputPins);
    DSP.SetLoopCount       ("Sine", 0);
    DSP.SetFilter          ("Sine", DSP_FILTER_BYPASS, 0.0);
    DSP.LoadWaveform       ("Sine", OutputPins, awgData);

	DSP.SetSampleRate      ("Sine", sampleRate);
    DSP.SetRange           ("Sine", 0.3);

	DSP.SetOffsetMode       (OutputPins, DSP_OFFSET_INTERNAL);
    DSP.SetCommonModeOffset (OutputPins, offset);

    DSP.Connect  (OutputPins, DSP_TO_DUT, DSP_MODE_SE);
	DSP.SetGain  (OutputPins, 1.0, DSP_DIGITAL_GAIN);
	DSP.SetGain  (OutputPins, 1.0, DSP_ANALOG_GAIN);

    DSP.Select   ("Sine", OutputPins);
    DSP.Prepare  ();
    DSP.Start    (OutputPins);

    // wait for delay to start
	(UTL_DELAY_MANAGER::GetDelayManager())->Wait(100e-3);

}

//--------------------------------------------------------------------------------------------------------------------------
// Stops the AWGNH
//--------------------------------------------------------------------------------------------------------------------------
void GeneratorStop(const PinML& OutputPins)
{
	// Stop and disconnect each AWGNH channel
   	DSP.Stop(OutputPins);
}

//--------------------------------------------------------------------------------------------------------------------------
// Uses the DIGNH to start digitizing signals on the input pins.
//--------------------------------------------------------------------------------------------------------------------------
FloatM2D DigitizerStart(const char* TestName, const PinML& InputPins, const FloatM& TestFrequencies, const StringS& WaveformName, 
			const UnsignedS& NumSamples, const FloatS& SampleRate, const FloatS& Range, const FloatS& Offset, 
			bool useDownconversion, double carrierFrequency) 
{
	#ifdef HUT_TRACE	
	printf("\n===================================================\n\n");
	printf("HUT => Digitize(InputPins=%s, WaveformName=%s, NumSamples=%u, SampleRate=%f MHz, Range=%1.2f, Offset=%1.2f)\n", 
	   (const char*)EnumerateNamesOfPins(InputPins), (const char*)WaveformName, (unsigned)NumSamples, 
	   (float)SampleRate/1e6, (float)Range, (float)Offset);
	#endif
	
	// Resolve the number of samples...it's 2x if we are using downconversion
	int numSamples = (useDownconversion ? (unsigned)NumSamples * 2 : (unsigned)NumSamples);
	
    // Establish DIGNH connections to input pins
    DSP.Connect(InputPins, DSP_TO_DUT, DSP_MODE_SE);
	
	// Define a waveform to contain the digitized input signal
    if (useDownconversion)
    {
	    DSP.DefineComplexWaveform (WaveformName, InputPins ); 
	    DSP.EnableDownconversionMode(InputPins, carrierFrequency, 0.0); 
    }
    else
    {
        DSP.DefineWaveform (WaveformName, InputPins ); 
	    DSP.DisableDownconversionMode(InputPins);
    }
    
    DSP.SetSampleRate  (WaveformName, SampleRate); 
    DSP.SetRange       (WaveformName, Range     );					 
    DSP.SetPoints      (WaveformName, NumSamples); 
    DSP.SetFilter      (WaveformName, DSP_FILTER_LOW_PASS, 50e6); 
    
    DSP.DisableLowSamplingMode(InputPins);               


    DSP.SetOffsetMode      (InputPins, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset(InputPins, 0.0);              

    // Select and prepare waveform
    DSP.Select(WaveformName, InputPins);
    DSP.Prepare();
	
    // Start the digitizer and wait for capture to finish
	DSP.SetTimeout(((float)numSamples/(float)SampleRate) * 1.05);
    DSP.Start(InputPins);
    DSP.Wait(InputPins);

    FloatM2D simData(InputPins.GetNumPins(), numSamples);

    // Read back data using sized SV array
    FloatM2D waveData(InputPins.GetNumPins(), numSamples);
    DSP.ReadWaveform(WaveformName, InputPins, waveData, simData);

    // 2nd Read back of data using non-sized SV array
    FloatM2D waveData2;
    DSP.ReadWaveform(WaveformName, InputPins, waveData2, simData);

    utl_IPinMLIter iter;
    for (iter = utl_PinML::GetInternal(InputPins)->GetInternalPinML().Begin(); !iter.End(); iter++)
    {
        SITE		siteIndex = (*iter).GetSite();
        UINT            pinIndex  = (*iter).GetPinIndex();
	    const FloatS1D&	data1     = waveData[siteIndex][pinIndex];
	    const FloatS1D&	data2     = waveData2[siteIndex][pinIndex];


	    for (int idx = 0; idx < data2.GetSize(); idx++)
	    {
	        if (data1[idx] != data2[idx])
	        {
	          printf("The ReadWaveform() are not same  [%d] %f %f\n",idx, (double)data1[idx], (double)data2[idx]);
	        }
	    }
    }

    return waveData;
}



//--------------------------------------------------------------------------------------------------------------------------
// Stops the DIGNH and disconnects.
//--------------------------------------------------------------------------------------------------------------------------
void DigitizerStop(const PinML& InputPins)
{
	// Disconnect each DIGNH channel
    DSP.Disconnect(InputPins, DSP_TO_DUT);
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1554, 0, 100))); // DMDx_Night_Hawk_Loop_Back
}

//--------------------------------------------------------------------------------------------------------------------------
// Functional test to determine if basic digitizing is working properly.
//
// To test this, we'll generate a couple of sinusoidal signals via the AWGNH and then digitize this signal with the DIGNH.
//
// Once we have digitized a sinusoidal signal, we can then use a real mag DFT to find the power at this point in
// the frequency domain.  Then we can do a complex FFT to get the power values over the entire spectrum.  Each FFT bin will 
// represent Fs/N amount of bandwidth for the digitized baseband signal we received.  
//
// To detect the original signal, we'll compare the power at a point (from DFT) to the average power of all FFT bins in the 
// frequency spectrum.  If the power at the signal frequency is at least 10x the average power of all FFT bins, then we 
// can safely assume we have detected the original signal.
//--------------------------------------------------------------------------------------------------------------------------
#ifdef POWER_AT_A_POINT_TEST
TEST(POWER_AT_A_POINT)
{
    // run on hardware only
    if (isSim()) return;

    cout << "\nHUT => Begin POWER_AT_A_POINT test\n"; 
	 
    PinML		    outputPins; 
    PinML          	inputPins; 
    const char*         waveformName = "Signal";
    const unsigned int  numSamples = 8192;
    const double        sampleRate = 81.92e6;
	const double		binWidth = sampleRate/numSamples;		// Also known as Fourier frequency
    const double        range = 0.6;
    const double        offset = 0.0;
	const char*			testName = "PowerAtPoint";

    outputPins = "SrcPins";
    CHECK_EQUAL(outputPins.Valid(), true);

    inputPins  = "MsrPins";
    CHECK_EQUAL(inputPins.Valid(), true);
    FloatM		testFrequencies(inputPins.GetNumPins());
    
	testFrequencies[SITE_1] = 10.0e6;
    testFrequencies[SITE_2] =  0.1e6;

    // Generate sinusoidal signals on all output pins looping indefinitely. 
    GeneratorStart(testName, outputPins, testFrequencies); 
    

    //EV_BreakPoint("see scope");

    // Digitize the signals on all input pins. 
    FloatM2D    digitizedData = DigitizerStart(testName, inputPins, testFrequencies, waveformName, numSamples, sampleRate, range, offset, false, 0.0); 

	// read slice
	FloatM2D slice;
	DSP.ReadWaveform(waveformName, inputPins, FloatM1D(inputPins.GetNumPins(), numSamples / 2), FloatM1D(inputPins.GetNumPins(), numSamples / 4), slice, FloatM1D(UTL_VOID));

    #ifdef HUT_TRACE	 
    printf("\n===================================================\n\n"); 
	#endif
		
	// Analyze each pin/site's frequency domain to detect the presence of a signal at the appropriate frequency bin
	for (int pinIndex=0; pinIndex<inputPins.GetNumPins(); pinIndex++)
	{
		for (int site = 0; site < ActiveSites.GetNumSites(); site++)
		{
			SITE   siteIndex = (SITE)(site+1);
			const FloatS1D&	data = digitizedData[siteIndex][pinIndex];

			// Perform a FFT with magnitudes returned
			FloatS1D		magFFT = UTL_MATH::MagFFT(data);
			unsigned		fftSize = magFFT.GetSize();
			#ifdef HUT_TRACE	
			printf("HUT => Analyzing frequency spectrum for pin %d, site %d (FFT is %u points with each bin containing %3.2f KHz)\n", 
							pinIndex, siteIndex, fftSize, binWidth/1e3);
			#endif
			
			// Determine the bin that contains the desired frequency
			int			bin = (unsigned)floor(testFrequencies[siteIndex] / binWidth);
			float		magnitudeAtTestPoint = (float)magFFT[bin];

			#ifdef HUT_TRACE	
			printf("HUT => Test frequency %3.3f MHz lies in FFT bin# %d (one based) and has a magnitude of %1.4f volts\n", 
						(float)testFrequencies[siteIndex]/1e6, bin + 1, magnitudeAtTestPoint);
			#endif 

    		// Find the total magnitude of the signal and then determine the average magnitude of the signal.
    		float 		totalMagnitude = 0.0, maxMagnitude = 0.0;
#ifdef HUT_TRACE	
			int			maxMagIndex = -1;
#endif
    		for (int i=0; i<fftSize; i++) 
			{
				float	mag = magFFT[i];
				totalMagnitude += mag;
				if (mag > maxMagnitude)
				{
					maxMagnitude = mag;
#ifdef HUT_TRACE	
					maxMagIndex = i;
#endif
				}
			}
    		float averageMagnitude = totalMagnitude / numSamples;
	
			#ifdef HUT_TRACE	
			printf("HUT => Average magnitude of all FFT bins is %1.4f\n", averageMagnitude);
			printf("HUT => Max magnitude of all FFT bins is %1.4f and occurs in bin %d (one based)\n", maxMagnitude, maxMagIndex + 1);
			#endif
   
    		// Make sure that the DFT magnitude at this point is at least 100x the average magnitude of any FFT bin. Use average magnitude
    		// and don't compare to total magnitude because over the whole spectrum, low noise levels may actually contribute a
    		// surprisingly large amount of total power.
			double	signalToAvgMagRatio = magnitudeAtTestPoint / averageMagnitude;
    		bool 	signalDetected = (signalToAvgMagRatio >= 100.0);
		
			#ifdef HUT_TRACE	
			printf("HUT => signalDetected = %s (mag of signal bin was %3.2lf times stronger than average bin mag)\n", 
						signalDetected ? "true" : "false", signalToAvgMagRatio);
			printf("\n===================================================\n\n");
			#endif 
	    
	        // Post any errors 
	        CHECK (signalDetected == true); 
	    } 
    } 
    
    #ifdef HUT_TRACE	 
    printf("\n===================================================\n\n"); 
	#endif
	
	// Wait for 15 seconds to see the signals on oscilloscope
    /////StiIDriver::WaitmSec(1000 * 15);														                                  

    // Stop all AWGNH and DIGNH devices. 
	DigitizerStop(inputPins);
	GeneratorStop(outputPins);

    //EV_BreakPoint("Test Done");

}
#endif

BoolM1D DownconversionTest(PinML& inputPins, PinML& outputPins, unsigned int& numSamples, double& sampleRate, double& carrierFrequency, double& basebandFrequency)
{
    BoolM1D             status(inputPins.GetNumPins(), false);

    const char*         waveformName = "Signal"; 
    const double        range = 0.6;
    const double        offset = 0.0;
	const char*			testName = "Downconversion";
	
	// Establish test frequency for downconversion
    FloatM            testFrequencies(inputPins.GetNumPins()); 
    testFrequencies = FloatM(basebandFrequency + carrierFrequency); 
 
    // Generate sinusoidal signals on all output pins looping indefinitely. 
    GeneratorStart(testName, outputPins, testFrequencies); 
	 
    // Digitize the signals on all input pins. 
    FloatM2D    digitizedData = DigitizerStart(testName, inputPins, testFrequencies, waveformName, numSamples, sampleRate, range, offset, true, carrierFrequency); 

    #ifdef HUT_TRACE	 
        printf("\n===================================================\n"); 
    #endif 
		 
    const double        binWidth = sampleRate/numSamples;		// Also known as Fourier frequency 
		
	// Analyze each pin/site's frequency domain to detect the presence of a signal at the appropriate frequency bin
	for (int pinIndex=0; pinIndex<inputPins.GetNumPins(); pinIndex++)
	{
		for (int site = 0; site < ActiveSites.GetNumSites(); site++)
		{
			SITE			siteIndex = (SITE)(site+1);
			const FloatS1D&	data = digitizedData[siteIndex][pinIndex];

			#ifdef HUT_TRACE	
			    printf("HUT => Analyzing complex frequency spectrum for pin %d, site %d\n", pinIndex, siteIndex);
                double realData[data.GetSize()];
                double imagData[data.GetSize()];
		        for (int jdx=0, idx=0; jdx<data.GetSize(); jdx+=2, idx++)
		        {
		            realData[idx] = data[jdx];
		            imagData[idx] = data[jdx+1];
		        }
            #endif 
			 
	        //EV_BreakPoint("see scope");
			
			// Perform a FFT with complex amplitudes returned (numSamples * 2 points)
			FloatS1D		complexFFT = UTL_MATH::ComplexFFT(data);
			unsigned		complexFFTSize = complexFFT.GetSize();

			#ifdef HUT_TRACE	
			    printf("HUT => Complex FFT size is %u points\n", complexFFTSize);
			#endif
			
			// Convert complex values to magnitudes (cuts size of data in half as we're combining real and imaginary parts)
			FloatS1D		magFFT(numSamples);
			int				m = 0;
            float       maxMagFFT = 0.0;
#ifdef HUT_TRACE	
            int         maxBin    = 0;
#endif
			for (int c=0; c<complexFFTSize; m++,c+=2)
			{
				double	real = complexFFT[c];
				double	imag = complexFFT[c+1];
				
				magFFT[m] = sqrt(real * real + imag * imag);
                 
                if ( magFFT[m] > maxMagFFT )
                {
                    maxMagFFT = magFFT[m];
#ifdef HUT_TRACE	
                    maxBin    = m;
#endif
                }
            } 

			#ifdef HUT_TRACE	
			    printf("HUT => Real mag FFT size is %u points\n", magFFT.GetSize());
                printf("HUT => max mag FFT is %f at %d\n", maxMagFFT, maxBin);
			#endif
	
			// Determine the bin that contains the desired baseband frequency
			double 		nyquist = sampleRate / 2.0;
			unsigned	bin = (unsigned)(basebandFrequency / binWidth);
			float		magnitudeAtTestPoint = (float)magFFT[bin];

			#ifdef HUT_TRACE	
			    printf("HUT => Bin width is %f KHz\n", binWidth/1e3);
			    printf("HUT => Bin# %u (1 based) contains baseband frequency %f MHz and has a magnitude of %f\n", 
						bin+1, basebandFrequency/1e6, magnitudeAtTestPoint);
			#endif
	
    		// Find the total magnitude of the signal and then determine the average magnitude of the signal.
    		float totalMagnitude = 0.0;
    		for (int i=0; i<magFFT.GetSize(); i++) totalMagnitude += magFFT[i];
    		float averageMagnitude = totalMagnitude / numSamples;
	
			#ifdef HUT_TRACE	
			    printf("HUT => Average magnitude of all FFT bins is %f\n", averageMagnitude);
			#endif
   
    		// Make sure that the DFT magnitude at this point is at least 1000x the average magnitude of any FFT bin. Use average magnitude
    		// and don't compare to total magnitude because over the whole spectrum, low noise levels may actually contribute a
    		// surprisingly large amount of total power.
			double	signalToAvgMagRatio = magnitudeAtTestPoint / averageMagnitude;
    		bool 	signalDetected = (signalToAvgMagRatio >= 1000.0);
		
			#ifdef HUT_TRACE	
			    printf("HUT => signalDetected = %s (mag of signal bin was %5.2lf times stronger than average bin mag)\n", 
						signalDetected ? "true" : "false", signalToAvgMagRatio);
			    printf("\n===================================================\n");
			#endif
    
		    status[siteIndex][pinIndex] = BoolS(signalDetected);
        } 
    } 

    // Stop all AWGNH and DIGNH devices. 
    DigitizerStop(inputPins); 
    GeneratorStop(outputPins); 

    return status;
}

//-------------------------------------------------------------------------------------------------------------------------- 
// Functional test to determine if digital downconversion is working properly (only valid for baseline 3 and higher boards). 
// 
// First, we generate a 12 MHz tone via the AWGNH that will "fake out" an SWG upconverted 2 MHz pure sinusoid baseband signal. 
// We don't have an SWGHSB, so we can just simulate it's output this way.  The baseband will be upconverted using a 10 MHz 
// carrier.  Once the AWGNH is playing this signal, we can digitize it using the DIGNH with downconversion enabled.  We'll 
// specify an IF of zero (DC) and a carrier of 10 MHz.  We should end up digitizing a relatively pure 2 MHz sinusoid as a result.   
// The only impurities will be the artifacts attributed to sampling (sinc stuff) and any hardware related artifacts.  However, 
// the signal should be very, very close to what we expect. 
// 
// Once we have digitized the downconverted signal, we can then use a complex DFT to find the power at a point (2 MHz) in 
// the frequency domain.  Then we can do a complex FFT to get the power values over the entire spectrum from 0 Hz up to  
// the sample rate (4.096 MHz).  While digitizing, we'll ask for 4096 samples.  Therefore, each FFT bin will represent 1 KHz of  
// bandwidth for the digitized baseband signal we received after downconverting.   
// 
// To detect the baseband signal, we'll compare the power at 2 MHz (from DFT) to the average power of all FFT bins in the  
// 4.096 MHz wide spectrum.  If the power at 2 MHz is at least 10x the average power of all FFT bins, then we can safely  
// assume we have detected the 2 MHz baseband sinusoidal signal. 
//-------------------------------------------------------------------------------------------------------------------------- 
#ifdef DOWNCONVERSION_TEST
TEST(DOWNCONVERSION)
{
    // run on hardware only
    if (isSim()) return;

    cout << "\nHUT => Begin DOWNCONVERSION test\n"; 

    PinML               inputPins         = "MsrPins";
    PinML               outputPins        = "SrcPins";
    unsigned int        numSamples        = 4096;     //4096
    double              sampleRate        = 4.096e6;  //40.96e6
    double              carrierFrequency  = 20.48e6;  //10e6;
    double              basebandFrequency = 0.0;      //2e6;

    CHECK(outputPins.Valid());
    CHECK(inputPins.Valid());
    
    BoolM1D result(inputPins.GetNumPins(), false);

    DSP.Initialize(inputPins);
    DSP.Initialize(outputPins);


    numSamples        = 4096;
    sampleRate        = 40.96e6;
    carrierFrequency  = 10e6;
    basebandFrequency = 2e6;
    result = DownconversionTest(inputPins, outputPins, numSamples, sampleRate, carrierFrequency, basebandFrequency);
    CHECK(result == M1D(true, true));

    numSamples        = 4096;
    sampleRate        = 40.96e6;
    carrierFrequency  = 30e6;
    basebandFrequency = 2e6;
    result = DownconversionTest(inputPins, outputPins, numSamples, sampleRate, carrierFrequency, basebandFrequency);
    CHECK(result == M1D(true, true));

    numSamples        = 4096;
    sampleRate        = 4.096e6;
    carrierFrequency  = 20.48e6;
    basebandFrequency = 0e6;
    result = DownconversionTest(inputPins, outputPins, numSamples, sampleRate, carrierFrequency, basebandFrequency);
    CHECK(result == M1D(true, true));

}
#endif

//--------------------------------------------------------------------------------------------------------------------------
// Loopback testing of the trigger statements.  Requires hardware so it's in HUT
//--------------------------------------------------------------------------------------------------------------------------
#ifdef TRIGGER_STATEMENTS_LOOPBACK_TEST
TEST(TRIGGER_STATEMENTS_LOOPBACK)
{
    // run on hardware only
    if (isSim()) return;

    cout << "\nHUT => Begin TRIGGER_STATEMENTS_LOOPBACK test\n";
    PinML          	inputPins; 
    inputPins  = "MsrPins";

    cout << "---------Internal Trigger Statements -----------\n";
    cout << "           DSP_TRIGGER_START -------------------\n";
    /////////////DSP.ConnectTrigger(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START));
    DSP.ConnectTrigger(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START));
    CHECK_EQUAL(EM1D<DSP_TRIGGER_SOURCE>(DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS), DSP.GetTriggerSource(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START)));
    CHECK_EQUAL(EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_RISING, DSP_TRIGGER_RISING), DSP.GetTriggerEvent(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START)));

    cout << "           DSP_TRIGGER_AWG_START ---------------\n";
    ////////////DSP.ConnectTrigger(inputPins, DSPTriggerTypeS(DSP_TRIGGER_AWG_START));
    DSP.ConnectTrigger(inputPins, DSPTriggerTypeS(DSP_TRIGGER_AWG_START));
    CHECK_EQUAL(EM1D<DSP_TRIGGER_SOURCE>(DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS), DSP.GetTriggerSource(inputPins, DSPTriggerTypeS(DSP_TRIGGER_AWG_START)));
    CHECK_EQUAL(EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_HIGH, DSP_TRIGGER_HIGH), DSP.GetTriggerEvent(inputPins, DSPTriggerTypeS(DSP_TRIGGER_AWG_START)));

    DSP.DisconnectTrigger(inputPins, DSPTriggerTypeS(DSP_TRIGGER_AWG_START));
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF), DSP.GetTriggerConnectState(inputPins, DSPTriggerTypeS(DSP_TRIGGER_AWG_START)));

    cout << "           DSP_TRIGGER_ENVELOPE_DETECTOR -------\n";
    ////////////DSP.ConnectTrigger(inputPins, DSPTriggerTypeS(DSP_TRIGGER_ENVELOPE_DETECTOR));
    DSP.ConnectTrigger(inputPins, DSPTriggerTypeS(DSP_TRIGGER_ENVELOPE_DETECTOR));
    CHECK_EQUAL(EM1D<DSP_TRIGGER_SOURCE>(DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS), DSP.GetTriggerSource(inputPins, DSPTriggerTypeS(DSP_TRIGGER_ENVELOPE_DETECTOR)));
    CHECK_EQUAL(EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_HIGH, DSP_TRIGGER_HIGH), DSP.GetTriggerEvent(inputPins, DSPTriggerTypeS(DSP_TRIGGER_ENVELOPE_DETECTOR)));

    DSP.DisconnectTrigger(inputPins, DSPTriggerTypeS(DSP_TRIGGER_ENVELOPE_DETECTOR));
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF), DSP.GetTriggerConnectState(inputPins, DSPTriggerTypeS(DSP_TRIGGER_ENVELOPE_DETECTOR)));


    cout << "---------DUT Trigger Statements -----------\n";
    ////////////DSP.ConnectDUTTrigger(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START), DSPTriggerEventS(DSP_TRIGGER_RISING));
    DSP.ConnectDUTTrigger(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START), DSPTriggerEventS(DSP_TRIGGER_RISING));
    CHECK_EQUAL(EM1D<DSP_TRIGGER_SOURCE>(DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS), DSP.GetTriggerSource(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START)));
    CHECK_EQUAL(EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_RISING, DSP_TRIGGER_RISING), DSP.GetTriggerEvent(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START)));

    ////////////DSP.ConnectDUTTrigger(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START), DSPTriggerEventS(DSP_TRIGGER_FALLING));
    DSP.ConnectDUTTrigger(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START), DSPTriggerEventS(DSP_TRIGGER_FALLING));
    CHECK_EQUAL(EM1D<DSP_TRIGGER_SOURCE>(DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS), DSP.GetTriggerSource(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START)));
//    CHECK_EQUAL(EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_FALLING, DSP_TRIGGER_FALLING), DSP.GetTriggerEvent(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START)));

    ////////////DSP.ConnectDUTTrigger(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START_TOGETHER), DSPTriggerEventS(DSP_TRIGGER_RISING));
    DSP.ConnectDUTTrigger(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START_TOGETHER), DSPTriggerEventS(DSP_TRIGGER_RISING));
    CHECK_EQUAL(EM1D<DSP_TRIGGER_SOURCE>(DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS), DSP.GetTriggerSource(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START_TOGETHER)));
    CHECK_EQUAL(EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_HIGH, DSP_TRIGGER_HIGH), DSP.GetTriggerEvent(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START_TOGETHER)));

    ////////////DSP.ConnectDUTTrigger(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START_TOGETHER), DSPTriggerEventS(DSP_TRIGGER_FALLING));
    DSP.ConnectDUTTrigger(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START_TOGETHER), DSPTriggerEventS(DSP_TRIGGER_FALLING));
    CHECK_EQUAL(EM1D<DSP_TRIGGER_SOURCE>(DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS), DSP.GetTriggerSource(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START_TOGETHER)));
    CHECK_EQUAL(EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_HIGH, DSP_TRIGGER_HIGH), DSP.GetTriggerEvent(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START_TOGETHER)));


    DSP.DisconnectTrigger(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START_TOGETHER));
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF), DSP.GetTriggerConnectState(inputPins, DSPTriggerTypeS(DSP_TRIGGER_START_TOGETHER)));

    cout << "---------Set Envelope Trigger Level Statements -----------\n";
//  UTL_DSP::SetEnvelopeTriggerLevel(const PinML& Pins, const FloatM& ThresholdLevelInVolts, const FloatS& EnvelopeFilterParam,
//                                         const DSPTriggerEventS& Event, const BoolS& FilterTypeFrequency)

    FloatM ThresholdLevelInVolts = 0.3;
    cout << "             FilterTypeFrequency -------------------------\n";
    FloatS EnvelopeFilterParam = 50e6;
    DSP.SetEnvelopeTriggerLevel(inputPins, ThresholdLevelInVolts, EnvelopeFilterParam, DSPTriggerEventS(DSP_TRIGGER_RISING), true);
    DSP.SetEnvelopeTriggerLevel(inputPins, ThresholdLevelInVolts, EnvelopeFilterParam, DSPTriggerEventS(DSP_TRIGGER_FALLING), true);

    cout << "             FilterTypeTime ------------------------------\n";
    EnvelopeFilterParam = 50e-6;
    DSP.SetEnvelopeTriggerLevel(inputPins, ThresholdLevelInVolts, EnvelopeFilterParam, DSPTriggerEventS(DSP_TRIGGER_RISING), false);
    DSP.SetEnvelopeTriggerLevel(inputPins, ThresholdLevelInVolts, EnvelopeFilterParam, DSPTriggerEventS(DSP_TRIGGER_FALLING), false);

    cout << "---------Trigger Delay Statements -----------\n";
    // Trigger delay statements are supported by DIGNH.
    DSP.SetTriggerDelay(inputPins, 2.0e-6);
    CHECK_CLOSE(M1D(2.0e-6, 2.0e-6), DSP.GetTriggerDelay(inputPins), 0.1e-6);
    
    //EV_BreakPoint("Test Done");
}
#endif
