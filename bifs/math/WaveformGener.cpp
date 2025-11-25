// ****************************** Unison ***************************************
// WaveformGener.cpp
// Source for wave form generation math functions
// ****************************** Unison ***************************************

#include "Unison.h"
#include <MtStack.h>
#include "vector"
#include "UnisonErrors.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include <math.h>
#include "internal/Math.h"
#include <complex>


static void generate_ramp_m(UTL_MT_StackS &stack)
{
	const double startV = stack.PopConstFloatS();
	const double endV = stack.PopConstFloatS();
	double *resultFrom, *resultTo;
	stack.PopFloat(resultFrom, resultTo);
	// Call the actual algorithm generate_ramp_s to do the real work.
   	LTXC::Math::GenerateRamp(startV,endV,resultFrom,resultTo);
}


static bool checkRampParams(const UnsignedS& count)
{
	if (count < 2)
    {
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("NumberOfSamples",count));
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::GenerateRamp function - "
        "NumberOfSamples must be not less than 2", UTL_VOID,
                      NO_SITES, values, __FILE__, __LINE__);
        return false;
    }
    return true;
}

static void generate_triangle_m(UTL_MT_StackS &stack)
{
	const double startV = stack.PopConstFloatS();
	const double peakV = stack.PopConstFloatS();
	unsigned int peakSampleV = stack.PopConstUnsignedS();
	double *resultFrom, *resultTo;
	stack.PopFloat(resultFrom, resultTo);
	// Call the actual algorithm generate_triangle_s to do the real work.
	LTXC::Math::GenerateTriangle(startV,peakV,peakSampleV,resultFrom,resultTo);
}

// Chekcing indexes for Triangle wave
// NumberOfSamples is at least 3.
// PickSample at least 2 and no greater than the highest index
// of the array-1.
static bool checkTriangleParams(const UnsignedS& NumberOfSamples,
            const UnsignedS& PeakSample,SITE site)
{
    UTL_ErrorValueList values;

	if (NumberOfSamples < 3)
    {
        values.push_back(UTL_ErrorValueInfo("NumberOfSamples", NumberOfSamples));
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::GenerateTriangle function - "
        "NumberOfSamples must be not less than 3", UTL_VOID,
                      site, values, __FILE__, __LINE__);
        return false;
    }

	// not grater than highest index  of the array-1
	if ((PeakSample < 1) || (PeakSample > NumberOfSamples-UnsignedS(2)))
	{
        values.push_back(UTL_ErrorValueInfo("PeakSample", PeakSample));
        values.push_back(UTL_ErrorValueInfo("NumberOfSamples", NumberOfSamples));
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::GenerateTriangle function - "
        "PeakSample must be not less than 1 and not greater than NumberOfSamples-2", UTL_VOID,
                      site, values, __FILE__, __LINE__);
        return false;
	}

    return true;
}


static void generate_sine_m(UTL_MT_StackS &stack)
{
    double pointsPerCycle = stack.PopFloatS();
    double amplitude      = stack.PopConstFloatS();
    double phase          = stack.PopConstFloatS();
    bool   sinx_corr      = stack.PopConstBoolS();
	double *resultFrom, *resultTo;
	stack.PopFloat(resultFrom, resultTo);

	// Call the actual algorithm to do the real work.
	LTXC::Math::GenerateSine(pointsPerCycle,amplitude,phase,sinx_corr,resultFrom,resultTo);
}

template <class T>
static bool checkSineBinParams(const T& NumberOfSamples, const FloatS &PeakAmplitude,
                               const T& Bin, SITE site, const BoolS  &DoSinxCorrection)
{
	bool ret = true;
	UTL_ErrorValueList values;
	if (NumberOfSamples < 1)
	{
        values.push_back( UTL_ErrorValueInfo("NumberOfSamples",NumberOfSamples) );
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::SineBin function - "
        "NumberOfSamples must be 1 or greater", UTL_VOID,
        	NO_SITES, values, __FILE__, __LINE__);
        ret = false;
	}
	if  (PeakAmplitude < 0.0)
	{
        values.push_back( UTL_ErrorValueInfo("PeakAmplitude",PeakAmplitude) );
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::SineBin function - "
        "PeakAmplitude must be 0.0 or greater", UTL_VOID,
                      site, values, __FILE__, __LINE__);
        ret = false;
	}
	if (Bin < 1)
	{
        values.push_back( UTL_ErrorValueInfo("Bin",Bin) );
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::SineBin function - "
        "Bin must be 1 or greater", UTL_VOID,
                      site, values, __FILE__, __LINE__);
        ret = false;
	}
	else if ((unsigned int)Bin > (unsigned int)(NumberOfSamples/2) )
	{
        values.push_back( UTL_ErrorValueInfo("Bin",Bin) );
        values.push_back( UTL_ErrorValueInfo("NumberOfSamples",NumberOfSamples) );
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::SineBin function - "
        "Bin value is greater than the NumberOfSamples divided by 2", UTL_VOID,
                      site, values, __FILE__, __LINE__);
        ret = false;
	}

	// SPR 149164
  if (DoSinxCorrection == UTL_VOID)
  {
    values.push_back( UTL_ErrorValueInfo("DoSinxCorrection",DoSinxCorrection) );
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
    "UTL_MATH::SineBin function - "
    "DoSinxCorrection can not be UTL_VOID", UTL_VOID,
      NO_SITES, "", __FILE__, __LINE__);
      ret =  false;
  }

	return ret;
}


