#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"
#include <math.h>
#include <stdlib.h>
#include <complex>
#include "include/tc_sts.h"
#include <iomanip>

#define USE_NS
#include "fftw_mgr.h"



// Test power of two, non-power of two, even and odd sizes.

const int typicalSize  = 1024;
const int nonPowerSize = 237;

const int allSizes[] = {1, 2, 3, 4, 5, 6, 8, 237, 1024-1, 1024, 1024+1, 8*1024, -1};

// 1024*1024-4 is important for GSM.

const int bigSizes[] = {1024*1024-4, 1024*1024, -1};

static double *output;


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


static LWORD   mag_power_complex_fft_d( BOOL mag, LWORD len, DOUBLE* in_arr, DOUBLE *out_arr)
{
    dpFFTW::fftw_complex   *in;
    LWORD                i, sts = STS_OK;
    DOUBLE               *tmp;

    in  = (dpFFTW::fftw_complex*)in_arr;
    tmp = (DOUBLE*)calloc( len, sizeof(DOUBLE) );

    if( !tmp )
    {
        sts = TC_OUT_OF_MEMORY;
        return sts;
    }

    sts = dpFFTW::CmplxFFT.forwardFFT( len, in );

    if( sts == STS_OK )
    {
        for (i=0 ; i<len ; i++)
        {
           /*** This is cos^2 + sin^2 ***/
           tmp[i] = (in[i].re * in[i].re) + (in[i].im * in[i].im);
           if (mag)
              tmp[i] = sqrt(tmp[i]);
        }
        memcpy (out_arr, tmp, len * sizeof(DOUBLE));
    }

    if( tmp ) free( tmp );

    return sts;
}
//------------------------------------------------------------------------------
// 
// Construct a suitable acceptable tolerance for comparing expected and actual
// results. This depends on the size of the FFT being performed.
// 
//-----------------------------------------------------------------------------

static double tolerance(int size)
{
	return 1e-11*size;
}


//------------------------------------------------------------------------------
// 
// Make a random waveform.
// 
//-----------------------------------------------------------------------------

static FloatS1D MakeRandomWave(int size)
{
	FloatS1D data(size);

	drand48_data rand48Data;
	srand48_r(1, &rand48Data);
	for (int i = 0; i < data.GetSize(); ++i)
	{
		drand48_r(&rand48Data, &data[i]);
	}

	return data;
}


//------------------------------------------------------------------------------
// 
// Check if the new duration is better than the new duration.
// 
//------------------------------------------------------------------------------

static const char *GoodOrBad(clock_t oldDuration, clock_t newDuration)
{
	if ((oldDuration > 0) && (newDuration > 0))
	{
		if (newDuration < oldDuration)
			return "good";
		if (newDuration > oldDuration+20000)
			return "bad";
	}

	return "";
}


//------------------------------------------------------------------------------
// 
// 
//------------------------------------------------------------------------------

static bool IsPowerOfTwo(int input)
{
	return !(input & (input-1));
}


//------------------------------------------------------------------------------
// 
// Get the current time as a string.
// 
//------------------------------------------------------------------------------

static std::string GetTime()
{
	time_t now;

	time(&now);
	struct tm t;
	char acb[32];
    
	return std::string(asctime_r(localtime_r(&now, &t), acb));
}


//------------------------------------------------------------------------------
// 
// Test the accuracy of the ComplexFFT BIF.
// 
//------------------------------------------------------------------------------

TEST(ComplexFft)
{
	std::cout << "Testing ComplexFft " << GetTime() << std::flush;

    // Cheking parameters boundary conditions
    // inputArray size < 2

	FloatS1D data1(1,0);
	FloatS1D result1 = MATH.ComplexFFT(data1); // SPR_165231
    CHECK_EQUAL(result1.GetSize(), 0);

	// Run the tests for a range of array sizes, power of two,
	// non-power of two, even and odd.

	for (int s = 0; allSizes[s] > 0; ++s)
	{
		int size = allSizes[s] * 2;	// *2 for complex numbers.
		FloatS1D data(size);

		// Simple one first. Check a DC level with real and imaginary components.

		for (int i = 0; i < size; ++i)
			data[i] = 1.0;

		FloatS1D result = MATH.ComplexFFT(data);

		CHECK_CLOSE(1.0, result[0], tolerance(size));
		CHECK_CLOSE(1.0, result[1], tolerance(size));

		for (int i = 2; i < size; ++i)
			CHECK_CLOSE(0.0, result[i], tolerance(size));

		for (int i = 0; i < size; ++i)
			CHECK_EQUAL(1.0, data[i]);	// Make sure the input waveform hasn't been touched.

		// Now check a multi-tone waveform.

		if (size > 16)
		{
			for (int i = 0; i < size; i += 2)
			{
				data[i]   = cos(M_PI * 4.0 * i / (double)size);
				data[i+1] = cos(M_PI * 8.0 * i / (double)size);
			}

			result = MATH.ComplexFFT(data);

			for (int i = 0; i < size; ++i)
			{
				if ((i == 4) || (i == 9) || (i == size-7) || (i == size-4))
					CHECK_CLOSE(0.5, result[i], tolerance(size));
				else
					CHECK_CLOSE(0.0, result[i], tolerance(size));
			}
		}

		// Finally, compare this BIF against the original Cadence function.

		data = MakeRandomWave(size);

		result = MATH.ComplexFFT(data);
		dpFFTW::CmplxFFT.forwardFFT(size/2, (dpFFTW::fftw_complex *)&data[0], (dpFFTW::fftw_complex *)output);

		CHECK_ARRAY_CLOSE(output, &result[0], size, tolerance(size));
	}
}


