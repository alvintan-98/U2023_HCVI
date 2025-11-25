#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"
#include <cstdlib>
#include <time.h>
#include <math.h>
#include "../internal/Math.h"
#include <complex>
#include "include/tc_sts.h"
#include <malloc.h>

#define USE_NS
#include "fftw_mgr.h"
#include "include/intp_sts.h"
#include "cosmlib/numeric/Random.h"


const static double tolerance = 0.0001;

const int LOW = 10;
const int HIGH = 30;


static LWORD   mag_power_fft_d( BOOL mag, LWORD len, DOUBLE* in_arr, DOUBLE* out_arr)
{
    dpFFTW::fftw_real   *in, *out, *ptr;
    dpFFTW::fftw_real   *arr = NULL;
    LWORD                i, j, k, sts = STS_OK;
    DOUBLE               dc, nyq, tmp;

    in  = (dpFFTW::fftw_real*)in_arr;
    out = (dpFFTW::fftw_real*)out_arr;

    arr = (dpFFTW::fftw_real*)calloc( len, sizeof(DOUBLE) );

    if( !arr )
    {
        sts = TC_OUT_OF_MEMORY;
        return sts;
    }

    memcpy( arr, in_arr, len*sizeof(DOUBLE) );

    if( !out )  /* return data in the input array */
        ptr = in;
    else
        ptr = out;

    sts = dpFFTW::RealFFT.forwardFFT( len, in, arr );

    if( sts == STS_OK )
    {
        dc  = arr[0] * arr[0];
        nyq = arr[1] * arr[1];

        for( i=1, j=2, k=3; k<len; i++, j+=2, k+=2 )
        {
            tmp  = arr[j]*arr[j];
            tmp += arr[k]*arr[k];
            ptr[i] = ( mag ? sqrt( tmp ) : tmp );
        }
        ptr[0]      = (dpFFTW::fftw_real)( mag ? sqrt( dc ) : dc );
        ptr[len/2]  = (dpFFTW::fftw_real)( mag ? sqrt( nyq ) : nyq );
    }

    if( arr ) free( arr );

    return sts;
}

// Get random values in some range LOW, HIGH
// and change sine on request

static void getRandomRange(int &start, int &end, int changeSign = 0)
{
	start = LTXC::Cosmos::rand_r() % (LOW+1);
	end = LTXC::Cosmos::rand_r() % (HIGH - LOW + 1) + LOW;

	// if changeSign = 0, signs are not changed

	if (changeSign & 0x1)
		start = -start;
	if (changeSign & 0x2)
		end -= end;
}


// Get random not zero value 'ret' in some range:
// low <= ret <= high

static int getRandomValue(int high, int low = 1)
{
	int val = LTXC::Cosmos::rand_r() % (high-low+1);
	val += low;
    return val;
}


static double getCorrFactor(double frequency, double sample_rate)
{
    double	x = M_PI * frequency / sample_rate;
    return	(x / sin ( x ));
}




static int meas_freq_last_len = 0;
static double *meas_freq_window = 0;

static const int meas_freq_nr_results = 9;
static const int meas_freq_amp_width  = 7;