static bool checkSineFreqParams(const FloatS& SampleRate,const UnsignedS& NumberOfSamples,
                       const FloatS& PeakAmplitude,
                       const FloatS&  Frequency,SITE site)
{
	bool ret = true;
	UTL_ErrorValueList values;
	if (SampleRate <= 0.0)
	{
        values.push_back( UTL_ErrorValueInfo("SampleRate",SampleRate) );
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::SineFrequency function - "
        "SampleRate must be greater of 0.0 ", UTL_VOID,
                      site, values, __FILE__, __LINE__);
        ret = false;
	}
	if (NumberOfSamples < 1)
	{
        values.push_back( UTL_ErrorValueInfo("NumberOfSamples",NumberOfSamples) );
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::SineFrequency function - "
        "NumberOfSamples must be 1 or greater", UTL_VOID,
                      site, values, __FILE__, __LINE__);
        ret = false;
	}
	if  (PeakAmplitude < 0.0)
	{
        values.push_back( UTL_ErrorValueInfo("PeakAmplitude",PeakAmplitude) );
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::SineFrequency function - "
        "PeakAmplitude must be 0.0 or greater", UTL_VOID,
                      site, values, __FILE__, __LINE__);
        ret = false;
	}
	if (Frequency < 0.0)
	{
        values.push_back( UTL_ErrorValueInfo("Frequency",Frequency) );
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::SineFrequency function - "
        "Frequency must be 0.0 or greater", UTL_VOID,
                      site, values, __FILE__, __LINE__);
        ret = false;
	}
	return ret;
}


static void up_sample_m(UTL_MT_StackS &stack)
{
	int small_size = stack.PopIntS();
	int big_size = stack.PopIntS();
	int which = stack.PopIntS();  //	UpSampleTypeS which = stack.PopEnumS());
	const double *small_ary_from, *small_ary_to;
	stack.PopConstFloat(small_ary_from, small_ary_to);
	double *big_ary_from, *big_ary_to;
	stack.PopFloat(big_ary_from, big_ary_to);
	// Call the actual algorithm up_sample_s to do the real work.
	LTXC::Math::UpSample(small_size,big_size,small_ary_from,big_ary_from,(LTXC::Math::UP_SAMPLE_TYPE)which);
}


// check boundary restriction of UpSample() parameters
static bool checkUpSampleParams(const UnsignedS& SamplingRateRatio,int arrSize)
{
	bool ret = true;
	UTL_ErrorValueList values;
	if (SamplingRateRatio < 1)
	{
        values.push_back( UTL_ErrorValueInfo("SamplingRateRatio",SamplingRateRatio) );
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::UpSample function - "
        "SamplingRateRatio must be greater or equal to 1", UTL_VOID,
                      NO_SITES, values, __FILE__, __LINE__);
        ret = false;
	}
	if (arrSize == 0)
	{
        ret = false;
	}
	return ret;
}

static void decimate_m(UTL_MT_StackS &stack)
{
	int small_size = stack.PopIntS();
	int big_size = stack.PopIntS();
	double *small_ary_from, *small_ary_to;
	stack.PopFloat(small_ary_from, small_ary_to);
	const double *big_ary_from, *big_ary_to;
	stack.PopConstFloat(big_ary_from, big_ary_to);
	// Call the actual algorithm up_sample_s to do the real work.
	LTXC::Math::Decimate(small_size,big_size,small_ary_from,big_ary_from);

}


// check boundary restriction of Decimate() parameters
static bool checkDecimateParams(const UnsignedS& SamplingRateRatio,int arrSize)
{
	bool ret = true;
	UTL_ErrorValueList values;
	if (SamplingRateRatio < 2)
	{
        values.push_back( UTL_ErrorValueInfo("SamplingRateRatio",SamplingRateRatio) );
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::Decimate function - "
        "SamplingRateRatio must be greater or equal to 2", UTL_VOID,
             NO_SITES, values, __FILE__, __LINE__);
        ret = false;
	}
	if (arrSize == 0)
	{
        ret = false;
	}
	return ret;
}

static void utp_average_m(UTL_MT_StackS &stack)
{
	double *small_ary_from, *small_ary_to;
	const double *big_ary_from, *big_ary_to;
	int small_size = stack.PopIntS();
	int big_size = stack.PopIntS();
	stack.PopFloat(small_ary_from, small_ary_to);
	stack.PopConstFloat(big_ary_from, big_ary_to);
	// Call the actual algorithm up_sample_s to do the real work.
	LTXC::Math::UTPAverage(small_size,big_size,small_ary_from,big_ary_from);
}