//------------------------------------------------------------------------------
// 
// Test the accuracy and performance of the ComplexFFT BIF.
// 
//------------------------------------------------------------------------------

TEST(LargeComplexFft)
{
	std::cout << "Testing LargeComplexFft " << GetTime() << std::flush;

	// Run the tests for a range of large array sizes,
	// both power of two and non-power of two.

	for (int s = 0; bigSizes[s] > 0; ++s)
	{
		int size = bigSizes[s] * 2;	// *2 for complex numbers.
		FloatS1D data(size);

		// Simple one first. Check a DC level with real and imaginary components.

		for (int i = 0; i < size; ++i)
			data[i] = 1.0;

		FloatS1D result = MATH.ComplexFFT(data);

		CHECK_CLOSE(1.0, result[0], tolerance(size));
		CHECK_CLOSE(1.0, result[1], tolerance(size));

		for (int i = 2; i < size; ++i)
			CHECK_CLOSE(0.0, result[i], tolerance(size));

		for (int i = 0; i < size; ++i)
			CHECK_EQUAL(1.0, data[i]);	// Make sure the input waveform hasn't been touched.

		// Now check a multi-tone waveform.

		if (size > 16)
		{
			for (int i = 0; i < size; i += 2)
			{
				data[i]   = cos(M_PI * 4.0 * i / (double)size);
				data[i+1] = cos(M_PI * 8.0 * i / (double)size);
			}

			result = MATH.ComplexFFT(data);

			for (int i = 0; i < size; ++i)
			{
				if ((i == 4) || (i == 9) || (i == size-7) || (i == size-4))
					CHECK_CLOSE(0.5, result[i], tolerance(size));
				else
					CHECK_CLOSE(0.0, result[i], tolerance(size));
			}
		}

		// Finally, compare this BIF against the original Cadence function.

		data = MakeRandomWave(size);

		clock_t start = clock();
		result = MATH.ComplexFFT(data);
		clock_t newDuration = clock() - start;

		start = clock();
		dpFFTW::CmplxFFT.forwardFFT(size/2, (dpFFTW::fftw_complex *)&data[0], (dpFFTW::fftw_complex *)output);
		clock_t oldDuration = clock() - start;

		CHECK_ARRAY_CLOSE(output, &result[0], size, tolerance(size));

		std::cout << "Complex FFT " << std::setw(7) << size/2 << "\t" << oldDuration << "\t" << newDuration << "\t" << GoodOrBad(oldDuration, newDuration) << std::endl;
	}
}


//------------------------------------------------------------------------------
// 
// Test the multi-site version of the ComplexFFT BIF.
// 
// We assume that the basic FFT algorithm is correct because we have already
// tested it, so we just make sure that each site does not interfer with any
// other site.
// 
//------------------------------------------------------------------------------

TEST(ComplexFftMultiSite)
{
	std::cout << "Testing ComplexFftMultiSite " << GetTime() << std::flush;

    // Cheking parameters boundary conditions
    // inputArray size < 2

	FloatM1D data1(1,0);
	FloatM1D result1 = MATH.ComplexFFT(data1); // SPR_165231
    CHECK_EQUAL(result1.GetSize(), 0);

	const int size = typicalSize;
	FloatM1D data(size);

	// Make a different tone for each site.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		for (int i = 0; i < size; i += 2)
		{
			data[*sil][i]   = cos(M_PI * 2.0 * (int)(sil.GetValue()) * i / (double)size);
			data[*sil][i+1] = 0.0;
		}
	}

	// Do the FFT.

	FloatM1D result = MATH.ComplexFFT(data);

	// Confirm that the peak is in the expected location.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		for (int i = 0; i < size; i += 1)
		{
			if ((i == sil.GetValue() * 2) || (i == size - sil.GetValue() * 2))
				CHECK_CLOSE(0.5, result[*sil][i], tolerance(size));
			else
				CHECK_CLOSE(0.0, result[*sil][i], tolerance(size));
		}
	}
}


//------------------------------------------------------------------------------
// 
// Test the accuracy and performance of the InverseComplexFFT BIF.
// 
//------------------------------------------------------------------------------

TEST(InverseComplexFft)
{
	std::cout << "Testing InverseComplexFft " << GetTime() << std::flush;

    // Cheking parameters boundary conditions
    // inputArray size < 2

	FloatS1D data1(1,0);
	FloatS1D result1 = MATH.InverseComplexFFT(data1); // SPR_165231
    CHECK_EQUAL(result1.GetSize(), 0);

	// Run the tests for a range of array sizes, power of two,
	// non-power of two, even and odd.

	for (int s = 0; allSizes[s] > 0; ++s)
	{
		int size = allSizes[s] * 2;	// *2 for complex numbers.
		FloatS1D data(size);

		// Simple one first. Check that we can recreate a DC level.

		data[0] = 1.0;
		for (int i = 1; i < size; ++i)
			data[i] = 0.0;

		FloatS1D result = MATH.InverseComplexFFT(data);

		for (int i = 0; i < size; i += 2)
		{
			CHECK_CLOSE(1.0, result[i],   tolerance(size));
			CHECK_CLOSE(0.0, result[i+1], tolerance(size));
		}

		// Make sure that an FFT followed by its inverse is a no-op.

		if (IsPowerOfTwo(size))
		{
			data = MakeRandomWave(size);
			FloatS1D fftResult = MATH.ComplexFFT(data);
			result = MATH.InverseComplexFFT(fftResult);

			CHECK_ARRAY_CLOSE(&data[0], &result[0], size, tolerance(size));
		}

		// Finally, compare this BIF against the original Cadence function.

		data = MakeRandomWave(size);

		result = MATH.InverseComplexFFT(data);
		dpFFTW::CmplxFFT.inverseFFT(size/2, (dpFFTW::fftw_complex *)&data[0], (dpFFTW::fftw_complex *)output);

		CHECK_ARRAY_CLOSE(output, &result[0], size, tolerance(size));
	}
}