INT meas_frequency_d(DOUBLE f_sampl, DOUBLE offset, DOUBLE *in_arr, LWORD in_len_bytes,
                            DOUBLE *out_arr, LWORD out_len_bytes, DOUBLE *out_ph_arr,
                            LWORD out_ph_len_bytes, DOUBLE *out_res )
{
    DOUBLE              wnd_scale_factor;
    DOUBLE              off_bins;
    DOUBLE              low_spur_bin, high_spur_bin;
    DOUBLE              results[meas_freq_nr_results];
    INT                 cur_idx;
    DOUBLE             *input = NULL, *out_ph_tmp_arr = NULL;
    INT                 low_spur_idx, high_spur_idx, len_2;
    LWORD               length, ier, start_idx, stop_idx;
    INT                 ii;
    DOUBLE              max_val = 0.0;
    LWORD               max_idx = 0;
    DOUBLE              var1, var2, bin, rms_sum;
    DOUBLE              dc, sum;

    //clean results table
    memset( results, 0, meas_freq_nr_results*sizeof(DOUBLE) );

    length = in_len_bytes/sizeof(DOUBLE);
    len_2  = length/2;

    if((out_len_bytes/sizeof(DOUBLE)) != (len_2 + 1))
    {
        return (INTP_BAD_ARR_SIZE);
    }
    if(out_ph_arr && ((out_ph_len_bytes/sizeof(DOUBLE)) != length))
    {
        return (INTP_BAD_ARR_SIZE);
    }
    //generate rosenfeld window
    if( meas_freq_last_len != length )
    {
        if( meas_freq_window )
            free( meas_freq_window );

        meas_freq_window = (DOUBLE*)memalign( sizeof(DOUBLE), length*sizeof(DOUBLE) );
        if( !meas_freq_window )
        {
            return ( 55);
        }
        meas_freq_last_len = length;

        memset( meas_freq_window, 0, length*sizeof(DOUBLE));

        //calculate the meas_freq_window
        meas_freq_window[0] = 0.762;
        meas_freq_window[2] = -1.00;
        meas_freq_window[4] = 0.238;

        //call the inverse fft
        dpFFTW::RealFFT.inverseFFT( length, (dpFFTW::fftw_real*)meas_freq_window );

        //normalize the window to the unity power gain
        for(ii=0, rms_sum=0; ii<length; ii++ )
            rms_sum += meas_freq_window[ii]*meas_freq_window[ii];

        wnd_scale_factor = sqrt( (DOUBLE)length / rms_sum );

        for( ii=0; ii<length; ii++ )
            meas_freq_window[ii] *= wnd_scale_factor;
    }

    sum = 0;
    //remove dc component
    for(ii = 0; ii < length; ii++)
        sum = sum + in_arr[ii];

    dc = sum/length;
    for(ii = 0; ii < length; ii++)
        in_arr[ii] = in_arr[ii] - dc;

    ///make a local, windowed copy of the array
    input = (DOUBLE*)memalign(sizeof(DOUBLE), in_len_bytes );
    if( !input )
    {
        return ( 55);
    }

    memcpy( input, in_arr, in_len_bytes );
    for( ii=0; ii<length; ii++ )
    {
        input[ii] *= meas_freq_window[ii];
    }
    if(out_ph_arr)
    {

        out_ph_tmp_arr = (DOUBLE*)memalign( sizeof(DOUBLE), out_ph_len_bytes );
        if(!out_ph_tmp_arr)
        {
            return ( 55);
        }
        memcpy(out_ph_tmp_arr,input, in_len_bytes);
        ier = dpFFTW::RealFFT.forwardFFT( length, (dpFFTW::fftw_real*)out_ph_tmp_arr);
        if( ier )
        {
            if(input) free(input);
            if(out_ph_tmp_arr) free(out_ph_tmp_arr);
            return ( ier );
        }
        memcpy(out_ph_arr,out_ph_tmp_arr,in_len_bytes);
        free(out_ph_tmp_arr);
    }
    //take a mag fft
    ier = mag_power_fft_d( YES, length, input, NULL );
    if( ier )
    {
        if(input) free(input);
        return ( ier );
    }

    //search for the maximum
    start_idx = 2;
    stop_idx = length/2;
    for( ii=start_idx; ii<=stop_idx; ii++ )
    {
        if( input[ii] > max_val )
        {
            max_val = input[ii];
            max_idx = ii;
        }
    }
    //interpolate major frequency
    if( max_idx > 1 && max_idx < (length/2-1) )
    {
        var1 = input[max_idx+1] - input[max_idx-1];
        var2 = 0.475 * ( input[max_idx+2] - input[max_idx-2] );
        bin = max_idx + (var1 - var2)*1.22453/input[max_idx];
        results[0] = bin * f_sampl / (DOUBLE)length;

        //calculate magnitude
        for( ii=0, rms_sum=0; ii< meas_freq_amp_width; ii++ )
        {
            cur_idx = max_idx-(meas_freq_amp_width/2)+ii;
            if(cur_idx < 0 || cur_idx > len_2 )
                continue;
            rms_sum += input[cur_idx]*input[cur_idx];
        }

        results[1] = sqrt( rms_sum/2 );
        results[2] = (INT)(bin + 0.5) + 1; // plus 1 because in Cadence index starts from 1 not 0

        if( offset != 0.0 )
        {
            //calculate offset in bins
            off_bins = offset/f_sampl*(DOUBLE)length;

            low_spur_idx  = max_idx - (INT)floor(off_bins + 0.5);
            high_spur_idx = max_idx + (INT)floor(off_bins + 0.5);

            //calculate lower spurious component
            if( low_spur_idx > 1 &&  low_spur_idx < (length/2-1) )
            {
                var1 = input[low_spur_idx+1] - input[low_spur_idx-1];
                var2 = 0.475 * ( input[low_spur_idx+2] - input[low_spur_idx-2] );
                low_spur_bin = low_spur_idx + (var1 - var2)*1.22453/input[low_spur_idx];

                for( ii=0, rms_sum=0.0; ii<meas_freq_amp_width; ii++ )
                {
                    cur_idx = low_spur_idx-(meas_freq_amp_width/2)+ii;
                    if( cur_idx < 0 || cur_idx > len_2 )
                        continue;
                    rms_sum += input[cur_idx]*input[cur_idx];
                }
                results[3] = low_spur_bin*f_sampl/(DOUBLE)length;
                results[4] = sqrt( rms_sum / 2 );
                results[5] = low_spur_idx + 1;
            }

            //calculate higher spurious component
            if( high_spur_idx > 1 &&  high_spur_idx < (length/2-1) )
            {
                var1 = input[high_spur_idx+1] - input[high_spur_idx-1];
                var2 = 0.475 * ( input[high_spur_idx+2] - input[high_spur_idx-2] );
                high_spur_bin = high_spur_idx + (var1 - var2)*1.22453/input[high_spur_idx];

                for( ii=0, rms_sum=0.0; ii<meas_freq_amp_width; ii++ )
                {
                    cur_idx = high_spur_idx-(meas_freq_amp_width/2)+ii;
                    if( cur_idx < 0 || cur_idx > len_2 )
                        continue;
                    rms_sum += input[cur_idx]*input[cur_idx];
                }
                results[6] = high_spur_bin*f_sampl/(DOUBLE)length;
                results[7] = sqrt( rms_sum/2 );
                results[8] = high_spur_idx + 1;
            }

        }
    }

    //copy results to destination
    memcpy( out_res, results, meas_freq_nr_results*sizeof(DOUBLE) );
    memcpy( out_arr, input, (len_2 + 1) * sizeof(DOUBLE));


    //add dc component back in
    out_arr[0] = out_arr[0] + dc;

    if(input)
        free(input);
    return 0;
}



//------------------------------------------------------------------------------
//
// Test for UTL_MATH:GenerateRamp function
// Single site variant
// In the test are checked:
//	 array boundary values - for first and last index
//	 is identical step size between each pair of result array
//    if samples count less of 2
//    if samples count is negative
// With tolerance equal 1e-w15 some test CHECK failes,
// but with 1e-13 all test passes
//   e.g.
//   result = MATH.GenerateRamp(IntS(10),FloatS(-4),-16);
//   CHECK_CLOSE(result[5] - result[4],result[7] -result[6],1e-15);
//------------------------------------------------------------------------------


TEST(GenerateRampS)
{
    const int numTests = 5; // number of test sequences
	int numSamples;
	int start = 0,end = 1;
	FloatS1D result;

    std::cout << "-------\nStarting GenerateRampS test.\n";
    // Check if samples count less of 2
    result = MATH.GenerateRamp(UnsignedS(1),FloatS(start),end);
    CHECK_EQUAL(result.GetSize(), 0);

	for (int i = 0; i < numTests; i ++)
	{
	   getRandomRange(start, end, i);
	   numSamples = getRandomValue(30, 2);

	   result = MATH.GenerateRamp(UnsignedS(numSamples),FloatS(start),end);

	   // Cheking array boundary values - for first and last index
	   CHECK_CLOSE(result[0],start,1e-13);
	   CHECK_CLOSE(result[numSamples-1],end,1e-13);

	   // checking that step size between each pair is identical
	   for(int j = 0; j < numSamples-2; j++)
	   		CHECK_CLOSE(result[j+1]-result[j], result[j+2]-result[j+1], 1e-13);
	}
}


//  Test for UTL_MATH:GenerateRamp function
//  multi site variant

TEST(GenerateRampM)
{
	FloatM    startM;
	FloatM    endM;
	const int numSamples = 10;
	int  start,end;
    std::cout << "-------\nStarting GenerateRampM test.\n";
    // Check if samples count less of 2
	FloatM1D result= MATH.GenerateRamp(UnsignedS(1),startM,endM);
	CHECK_EQUAL(result.GetSize(), 0);
    // initating startM, endM variables
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		getRandomRange(start, end);
		startM[*si] = start;
		endM[*si] = end;
	}
	result= MATH.GenerateRamp(UnsignedS(numSamples),startM,endM);
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
		   // Cheking array boundary values - for first and last index
	   CHECK_CLOSE(result[*si][0],startM[*si],1e-13);
	   CHECK_CLOSE(result[*si][numSamples-1],endM[*si],1e-13);
		// checking that step size between each pair is identical
	   for(int j = 0; j < numSamples-2; j++)
	   		CHECK_CLOSE(result[*si][j+1] - result[*si][j],result[*si][j+2] -result[*si][j+1],1e-13);
	}
}