// check boundary restriction of UTPAverage() parameters
static bool checkUTPAverageParams(const UnsignedS& UTPs,int arrSize)
{
	bool ret = true;
	UTL_ErrorValueList values;
	if (UTPs < 2)
	{
        values.push_back( UTL_ErrorValueInfo("UTPs",UTPs) );
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::UTPAverage function - "
        "UTPs must be equal or greater 2", UTL_VOID,
        NO_SITES, values, __FILE__, __LINE__);
        ret = false;
	}
	if (arrSize < UTPs)
	{
        values.push_back( UTL_ErrorValueInfo("InputArray",(IntS)arrSize) );
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::UTPAverage function - "
        "InputArray size must be equal or greater UTPs value", UTL_VOID,
        NO_SITES, values, __FILE__, __LINE__);
        ret = false;
	}
	return ret;
}


/** This function returns an array of values that represents a ramp.
 *  For an m-based array:
 *  RampArray[n] = StartValue + (n*(EndValue-StartValue))/(NumberOfSamples-1)
 *  NumberOfSamples is single-valued.
 *  StartValue and EndValue are single-values or multi-site values.
 *  The output is a one-dimensional array.
 *  For multi-site inputs, each site is evaluated independently
 *  of the others and the result is a multi-site one-dimensional array.
 * \param NumberOfSamples to generate in the output array.
 *		NumberOfSamples is at least 2. Type - UnsignedS.
 * \param StartValue The value of the first sample in the output array.
 *  	Type - FloatS, FloatM,Any Float
 * \param EndValue The value of the last sample in the output array.
 *   	Type - FloatS, FloatM, Any Float
 * \return A floating-point array containing the ramp waveform
 *   	Type - FloatS1D, FloatM1D
 */


FloatS1D  UTL_MATH::GenerateRamp(const UnsignedS& NumberOfSamples,const FloatS& StartValue,const FloatS& EndValue)
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();

    if (!checkRampParams(NumberOfSamples))
    {
        return FloatS1D(0);
    }
   	FloatS1D result (NumberOfSamples);
   	double       *resultFrom, *resultTo;
   	if (UTL_SV_Helpers::GetPointers(result, resultFrom, resultTo))
   	{
   		LTXC::Math::GenerateRamp(StartValue,EndValue,resultFrom,resultTo);
   	}
   	return result;
}


//--------------------------------------------------
// Multisite versions of GenerateRamp()
//--------------------------------------------------
/** This function returns an multisite array of values that represents a ramp.
 *  For multi-site inputs, each site is evaluated independently
 *  of the others and the result is a multi-site one-dimensional array.
 *  see also single site version FloatS1D GenerateRamp()
*/
FloatM1D UTL_MATH::GenerateRamp(const UnsignedS& NumberOfSamples,const FloatM& StartValue,const FloatM& EndValue )
{
    UTL_TRACE_BIFS_MSITE();

    if (!checkRampParams(NumberOfSamples))
    {
        return FloatS1D(0);
    }
   	FloatM1D result (NumberOfSamples);
   	UTL_MT_Stack stack;
    stack.Push (StartValue);
    stack.Push (EndValue);
    stack.Push (result);
	UTL_MT_Execute (generate_ramp_m, stack);
    return result;
}

//-----------------------------------------------------------
// Generate Trianglewave functions
//-----------------------------------------------------------



/** This function returns an array of values that represents a triangle.
 * \param NumberOfSamples number of samples to generate in the output array
 *		NumberOfSamples is at least 3. Type - UnsignedS.
 * \param StartValue The value of the first sample in the output array.
 *  	Type - FloatS, FloatM,Any Float
 * \param PickValue The value of the apex of the triangle waveform
 *  	Type - FloatS, FloatM, Any Float
 * \param PeakSample The index of the element of the output array that
 *      holds PeakValue. At least 1 and no greater than the legth
 *      of the array-1. Type - UnsignedS, UnsignedM
 * For an n-based array, for values of the index n between 0 and PeakSample:
 * TriangleArray[n] = StartValue + (n*( PeakValue-StartValue))/PeakSample
 * For values of the index n greater than PeakSample:
 * TriangleArray[n] = PeakValue + ((n-PeakSample)*( StartValue-PeakValue))/( NumberOfSamples-PeakSample-1)
 *
 * \return FloatS1D floating-point array containing the triangle waveform.
 * 		The output is a one-dimensional array. 	Type - FloatS1D, FloatM1D
 */
FloatS1D  UTL_MATH::GenerateTriangle(const UnsignedS& NumberOfSamples,const FloatS& StartValue,
             const FloatS& PeakValue,const UnsignedS& PeakSample)
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();

    if (!checkTriangleParams(NumberOfSamples,PeakSample,NO_SITES))
        return (FloatS1D(0));

   	FloatS1D result (NumberOfSamples);
   	double       *resultFrom, *resultTo;
   	if (UTL_SV_Helpers::GetPointers(result, resultFrom, resultTo))
   	{
   		LTXC::Math::GenerateTriangle(StartValue,PeakValue,PeakSample,resultFrom,resultTo);
   	}
   	return result;
}