//------------------------------------------------------------------------------
// 
// Test the multi-site version of the InverseComplexFFT BIF.
// 
// We assume that the basic FFT algorithm is correct because we have already
// tested it, so we just make sure that each site does not interfer with any
// other site.
// 
//------------------------------------------------------------------------------

TEST(InverseComplexFftMultiSite)
{
	std::cout << "Testing InverseComplexFftMultiSite " << GetTime() << std::flush;

	FloatM1D data1(1,0);
	FloatM1D result1 = MATH.InverseComplexFFT(data1); // SPR_165231
    CHECK_EQUAL(result1.GetSize(), 0);

	const int size = typicalSize;
	FloatM1D data(size);

	// Make a different tone for each site.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		for (int i = 0; i < size; i += 2)
		{
			data[*sil][i]   = cos(M_PI * 2.0 * (int)(sil.GetValue()) * i / (double)size);
			data[*sil][i+1] = 0.0;
		}
	}

	// Do the FFT followed by its inverse. We assume by
	// this test that the FFT algorithm is working ok.

	FloatM1D fftResult = MATH.ComplexFFT(data);
	FloatM1D result = MATH.InverseComplexFFT(fftResult);

	// Confirm that we got back the original data.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
		CHECK_ARRAY_CLOSE(&data[*sil][0], &result[*sil][0], size, tolerance(size));
}


//------------------------------------------------------------------------------
// 
// Test the accuracy of the ComplexFFT BIF.
// 
//------------------------------------------------------------------------------

TEST(RealFft)
{
	std::cout << "Testing RealFft " << GetTime() << std::flush;

	// Run the tests for a range of array sizes.

	for (int s = 0; allSizes[s] > 0; ++s)
	{
		int size = allSizes[s];
		FloatS1D data(size);

		// Simple one first. Check a DC level.

		for (int i = 0; i < size; ++i)
			data[i] = 1.0;

		FloatS1D result = MATH.FFT(data);

		CHECK_CLOSE(1.0, result[0], tolerance(size));

		for (int i = 1; i < size; ++i)
			CHECK_CLOSE(0.0, result[i], tolerance(size));

		for (int i = 0; i < size; ++i)
			CHECK_EQUAL(1.0, data[i]);	// Make sure the input waveform hasn't been touched.

		// Now check a multi-tone waveform.

		if (size > 16)
		{
			for (int i = 0; i < size; ++i)
			{
				data[i] = cos(M_PI * 4.0 * i / (double)size)
						  + cos(M_PI * 8.0 * i / (double)size);
			}

			result = MATH.FFT(data);

			for (int i = 0; i < size; ++i)
			{
				if ((i == 4) || (i == 8))
					CHECK_CLOSE(1.0, result[i], tolerance(size));
				else
					CHECK_CLOSE(0.0, result[i], tolerance(size));
			}
		}

		// Check the Nyquest limit. This is easist for even sized arrays.

		if ((size & 1) == 0)
		{
			for (int i = 0; i < size; ++i)
				data[i] = (i & 1) ? -1.0 : 1.0;

			result = MATH.FFT(data);

			CHECK_CLOSE(0.0, result[0], tolerance(size));
			CHECK_CLOSE(1.0, result[1], tolerance(size));

			for (int i = 2; i < size; ++i)
				CHECK_CLOSE(0.0, result[i], tolerance(size));
		}

		// Finally, compare this BIF against the original Cadence function.

		data = MakeRandomWave(size);

		result = MATH.FFT(data);
		dpFFTW::RealFFT.forwardFFT(size, (dpFFTW::fftw_real *)&data[0], (dpFFTW::fftw_real *)output);

		CHECK_CLOSE(output[0], result[0], tolerance(size));
		if (size > 2)
			CHECK_ARRAY_CLOSE(&output[2], &result[2], size-2, tolerance(size));
		if ((size & 1) == 0)	// The original Cadence function does not calculate the nyqest term correctly for odd length arrays.
			CHECK_CLOSE(output[1], result[1], tolerance(size));
	}
}


//------------------------------------------------------------------------------
// 
// Test the multi-site version of the real FFT BIF.
// 
// We assume that the basic FFT algorithm is correct because we have already
// tested it, so we just make sure that each site does not interfer with any
// other site.
// 
//------------------------------------------------------------------------------

TEST(RealFftMultiSite)
{
	std::cout << "Testing RealFftMultiSite " << GetTime() << std::flush;

	const int size = typicalSize;
	FloatM1D data(size);

	// Make a different tone for each site.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		for (int i = 0; i < size; ++i)
		{
			data[*sil][i] = cos(M_PI * 2.0 * (int)(sil.GetValue()) * i / (double)size);
		}
	}

	// Do the FFT.

	FloatM1D result = MATH.FFT(data);

	// Confirm that the peak is in the expected location.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		for (int i = 0; i < size; i += 1)
		{
			if (i == sil.GetValue()*2)
				CHECK_CLOSE(1.0, result[*sil][i], tolerance(size));
			else
				CHECK_CLOSE(0.0, result[*sil][i], tolerance(size));
		}
	}
}