//------------------------------------------------------------------------------
//  Test for UTL_MATH:GenerateTriangle function
//  Single site variant
//  In the test are checked:
//	 array boundary values - for first and pickSample index
//	 is identical step size between each pair of result array, for two
//	 two ranges- 1 from 0 index to ('pickSample-1') index
//	             2 from 'pickSample' index 'numSamples-1' index
//     if samples count less of 3
//     if samples, pickSample count is negative
//     if pickSample count less of 1
//------------------------------------------------------------------------------

TEST(GenerateTriangleS)
{
    const int numTests = 20; // number of test sequences
	int start = 0,peak = 1;
	FloatS1D result;

    std::cout << "-------\nStarting GenerateTriangleS test.\n";

    // Check if samples count less of 3
    result = MATH.GenerateTriangle(UnsignedS(2),FloatS(start),peak,1);
    CHECK_EQUAL(result.GetSize(), 0);

    // Check if peakSample less of 1
    result = MATH.GenerateTriangle(UnsignedS(5),FloatS(start),peak,0);
    CHECK_EQUAL(result.GetSize(), 0);

    // Check if peakSample not greater than NumberOfSamples-2
    result = MATH.GenerateTriangle(UnsignedS(5),FloatS(start),peak,4);
    CHECK_EQUAL(result.GetSize(), 0);

	for (int i = 0; i < numTests; ++i)
	{
		getRandomRange(start, peak, i);
		int numSamples = getRandomValue(30, 3);
		int peakSample = getRandomValue(numSamples-2, 1);

        result = MATH.GenerateTriangle(UnsignedS(numSamples),FloatS(start),peak,peakSample);
		// checking that step size between each pair is identical
        if (result.GetSize() > 0)
	    {
		   	// Cheking array boundary values - for first and last index
			CHECK_CLOSE(result[0],start,1e-13);
		   	CHECK_CLOSE(result[peakSample],peak,1e-13);
		   	// Cheking array last value equal first value
	   		CHECK_CLOSE(result[numSamples-1],start,1e-13);
	    	// checking from 0 index to apex index(PeakSample)
	   		if (peakSample > 1)
	   	    	for(int j = 0; j < peakSample-1; j++)
	   				CHECK_CLOSE(result[j+1] - result[j],result[j+2] -result[j+1],1e-13);
	   		else
		   		CHECK_CLOSE(result[1] - result[0],peak - start,1e-13);

	    	// checking from apex index(peakSample) to last index (numSamples)
	   	    if (numSamples - peakSample > 2)
	   	    	for(int j = peakSample; j < numSamples-2; j++)
	   				CHECK_CLOSE(result[j+1] - result[j],result[j+2] -result[j+1],1e-13);
	   		else
		   		CHECK_CLOSE(result[peakSample] - result[numSamples-1],peak - start,1e-13);
		}
	}
}

//  Test for UTL_MATH:GenerateTriangle function
//  multi site variant

TEST(GenerateTriangleM)
{
    const int numTests = 10; // number of test sequences
	const int numSamples = 25;
	int peakSample;
	int start = 0,peak = 1,buffer;
	UnsignedM peakSampleM;
	FloatM startM,peakM;
	FloatM1D result;
    // initating startM, endM variables
    std::cout << "-------\nStarting GenerateTriangleM test.\n";
	startM = 2; peakM = 10; peakSampleM = 9;
    // Check if samples count less of 3
    result = MATH.GenerateTriangle(UnsignedS(2),startM,peakM,UnsignedM(1));
    CHECK_EQUAL(result.GetSize(), 0);
    //Check if  peakSample count less of 1
    result = MATH.GenerateTriangle(UnsignedS(10),startM,peakM,UnsignedM(0));
    CHECK_EQUAL(result.GetSize(), 0);
    // Check if peakSample not greater than NumberOfSamples-2
    result = MATH.GenerateTriangle(UnsignedS(10),startM,peakM,peakSampleM);
    CHECK_EQUAL(result.GetSize(), 0);

	for (int i = 0; i < numTests; ++i)
    {
		getRandomRange(start, peak, i);
		startM = start;
		peakM = peak;

		int peakSample = getRandomValue(numSamples-2, 1);
	    peakSampleM = peakSample;

        result = MATH.GenerateTriangle(numSamples,startM,peakM,peakSampleM);
	 	// checking that step size between each pair in the array is identical
	    if (result.GetSize() > 0)
	    {
			for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
			{
			   	// checking from 0 index to apex index(PeakSample)
			 	if (peakSampleM[*si] > 1)
			   	{
			   	   	for(int j = 0; j < peakSampleM[*si]-1; j++)
				   		CHECK_CLOSE(result[*si][j+1] - result[*si][j],
				   		            result[*si][j+2] -result[*si][j+1],1e-13);
			   	}
				else
					CHECK_CLOSE(result[*si][1] - result[*si][0],
					            peakM[*si] - startM[*si],1e-13);
			    // checking from apex index(peakSample) to last index (sample)
			   	if (numSamples - peakSampleM[*si] > 2)
			   	{
			   	   	for(int j = peakSampleM[*si]; j < numSamples-2; j++)
					   		CHECK_CLOSE(result[*si][j+1] - result[*si][j],
					   		            result[*si][j+2] -result[*si][j+1],1e-13);
			   	}
			   	else
			   	{
					CHECK_CLOSE(result[*si][peakSample] - result[*si][numSamples-1],
					            peakM[*si] - startM[*si],1e-13);
				}
			}
    	}
    }
}

//------------------------------------------------------------------------------
//
// Test for UTL_MATH:SineBin function
//
//------------------------------------------------------------------------------


static FloatS1D generateSine(int samples,double pointsPerCycle,double amplitude)
{
	FloatS1D data(samples);
	double step_inc = M_PI * 2 / pointsPerCycle;
	double angle = 0;
	for (int i = 0; i < samples; ++i)
	{
		data[i] = amplitude * sin(angle);
		angle += step_inc;
	}
	return data;
}