FloatM1D  UTL_MATH::GenerateTriangle(const UnsignedS& NumberOfSamples,const FloatM& StartValue,
             const FloatM& PeakValue,const UnsignedM& PeakSample)
{
    UTL_TRACE_BIFS_MSITE();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	if (! checkTriangleParams(NumberOfSamples,PeakSample[*si1],*si1) )
	        return FloatS1D(0);

   	FloatM1D result (NumberOfSamples);
   	UTL_MT_Stack stack;
    stack.Push (StartValue);
    stack.Push (PeakValue);
    stack.Push (PeakSample);
    stack.Push (result);
	UTL_MT_Execute (generate_triangle_m, stack);
    return result;
}


//------------------------------------------


/**
 *\brief Returns an array of values that represents a sine wave.
 * Bin determines the number of sine wave periods represented by the array.
 *\param NumberOfSamples The number of samples in the output array.
 * 		 NumberOfSamples is at least 1.
 *\param PeakAmplitude The maximum value of the samples in the output array.
 *       PeakAmplitude is 0.0 or greater.
 *\param Bin The Fourier Frequency harmonic to generate.
 *       Bin is at least 1.
 *\param Phase Optional parameter. The phase offset, in radians, of SineArray.
 *       The default is 0.0.
 *\param DoSinxCorrection Optional parameter only if Phase is specified.
 *       This Boolean enables or disables sinx / x correction.
 *       Default is false (no correction).
 *\return An array of floats that represents the sine wave specified by the input arguments.
 *
 * ERR_PARAMETER_OUT_OF_RANGE  An invalid NumberOfSamples, PeakAmplitude or Bin has been passed.
*/

FloatS1D  UTL_MATH::SineBin(const UnsignedS& NumberOfSamples,const FloatS& PeakAmplitude,
                            const UnsignedS& Bin,const FloatS& Phase,const BoolS& DoSinxCorrection)
{

  UTL_TRACE_BIFS_SSITE_THREAD_SAFE();

  // SPR 149164
  if (!checkSineBinParams(NumberOfSamples,PeakAmplitude,Bin,NO_SITES, DoSinxCorrection))
           return FloatS1D(0);
    FloatS1D result (NumberOfSamples);
    double       *resultFrom, *resultTo;
    FloatS bin = Bin;
    if (UTL_SV_Helpers::GetPointers(result, resultFrom, resultTo))
    {
        LTXC::Math::GenerateSine(bin/NumberOfSamples,PeakAmplitude,Phase,DoSinxCorrection,resultFrom,resultTo);
    }
    return result;
}

FloatS1D  UTL_MATH::SineBin(const unsigned NumberOfSamples,const double PeakAmplitude,
                            const unsigned Bin,const double Phase,const bool DoSinxCorrection)
{

    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    // SPR 149164
    if (!checkSineBinParams(UnsignedS(NumberOfSamples),PeakAmplitude,UnsignedS(Bin),NO_SITES, DoSinxCorrection))
	return FloatS1D(0);
    FloatS1D result (NumberOfSamples);
    double       *resultFrom, *resultTo;
    FloatS bin = Bin;
    if (UTL_SV_Helpers::GetPointers(result, resultFrom, resultTo))
    {
        LTXC::Math::GenerateSine(bin/NumberOfSamples,PeakAmplitude,Phase,DoSinxCorrection,resultFrom,resultTo);
    }
    return result;
}

FloatM1D  UTL_MATH::SineBin(const UnsignedS& NumberOfSamples,const FloatM& PeakAmplitude,
                            const UnsignedM& Bin,const FloatM& Phase,const BoolM& DoSinxCorrection)
{
  UTL_TRACE_BIFS_MSITE();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
      // SPR 149164
        if (!checkSineBinParams(NumberOfSamples,PeakAmplitude[*si1],Bin[*si1],*si1, DoSinxCorrection[*si1]) )
            return FloatM1D(0);
    }
    FloatM1D result (NumberOfSamples);
    UTL_MT_Stack stack;
    FloatM bin = Bin;
    FloatM pointsPerCycle = bin/NumberOfSamples;
    stack.Push (pointsPerCycle);
    stack.Push (PeakAmplitude);
    stack.Push (Phase);
    stack.Push (DoSinxCorrection);
    stack.Push (result);
    UTL_MT_Execute (generate_sine_m, stack);
    return result;
}


//-----------------------------------------------------------
// Generate Sinewave by frequency functions
//-----------------------------------------------------------