//------------------------------------------------------------------------------
// 
// Test the accuracy of the inverse real FFT BIF.
// 
//------------------------------------------------------------------------------

TEST(InverseRealFft)
{
	std::cout << "Testing InverseRealFft " << GetTime() << std::flush;

	// Run the tests for a range of array sizes.

	for (int s = 0; allSizes[s] > 0; ++s)
	{
		int size = allSizes[s];
		FloatS1D data(size);

		// Simple one first. Check that we can recreate a DC level.

		data[0] = 1.0;
		for (int i = 1; i < size; ++i)
			data[i] = 0.0;

		FloatS1D result = MATH.InverseFFT(data);

		for (int i = 0; i < size; ++i)
			CHECK_CLOSE(1.0, result[i], tolerance(size));

		// Now check that we can recreate some simple waves.

		if (size >= 4)
		{
			// Recreate a one-cycle cosine wave.

			for (int i = 0; i < size; ++i)
				data[i] = 0.0;
			data[2] = 1.0;

			FloatS1D result = MATH.InverseFFT(data);

			for (int i = 0; i < size; ++i)
				CHECK_CLOSE(cos(M_PI * 2.0 * i / (double)size), result[i], tolerance(size));

			// Recreate a one-cycle sine wave.

			for (int i = 0; i < size; ++i)
				data[i] = 0.0;
			data[3] = -1.0;

			result = MATH.InverseFFT(data);

			for (int i = 0; i < size; ++i)
				CHECK_CLOSE(sin(M_PI * 2.0 * i / (double)size), result[i], tolerance(size));
		}

		// Finally, compare this BIF against the original Cadence function.
		// Note, the original function did not work properly for odd length arrays.

		if ((size & 1) == 0)
		{
			data = MakeRandomWave(size);

			result = MATH.InverseFFT(data);
			dpFFTW::RealFFT.inverseFFT(size, (dpFFTW::fftw_real *)&data[0], (dpFFTW::fftw_real *)output);

			CHECK_ARRAY_CLOSE(output, &result[0], size, tolerance(size));
		}
	}
}


//------------------------------------------------------------------------------
// 
// Test the multi-site version of the InverseFFT BIF.
// 
// We assume that the basic FFT algorithm is correct because we have already
// tested it, so we just make sure that each site does not interfer with any
// other site.
// 
//------------------------------------------------------------------------------

TEST(InverseRealFftMultiSite)
{
	std::cout << "Testing InverseRealFftMultiSite " << GetTime() << std::flush;

	const int size = typicalSize;
	FloatM1D data(size);

	// Make a different tone for each site.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		// Recreate a cosine wave.

		for (int i = 0; i < size; ++i)
			data[*sil][i] = 0.0;

		// Site 0 will have one cycle, site 1 will have 2 cycles, etc.

		int cycles = sil.GetValue()+1;
		data[*sil][cycles*2] = 1.0;
	}

	// Do the inverse FFT.

	FloatM1D result = MATH.InverseFFT(data);

	// Confirm that we got the generated cosine waves.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		int cycles = sil.GetValue()+1;

		for (int i = 0; i < size; ++i)
			CHECK_CLOSE(cos(M_PI * 2.0 * cycles * i / (double)size), result[*sil][i], tolerance(size));
	}
}


//------------------------------------------------------------------------------
// 
// Test the accuracy of the magnitude FFT BIF for various sizes.
// 
//------------------------------------------------------------------------------

TEST(MagFft)
{
	std::cout << "Testing MagFft " << GetTime() << std::flush;

	// Run the tests for a range of array sizes. (Power of two,
	// non-power of two odd and non-power of two even.)

	for (int s = 0; allSizes[s] > 0; ++s)
	{
		int size = allSizes[s];
		FloatS1D data(size);

		// Simple one first. Check a DC level.

		for (int i = 0; i < size; ++i)
			data[i] = -0.5;

		FloatS1D result = MATH.MagFFT(data);

		CHECK_CLOSE(0.5, result[0], tolerance(size));

		for (int i = 1; i < size/2+1; ++i)
			CHECK_CLOSE(0.0, result[i], tolerance(size));

		for (int i = 0; i < size; ++i)
			CHECK_EQUAL(-0.5, data[i]);	// Make sure the input waveform hasn't been touched.

		// Check the Nyquest limit.

		if ((size & 1) == 0)
		{
			for (int i = 0; i < size; ++i)
				data[i] = (i & 1) ? -1.0 : 1.0;

			result = MATH.MagFFT(data);

			for (int i = 0; i < size/2; ++i)
				CHECK_CLOSE(0.0, result[i], tolerance(size));

			CHECK_CLOSE(1.0, result[size/2], tolerance(size));
		}

		// Now check a multi-tone waveform.

		if (size > 16)
		{
			for (int i = 0; i < size; ++i)
			{
				data[i] = cos(M_PI * 4.0 * i / (double)size)
						  + sin(M_PI * 8.0 * i / (double)size);
			}

			result = MATH.MagFFT(data);

			for (int i = 0; i < size/2+1; ++i)
			{
				if ((i == 2) || (i == 4))
					CHECK_CLOSE(1.0, result[i], tolerance(size));
				else
					CHECK_CLOSE(0.0, result[i], tolerance(size));
			}
		}

		// Finally, compare this BIF against the original Cadence
		// function (which doesn't work for odd lengths).

		if ((size & 1) == 0)
		{
			data = MakeRandomWave(size);

			result = MATH.MagFFT(data);
			mag_power_fft_d(true, size, &data[0], output);

			CHECK_ARRAY_CLOSE(output, &result[0], size/2+1, tolerance(size));
		}
	}
}