TEST(SineBinS)
{
    // parameters
	int samples = 128;
	FloatS amplitude = 22;
    double damplitude = 22;
	int bin_number = 4;
	double phase;
    bool sinx_corr ;
	FloatS1D result;
	// M - max amplitude
	// sm=128 am=M, bin=8 - generate 8 period wave [0]0,[4]M,[8]0,[12]-M,[16]0,  [24]M...
	// sm=128 am=M, bin=4 - generate 4 period wave [0]0,[8]M,[16]0,[24]-M,[32]0, [40]M...
	// sm=128 am=M, bin=2 - generate 2 period wave [0]0,[16]M,[32]0,[48]-M,[64]0, [80]M...
	// sm=256 am=M, bin=4 - generate 4 period wave [0]0,[16]M,[32]0,[48]-M,[64]0, [80]M...
    std::cout << "-------\nStarting SineBinS test.\n";
    // Checking UnsigendS version of function

    // Cheking parameters boundary conditions
    // samples > 0 ,amplitude >= 0,bin_number > 0
    // SPR 149164
    //result = MATH.SineBin(UnsignedS(0),FloatS(-1),UnsignedS(0));
    result = MATH.SineBin(UnsignedS(0),FloatS(-1),UnsignedS(0), BoolS(UTL_VOID));
    CHECK_EQUAL(result.GetSize(), 0);
    // Bin value is not greater than the NumberOfSamples divided by 2
    result = MATH.SineBin(UnsignedS(samples),amplitude,UnsignedS(samples/2+1));
    CHECK_EQUAL(result.GetSize(), 0);
	result = MATH.SineBin(UnsignedS(samples),amplitude,UnsignedS(bin_number));

    FloatS min = MATH.Min(result);
    FloatS max = MATH.Max(result);
    CHECK_CLOSE(min,-amplitude,1e-10);
    CHECK_CLOSE(max,amplitude,1e-10);

    FloatS1D answer = generateSine(samples,samples/bin_number,amplitude);
    CHECK_CLOSE(answer,result,1e-10);

    // Check calling with correction true
    sinx_corr = true;
    unsigned usamples =128;
    double corrFactor = getCorrFactor(bin_number,samples);
    result = MATH.SineBin(samples,damplitude,bin_number,0,sinx_corr);

    max = MATH.Max(result);
    min = MATH.Min(result);
    CHECK_CLOSE(min,-amplitude*corrFactor,1e-10);
    CHECK_CLOSE(max,amplitude*corrFactor,1e-10);

    // Calling with simple params
    result = MATH.SineBin(2048,1.0, 17);
    result = MATH.SineBin(2048,22,4,0,sinx_corr);
    // Checking compilation with different parameters
    int k = UnsignedS(128);
    IntS is = UnsignedS(k);
    IntS ib = 4;
    double k1 = UnsignedS(k);
    FloatS fk1 = UnsignedS(k);
    IntM ism(128);
    IntM ibm(4);
    UnsignedS us(128);
    UnsignedS ub(4);
    UnsignedM ubm(4);
    FloatM1D resultM;
	FloatM amplitudeM(22);
    result = MATH.SineBin(is,amplitude,ib);    // nSsamples(IntS),Bin(IntS)
    resultM = MATH.SineBin(is,amplitudeM,ibm); // nSsamples(IntS),Bin(IntM)
    result = MATH.SineBin(us,amplitude,ib);    // nSsamples(UnsignedS),Bin(IntS)
    resultM = MATH.SineBin(us,amplitudeM,ibm); // nSsamples(UnsignedS),Bin(IntM)
    result = MATH.SineBin(us,amplitude,ub);    // nSsamples(UnsignedS),Bin(UnsigendS)
    resultM = MATH.SineBin(us,amplitudeM,ubm); // nSsamples(UnsignedS),Bin(UnsigendM)

    // Calling with mixed (StructVar and simple) param is not compiled
    // result = MATH.SineBin(2048,FloatS(1.0), 17);
    // is necessary to convert all parameters to SV variable  or do all parameters as simple type
    result = MATH.SineBin(UnsignedS(samples),amplitude,UnsignedS(bin_number),FloatS(0),BoolS(sinx_corr));

    // Checling call with IntS

    // Cheking parameters boundary conditions
    // samples > 0 ,amplitude >= 0,bin_number > 0
    result = MATH.SineBin(IntS(0),FloatS(-1),IntS(0));
    CHECK_EQUAL(result.GetSize(), 0);
    // Bin value is not greater than the NumberOfSamples divided by 2
    result = MATH.SineBin(IntS(samples),amplitude,IntS(samples/2+1));
    CHECK_EQUAL(result.GetSize(), 0);
	result = MATH.SineBin(IntS(samples),amplitude,IntS(bin_number));

    min = MATH.Min(result);
    max = MATH.Max(result);
    CHECK_CLOSE(min,-amplitude, 1e-13);
    CHECK_CLOSE(max,amplitude, 1e-13);

    answer = generateSine(samples,samples/bin_number,amplitude);
    CHECK_CLOSE(answer,result,1e-10);

    // Check calling with correction true
    sinx_corr = true;
    corrFactor = getCorrFactor(bin_number,samples);
    result = MATH.SineBin(samples,damplitude,bin_number,0,sinx_corr);
    min = MATH.Min(result);
    max = MATH.Max(result);
    CHECK_CLOSE(min,-amplitude*corrFactor, 1e-13);
    CHECK_CLOSE(max,amplitude*corrFactor, 1e-13);
}



TEST(SineBinM)
{
    // parameters
	const int numSamples = 128;
	double phase;
    bool sinx_corr ;
	FloatM1D result;
	FloatM amplitudeM;
	UnsignedM bin_numberUM;
    std::cout << "-------\nStarting SineBinM test.\n";
	amplitudeM = -1;
	bin_numberUM = 0;
    // Checking UnsigendS version of function
    // Cheking parameters boundary conditions
    // samples > 0 ,amplitude >= 0,bin_number > 0
    // SPR 149164
    //result = MATH.SineBin(UnsignedS(0),amplitudeM,bin_numberUM);
    result = MATH.SineBin(UnsignedS(0),amplitudeM,bin_numberUM, FloatM(-1), BoolM(UTL_VOID));
    CHECK_EQUAL(result.GetSize(), 0);

    FloatM1D answerM(numSamples);
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
		amplitudeM[*si] = getRandomValue(10);
		bin_numberUM[*si] = getRandomValue(25);
	    answerM[*si] = generateSine(numSamples,(double)numSamples/bin_numberUM[*si],amplitudeM[*si]);
	}
    // Check call UnsignedS,UnsignedM type function
    result = MATH.SineBin(UnsignedS(numSamples),amplitudeM,bin_numberUM);
    FloatM minM = MATH.Min(result);
    FloatM maxM = MATH.Max(result);
    CHECK_CLOSE(minM,-amplitudeM,1e-13);
    CHECK_CLOSE(maxM,amplitudeM,1e-13);
    CHECK_CLOSE(answerM,result,1e-10);

    // Check calling with correction true
    sinx_corr = true;
    FloatM corrFactorM;
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	corrFactorM[*si] = getCorrFactor(bin_numberUM[*si],numSamples);
	}
    result = MATH.SineBin(UnsignedS(numSamples),amplitudeM,bin_numberUM,0,sinx_corr);
    minM = MATH.Min(result);
    maxM = MATH.Max(result);
    CHECK_CLOSE(minM,-amplitudeM*corrFactorM,1e-13);
    CHECK_CLOSE(maxM,amplitudeM*corrFactorM,1e-13);

    // Checling call with IntM

    // Cheking parameters boundary conditions
    // samples > 0 ,amplitude >= 0,bin_number > 0
    result = MATH.SineBin(IntS(0),amplitudeM,IntM(0));
    CHECK_EQUAL(result.GetSize(), 0);
    IntM bin_numberIntM = bin_numberUM;

    // Checling call with IntS
    // Check call IntS,IntM type function
    result = MATH.SineBin(IntS(numSamples),amplitudeM,bin_numberIntM);
    minM = MATH.Min(result);
    maxM = MATH.Max(result);
    CHECK_CLOSE(minM,-amplitudeM,1e-13);
    CHECK_CLOSE(maxM,amplitudeM,1e-13);
    CHECK_CLOSE(answerM,result,1e-10);

    // Check calling with correction true
    sinx_corr = true;
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	corrFactorM[*si] = getCorrFactor(bin_numberIntM[*si],numSamples);
	}
    result = MATH.SineBin(IntS(numSamples),amplitudeM,bin_numberIntM,0,sinx_corr);
    minM = MATH.Min(result);
    maxM = MATH.Max(result);
    CHECK_CLOSE(minM,-amplitudeM*corrFactorM,1e-13);
    CHECK_CLOSE(maxM,amplitudeM*corrFactorM,1e-13);

}