/**
 *\brief Returns an array of values that represents a sine wave.
 *
 *\param SampleRate The rate, in Hz, at which samples are generated.
 *       SampleRate is greater than 0.0.
 *\param NumberOfSamples The number of samples in the output array.
 * 		 NumberOfSamples is at least 1.
 *\param PeakAmplitude The maximum value of the samples in the output array.
 *       PeakAmplitude is 0.0 or greater.
 *\param Frequency in Hz, of the sine wave to generate.
 *       Frequency is is 0.0 or greater.
 *\param Phase Optional parameter. The phase offset, in radians, of SineArray.
 *       The default is 0.0.
 *\param DoSinxCorrection Optional parameter only if Phase is specified.
 *       This Boolean enables or disables sinx / x correction.
 *       Default is false (no correction).
 *\return An array of floats that represents the sine wave specified by the input arguments.
 *
 * ERR_PARAMETER_OUT_OF_RANGE   invalid SampleRate, NumberOfSamples, PeakAmplitude
 *                               or Frequency has been passed.
*/

FloatS1D  UTL_MATH::SineFrequency(const FloatS& SampleRate,const UnsignedS& NumberOfSamples,const FloatS& PeakAmplitude,
                            const FloatS&  Frequency,const FloatS& Phase,const BoolS& DoSinxCorrection)
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    if (!checkSineFreqParams(SampleRate,NumberOfSamples,PeakAmplitude,Frequency,NO_SITES))
        return FloatS1D(0);
   	FloatS1D result (NumberOfSamples);
   	double       *resultFrom, *resultTo;
   	if (UTL_SV_Helpers::GetPointers(result, resultFrom, resultTo))
   	{
   		LTXC::Math::GenerateSine(Frequency/SampleRate,PeakAmplitude,Phase,DoSinxCorrection,resultFrom,resultTo);
   	}
   	return result;
}



FloatM1D  UTL_MATH::SineFrequency(const FloatM& SampleRate,const UnsignedS& NumberOfSamples,const FloatM& PeakAmplitude,
                            const FloatM& Frequency,const FloatM& Phase,const BoolM& DoSinxCorrection)
{
    UTL_TRACE_BIFS_MSITE();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
    	if (!checkSineFreqParams(SampleRate[*si1],NumberOfSamples,PeakAmplitude[*si1],Frequency[*si1],*si1) )
	        return FloatS1D(0);
    }
   	FloatM1D result (NumberOfSamples);
   	UTL_MT_Stack stack;
   	FloatM pointsPerCycle = Frequency/SampleRate;
    stack.Push (pointsPerCycle);
    stack.Push (PeakAmplitude);
    stack.Push (Phase);
    stack.Push (DoSinxCorrection);
    stack.Push (result);
	UTL_MT_Execute (generate_sine_m, stack);
    return result;
}



/**
 *\brief re-sample waveform array to create more samples from fewer.
 *\param InputArray contains the sample sequence that is to be up-sampled.
 *       array size must greater than zero.
 *\param SamplingRateRatio is the factor by which the function increases
 *      the sampling rate in the generated array.
 *    SamplingRateRatio = (UpSampledArray sampling rate) / (InputArray sampling rate).
 *   or, SamplingRateRatio = UpSampledArrayLength / InputArrayLength.
 *    SamplingRateRatio size must greater than zero
 *\param Type can have three value:
 *  UP_SAMPLE_IDEAL implements FFT interpolation.
 *  UP_SAMPLE_ZERO_ORDER_HOLD fills in the gaps in the output array
 *    by duplicating the value of each sample of InputArray N consecutive times.
 *    Thus, if N=10, samples 0, 1, 2 and 3 of InputArray map to samples 0 - 9,
 *    10 - 19, 20 - 29 and 30-39 of the output array, respectively.
 *    A sequence of 2785 in InputArray maps to the sequence:
 *    2222222222777777777788888888885555555555 in the output array.
 *  UP_SAMPLE_ZERO_PAD fills in the gaps in the output arrays by inserting zeros.
 *     Thus, if N=10, a sequence of 2785 in InputArray maps to the sequence:
 *     2000000000700000000080000000005000000000 in the output array.
 *
 *\return UpSampledArray is the generated up-sampled array.

*/

FloatS1D  UTL_MATH::UpSample(const FloatS1D& InputArray,const UnsignedS& SamplingRateRatio,UpSampleTypeS Type)
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    int small_size = InputArray.GetSize();
    if (!checkUpSampleParams(SamplingRateRatio,small_size))
        return FloatS1D(0);
    int big_size = small_size * SamplingRateRatio;
   	FloatS1D result (big_size);

   	double       *resultFrom, *resultTo;
    const double       *inputFrom, *inputTo;
    if ( UTL_SV_Helpers::GetPointers(InputArray, inputFrom, inputTo) &&
   	   UTL_SV_Helpers::GetPointers(result, resultFrom, resultTo) )
   	{
    	int which = Type;
    	LTXC::Math::UpSample(small_size,big_size,inputFrom,resultFrom,(LTXC::Math::UP_SAMPLE_TYPE)which);
   	}
   	return result;

}