//------------------------------------------------------------------------------
// 
// Test the multi-site version of the magnitude FFT BIF.
// 
//------------------------------------------------------------------------------

TEST(MagFftMultiSite)
{
	std::cout << "Testing MagFftMultiSite " << GetTime() << std::flush;

	const int size = typicalSize;
	FloatM1D data(size);

	// Make a different tone for each site.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		for (int i = 0; i < size; ++i)
			data[*sil][i] = cos(M_PI * 2.0 * (int)(sil.GetValue()) * i / (double)size);
	}

	// Do the FFT.

	FloatM1D result = MATH.MagFFT(data);

	// Confirm that the peak is in the expected location.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		for (int i = 0; i <= size/2; i += 1)
		{
			if (i == sil.GetValue())
				CHECK_CLOSE(1.0, result[*sil][i], tolerance(size));
			else
				CHECK_CLOSE(0.0, result[*sil][i], tolerance(size));
		}
	}
}


//------------------------------------------------------------------------------
// 
// Test the accuracy of the power FFT BIF for various sizes.
// 
//------------------------------------------------------------------------------

TEST(PowerFft)
{
	std::cout << "Testing PowerFft " << GetTime() << std::flush;

	// Run the tests for a range of array sizes. (Power of two,
	// non-power of two odd and non-power of two even.)

	for (int s = 0; allSizes[s] > 0; ++s)
	{
		int size = allSizes[s];
		FloatS1D data(size);

		// Simple one first. Check a DC level.

		for (int i = 0; i < size; ++i)
			data[i] = -0.5;

		FloatS1D result = MATH.PowerFFT(data);

		CHECK_CLOSE(0.5*0.5, result[0], tolerance(size));

		for (int i = 1; i < size/2+1; ++i)
			CHECK_CLOSE(0.0, result[i], tolerance(size));

		for (int i = 0; i < size; ++i)
			CHECK_EQUAL(-0.5, data[i]);	// Make sure the input waveform hasn't been touched.

		// Check the Nyquest limit.

		if ((size & 1) == 0)
		{
			for (int i = 0; i < size; ++i)
				data[i] = (i & 1) ? -0.5 : 0.5;

			result = MATH.PowerFFT(data);

			for (int i = 0; i < size/2; ++i)
				CHECK_CLOSE(0.0, result[i], tolerance(size));

			CHECK_CLOSE(0.5*0.5, result[size/2], tolerance(size));
		}

		// Now check a multi-tone waveform.

		if (size > 16)
		{
			for (int i = 0; i < size; ++i)
			{
				data[i] = cos(M_PI * 4.0 * i / (double)size)
						  + sin(M_PI * 8.0 * i / (double)size);
			}

			result = MATH.PowerFFT(data);

			for (int i = 0; i < size/2+1; ++i)
			{
				if ((i == 2) || (i == 4))
					CHECK_CLOSE(1.0, result[i], tolerance(size));
				else
					CHECK_CLOSE(0.0, result[i], tolerance(size));
			}
		}

		// Finally, compare this BIF against the original Cadence
		// function (which doesn't work for odd lengths).

		if ((size & 1) == 0)
		{
			data = MakeRandomWave(size);

			result = MATH.PowerFFT(data);
			mag_power_fft_d(false, size, &data[0], output);

			CHECK_ARRAY_CLOSE(output, &result[0], size/2+1, tolerance(size));
		}
	}
}

//------------------------------------------------------------------------------
// 
// Test the multi-site version of the power FFT BIF.
// 
//------------------------------------------------------------------------------

TEST(PowerFftMultiSite)
{
	std::cout << "Testing PowerFftMultiSite " << GetTime() << std::flush;

	const int size = typicalSize;
	FloatM1D data(size);

	// Make a different tone for each site.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		for (int i = 0; i < size; ++i)
		{
			data[*sil][i] = cos(M_PI * 2.0 * (int)(sil.GetValue()) * i / (double)size);
		}
	}

	// Do the FFT.

	FloatM1D result = MATH.PowerFFT(data);

	// Confirm that the peak is in the expected location.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		for (int i = 0; i <= size/2; i += 1)
		{
			if (i == sil.GetValue())
				CHECK_CLOSE(1.0, result[*sil][i], tolerance(size));
			else
				CHECK_CLOSE(0.0, result[*sil][i], tolerance(size));
		}
	}
}


//------------------------------------------------------------------------------
// 
// Test the accuracy of the complex power FFT BIF for various sizes.
// 
//------------------------------------------------------------------------------