//------------------------------------------------------------------------------
//
// Test for UTL_MATH:SineFrequency function
//
//------------------------------------------------------------------------------


TEST(SineFrequencyS)
{
    // parameters
    double sampleRate = 128;
	unsigned int samples = 128;
	double amplitude = 22;
    double frequency = 8;
	double phase;
    bool sinx_corr;
	FloatS1D result;
	// M - max amplitude
	// sr=128, sm=128 am=M, fr=4 - generate 4 period wave [0]0,[8]M,[16]0,[24]-M,[32]0,  [40]M...
	// sr=256, sm=128 am=M, fr=4 - generate 2 period wave [0]0,[16]M,[32]0,[48]-M,[64]0, [80]M...
	// sr=256, sm=256 am=M, fr=8 - generate 4 period wave [0]0,[8]M,[16]0,[24]-M,[32]0,  [40]M..
    std::cout << "-------\nStarting SineFrequency test\n";

    // Cheking parameters boundary conditions
    // sampleRate > 0, samples > 0 ,amplitude >= 0,frequency >= 0
    result = MATH.SineFrequency(FloatS(0),UnsignedS(0),-1,-1);
    CHECK_EQUAL(result.GetSize(), 0);

    // Check call of function
    result = MATH.SineFrequency(FloatS(sampleRate),UnsignedS(samples),amplitude,frequency);
    FloatS min = MATH.Min(result);
    FloatS max = MATH.Max(result);
    CHECK_CLOSE(min,-amplitude,1e-13);
    CHECK_CLOSE(max,amplitude,1e-13);
    FloatS1D answer = generateSine(samples,sampleRate/frequency,amplitude);
    CHECK_CLOSE(answer,result,1e-10);

    // Check call whith frequency  = 0, and phase = 90 degree,
    result = MATH.SineFrequency(FloatS(sampleRate),UnsignedS(samples),amplitude,0,M_PI/2);
    CHECK_CLOSE(result[0],amplitude,1e-13);

    // Check calling with correction true
    sinx_corr = true;
    double corrFactor = getCorrFactor(frequency,sampleRate);
    result = MATH.SineFrequency(FloatS(sampleRate),UnsignedS(samples),amplitude,frequency,0,sinx_corr);
    min = MATH.Min(result);
    max = MATH.Max(result);
    CHECK_CLOSE(min,-amplitude*corrFactor,1e-13);
    CHECK_CLOSE(max,amplitude*corrFactor,1e-13);

}


TEST(SineFrequencyM)
{
    // parameters
    FloatM sampleRateM = 128;
	const unsigned int numSamples = 128;
	double phase;
    bool sinx_corr;
	FloatM1D result;
	FloatM amplitudeM;
	FloatM frequencyM;
    std::cout << "-------\nStarting SineFrequencyM test.\n";
    FloatM1D answerM(numSamples);
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
		amplitudeM[*si] = getRandomValue(10);
		frequencyM[*si] = getRandomValue(20);
	    answerM[*si] = generateSine(numSamples,sampleRateM[*si]/frequencyM[*si],amplitudeM[*si]);
	}
    // Cheking parameters boundary conditions
    // sampleRate > 0, numSamples > 0 ,amplitude >= 0,frequency > 0
    result = MATH.SineFrequency(FloatM(0),UnsignedS(0),-1,-1);
    CHECK_EQUAL(result.GetSize(), 0);

    // Check call of function
    result = MATH.SineFrequency(sampleRateM,UnsignedS(numSamples),amplitudeM,frequencyM);
    FloatM minM = MATH.Min(result);
    FloatM maxM = MATH.Max(result);
    CHECK_CLOSE(minM,-amplitudeM,1e-13);
    CHECK_CLOSE(maxM,amplitudeM,1e-13);
    CHECK_CLOSE(answerM,result,1e-10);

    // Check calling with correction true
    sinx_corr = true;
    FloatM corrFactorM;
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	corrFactorM[*si] = getCorrFactor(frequencyM[*si],sampleRateM[*si]);
	}
    result = MATH.SineFrequency(sampleRateM,UnsignedS(numSamples),amplitudeM,frequencyM,0,sinx_corr);
    minM = MATH.Min(result);
    maxM = MATH.Max(result);
    CHECK_CLOSE(minM,-amplitudeM*corrFactorM,1e-13);
    CHECK_CLOSE(maxM,amplitudeM*corrFactorM,1e-13);
}


//------------------------------------------------------------------------------
//
// Test for UpSample function
// Single site variant
//------------------------------------------------------------------------------
TEST(UpSampleS)
{
    // parameters
    UnsignedS samplingRateRatio = getRandomValue(4,2);
	const int array_size = 8;
	FloatS1D inputArray(array_size);
	FloatS1D result;
    std::cout << "-------\nStarting UpSampleS test\n";


    // Cheking parameters boundary conditions
    // SamplingRateRatio < 1
    result = MATH.UpSample(FloatS1D(5),UnsignedS(0),UP_SAMPLE_ZERO_ORDER_HOLD);
    CHECK_EQUAL(result.GetSize(), 0);
    // inputArray size = 0
    result = MATH.UpSample(FloatS1D(0),UnsignedS(2),UP_SAMPLE_ZERO_ORDER_HOLD);
    CHECK_EQUAL(result.GetSize(), 0);

    //Checking with UP_SAMPLE_IDEAL parameter
    // 5 tests;
    for (int i = 1; i < 5; i++)
    {
	    int small_size = 32 * getRandomValue(60);
	    FloatS amplitude = 8;
	    UnsignedS bin = getRandomValue(10);
	    UnsignedS samplingRateRatio = getRandomValue(10,2);
	    FloatS1D sineArray = MATH.SineBin(UnsignedS(small_size),amplitude,bin);
	    result = MATH.UpSample(sineArray,samplingRateRatio,UP_SAMPLE_IDEAL);
	    sineArray = MATH.SineBin((UnsignedS)result.GetSize(),amplitude,bin);
	    CHECK_EQUAL(sineArray.GetSize(),result.GetSize());
	    CHECK_CLOSE(result,sineArray,1e-10); // with tolerance >= 1e-11 we get error sometime
    }

    // inititating input array
    for (int i = 0; i < array_size; i++)
    	inputArray[i] = MATH.Rnd();

    // Check call of  function with UP_SAMPLE_ZERO_ORDER_HOLD
    result = MATH.UpSample(inputArray,samplingRateRatio,UP_SAMPLE_ZERO_ORDER_HOLD);
	// every i element of input array element maps to every samplingRateRatio number elements
    // in result array
    // e.g. if samplingRateRatio = 10,a sequence of 2785 in inputArray maps to the sequence:
    // 2222222222777777777788888888885555555555 in the result array.
   	for(int i=0; i<array_size; i++)
   	{
   	   	for(int j=0; j<samplingRateRatio; j++)
   	   		CHECK_CLOSE(result[i*samplingRateRatio + j],inputArray[i],1e-13);
   	}
    // Check call of function with UP_SAMPLE_ZERO_PAD
    // fills in the gaps in the output arrays by inserting zeros.
    // Thus, if samplingRateRatio=10, a sequence of 2785 in inputArray maps to the sequence:
    // 2000000000700000000080000000005000000000 in the result array.
    result = MATH.UpSample(inputArray,samplingRateRatio,UP_SAMPLE_ZERO_PAD);
   	for(int i=0; i<array_size; i++)
   	{
   		int j = 0;
   		CHECK_CLOSE(result[i*samplingRateRatio],inputArray[i],1e-13);
   	   	for(int j=1; j<samplingRateRatio; j++)
   	   		CHECK_EQUAL(result[i*samplingRateRatio + j],0);
   	}

}