FloatM1D  UTL_MATH::UpSample(const FloatM1D& InputArray,const UnsignedS& SamplingRateRatio,UpSampleTypeS Type)
{
    UTL_TRACE_BIFS_MSITE();
    IntS small_size  = InputArray.GetSize();
   	if (!checkUpSampleParams(SamplingRateRatio,small_size) )
        return FloatM1D(0);

    IntS big_size = small_size * SamplingRateRatio;

   	FloatM1D resultArray (big_size);
   	UTL_MT_Stack stack;
   	stack.Push (small_size);
   	stack.Push (big_size);
   	IntS typeS((int)Type);
   	stack.Push (typeS);
   	stack.Push (InputArray);
   	stack.Push (resultArray);
   	UTL_MT_Execute (up_sample_m, stack);
   	return resultArray;
}

//---------------------------------------------------
// Decimate functions
//---------------------------------------------------



/**
 *\brief re-sample waveform array to create fewer samples from more .
 *\param InputArray contains the sample sequence that is to be decimated.
 *       array size must greater than zero.
 *\param SamplingRateRatio is the factor by which the function decreases
 *      the sampling rate in the generated array.
 *    SamplingRateRatio = (InputArray sampling rate)/(DecimatedArray sampling rate).
 *   or, SamplingRateRatio = InputArrayLength /DecimatedArrayLength .
 *    SamplingRateRatio size must greater than zero
 *
 *\return DecimatedArray is the generated decimated array.

*/

FloatS1D  UTL_MATH::Decimate(const FloatS1D& InputArray,const UnsignedS& SamplingRateRatio)
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    int inputArraySize = InputArray.GetSize();
    if (!checkDecimateParams(SamplingRateRatio,inputArraySize))
        return FloatS1D(0);
    int resultArraySize = inputArraySize/SamplingRateRatio;
   	FloatS1D result (resultArraySize);
   	double       *resultFrom, *resultTo;
    const double       *inputFrom, *inputTo;
    if ( UTL_SV_Helpers::GetPointers(InputArray, inputFrom, inputTo) &&
   	   UTL_SV_Helpers::GetPointers(result, resultFrom, resultTo) )
   	{
    	LTXC::Math::Decimate(resultArraySize,inputArraySize,resultFrom,inputFrom);
   	}
   	return result;
}


FloatM1D  UTL_MATH::Decimate(const FloatM1D& InputArray,const UnsignedS& SamplingRateRatio)
{
    UTL_TRACE_BIFS_MSITE();
    IntS inputArraySize = InputArray.GetSize();
   	if (!checkDecimateParams(SamplingRateRatio,inputArraySize) )
        return FloatM1D(0);

    IntS resultArraySize = inputArraySize/SamplingRateRatio;
   	FloatM1D resultArray (resultArraySize);
   	UTL_MT_Stack stack;
   	stack.Push (resultArraySize);
   	stack.Push (inputArraySize);
   	stack.Push (resultArray);
   	stack.Push (InputArray);
   	UTL_MT_Execute (decimate_m, stack);
   	return resultArray;
}


/**
 *\brief generates a sequence of samples representing a single UTP of the same waveform.
 *       Note that the algorithm ignores samples in InputArray after the last complete UTP.
 *
 *\param InputArray contains a sequence of samples that represents multiple UTPs of a waveform.
 *         ( Unit Test Periods - the number of signal samples over which the signal is
 *           coherently repeating).
 *         array size must greater than zero.
 *\param UTPs  is the number of UTPs represented by InputArray.
 *         UTPs  must be 2 or greater for representing the number of UTPs to average.
 *
 *\return result is the array in which the UTP averaged sequence is generated.
*/

FloatS1D  UTL_MATH::UTPAverage(const FloatS1D& InputArray,const UnsignedS& UTPs)
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    int inputArraySize = InputArray.GetSize();
    if (!checkUTPAverageParams(UTPs,inputArraySize))
        return FloatS1D(0);
    int resultArraySize = inputArraySize/UTPs;
   	FloatS1D result (resultArraySize);
   	double       *resultFrom, *resultTo;
    const double       *inputFrom, *inputTo;
    if ( UTL_SV_Helpers::GetPointers(InputArray, inputFrom, inputTo) &&
   	   UTL_SV_Helpers::GetPointers(result, resultFrom, resultTo) )
   	{
    	LTXC::Math::UTPAverage(resultArraySize,inputArraySize,resultFrom,inputFrom);
   	}
   	return result;

}


FloatM1D  UTL_MATH::UTPAverage(const FloatM1D& InputArray,const UnsignedS& UTPs)
{
    UTL_TRACE_BIFS_MSITE();
    IntS inputArraySize = InputArray.GetSize();
   	if (!checkUTPAverageParams(UTPs,inputArraySize) )
        return FloatM1D(0);

    IntS resultArraySize = inputArraySize/UTPs;
   	FloatM1D resultArray (resultArraySize);
   	UTL_MT_Stack stack;
   	stack.Push (resultArraySize);
   	stack.Push (inputArraySize);
   	stack.Push (resultArray);
   	stack.Push (InputArray);
   	UTL_MT_Execute (utp_average_m, stack);
   	return resultArray;
}