TEST(ComplexPowerFft)
{
	std::cout << "Testing ComplexPowerFft " << GetTime() << std::flush;

	FloatS1D data1(1,0);
	FloatS1D result1 = MATH.ComplexPowerFFT(data1); // SPR_165231
    CHECK_EQUAL(result1.GetSize(), 0);

	// Run the tests for a range of array sizes. (Power of two,
	// non-power of two odd and non-power of two even.)

	for (int s = 0; allSizes[s] > 0; ++s)
	{       
		int size = allSizes[s] * 2; // *2 for complex numbers
		FloatS1D data(size);
 
		// Simple one first. Check a DC level.

		for (int i = 0; i < size; i +=2)
		{	
			data[i] = -0.5;
			data[i+1] = 0.0;
		}
		FloatS1D result = MATH.ComplexPowerFFT(data);

		CHECK_CLOSE(0.5*0.5, result[0], tolerance(size));

		for (int i = 1; i < size/2; ++i)
			CHECK_CLOSE(0.0, result[i], tolerance(size));

		for (int i = 0; i < size; i += 2)
		{	
			CHECK_EQUAL(-0.5, data[i]);	// Make sure the input waveform hasn't been touched.
			CHECK_EQUAL( 0.0, data[i+1]);	// Make sure the input waveform hasn't been touched.
		}	

		// Now check a multi-tone waveform.

		if (size > 16)
		{
			for (int i = 0; i < size; i += 2)
			{
				data[i] = cos(M_PI * 4.0 * i / (double)size);
				data[i+1] = cos(M_PI * 8.0 * i / (double)size);
			}

			result = MATH.ComplexPowerFFT(data);
			
			for (int i = 0; i < size/2; ++i)
			{
				if ((i == 2) || (i == 4) || (i == size/2 - 2) || (i == size/2 - 4)) 
					CHECK_CLOSE(0.25, result[i], tolerance(size));
				else
					CHECK_CLOSE(0.0, result[i], tolerance(size));
			}
		}

		// Finally, compare this BIF against the original Cadence
		// function (which doesn't work for odd lengths).

		if ((size & 1) == 0)
		{
			data = MakeRandomWave(size);

			result = MATH.ComplexPowerFFT(data);
			mag_power_complex_fft_d(false, size/2,&data[0],output);

			CHECK_ARRAY_CLOSE(output, &result[0], size/2, tolerance(size));
		}
	}
}

//------------------------------------------------------------------------------
// 
// Test the multi-site version of the complex power FFT BIF.
// 
//------------------------------------------------------------------------------

TEST(ComplexPowerFftMultiSite)
{
	std::cout << "Testing ComplexPowerFftMultiSite " << GetTime() << std::flush;

	FloatM1D data1(1,0);
	FloatM1D result1 = MATH.ComplexPowerFFT(data1); // SPR_165231
    CHECK_EQUAL(result1.GetSize(), 0);

	const int size = typicalSize;
	FloatM1D data(size);

	// Make a different tone for each site.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		for (int i = 0; i < size; i += 2)
		{
			data[*sil][i]   = cos(M_PI * 2.0 * (int)(sil.GetValue()) * i / (double)size);
			data[*sil][i+1] = 0.0;
		}
	}

	// Do the FFT.

	FloatM1D result = MATH.ComplexPowerFFT(data);

	// Confirm that the peak is in the expected location.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		for (int i = 0; i < size/2; i += 1)
		{
			if ((i == sil.GetValue()) || (i == size/2 - sil.GetValue() ))
				CHECK_CLOSE(0.25, result[*sil][i], tolerance(size));
			else
				CHECK_CLOSE(0.0, result[*sil][i], tolerance(size));
		}
	}
}


//------------------------------------------------------------------------------
// 
// Test the accuracy of the DFTHarmonics BIFs.
// 
//------------------------------------------------------------------------------