//------------------------------------------------------------------------------
//
// Test for UpSample function
// multi site variant
//------------------------------------------------------------------------------

TEST(UpSampleM)
{
    // parameters
    UnsignedS samplingRateRatio = getRandomValue(8,2);
	const int array_size = 64;
	FloatM1D inputArray(array_size);
	FloatM1D result;
    std::cout << "-------\nStarting UpSampleM test\n";

    // Cheking parameters boundary conditions
    // SamplingRateRatio < 1
    result = MATH.UpSample(FloatM1D(5),UnsignedS(0),UP_SAMPLE_ZERO_ORDER_HOLD);
    CHECK_EQUAL(result.GetSize(), 0);
    // inputArray size = 0
    result = MATH.UpSample(FloatM1D(0),UnsignedS(5),UP_SAMPLE_ZERO_ORDER_HOLD);
    CHECK_EQUAL(result.GetSize(), 0);
    //Checking with UP_SAMPLE_IDEAL parameter
    // 5 tests;
    for (int i = 1; i < 5; i++)
    {
	    // When the value of small_size is increased the accurancy
    	// of comparison in CHECK_CLOSE is decreased
    	// e.g. with small_size = 32 * getRandomValue(60) tolerance must be less is 1e-11
    	//     with small_size = 712 * getRandomValue(60) tolerance must be is 1e-8

    	int small_size = 32 * getRandomValue(60);
	    FloatM amplitude;
	    UnsignedM bin;
	    UnsignedS samplingRateRatio = getRandomValue(10,2);
		for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
		{
		    amplitude[*si] = getRandomValue(8);
		    bin[*si] = getRandomValue(10);
		}
	    FloatM1D sineArray = MATH.SineBin(UnsignedS(small_size),amplitude,bin);
	    result = MATH.UpSample(sineArray,samplingRateRatio,UP_SAMPLE_IDEAL);
	    sineArray = MATH.SineBin((UnsignedS)result.GetSize(),amplitude,bin);
	    CHECK_EQUAL(sineArray.GetSize(),result.GetSize());
	    CHECK_CLOSE(result,sineArray,1e-10); // with tolerance >= 1e-11 we get error sometime
    }

    // inititating input array
    for (int i = 0; i < array_size; i++)
    {
    	double val = MATH.Rnd();
        for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
    	{
    	  inputArray[*si][i] = val;
    	}
    }

    // Check call of UnsignedS type function with UP_SAMPLE_ZERO_ORDER_HOLD
    result = MATH.UpSample(inputArray,samplingRateRatio,UP_SAMPLE_ZERO_ORDER_HOLD);
	// every i element of input array element maps to every samplingRateRatio number elements
    // in result array
    // e.g. if samplingRateRatio = 10,a sequence of 2785 in inputArray maps to the sequence:
    // 2222222222777777777788888888885555555555 in the result array.
   	for(int i=0; i<array_size; i++)
   	{
   	   	for(int j=0; j<samplingRateRatio; j++)
   	   		CHECK_CLOSE(result[i*samplingRateRatio + j],inputArray[i],1e-13);
   	}
    // Check call of type function with UP_SAMPLE_ZERO_PAD
    // fills in the gaps in the output arrays by inserting zeros.
    // Thus, if samplingRateRatio=10, a sequence of 2785 in inputArray maps to the sequence:
    // 2000000000700000000080000000005000000000 in the result array.
    result = MATH.UpSample(inputArray,samplingRateRatio,UP_SAMPLE_ZERO_PAD);
   	for(int i=0; i<array_size; i++)
   	{
   		int j = 0;
   		CHECK_CLOSE(result[i*samplingRateRatio],inputArray[i],1e-13);
   	   	for(j = 1; j<samplingRateRatio; j++)
   	   		CHECK_EQUAL(result[i*samplingRateRatio + j],FloatM(0));
   	}

}

//------------------------------------------------------------------------------
//
// Test for Decimate function
// Single site variant
//------------------------------------------------------------------------------
TEST(DecimateS)
{
    // parameters
    UnsignedS samplingRateRatio = 2;
	const int array_size =24;
	FloatS1D inputArray(array_size);
	FloatS1D result;
	FloatS1D sineArray;
	UnsignedS big_size = 64;
    FloatS amplitude = 8;
    UnsignedS bin = 1;

    std::cout << "-------\nStarting DecimateS test\n";

    // Cheking parameters boundary conditions
    // SamplingRateRatio < 2
    result = MATH.Decimate(FloatS1D(0),UnsignedS(1));
    CHECK_EQUAL(result.GetSize(), 0);
    // inputArray size = 0
    result = MATH.Decimate(FloatS1D(0),UnsignedS(5));
    CHECK_EQUAL(result.GetSize(), 0);

    //checking with array like sine wave
    sineArray = MATH.SineBin(big_size, amplitude,bin);
    result = MATH.Decimate(sineArray,samplingRateRatio);
    sineArray = MATH.SineBin((UnsignedS)result.GetSize(),amplitude,bin);
	CHECK_CLOSE(result,sineArray,1e-12);

}