static void measureFrequency_m(UTL_MT_StackS &stack)
{
	const double *inputFrom, *inputTo;
	double *outFrom, *outTo;
	double *resultFrom, *resultTo;
	stack.PopConstFloat(inputFrom, inputTo);
	stack.PopFloat(outFrom, outTo);
	stack.PopFloat(resultFrom, resultTo);
	const double SamplingFrequency = stack.PopConstFloatS();
	const double FrequencyOffset = stack.PopConstFloatS();
	unsigned int inputArraySize = inputTo - inputFrom;
	// Call the actual algorithm to do the real work.
	LTXC::Math::MeasureFrequency(SamplingFrequency,FrequencyOffset,inputFrom,inputArraySize,outFrom,resultFrom);
}


// check boundary restriction of MeasureFrequency() parameters
static bool checkMeasureFrequencyParams(unsigned int arrSize,const FloatS& SamplingFrequency,
		const FloatS& FrequencyOffset,SITE site)
{
	bool ret = true;
	UTL_ErrorValueList values;
	if (arrSize == 0)
	{
        values.push_back( UTL_ErrorValueInfo("InputArray",(UnsignedS)arrSize) );
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::MeasureFrequency function - "
        "InputArray size must be greater than zero", UTL_VOID,
                      site, values, __FILE__, __LINE__);
        ret = false;
	}
	if (SamplingFrequency <= 0)
	{
        values.push_back( UTL_ErrorValueInfo("SamplingFrequency",SamplingFrequency) );
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::MeasureFrequency function - "
        "SamplingFrequency must be any positive float", UTL_VOID,
                      site, values, __FILE__, __LINE__);
        ret = false;
	}
	if (FrequencyOffset < 0)
	{
        values.push_back( UTL_ErrorValueInfo("FrequencyOffset",FrequencyOffset) );
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "UTL_MATH::MeasureFrequency function - "
        "FrequencyOffset cannot be a negative value", UTL_VOID,
                      site, values, __FILE__, __LINE__);
        ret = false;
	}
	return ret;
}

/**
 *\brief interpolates the frequency of the strongest spectral component (carrier) of the signal using the
 *       Rosenfeld window.
 *\param InputArray representing the time domain signal. Its length must be an integral power of 2.
 *         array size must greater than zero.
 *\param SamplingFrequency specifying the sample rate at which the waveform represented in InputArray
 *         was sampled. Any positive float.
 *\param FrequencyOffset specifying the frequency difference between the major spectral component (carrier)
 *         and the symmetrically located spurious components of interest.
 *         If frequency offset is equal to 0.0 no spurious components calculations are made.
 *         Any non-negative float
 *\param OutputArray A Float array, that holds the generated MagFFT(RosenfeldWindow(InputArray))).
 *         Its size must be: N/2 + 1, where N is the size of the input array.
 *
 *\return   A Float array of length: 9.
 *          It holds the generated results described below.
 *          Note that elements 4 - 9 will be set to 0.0 if FrequencyOffset is 0.0.
 *          ResultsArray element definitions:
 *          ResultsArray [0] interpolated frequency of the carrier
 *          ResultsArray [1] interpolated carrier magnitude RMS
 *          ResultsArray [2] index (freq_bin) to carrier
 *          ResultsArray [3] interpolated frequency of the low spur
 *          ResultsArray [4] interpolated low spur magnitude RMS
 *          ResultsArray [5] index (freq bin) to the low spur
 *          ResultsArray [6] interpolated frequency of the high spur
 *          ResultsArray [7] interpolated high spur magnitude RMS
 *          ResultsArray [8] index (freq bin) to the high spur
 *
*/

FloatS1D  UTL_MATH::MeasureFrequency(const FloatS1D& InputArray,const FloatS& SamplingFrequency,
		const FloatS& FrequencyOffset,FloatS1DRef OutputArray)
{
    UTL_TRACE_BIFS_SSITE_THREAD_SAFE();
    unsigned int inputArraySize = InputArray.GetSize();
    if (!checkMeasureFrequencyParams(inputArraySize,SamplingFrequency,FrequencyOffset,NO_SITES))
        return FloatS1D(0);
    unsigned int outArraySize = inputArraySize/2 + 1;
    OutputArray.Resize(outArraySize,SV_CONTENT_LOSE);
   	FloatS1D result (9);
    double       *outFrom, *outTo;
    const double       *inputFrom, *inputTo;
  	double       *resultFrom, *resultTo;
    if ( UTL_SV_Helpers::GetPointers(InputArray, inputFrom, inputTo) &&
   	   UTL_SV_Helpers::GetPointers(OutputArray, outFrom, outTo) &&
   	   UTL_SV_Helpers::GetPointers(result, resultFrom, resultTo) )
   	{
    	LTXC::Math::MeasureFrequency(SamplingFrequency,FrequencyOffset,inputFrom,inputArraySize,outFrom,resultFrom);
   	}
   	return result;
}