TEST(DftHarmonics)
{
	std::cout << "Testing DftHarmonics " << GetTime() << std::flush;

	const int size = typicalSize;
	FloatS1D data(size);

	// Simple one first. Check a +/-1.0 square wave.

	for (int i = 0; i < size; ++i)
		data[i] = (i < size/2) ? 1.0 : -1.0;

	FloatS signalRms, nonHarmonicRms, dcVoltage;
	FloatS1D result = MATH.DFTHarmonics(data, 1.0, size, IntS(0), signalRms, nonHarmonicRms, dcVoltage);

	// The RMS of a square wave of amplitude 1 (from +1 to -1) is 1. But Cadence
	// multiplies this by sqrt(2) so, make sure that is the answer we get.

	CHECK_EQUAL(0, result.GetSize());
	CHECK_CLOSE(M_SQRT2, signalRms, tolerance(size));
	CHECK_CLOSE(M_SQRT2, nonHarmonicRms, tolerance(size));
	CHECK_CLOSE(0.0, dcVoltage, tolerance(size));

	// check call with UnsignedS for SignalFrequency and SamplingFrequency parameters 
	result = MATH.DFTHarmonics(data, UnsignedS(1), size, 0, signalRms, nonHarmonicRms, dcVoltage);
	CHECK_EQUAL(0, result.GetSize());
	CHECK_CLOSE(M_SQRT2, signalRms, tolerance(size));
	CHECK_CLOSE(M_SQRT2, nonHarmonicRms, tolerance(size));
	CHECK_CLOSE(0.0, dcVoltage, tolerance(size));

	// Check a +/-0.5 square wave with a 0.5 offset.

	for (int i = 0; i < size; ++i)
		data[i] = (i < size/2) ? 1.0 : 0.0;

	result = MATH.DFTHarmonics(data, 1.0, size, IntS(0), signalRms, nonHarmonicRms, dcVoltage);

	CHECK_EQUAL(0, result.GetSize());
	CHECK_CLOSE(M_SQRT1_2, signalRms, tolerance(size));
	CHECK_CLOSE(M_SQRT1_2, nonHarmonicRms, tolerance(size));
	CHECK_CLOSE(0.5, dcVoltage, tolerance(size));

	// Now check a multi-tone with three related frequencies.

	for (int i = 0; i < size; ++i)
	{
		data[i] = cos(M_PI * 2.0 * i / (double)size)	// One cycle
				  + sin(M_PI * 4.0 * i / (double)size)	// Two cycles
				  + cos(M_PI * 6.0 * i / (double)size);	// Three cycles
	}

	// Use the alternative call signature for completeness. Only get the results of the first 2 frequencies.

	result = MATH.DFTHarmonics(data, 1.0, size, IntS(2));

	// The RMS of the 3rd frequency was not included in the first 2, so it will appear in the nonHarmonicRms value.
	// It should have an RMS of 0.707, but again Cadence multiplies this by sqrt(2).

	CHECK_CLOSE(1.0, result[1], tolerance(size));	// Non-harmonic RMS
	CHECK_CLOSE(0.0, result[2], tolerance(size));	// DC should be 0.

	// One cycle cos wave.

	CHECK_CLOSE(1.0, result[3], tolerance(size));	// Combined
	CHECK_CLOSE(0.0, result[4], tolerance(size));	// Imaginary
	CHECK_CLOSE(1.0, result[5], tolerance(size));	// Real

	// Two cycle sin wave.

	CHECK_CLOSE(1.0, result[6], tolerance(size));	// Combined
	CHECK_CLOSE(-1.0, result[7], tolerance(size));	// Imaginary
	CHECK_CLOSE(0.0, result[8], tolerance(size));	// Real
	
	// check call with UnsignedS for SignalFrequency and SamplingFrequency parameters 
	result = MATH.DFTHarmonics(data, UnsignedS(1), size, 2);
	CHECK_CLOSE(1.0, result[1], tolerance(size));	// Non-harmonic RMS
	CHECK_CLOSE(0.0, result[2], tolerance(size));	// DC should be 0.

	// Check the method against a normal FFT.

	for (int i = 0; i < size; ++i)
		data[i] = cos(M_PI * 2.0 * i / (double)size) * 2.2 - 1.1;

	FloatS1D fftResult = MATH.FFT(data);
	result = MATH.DFTHarmonics(data, 1.0, size, IntS(1), signalRms, nonHarmonicRms, dcVoltage);

	CHECK_CLOSE(fftResult[0], dcVoltage, tolerance(size));
	CHECK_CLOSE(fftResult[2], signalRms, tolerance(size));

	double snr = 20.0 * MATH.Log(FloatS(result[0] / nonHarmonicRms));
	CHECK(snr > 300);

	// Finally, let's do a couple of negative testcase.

	signalRms = -1.0;
	result = MATH.DFTHarmonics(data, 1.0, size, IntS(-1), signalRms, nonHarmonicRms, dcVoltage);
	CHECK_EQUAL(0, result.GetSize());
	CHECK_EQUAL(-1.0, signalRms);	// Because RMS can never be negative, this check confirms that the DFTHarmonics method didn't do anything.

	result = MATH.DFTHarmonics(data, 1.0, size, IntS(-1));
	CHECK_EQUAL(0, result.GetSize());
}


//------------------------------------------------------------------------------
// 
// Test the multi-site versions of the DFTHarmonics BIFs.
// 
//------------------------------------------------------------------------------

TEST(DftHarmonicsMultiSite)
{
	std::cout << "Testing DftHarmonicsMultiSite " << GetTime() << std::flush;

	const int size = typicalSize;
	FloatM1D data(size);

	// Make a different amplitude for each site.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		for (int i = 0; i < size; ++i)
			data[*sil][i] = (int)(sil.GetValue()) * cos(M_PI * 2.0 * i / (double)size);
	}

	// Call the first method signature.

	FloatM signalRms, nonHarmonicRms, dcVoltage;
	FloatM1D result = MATH.DFTHarmonics(data, FloatM(1.0), FloatM(size), IntS(0), signalRms, nonHarmonicRms, dcVoltage);

	// Check the results.

	CHECK_EQUAL(0, result.GetSize());

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		CHECK_CLOSE(+sil.GetValue(), signalRms[*sil], tolerance(size));
		CHECK_CLOSE(+sil.GetValue(), nonHarmonicRms[*sil], tolerance(size));
		CHECK_CLOSE(0.0, dcVoltage[*sil],      tolerance(size));
	}

	// check call with UnsignedS for SignalFrequency and SamplingFrequency parameters 
	result = MATH.DFTHarmonics(data, UnsignedM(1), size, 0, signalRms, nonHarmonicRms, dcVoltage);
	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		CHECK_CLOSE(+sil.GetValue(), signalRms[*sil], tolerance(size));
		CHECK_CLOSE(+sil.GetValue(), nonHarmonicRms[*sil], tolerance(size));
		CHECK_CLOSE(0.0, dcVoltage[*sil],      tolerance(size));
	}

	// Now do for the other UnsigneS method signature.
	result = MATH.DFTHarmonics(data, UnsignedM(1), size, 1);
	CHECK_EQUAL(6, result.GetSize());
	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		CHECK_CLOSE(+sil.GetValue(), result[*sil][0], tolerance(size));
		CHECK_CLOSE(0.0, result[*sil][1], tolerance(size));
		CHECK_CLOSE(0.0, result[*sil][2], tolerance(size));
		CHECK_CLOSE(+sil.GetValue(), result[*sil][3], tolerance(size));
	}

	// Now do for FloatM method signature.

	result = MATH.DFTHarmonics(data, FloatM(1.0), FloatM(size), IntS(1));

	// Check the results.

	CHECK_EQUAL(6, result.GetSize());

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		CHECK_CLOSE(+sil.GetValue(), result[*sil][0], tolerance(size));
		CHECK_CLOSE(0.0, result[*sil][1], tolerance(size));
		CHECK_CLOSE(0.0, result[*sil][2], tolerance(size));
		CHECK_CLOSE(+sil.GetValue(), result[*sil][3], tolerance(size));
	}

	// Finally, let's do a couple of negative testcase.

	signalRms = -1.0;
	result = MATH.DFTHarmonics(data, FloatM(1.0), FloatM(size), IntS(-1), signalRms, nonHarmonicRms, dcVoltage);
	CHECK_EQUAL(0, result.GetSize());

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
		CHECK_EQUAL(-1.0, signalRms[*sil]);	// Because RMS can never be negative, this check confirms that the DFTHarmonics method didn't do anything.

	result = MATH.DFTHarmonics(data, FloatM(1.0), FloatM(size), IntS(-1));
	CHECK_EQUAL(0, result.GetSize());
}