//------------------------------------------------------------------------------
//
// Test for Decimate function
// Multi site variant
//------------------------------------------------------------------------------
TEST(DecimateM)
{
    // parameters
    UnsignedS samplingRateRatio = 2;
	const int array_size =24;
	FloatM1D inputArray(array_size);
	FloatM1D result;
	FloatM1D sineArray;
    std::cout << "-------\nStarting DecimateM test\n";
    UnsignedS big_size = 64;
	FloatM amplitude;
	UnsignedM bin;


    // Cheking parameters boundary conditions
    // SamplingRateRatio < 2
    result = MATH.Decimate(FloatM1D(5),UnsignedS(1));
    CHECK_EQUAL(result.GetSize(), 0);
    // inputArray size = 0
    result = MATH.Decimate(FloatM1D(0),UnsignedS(5));
    CHECK_EQUAL(result.GetSize(), 0);

    //checking with array like sine wave
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{
	    amplitude[*si] = getRandomValue(8);
	    bin[*si] = getRandomValue(2);
	}
    sineArray = MATH.SineBin(big_size, amplitude, bin);
    result = MATH.Decimate(sineArray,samplingRateRatio);
    sineArray = MATH.SineBin((UnsignedS)result.GetSize(),amplitude,bin);
	CHECK_CLOSE(result,sineArray,1e-13);

}

//------------------------------------------------------------------------------
//
// Test for UTPAverage function
// Single site variant
//------------------------------------------------------------------------------

TEST(UTPAverageS)
{
    // parameters
    UnsignedS UTPs;
    FloatS amplitude;
	FloatS1D result;
	FloatS1D sineArray;
	int big_size;

    std::cout << "-------\nStarting UTPAverageS test\n";

    // Cheking parameters boundary conditions
    // inputArray size >= UTPs, UTPs < 2
    result = MATH.UTPAverage(FloatS1D(5),UnsignedS(1));
    CHECK_EQUAL(result.GetSize(), 0);
    // inputArray size >= UTPs
    result = MATH.UTPAverage(FloatS1D(4),UnsignedS(5));
    CHECK_EQUAL(result.GetSize(), 0);

    //checking with array like sine wave
    for (int i = 0; i < 6; i++)
    {
	    big_size = 32 * (int)pow(2,(float)getRandomValue(5));
	    amplitude = getRandomValue(7);
	    UTPs = (int)pow(2,(float)getRandomValue(5));
        sineArray = MATH.SineBin(UnsignedS(big_size),amplitude,UTPs);
        result = MATH.UTPAverage(sineArray,UTPs);
	    sineArray = MATH.SineBin((UnsignedS)result.GetSize(),amplitude,UnsignedS(1));
	    CHECK_CLOSE(result,sineArray,1e-12);
    }
}

//------------------------------------------------------------------------------
//
// Test for UTPAverage function
// Multi site variant
//------------------------------------------------------------------------------

TEST(UTPAverageM)
{
    // parameters
    UnsignedS UTPs;
    FloatM amplitude;
	FloatM1D result;
	FloatM1D sineArray;
	int big_size;

    std::cout << "-------\nStarting UTPAverageM test\n";

    // Cheking parameters boundary conditions
    // inputArray size >= UTPs, UTPs < 2
    result = MATH.UTPAverage(FloatM1D(5),UnsignedS(1));
    CHECK_EQUAL(result.GetSize(), 0);
    // inputArray size >= UTPs
    result = MATH.UTPAverage(FloatM1D(4),UnsignedS(5));
    CHECK_EQUAL(result.GetSize(), 0);

    //checking with array like sine wave
    for (int i = 0; i < 6; i++)
    {
	    big_size = 32 * (int)pow(2,(float)getRandomValue(5));
	    amplitude = getRandomValue(7);
	    UTPs = (int)pow(2,(float)getRandomValue(5));
        sineArray = MATH.SineBin(UnsignedS(big_size),amplitude,UTPs);
	    result = MATH.UTPAverage(sineArray,UTPs);
	    sineArray = MATH.SineBin((UnsignedS)result.GetSize(),amplitude,UnsignedS(1));
	    CHECK_CLOSE(result,sineArray,1e-12);
    }
}



//------------------------------------------------------------------------------
//
// Test for MeasureFrequency function
// Single site variant
//------------------------------------------------------------------------------
const int allSizes[] = {237, 1024-1, 1024, 1024+1, -1};
TEST(MeasureFrequencyS)
{
	FloatS1D result;
	FloatS1D outputArray;

    std::cout << "-------\nStarting MeasureFrequencyS test\n";

    // Cheking parameters boundary conditions
    // inputArray size >0, SamplingFrequency > 0 ,FrequencyOffset >= 0
    result = MATH.MeasureFrequency(FloatS1D(0),FloatS(0),FloatS(-1),outputArray);
    CHECK_EQUAL(result.GetSize(), 0);
    // inputArray size be an integral power of 2
//    result = MATH.MeasureFrequency(FloatS1D(7),FloatS(5),FloatS(0),outputArray);
//    CHECK_EQUAL(result.GetSize(), 0);


  for (int s = 0; allSizes[s] > 0; ++s)
  {
    const unsigned sampleRate = allSizes[s];
    const unsigned carrierCycles = 16;
	const unsigned size = sampleRate*carrierCycles;
	const unsigned signalCycles = 2;
	const double modulationAmplitude = 0.01;


	FloatS1D inputArray(size);


	for (int i = 0; i < size; ++i)
	{
		double modulationSignal = sin(M_PI*2*signalCycles*i/(double)size) * modulationAmplitude;
		double carrierPhase     = M_PI*2*carrierCycles*i/(double)size;
		inputArray[i] = cos(carrierPhase + modulationSignal);
	}

	FloatS FrequencyOffset = signalCycles/(double)carrierCycles;

	result = MATH.MeasureFrequency(inputArray,sampleRate,FrequencyOffset,outputArray);


	double out_arr[size/2+1];
	double out_ph_arr[size];
	double out_res[meas_freq_nr_results];

	int ret_result = meas_frequency_d(sampleRate, signalCycles/(double)carrierCycles, &inputArray[0], size*sizeof(double),
                            out_arr, sizeof(out_arr),
							out_ph_arr, sizeof(out_ph_arr),
                            out_res);

	CHECK_CLOSE(result[0], 1.0, 0.001);
	CHECK_CLOSE(result[1], M_SQRT1_2, 0.001);
	CHECK_EQUAL(result[2], carrierCycles);
	CHECK_EQUAL(result[5], carrierCycles-2);
	CHECK_EQUAL(result[8], carrierCycles+2);

	// Minus 1 for out_res[2],[5],[8] because in meas_frequency_d is calculated Cadence index staring from 1
	for (int i = 0; i < meas_freq_nr_results; i++ )
		if (i == 2 || i == 5 || i == 8)
			CHECK_CLOSE(out_res[i]-1,result[i], tolerance);
		else
			CHECK_CLOSE(out_res[i],result[i], tolerance);

	for (int i = 0; i < size/2+1; i++ )
		CHECK_CLOSE(out_arr[i],outputArray[i], tolerance);

	// Minus 1 for out_res[2],[5],[8] because in meas_frequency_d is calculated Cadence index staring from 1
	MeasureFrequencyResultsS resultStruct = MATH.MeasureFrequency(inputArray,sampleRate,FrequencyOffset);
	CHECK_CLOSE(out_res[0],resultStruct.InterpolatedFrequencyOfTheCarrier, tolerance);
	CHECK_CLOSE(out_res[1],resultStruct.InterpolatedCarrierMagnitudeRMS, tolerance);
	CHECK_CLOSE(out_res[2]-1,resultStruct.IndexFreqBinToCarrier, tolerance);
	CHECK_CLOSE(out_res[3],resultStruct.InterpolatedFrequencyOfTheLowSpur, tolerance);
	CHECK_CLOSE(out_res[4],resultStruct.InterpolatedLowSpurMagnitudeRMS, tolerance);
	CHECK_CLOSE(out_res[5]-1,resultStruct.IndexFreqBinToTheLowSpur, tolerance);
	CHECK_CLOSE(out_res[6],resultStruct.InterpolatedFrequencyOfTheHighSpur, tolerance);
	CHECK_CLOSE(out_res[7],resultStruct.InterpolatedHighSpurMagnitudeRMS, tolerance);
	CHECK_CLOSE(out_res[8]-1,resultStruct.IndexFreqBinToTheHighSpur, tolerance);

	for (int i = 0; i < size/2+1; i++ )
		CHECK_CLOSE(out_arr[i],resultStruct.OutputArray[i], tolerance);

	// Cheking call of internal function with parameter out_ph
	// This give 100% purecoverage
	// This call is used in EVM.DspChanImb internal function
	double *out_ph_arr_new = new double[size];
	LTXC::Math::MeasureFrequency(sampleRate,FrequencyOffset,&inputArray[0], size,
							out_arr, out_res, out_ph_arr_new);
	CHECK_ARRAY_CLOSE(out_ph_arr_new,out_ph_arr, size, 1e-6);
	delete[] out_ph_arr_new;
}

}