FloatM1D  UTL_MATH::MeasureFrequency(const FloatM1D& InputArray,const FloatM& SamplingFrequency,
		const FloatM& FrequencyOffset,FloatM1DRef OutputArray)
{
    UTL_TRACE_BIFS_MSITE();
    unsigned int inputArraySize = InputArray.GetSize();
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        if (!checkMeasureFrequencyParams(inputArraySize,SamplingFrequency[*si],FrequencyOffset[*si],*si))
            return FloatM1D(0);
    }
    unsigned int outArraySize = inputArraySize/2 + 1;
    OutputArray.Resize(outArraySize,SV_CONTENT_LOSE);
   	FloatM1D result (9);
   	UTL_MT_Stack stack;
   	stack.Push (InputArray);
   	stack.Push (OutputArray);
   	stack.Push (result);
   	stack.Push (SamplingFrequency);
   	stack.Push (FrequencyOffset);
   	UTL_MT_Execute (measureFrequency_m, stack);
   	return result;
}


/**
*\brief interpolates the frequency of the strongest spectral component (carrier) of the signal using the Rosenfeld window..
*\param InputArray representing the time domain signal. Its length must be an integral power of 2.
*         array size must greater than zero.
*\param SamplingFrequency specifying the sample rate at which the waveform represented in InputArray
*         was sampled. Any positive float.
*\param FrequencyOffset specifying the frequency difference between the major spectral component (carrier)
*         and the symmetrically located spurious components of interest.
*         If frequency offset is equal to 0.0 no spurious components calculations are made.
*         Any non-negative float
*
*\return   A structure of type: MeasureFrequencyResultsS or MeasureFrequencyResultsM
*          having the following members:
*          FloatS,  FloatM InterpolatedFrequencyOfTheCarrier
*          FloatS,  FloatM InterpolatedCarrierMagnitudeRMS
*          FloatS,  FloatM IndexFreqBinToCarrier
*          FloatS,  FloatM InterpolatedFrequencyOfTheLowSpur
*          FloatS,  FloatM InterpolatedLowSpurMagnitudeRMS
*          FloatS,  FloatM Index_FreqBinToTheLowSpur
*          FloatS,  FloatM InterpolatedFrequencyOfTheHighSpur
*          FloatS,  FloatM InterpolatedHighSpurMagnitudeRMS
*          FloatS,  FloatM Index_FreqBinToTheHighSpur
*          FloatS1D,  FloatM1D  OutputArrayA Float array of length: 9 and Offset:1.
*/

MeasureFrequencyResultsS UTL_MATH::MeasureFrequency(const FloatS1D& InputArray,const FloatS& SamplingFrequency,
		const FloatS& FrequencyOffset)
{
    MeasureFrequencyResultsS resultStruct;
	FloatS1D result = MeasureFrequency(InputArray,SamplingFrequency,
			 FrequencyOffset,resultStruct.OutputArray);
    resultStruct.InterpolatedFrequencyOfTheCarrier = result[0];
    resultStruct.InterpolatedCarrierMagnitudeRMS = result[1];
    resultStruct.IndexFreqBinToCarrier = result[2];
    resultStruct.InterpolatedFrequencyOfTheLowSpur = result[3];
    resultStruct.InterpolatedLowSpurMagnitudeRMS = result[4];
    resultStruct.IndexFreqBinToTheLowSpur = result[5];
    resultStruct.InterpolatedFrequencyOfTheHighSpur = result[6];
    resultStruct.InterpolatedHighSpurMagnitudeRMS = result[7];
    resultStruct.IndexFreqBinToTheHighSpur = result[8];
    return resultStruct;
}

MeasureFrequencyResultsM UTL_MATH::MeasureFrequency(const FloatM1D& InputArray,const FloatM& SamplingFrequency,
		const FloatM& FrequencyOffset)
{
    MeasureFrequencyResultsM resultStruct;
	FloatM1D result = MeasureFrequency(InputArray,SamplingFrequency,
			 FrequencyOffset,resultStruct.OutputArray);
    resultStruct.InterpolatedFrequencyOfTheCarrier = result[0];
    resultStruct.InterpolatedCarrierMagnitudeRMS = result[1];
    resultStruct.IndexFreqBinToCarrier = result[2];
    resultStruct.InterpolatedFrequencyOfTheLowSpur = result[3];
    resultStruct.InterpolatedLowSpurMagnitudeRMS = result[4];
    resultStruct.IndexFreqBinToTheLowSpur = result[5];
    resultStruct.InterpolatedFrequencyOfTheHighSpur = result[6];
    resultStruct.InterpolatedHighSpurMagnitudeRMS = result[7];
    resultStruct.IndexFreqBinToTheHighSpur = result[8];
    return resultStruct;
}