//------------------------------------------------------------------------------
// 
// Test the accuracy of the FVM BIFs.
// 
//------------------------------------------------------------------------------

TEST(Fvm)
{
	std::cout << "Testing Fvm " << GetTime() << std::flush;

	const int size = nonPowerSize;
	FloatS1D data(size);

	// Create a multi-tone with a DC offset.

	for (int i = 0; i < size; ++i)
	{
		data[i] = cos(M_PI * 2.0 * i / (double)size)			// One cycle
				  + sin(M_PI * 4.0 * i / (double)size) * 2.3	// Two cycles with amplitude
				  - 1.2;										// DC offset
	}

	// Check the DC level.

	FloatS cosine, sine;
	MATH.FVM(data, 0, cosine, sine);
	CHECK_CLOSE(-1.2, cosine, tolerance(size));
	CHECK_CLOSE(0.0,  sine,   tolerance(size));

	// Check the first tone.

	MATH.FVM(data, 1, cosine, sine);
	CHECK_CLOSE(1.0, cosine, tolerance(size));
	CHECK_CLOSE(0.0, sine,   tolerance(size));

	// Check the second tone.

	MATH.FVM(data, 2, cosine, sine);
	CHECK_CLOSE(0.0,  cosine, tolerance(size));
	CHECK_CLOSE(-2.3, sine,   tolerance(size));

	// Make sure there is no third tone.

	MATH.FVM(data, 3, cosine, sine);
	CHECK_CLOSE(0.0, cosine, tolerance(size));
	CHECK_CLOSE(0.0, sine,   tolerance(size));

	// Quick check with the other method signature.

	FloatS1D result = MATH.FVM(data, 2);
	CHECK_CLOSE(0.0,  result[0], tolerance(size));
	CHECK_CLOSE(-2.3, result[1], tolerance(size));
}


//------------------------------------------------------------------------------
// 
// Test the multi-site version of the FVM BIFs.
// 
//------------------------------------------------------------------------------

TEST(FvmMultiSite)
{
	std::cout << "Testing FvmMultiSite " << GetTime() << std::flush;

	const int size = nonPowerSize;
	FloatM1D data(size);

	// Make a different tone for each site.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		for (int i = 0; i < size; ++i)
		{
			data[*sil][i] = cos(M_PI * 2.0 * (int)(sil.GetValue()) * i / (double)size) + 
							sin(M_PI * 2.0 * (int)(sil.GetValue()) * i / (double)size);
		}
	}

	// Check each tone separately.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		FloatM cosine, sine;
		MATH.FVM(data, sil.GetValue(), cosine, sine);

		for (SiteIter sil2 = ActiveSites.Begin(); !sil2.End(); ++sil2)
		{
			if (sil.GetValue() == sil2.GetValue())
			{
				CHECK_CLOSE(1.0,  cosine[*sil2], tolerance(size));
				CHECK_CLOSE(-1.0, sine[*sil2],   tolerance(size));
			}
			else
			{
				CHECK_CLOSE(0.0, cosine[*sil2], tolerance(size));
				CHECK_CLOSE(0.0, sine[*sil2],   tolerance(size));
			}
		}
	}

	// Check with the other method signature.

	for (SiteIter sil = ActiveSites.Begin(); !sil.End(); ++sil)
	{
		FloatM1D result = MATH.FVM(data, sil.GetValue());

		for (SiteIter sil2 = ActiveSites.Begin(); !sil2.End(); ++sil2)
		{
			if (sil.GetValue() == sil2.GetValue())
			{
				CHECK_CLOSE(1.0,  result[*sil2][0], tolerance(size));
				CHECK_CLOSE(-1.0, result[*sil2][1], tolerance(size));
			}
			else
			{
				CHECK_CLOSE(0.0, result[*sil2][0], tolerance(size));
				CHECK_CLOSE(0.0, result[*sil2][1], tolerance(size));
			}
		}
	}
}


//------------------------------------------------------------------------------
// 
// Support
// 
//------------------------------------------------------------------------------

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


static bool Setup()
{
	int biggestSize = 0;

	for (int s = 0; allSizes[s] > 0; ++s)
	{
		if (allSizes[s] > biggestSize)
			biggestSize = allSizes[s];
	}

	for (int s = 0; bigSizes[s] > 0; ++s)
	{
		if (bigSizes[s] > biggestSize)
			biggestSize = bigSizes[s];
	}

	output = new double[biggestSize*2];

	return SetupSites();
}


//------------------------------------------------------------------------------
// 
// Lets go...
// 
//------------------------------------------------------------------------------

SIMPLE_RUN_ALL_WITH_SETUP(Setup);