//------------------------------------------------------------------------------
//
// Test for MeasureFrequency function
// Multi site variant
//------------------------------------------------------------------------------


TEST(MeasureFrequencyM)
{
	FloatM1D resultM;
	FloatM1D outputArrayM;

    std::cout << "-------\nStarting MeasureFrequencyM test\n";

    // Cheking parameters boundary conditions
    // inputArray size >0, SamplingFrequency > 0 ,FrequencyOffset >= 0
    resultM = MATH.MeasureFrequency(FloatM1D(0),FloatM(0),FloatM(-1),outputArrayM);
    CHECK_EQUAL(resultM.GetSize(), 0);

  for (int s = 0; allSizes[s] > 0; ++s)
  {
    const unsigned sampleRate = allSizes[s];
	const unsigned carrierCycles = 16;
	const unsigned size = sampleRate*carrierCycles;
	const unsigned signalCycles = 2;
	const double modulationAmplitude = 0.01;
	FloatS1D inputArrayS(size);

	for (int i = 0; i < size; ++i)
	{
		double modulationSignal = sin(M_PI*2*signalCycles*i/(double)size) * modulationAmplitude;
		double carrierPhase     = M_PI*2*carrierCycles*i/(double)size;
		inputArrayS[i] = cos(carrierPhase + modulationSignal);
	}

	FloatM1D inputArrayM(inputArrayS);


	FloatM FrequencyOffset = signalCycles/(double)carrierCycles;

	resultM = MATH.MeasureFrequency(inputArrayM,FloatM(sampleRate),FrequencyOffset,outputArrayM);


	double out_arr[size/2+1];
	double out_ph_arr[size];
	double out_res[meas_freq_nr_results];

	int ret_result = meas_frequency_d(sampleRate, signalCycles/(double)carrierCycles, &inputArrayS[0], size*sizeof(double),
                            out_arr, sizeof(out_arr),
							out_ph_arr, sizeof(out_ph_arr),
                            out_res);

	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{

		CHECK_CLOSE(resultM[*si][0], 1.0, 0.001);
		CHECK_CLOSE(resultM[*si][1], M_SQRT1_2, 0.001);
		CHECK_EQUAL(resultM[*si][2], carrierCycles);
		CHECK_EQUAL(resultM[*si][5], carrierCycles-2);
		CHECK_EQUAL(resultM[*si][8], carrierCycles+2);
		// Minus 1 from out_res[2],[5],[8] because in meas_frequency_d is calculated Cadence index staring from 1
		for (int i = 0; i < meas_freq_nr_results; i++ )
			if (i == 2 || i == 5 || i == 8)
				CHECK_CLOSE(out_res[i]-1,resultM[*si][i], tolerance);
			else
			    CHECK_CLOSE(out_res[i],resultM[*si][i], tolerance);

		for (int i = 0; i < size/2+1; i++ )
			CHECK_CLOSE(out_arr[i],outputArrayM[*si][i], tolerance);

	}

	MeasureFrequencyResultsM resultStruct = MATH.MeasureFrequency(inputArrayM,FloatM(sampleRate),FrequencyOffset);

	// Minus 1 from out_res[2],[5],[8] because in meas_frequency_d is calculated Cadence index staring from 1
	for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	{

		CHECK_CLOSE(out_res[0],resultStruct.InterpolatedFrequencyOfTheCarrier[*si], tolerance);
		CHECK_CLOSE(out_res[1],resultStruct.InterpolatedCarrierMagnitudeRMS[*si]  , tolerance);
		CHECK_CLOSE(out_res[2]-1,resultStruct.IndexFreqBinToCarrier[*si]            , tolerance);
		CHECK_CLOSE(out_res[3],resultStruct.InterpolatedFrequencyOfTheLowSpur[*si], tolerance);
		CHECK_CLOSE(out_res[4],resultStruct.InterpolatedLowSpurMagnitudeRMS[*si]  , tolerance);
		CHECK_CLOSE(out_res[5]-1,resultStruct.IndexFreqBinToTheLowSpur[*si], tolerance);
		CHECK_CLOSE(out_res[6],resultStruct.InterpolatedFrequencyOfTheHighSpur[*si], tolerance);
		CHECK_CLOSE(out_res[7],resultStruct.InterpolatedHighSpurMagnitudeRMS[*si]  , tolerance);
		CHECK_CLOSE(out_res[8]-1,resultStruct.IndexFreqBinToTheHighSpur[*si], tolerance);
		for (int i = 0; i < size/2+1; i++ )
			CHECK_CLOSE(out_arr[i],resultStruct.OutputArray[*si][i], tolerance);

	}
  }
}



static bool SetupSites()
{
	int NUM_LOADED_SITES = 4;

	SITE arr1[MAX_SUPPORTED_SITES];

	arr1[0] = SITE_1;
	arr1[1] = SITE_2;
	arr1[2] = SITE_3;
	arr1[3] = SITE_4;

	utl_Sites::SetLoadedSites(arr1, NUM_LOADED_SITES);

	return true;
}

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);

