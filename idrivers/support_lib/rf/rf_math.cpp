//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf_math.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-09-09 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <limits>   // infinity()
#include <sstream>

// /vobs/idrivers
#include "rf_math.h"

// /vobs/bifs
#include "include/user/Math.h"
#include "Vp.h"


// /vobs/ltx_sys
#include "fftw/mathConstants.h"
//#include "AppsLib/MathUtilLib/mathConstants.h"
#include "Source/Core/fftlib/fftw/fftw.h"

#include <mkl.h>
#include <algorithm>

// Errors
#include <UTLErrorHandlerEnum.hxx>
#include <UnisonErrors.h>

using namespace std;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// LOCAL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace RFS
{
  // storage for hann window
  double* MATH::_hann = NULL;
  int MATH::_hann_size = 0;
  double MATH::_blackman[2][FILTER_SAMPLES] = {0.0};
  
  // debug
  bool MATH::_debug = false;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace UTL;
using namespace RFS;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::BuildBlackmanWindow()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void MATH::BuildBlackmanWindow()
{
	// create blackman window arrays
	for (int complex_factor = 1; complex_factor <= 2; complex_factor++)
	{
		int length = FILTER_SAMPLES / complex_factor;
		double window[length];
		double sqrt_complex_factor = sqrt(complex_factor);
		double pi2 = 2.0 * MLIB_PI;
		double pi4 = 2.0 * pi2;
		for (int i = 0; i < (length / 2); i++)
		{
			double j_lenght = (double)i / (double)length;
			_blackman[complex_factor-1][i] = _blackman[complex_factor-1][length-i-1] = (double)(0.42 + 0.5 * cos(pi2 * j_lenght) + 0.08 * cos(pi4 * j_lenght)) / sqrt_complex_factor;
		}

		// center the window function in the array
		ArrayShift(length, length/2, _blackman[complex_factor-1], _blackman[complex_factor-1]);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::BuildHannWindow()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void MATH::BuildHannWindow(int size)
{
	// build window if needed
	if (_hann_size != size)
	{
		if (_hann)
			delete [] _hann;
		_hann = new double[size];
		double power_scale = 0.0;
		double arg = 2.0 * MLIB_PI / (double)size;
		for(int i = 0 ; i < size ; ++i)
		{
			_hann[i] = 0.5 - 0.5 * cos(arg * (double)i);
			power_scale += _hann[i] * _hann[i];
		}
		power_scale = sqrt((double)size / power_scale);
		for(unsigned long i = 0 ; i < size ; ++i)
			_hann[i] *= power_scale;
		_hann_size = size;
		if (_debug) 
		  MATH::ArrayDump("HANN", size, _hann);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::ApplyHannWindow()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void MATH::ApplyHannWindow(int size, bool is_complex, FloatM1D& data)
{
	// build window if needed
	MATH::BuildHannWindow(size);

	// apply it
	int complex_factor = is_complex ? 2 : 1;
	for (int i = 0 ; i < size ; ++i)
		data.SetValue(i, data[i] * _hann[i / complex_factor]);
	if (_debug) 
	  MATH::ArrayDump("TD:HAN", data);
}

void MATH::ApplyHannWindow(int size, bool is_complex, FloatM2D& data)
{
	// build window if needed
	MATH::BuildHannWindow(size);

	// apply it
	unsigned long complex_factor = is_complex ? 2 : 1;
	for (unsigned long i = 0 ; i < size ; ++i)
		data.SetValue(0, i, data[0][i] * _hann[i / complex_factor]);
	if (_debug) 
	  MATH::ArrayDump("TD:HAN", data[0]);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::ArrayDump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void MATH::ArrayDump(const char* name, const unsigned long samples, double* data)
{
	double array_min = +1e20;
	double array_max = -1e20;
	for (unsigned long i = 0 ; i < samples ; i++)
	{
		if (data[i] < array_min)
			array_min = data[i];
		if (data[i] > array_max)
			array_max = data[i];
	}
	//if (_debug) debug("%s[%ld]=%.6f/%.6f [%.6f %.6f %.6f...%.6f %.6f %.6f]\n", name, samples, array_min, array_max, data[0], data[1], data[2], data[samples-3], data[samples-2], data[samples-1]);
}

void MATH::ArrayDump(const char* name, const unsigned long samples, int* data)
{
	int array_min = 0x7FFFFFFF;
	int array_max = 0x80000000;
	for (unsigned long i = 0 ; i < samples ; i++)
	{
		if (data[i] < array_min)
			array_min = data[i];
		if (data[i] > array_max)
			array_max = data[i];
	}
	//if (_debug) debug("%s[%ld]=%ld/%ld [%ld %ld %ld...%ld %ld %ld]\n", name, samples, array_min, array_max, data[0], data[1], data[2], data[samples-3], data[samples-2], data[samples-1]);
}

void MATH::ArrayDump(const char* name, const unsigned long samples, std::vector<double>& data)
{
	double array_min = +1e20;
	double array_max = -1e20;
	for (unsigned long i = 0 ; i < samples ; i++)
	{
		if (data[i] < array_min)
			array_min = data[i];
		if (data[i] > array_max)
			array_max = data[i];
	}
	//if (_debug) debug("%s[%ld]=%.6f/%.6f [%.6f %.6f %.6f...%.6f %.6f %.6f]\n", name, samples, array_min, array_max, data[0], data[1], data[2], data[samples-3], data[samples-2], data[samples-1]);
}

void MATH::ArrayDump(const char* name, const FloatM1D& data)
{
	unsigned long size = data.GetSize(1);
	for (SiteIter site = ActiveSites.Begin() ; !site.End() ; ++site)
	{
		//debug("%s[SITE_%d][%ld]=%.12f/%.12f [%.12f %.12f %.12f...%.12f %.12f %.12f]\n", name, (int)(*site), size, (double)UTL_MATH::Min(data[*site]), (double)UTL_MATH::Max(data[*site]), 
		//					 (double)data[*site][0], (double)data[*site][1], (double)data[*site][2], (double)data[*site][size-3], (double)data[*site][size-2], (double)data[*site][size-1]);
	}
}

void MATH::ArrayDump(const char* name, const FloatM2D& data)
{
	unsigned long size = data.GetSize(1);
	unsigned long num_pins = data.GetSize(2);
	for (unsigned short pin_index = 0 ; pin_index < num_pins ; pin_index++)
		for (SiteIter site = ActiveSites.Begin() ; !site.End() ; ++site)
		{
			//debug("%s[SITE_%d][%d][%ld]=%.12f/%.12f [%.12f %.12f %.12f...%.12f %.12f %.12f]\n", name, (int)(*site), pin_index, size, (double)UTL_MATH::Min(data[*site][pin_index]), 
			//					 (double)UTL_MATH::Max(data[*site][pin_index]), (double)data[*site][pin_index][0], (double)data[*site][pin_index][1], (double)data[*site][pin_index][2], 
			//					 (double)data[*site][pin_index][size-3], (double)data[*site][pin_index][size-2], (double)data[*site][pin_index][size-1]);
		}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::Bin()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
long MATH::Bin(const unsigned long samples, const double rate, const double if_frequency, const double lo_frequency)
{
	double frequency = if_frequency - lo_frequency;
	long bin = (long)(fmod(fabs(frequency), rate / 2.0) / (rate / samples));
	if ((long)(fabs(frequency) / (rate / 2.0)) % 2)
		bin = samples / 2 - bin;
	bin *= (long)(frequency / fabs(frequency));
	return bin;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::ComplexAverage()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void MATH::ComplexAverage(const unsigned long samples, const double* data, double& real, double& imag)
{
	// calculate real and imaginary
	for (unsigned long i = 0 ; i < samples ; i++)
	{
		real += data[i*2];
		imag += data[i*2+1];
	}
	real /= (double)(samples);
	imag /= (double)(samples);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::DFT()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void MATH::DFT(const unsigned long samples, const double* data, const double frequency, const double rate, double& real, double& imag)
{
	// calculate real and imaginary
	double theta = M_PI * 2.0 * frequency / rate;
	double wpreal = cos(theta), wpimag = sin(theta);
	double wreal = 1.0, wimag = 0.0;
	for (unsigned long i = 0 ; i < samples ; i++)
	{
		real += wreal * data[i];
		imag -= wimag * data[i];
		double temp = wimag;
		wimag = wreal * wpimag + wimag * wpreal;
		wreal = wreal * wpreal - temp * wpimag;
	}
	real *= 2.0 / (double)samples;
	imag *= 2.0 / (double)samples;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::ComplexDFT()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// samples is number of comlplex samples, not data array size
// Sign of frequency is significant.  (Use negative for high side LO.)
// The sine component is inverted to agree with UTL_MATH::ComplexFFT()
void MATH::ComplexDFT(const unsigned long samples, const double* data, const double frequency, const double rate, double& real, double& imag)
{
    // calculate real and imaginary
    double theta = M_PI * 2.0 * frequency / rate;
    double wpreal = cos(theta), wpimag = sin(theta);
    double wreal = 1.0, wimag = 0.0;
    real = 0;
    imag = 0;
    const double *ddd = data;
    for (unsigned long i = samples; i; --i)
    {
        double dreal(*ddd++);
        double dimag(*ddd++);
        real += wreal * dreal + wimag * dimag;
        imag -= wimag * dreal - wreal * dimag;
        double temp = wimag;
        wimag = wreal * wpimag + wimag * wpreal;
        wreal = wreal * wpreal - temp * wpimag;
    }
    double normalize(1.0 / samples);
    real *= normalize;
    imag *= normalize;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::FFT()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatM1D MATH::FFT(const bool power, const bool bcomplex, const FloatM1D& td_data)
{
	// perform fft
	if (power)
	  if (bcomplex)
		  return UTL_MATH::ComplexPowerFFT(td_data);
	  else
			return UTL_MATH::PowerFFT(td_data);
	else
	{
		if (bcomplex)
			return UTL_MATH::ComplexFFT(td_data);
		else
			return UTL_MATH::FFT(td_data);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::FFTSize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned long MATH::FFTSize(const unsigned long samples, const bool bcomplex, const bool power)
{
	return samples * (bcomplex ? 2 : 1) / (power ? 2 : 1) + (power && !bcomplex ? 1 : 0);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::PowerAverage()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatM MATH::PowerAverage(const FloatM1D data, int averages, int loop, int samples, int bin1, int bin2, int spur_limit, double offset, double band)
{

	// storage for power average
	FloatM power_average = 0.0;

	// local storage for fft
	FloatM1D fft(samples / 2 + 1);

	// calculate pointer to time domain slice
	int start = loop * averages * samples;

	// spur power limit
	FloatM spur_power_limit;
	
	// for each average
	for (int average = 0 ; average < averages ; average++)
	{
		// perform power fft (and slice it)
		fft = (MATH::FFT(true, false, data.Slice(start, start + samples - 1)) / 2.0);           
                FloatM1D fft1;
                fft1 = fft.Slice(bin1, bin2);   
                fft = fft1;

		if (_debug) 
		  MATH::ArrayDump("FD:FFT", fft);

		FloatM spur_count = 1;

		// calculate power average (only first time)
		if (average == 0)
			spur_power_limit = UTL_MATH::Average(fft) + 6.0 * UTL_MATH::RMS(fft);

		// remove spurs
		fft.SetValue(offset, 0.0);
		for (SiteIter site = ActiveSites.Begin() ; !site.End() ; ++site)
		{
			bool spurs_exist = true;
			while ((spur_count[*site] < spur_limit) && spurs_exist)
			{
				unsigned long max_bin = bin1;
				for (unsigned long bin = 0 ; bin <= (bin2-bin1) ; ++bin)
					if (fft[*site][bin] > fft[*site][max_bin])
						max_bin = bin;
				if (fft[*site][max_bin] > spur_power_limit[*site])
				{
					++spur_count[*site];
					fft[*site][max_bin] = 0.0;
				}
				else
					spurs_exist = false;
			}
			//if (_debug) 
			//  debug("AVERAGE=%d SITE=%d SPURS=%d LIMIT=%f\n", average, *site, (unsigned long)spur_count[*site], (double)spur_power_limit[*site]);
		}

		// add ffts
                if (_debug) 
                {
                   //std::cout << "Power Average. Sum FFT: "<<  UTL_MATH::Sum(fft)   <<"\tbin1: " << bin1   << "\tbin2: " << bin2 << "\tSpurCount: " <<spur_count << "band: " << band  << std::endl;
                   if (UTL_MATH::Sum(fft) < 0)
                   {
                      std::cout << "Sum Power: " << UTL_MATH::Sum(fft)   <<std::endl;
                      for (int n = bin1; n < bin2; ++n)
                      {
                         std::cout << "n: " <<  n  << "\t"<< fft[n] << std::endl;
                      }
                      std::cout <<std::endl;
                   }
                }

                power_average += (UTL_MATH::Sum(fft) / (band * ( bin2-bin1 + 1 - spur_count)));
		// increment pointer to time domain slice
		start += samples;
	}

//std::cout<<"rf_math.cpp. Sum of powers: " << power_average <<  "\tNum Averages: " <<  averages << "\taverage: " << power_average/averages    <<std::endl;

	// return power average
	return power_average/averages;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::ResequenceData()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void MATH::ResequenceData(const unsigned long modulo, const unsigned long size, FloatM1D& data)
{
	// resequence data
	FloatM1D t_data(size);
	FloatM t_0 = data[0];
	t_data.SetValue(0, data[0]);
	for (unsigned long i = 1 ; i < size ; ++i)
		t_data.SetValue(i, data[((unsigned long long)i * (unsigned long long)modulo) % (unsigned long long)size]);
	data = t_data;
	data.SetValue(0, t_0);
	//if (_debug) MATH::ArrayDump("TD:RES", data);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::ResequencingModulo()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned long MATH::ResequencingModulo(const double rate, const double max_rate, const unsigned long samples, const bool bcomplex)
{
	// check for undersampling
	if (rate > max_rate && !bcomplex)
	{
		unsigned short undersampling_factor = MATH::UndersamplingFactor(rate, max_rate);
		for (unsigned long step = 1 ; step <= ((undersampling_factor - 1) * samples + 1) ; step += samples)
			if (step % undersampling_factor == 0)
				return (step / undersampling_factor);
	}

	// default
	return 1;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::S1DRef()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double* MATH::S1DRef(FloatS1DRef data)
{
	double *p_s1d, *dummy;
	data.GetPointers(p_s1d, dummy);
	return p_s1d;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::TimeDomainFilter()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void MATH::TimeDomainFilter (double* frequencies, double* factors, unsigned short num_factors, unsigned short zone, double rate, double* data, double low, double high)
{
	// define # of taps
	unsigned short taps = FILTER_SAMPLES;

	// calculate the fourier frequency and nyquist
	double fourier = rate / (double)taps;
	double nyquist = rate / 2;

	// build filter
	fftw_complex t_data1[taps];
	for (unsigned short i = 0 ; i < taps ; i++)
	{
		t_data1[i].re = 1.0;
		t_data1[i].im = 0.0;
	}
	for (unsigned short i = 1 ; i < (taps / 2) ; i++)
	{
		double frequency = (zone % 2 ? (zone + 1) * nyquist - i * fourier : zone * nyquist + i * fourier);
		if (frequency >= (zone * nyquist) && frequency <= ((zone + 1) * nyquist))
			t_data1[i].re = t_data1[taps-i].re = Interpolation(frequencies, factors, num_factors, frequency, 1.0, low, high);
	}
	fftw_plan plan = fftw_create_plan(taps, FFTW_BACKWARD, FFTW_ESTIMATE);
	fftw_complex t_data2[taps];
	fftw_one(plan, t_data1, t_data2);
	fftw_destroy_plan(plan);
	double t_data3[FILTER_SAMPLES];
	for (unsigned short i = 0 ; i < taps ; i++)
		t_data3[i] = t_data2[i].re / (double)taps;
	ArrayShift(taps, -1 * (long)taps / 2, t_data3, t_data3);      
	ArrayMultiply(FILTER_SAMPLES, _blackman[0], t_data3, data);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::TimeDomainFilterLeastSquares()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void MATH::TimeDomainFilterLeastSquares (double* frequencies, double* factors, double *weight, unsigned short num_factors, double rate, double *result,  int numTaps)
{

    int i;

	if(!(numTaps%2))
	{
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"FIR Filter Least Squares algorithm requires an odd number of taps.",
						UTL_VOID, NO_SITES, "Number of taps", IntS(numTaps), __FILE__, __LINE__);
	}


    int taps = numTaps-1;  //this algorithm will generate an extra tap
	
    double * omega = (double *)mkl_malloc( num_factors * sizeof(double), 64);
    double * normalizedFactors = (double *)mkl_malloc( num_factors * sizeof(double), 64);
   // double * weight = weights;   // (double *)mkl_malloc( num_factors / 2 * sizeof(double), 64);
    
    // Matlab:
    // w = kron (weight(:), [-1; 1]);
    double * kronWeight = (double *)mkl_malloc( num_factors * sizeof(double), 64);
    for (i = 0; i < num_factors / 2; i++)
    {
        kronWeight[i * 2] = weight[i] * -1;
        kronWeight[i * 2 + 1] = weight[i];
    }
    
	
    //Normalize frequency array so that half the sample rate = 1
    // populate 'omega' array
    //
    // ML: omega = frequencies * pi; 
    for (i = 0; i < num_factors; i++)
    {
        normalizedFactors[i] = frequencies[i];
        omega[i] = normalizedFactors[i] * M_PI; 
	}

    /////////////////////////////////////////////////
    //ML: cos_ints = [omega; sin((1:N)' * omega)];  ##matrix [      omega         ]
    //                                              ##       [sin((1:N)' * omega) ] ?
    //
    // ????????????????????
    // ML: (1:N)' 
    double * OnetoTapsColumn =(double *)mkl_malloc( taps * sizeof(double), 64);
    for (i = 0; i < taps; i++)
        OnetoTapsColumn[i] = i + 1;
    
    //ML: sin((1:N)' * omega)  
    double *result1 = (double *)mkl_malloc( taps *  num_factors * sizeof(double), 64);
    
    //step 1: (1:N)' * omega
    //cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, m, n, k, alpha, A, k, B, n, beta, C, n);
    // m = rows of A, n = columns of b, k = columns of a and rows of b
    cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, taps, num_factors, 1, 1.0, OnetoTapsColumn, 1, omega, num_factors, 0.0, result1, num_factors);
     
    //step 2: sin ( (1:N)' * omega) )
    for (i = 0; i < (taps * num_factors); i++)
        result1[i] = sin(result1[i]);

       
    //step 3: Complete cos_ints as described below:
    // ML:  cos_ints = [omega; sin((1:N)' * omega)];
    double *cos_ints = (double *)mkl_malloc( (taps + 1) *  (int)num_factors * sizeof(double), 64);
    
    //copy omega for first row
    for (i = 0; i < num_factors; i++)
        cos_ints[i] = omega[i];
 
    // copy result1 for remaining rows
    for (i = 0; i < (num_factors * taps); i++)
        cos_ints[i+num_factors] = result1[i];
 
    /////////////////////////////////////////////////////////
    //ML: q = [1, 1./(1:N)]' .* (cos_ints * w);
    //ML: Q = toeplitz (q(1:M+1)) + hankel (q(1:M+1), q(M+1:end));
    //
    
    // small q = [1, 1./(1:N)]' .* (cos_ints * w);
    //
    //step 1: [1, 1./(1:N)]'
    double * qPart1 =  (double *)mkl_malloc( (taps + 1) * sizeof(double), 64);
    
    qPart1[0] = 1;    
    for (i = 0; i < taps; i++)
    {    
        qPart1[i+1] = 1 / OnetoTapsColumn[i];
    }
    
    //step 2: (cos_ints * w)
    double *qPart2 = (double *)mkl_malloc( (taps + 1) * sizeof(double), 64);
    
    for (i = 0; i < taps + 1; i++)
        qPart2[i] = 1;
  
    cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, (taps + 1), 1, num_factors, 1.0, cos_ints, num_factors, kronWeight, 1, 0.0, qPart2, 1);
      
    //step 3: [step1] .* [step2] = q
    double * final_q = (double *)mkl_malloc( (taps + 1) * sizeof(double), 64);
    
    for (i = 0; i < taps + 1; i++)
    {
        final_q[i] = qPart1[i] * qPart2[i];
    }

    //big Q = toeplitz (q(1:M+1)) + hankel (q(1:M+1), q(M+1:end));
    //step 1:
    //toeplitz (q(1:M+1))
    double *toeplitzQ = (double *)mkl_malloc((taps / 2 + 1) * (taps / 2 + 1) * sizeof(double), 64);

    int curIdx = 0;
    for (i = 0; i < (taps / 2 + 1); i++)
    {     
       for (int j = 0; j < (taps / 2 + 1); j++)
       {          
         toeplitzQ[curIdx] = final_q[abs(i - j)];
         curIdx++;
       }     
    }
    
    //step 2: hankel (q(1:M+1), q(M+1:end))
    double *hankelQ = (double *)mkl_malloc((taps / 2 + 1) * (taps / 2 + 1) * sizeof(double), 64);
    
    curIdx = 0;
    for (i = 0; i < (taps / 2 + 1); i++)
    {      
       for (int j = i; j < i + (taps / 2 + 1); j++)
       {
           hankelQ[curIdx] = final_q[j];
           curIdx++;
       }     
    }
 
    //step 3: Add step 1 and 2
    double *final_Q = (double *)mkl_malloc((taps / 2 + 1) * (taps / 2 + 1) * sizeof(double), 64);
    
    for (i = 0; i < (taps / 2 + 1) * (taps / 2 + 1); i++)
        final_Q[i] = toeplitzQ[i] + hankelQ[i];
    
    
    ////////////////////////////////////////////////////
    //ML:     cos_ints2 = [omega(i1).^2 - omega(i2).^2; ...
    //             cos((1:M)' * omega(i2)) - cos((1:M)' * omega(i1))] ./ ...
    //            ([2, 1:M]' * (omega(i2) - omega(i1)));
    //
    //        d = [-weight .* pass(i1); weight .* pass(i2)] (:);
    //        b = [1, 1./(1:M)]' .* ((kron (cos_ints2, [1, 1]) + cos_ints(1:M+1,:)) * d);
    
    //cos_ints2
    double *cos_ints2 = (double *)mkl_malloc((taps / 2 + 1) * (num_factors / 2) * sizeof(double), 64);
    
    //step1: first row: omega(i1).^2 - omega(i2).^2;
    for (i = 0; i < num_factors / 2; i++)
    {
       cos_ints2[i] = (omega[i * 2] * omega[i * 2]) - (omega[i * 2 + 1] * omega[i * 2 + 1]);
    }
    
    // step2: second row:  cos((1:M)' * omega(i2)) - cos((1:M)' * omega(i1))
    
    //2a. (1:M)'
    double *OnetoHalfTapsColumn = (double *)mkl_malloc((taps / 2 ) * sizeof(double), 64);
    
    for (i = 0; i < taps / 2; i++)
    {
        OnetoHalfTapsColumn[i] = i+1;
    }
    
    //2b. calculate omega(i1) and omega(i2)
    double * omega_i1 = (double *)mkl_malloc( (num_factors / 2) * sizeof(double), 64);
    double * omega_i2 = (double *)mkl_malloc( (num_factors / 2) * sizeof(double), 64);
 
    for (i = 0; i < num_factors / 2; i++)
    {
        omega_i1[i] = omega[i * 2];
        omega_i2[i] = omega[i * 2 + 1];
    }

    //2c. (1:M)' * omega(i2)
    double *omega_i2_product = (double *)mkl_malloc((taps / 2) * (num_factors / 2) * sizeof(double), 64);

    cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, taps / 2, num_factors / 2, 1, 1.0, OnetoHalfTapsColumn, 1, omega_i2, num_factors / 2, 0.0, omega_i2_product, num_factors / 2);         
            
    //2d. (1:M)' * omega(i1)
    double *omega_i1_product = (double *)mkl_malloc((taps / 2) * (num_factors / 2) * sizeof(double), 64);

    cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, taps / 2, num_factors / 2, 1, 1.0, OnetoHalfTapsColumn, 1, omega_i1, num_factors / 2, 0.0, omega_i1_product, num_factors / 2);
    
    //2e. cos of both results above - cos((1:M)' * omega(i2)) and cos((1:M)' * omega(i1))
    for (i = 0 ; i < (taps / 2) * (num_factors / 2); i++)
    {
        omega_i1_product[i] = cos(omega_i1_product[i]);
        omega_i2_product[i] = cos(omega_i2_product[i]);
    }
    
    //2f. subtract results to get 2nd row ( cos((1:M)' * omega(i2)) - cos((1:M)' * omega(i1))] )       
    // copy that entire result matrix into rest of cos_ints2
    int omegaIdx;
    for (i = num_factors / 2, omegaIdx = 0; i < (taps /2 + 1) * (num_factors / 2); i++, omegaIdx++)
    {
        cos_ints2[i] = omega_i2_product[omegaIdx] - omega_i1_product[omegaIdx];
    }

    //step 3: finalize cos_ints2 by dividing it ( ./ ([2, 1:M]' * (omega(i2) - omega(i1))))
   
    // 3a: [2, 1:M]'
    double * OnetoHalfTapsColumnPlus2Row = (double *)mkl_malloc((taps / 2 + 1) * sizeof(double), 64);
    
    OnetoHalfTapsColumnPlus2Row[0] = 2;
    for (i = 0; i < taps / 2; i++)
    {
       OnetoHalfTapsColumnPlus2Row[i+1] =  OnetoHalfTapsColumn[i];
    }

    //3b: (omega(i2) - omega(i1))
    double * omega_difference = (double *)mkl_malloc((num_factors / 2) * sizeof(double), 64);
    
    for (i = 0; i < num_factors / 2; i++)
    {
        omega_difference[i] = omega_i2[i] - omega_i1[i];   
    }

    //3c: [2, 1:M]' * (omega(i2) - omega(i1))   
    double *cos_ints2_divisor = (double *)mkl_malloc((taps / 2 + 1) * (num_factors / 2) * sizeof(double), 64);
    
    cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, taps / 2 + 1, num_factors / 2, 1, 1, OnetoHalfTapsColumnPlus2Row, 1, omega_difference, num_factors / 2, 0, cos_ints2_divisor, num_factors / 2);

    //3d: Perform division  ./  < 3c result > to complete cos_ints2 
    for (i = 0; i < (taps / 2 + 1) * (num_factors / 2); i++)
        cos_ints2[i] = cos_ints2[i] / cos_ints2_divisor[i];
 
    //////////////////////////////////////////////////////////
    //d = [-weight .* pass(i1); weight .* pass(i2)] (:);
    double * factors_i1 = (double *)mkl_malloc((num_factors / 2) * sizeof(double), 64);
    double * factors_i2 = (double *)mkl_malloc((num_factors / 2) * sizeof(double), 64);
    
    for (i = 0; i < num_factors / 2; i++)
    {
        factors_i1[i] = factors[i * 2];
        factors_i2[i] = factors[i * 2 + 1];
    }
    
    double * dTopRow = (double *)mkl_malloc((num_factors / 2) * sizeof(double), 64);
    double * dBotRow = (double *)mkl_malloc((num_factors / 2) * sizeof(double), 64);
    
    //step 1: first row: -weight .* factors(il)
    for (i = 0; i < num_factors / 2; i++)
    {
        dTopRow[i] = -1 * weight[i] * factors_i1[i];
    }
    //step 2: second row: weight .* factors_i2
    for (i = 0; i < num_factors / 2; i++)
    {
        dBotRow[i] = weight[i] * factors_i2[i]; 
    }
    
    //step 3: apply the (:) to complete d
    double *d_final = (double *)mkl_malloc(num_factors * sizeof(double), 64);
     
    int counter = 0;
    for (i = 0; i < num_factors; i++)
    {
        if (i % 2)
        {
            d_final[i] = dBotRow[counter];
            counter++;
        }
        else
            d_final[i] = dTopRow[counter]; 
    }
    
    //////////////////////////////////////////////////////////
    //b = [1, 1./(1:M)]' .* ((kron (cos_ints2, [1, 1]) + cos_ints(1:M+1,:)) * d);
    
    //step 1: [1, 1./(1:M)]'
    double *OnetoHalfTapsColumn_oneOver = (double *)mkl_malloc((taps / 2 + 1) * sizeof(double), 64);
    
    OnetoHalfTapsColumn_oneOver[0] = 1;
    for (i = 1; i < taps / 2 + 1; i++)
    {
        OnetoHalfTapsColumn_oneOver[i] = 1 / (double)i;
    }
    
    //step 2:  kron (cos_ints2, [1, 1])
    double *kron_cos_ints2 = (double *)mkl_malloc((taps / 2 + 1) * (num_factors) * sizeof(double), 64);
    
    for (i = 0; i < (taps / 2 + 1) * (num_factors / 2); i++)
    {       
        kron_cos_ints2[i * 2] = cos_ints2[i];
        kron_cos_ints2[i * 2 + 1] = cos_ints2[i];
    }
    
    //step 3: cos_ints(1:M+1,:)
    // get the upper half of cos_ints
    double *cos_ints_upperhalf = (double *)mkl_malloc((taps / 2 + 1) * (num_factors) * sizeof(double), 64);
    
    for (i = 0; i < num_factors * (taps / 2 + 1); i++)
    {
        cos_ints_upperhalf[i] = cos_ints[i];  
    }
    
    //step 4: ((kron (cos_ints2, [1, 1]) + cos_ints(1:M+1,:))
    // add step 2 and step 3
    double *kronCos2_plus_halfCos1 = (double *)mkl_malloc((taps / 2 + 1) * (num_factors) * sizeof(double), 64);

    for (i = 0; i < num_factors * (taps / 2 + 1); i++)
    {
        kronCos2_plus_halfCos1[i] = kron_cos_ints2[i] + cos_ints_upperhalf[i];
    }
    
    //step 5: <sum above> * d
    double *final_b = (double *)mkl_malloc(taps / 2 * sizeof(double), 64);
    
    cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, taps / 2 + 1, 1, num_factors, 1, kronCos2_plus_halfCos1, num_factors, d_final, 1, 0, final_b, 1);

    //step 6:  step 1 result .* step 5 result, finalizing b
    for (i = 0; i < taps / 2 + 1; i++)
    {
        final_b[i] = OnetoHalfTapsColumn_oneOver[i] * final_b[i];   
    }
        
    
    //////////////////////////////////////////////////
    // ML:     ## Having computed the components Q and b of the  matrix equation,
    //            ## solve for the filter coefficients.
    //            a = Q \ b;
    //            coef = [ a(end:-1:2); 2 * a(1); a(2:end) ];
    
    

    //step 1: Solve for 'a' using LAPACKE_dgesv 
    //
    //LAPACKE_dgesv (int matrix_layout , lapack_int n , lapack_int nrhs , double * a ,
    // lapack_int lda , lapack_int * ipiv , double * b , lapack_int ldb );
    // A*X = B
    //The routine solves for X the system of linear equations A*X = B, where A is an n-by-n matrix, 
    //the columns of matrix B are indiviual right-hand sides, and the columns of X are the corresponding solutions.

    int * pivotIndices = (int *)mkl_malloc((taps / 2 + 1) * sizeof(int), 64);
    for (i = 0; i < taps / 2 + 1; i++)
        pivotIndices[i] = 0;
 
    int returnedInfo = LAPACKE_dgesv(LAPACK_ROW_MAJOR, /*n*/ taps / 2 + 1, /* nrhs*/ 1, /* a */final_Q, /* lda*/ taps / 2 + 1, 
    /* ipiv */  pivotIndices, /* b */ final_b, /* ldb*/ 1);

    if (returnedInfo < 0)
    {

    		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"FIR Filter calculation failed- parameters to resolver contained an illegal value.",
						UTL_VOID, NO_SITES, "Returned value", IntS(returnedInfo), __FILE__, __LINE__);

    }
    else if (returnedInfo > 0)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"FIR Filter calculation failed- solution could not be computed with given parameters.",
						UTL_VOID, NO_SITES, "Returned value", IntS(returnedInfo), __FILE__, __LINE__);
    }

    //step 2: complete coefficients
    //coef = [ a(end:-1:2); 2 * a(1); a(2:end) ];
    //double firFilterCoeff[taps + 1];
    
    //2a. a(end:-1:2)
    int aIdx = taps / 2; //last element of a
    for (i = 0; i < (taps / 2); i++)
    {
        result[i] = final_b[aIdx];
        aIdx--;
    }
    
    //2b. 2 * a(1)
    result[taps / 2] = 2 * final_b[0];

    //2c. a(2:end)
    aIdx = 1;
    for (i = taps / 2 + 1; i < (taps + 1); i++)
    {
        result[i] = final_b[aIdx];
        aIdx++;
    }
  
    //free all the heap memory used
    mkl_free(omega);
    mkl_free(normalizedFactors);
    mkl_free(kronWeight);
    mkl_free(OnetoTapsColumn);
    mkl_free(result1);
    mkl_free(cos_ints);
    mkl_free(qPart1);
    mkl_free(qPart2);
    mkl_free(final_q);
    mkl_free(toeplitzQ);
    mkl_free(hankelQ);
    mkl_free(final_Q);
    mkl_free(cos_ints2);
    mkl_free(OnetoHalfTapsColumn);
    mkl_free(omega_i1);
    mkl_free(omega_i2);
    mkl_free(omega_i2_product);
    mkl_free(omega_i1_product);
    mkl_free(OnetoHalfTapsColumnPlus2Row);
    mkl_free(omega_difference);
    mkl_free(cos_ints2_divisor);
    mkl_free(factors_i1);
    mkl_free(factors_i2);
    mkl_free(dTopRow);
    mkl_free(dBotRow);
    mkl_free(d_final);
    mkl_free(OnetoHalfTapsColumn_oneOver);
    mkl_free(kron_cos_ints2);
    mkl_free(cos_ints_upperhalf);
    mkl_free(kronCos2_plus_halfCos1);
    mkl_free(final_b);
    mkl_free(pivotIndices);
    
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::BuildFilterCoefficients()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool MATH::BuildFilterCoefficients(std::vector<double> &freqsnyquist, std::vector<double> &correctionfactorsnyquist, const int numCalfactors, const double adcClockFrequency, const int decimationRatio, const double ddcLo, const double rfLoOffset, const int filterCombo, double *coeffs, int numTaps)
{

    double nyquist = adcClockFrequency/2;
    bool allowDc  = false;
    int nyquistzone = (int)(fabs(rfLoOffset/nyquist));
    int actualNumFactors = numCalfactors;

    if (numCalfactors < 2)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"BuildFilterCoefficients() - Number of Calfactors must be greater than 1.",
						UTL_VOID, NO_SITES, "Calfactors", IntS(numCalfactors), __FILE__, __LINE__);
        return false;
    }

    if(numCalfactors % 2)
    {        
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"BuildFilterCoefficients() - Number of Calfactors must be even.",
						UTL_VOID, NO_SITES, "Calfactors", IntS(numCalfactors), __FILE__, __LINE__);
		return false;
    }                                                                                            
    
    bool addNyquist = false;
    bool addDc = false;
    if(freqsnyquist[actualNumFactors - 1] < nyquist)
    {
        addNyquist = true;
    }

    if(freqsnyquist[0]>0 && allowDc)
    {
        addDc = true;
    }

    if(addNyquist && addDc) //We can add 2 elements to keep the array even
    {
        actualNumFactors += 2;
    }//otherwise we are going to just overwrite the first or second values in the calfactor array to keep the array even
       
    std::vector<double> correctionFactorsMag(actualNumFactors);
    std::vector<double> frequenciesNormalized(actualNumFactors);
    std::vector<double> weights(actualNumFactors / 2);  //weights are per band, which is why there is a /2 here. 

    //Calfactors come in as gain in decibels. Need to convert these to magnitude correction factors
    for(int i = 0, j = addDc; i < actualNumFactors; ++i, ++j)
    {
        correctionFactorsMag[j] = pow(10.0, (-1.0 * correctionfactorsnyquist[i]) / 20);
        frequenciesNormalized[j]= freqsnyquist[i] / nyquist; //Frequencies normalized to nyquist
    }

    //frequency table needs to include Nyquist
    if(addNyquist)
    {
        correctionFactorsMag[actualNumFactors - 1] = correctionFactorsMag[actualNumFactors - 2];
        frequenciesNormalized[actualNumFactors - 1] = 1.0;
    }

    if(addDc){
        correctionFactorsMag[0] = correctionFactorsMag[1];
        frequenciesNormalized[0] = 0;
    }

    //Default to the full nyquist band. Everything gets equal weight
    double highPass = 0;
    double lowPass = nyquist;
    double highPassNormalized;
    double lowPassNormalized;

    //compute weighting factors for "dont care" regions of the filter response
    //These will need to be defined for each of the filter combo's
    //For now we only have data for 1 combo
    switch(filterCombo)
    {
        case(7):
            highPass = 20e6;
            lowPass = 200e6;
        break;
        case(9):
            highPass = 20e6;
            lowPass = 420e6;
        break;
        case(10):
            highPass = 20e6;
            lowPass = 850e6;
        break;
        case(13):
            highPass = 50e6;
            lowPass  = 1.1e9;
        break;
        default:
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
						"BuildFilterCoefficients() - Unsupported Filter Combo.",
						UTL_VOID, NO_SITES, "Filter Combo", IntS(filterCombo), __FILE__, __LINE__);
						return false;
        break;
    }
   
    highPassNormalized = highPass / nyquist;
    lowPassNormalized = lowPass / nyquist;
    
    //For those frequencies outside of the filter limits, set a low weight
    //Everything else gets 0dB
    for(int i = 0; i < actualNumFactors - 1; i += 2)
    {
        if(frequenciesNormalized[i+1] < highPassNormalized)
            weights[i/2] = 0.000125;
        else if( frequenciesNormalized[i+1] > lowPassNormalized)
            weights[i/2] = 0.0125;
        else
            weights[i/2] = 1.0;            
    }
        
    RFS::MATH::TimeDomainFilterLeastSquares (&frequenciesNormalized[0], &correctionFactorsMag[0], &weights[0], actualNumFactors, adcClockFrequency, coeffs, numTaps);

    return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::FirFilterDebug()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void MATH::FirFilterDebug(double *coefficients, int numTaps, double digFs, std::vector<double> &calfactorsLog, std::vector<double> &frequencies, int numCalFactors, int portNum, double rf_measure_freq)
{
    //code below saves filter taps to a file
    //Run gnuplot in the terminal and run these commands to plot
   	//gnuplot> plot "FIRDEBUG_filterTaps..." using 1 with lines title "filter"
   	
   	std::ostringstream filterTapName;
    filterTapName << "/tmp/FIRDEBUG_FilterTaps_P" << portNum << "_RFFreq_" << (rf_measure_freq / 1e6) << "MHz";
    FILE * filterTapsFile = fopen(filterTapName.str().c_str(), "w");
    if(filterTapsFile) 
    {
        for(int i = 0;i < numTaps;i++)
        {
            fprintf(filterTapsFile, "%f \n ", coefficients[i]);
        }
        
        fclose(filterTapsFile);
    }
    
    std::vector<double> pfftOut;

    int analysisPoints = 512;
    std::vector<double> analysisFreqs(analysisPoints/2+1);

    double ff = digFs/(double)analysisPoints;
    
    FloatS1D coeffS1D(analysisPoints, 0.0);
    for (int i = 0; i < numTaps; i++)
    {
        coeffS1D[i] = coefficients[i];
    }
    
    //perform FFT
    FloatS1D powerFFTout = UTL_MATH::PowerFFT(coeffS1D);

    double rat = (double)(coeffS1D.GetSize()/2); 
    rat *= rat;

    for (int i = 0; i < powerFFTout.GetSize(); ++i)
    {
        powerFFTout[i] = 10.0 * log10(powerFFTout[i] * rat); 
        analysisFreqs[i] = (i * ff);
	}
    
   	std::ostringstream FreqResponseName;
    FreqResponseName << "/tmp/FIRDEBUG_FreqResponse_P" << portNum << "_RFFreq_" << (rf_measure_freq / 1e6) << "MHz";
    FILE * FreqResponseFile = fopen(FreqResponseName.str().c_str(), "w");
    if(FreqResponseFile) 
    {
        for(int i = 0;i < powerFFTout.GetSize(); i++)
        {
            fprintf(FreqResponseFile, "%f %f\n ", analysisFreqs[i], powerFFTout[i]);
        }
        
        fclose(FreqResponseFile);
    }
    
    std::ostringstream FrequenciesName;
    FrequenciesName << "/tmp/FIRDEBUG_Frequencies_P" << portNum << "_RFFreq_" << (rf_measure_freq / 1e6) << "MHz";
    FILE * frequenciesFile = fopen(FrequenciesName.str().c_str(), "w");
    if(frequenciesFile) 
    {
        for(int i = 0;i < numCalFactors; i++)
        {
            fprintf(frequenciesFile, "%f \n ", frequencies[i]);
        }
        
        fclose(frequenciesFile);
    }
    
    for(int i =0; i < numCalFactors; ++i) calfactorsLog[i] *= -1.0;
    
    std::ostringstream CalfactorsName;
    CalfactorsName << "/tmp/FIRDEBUG_Calfactors_P" << portNum << "_RFFreq_" << (rf_measure_freq / 1e6) << "MHz";
    FILE * CalfactorsFile = fopen(CalfactorsName.str().c_str(), "w");
    if(CalfactorsFile) 
    {
        for(int i = 0;i < numCalFactors; i++)
        {
            fprintf(CalfactorsFile, "%f %f\n ", frequencies[i], calfactorsLog[i]);
        }
        
        fclose(CalfactorsFile);
    }
    
    //Run gnuplot in the terminal and run these commands to plot
   	//gnuplot> plot "FIRDEBUG_FreqResponse....txt" using 1:2 with lines title "FreqResponse"
   	//gnuplot> replot "FIRDEBUG_Calfactors....txt" using 1:2 with lines title "CalfactorResponse"

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::multiply2by2Matrix()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS3D MATH::multiply2by2Matrix (FloatS3D matrix1, FloatS3D matrix2)
{
	//2 by 2 matrix of FloatS1D's (which stand for each complex number's pair)
	FloatS3D result (2,2,2);

	result[0][0] = UTL_MATH::ComplexMultiply(matrix1[0][0], matrix2[0][0]) + UTL_MATH::ComplexMultiply(matrix1[0][1],matrix2[1][0]);
	result[0][1] = UTL_MATH::ComplexMultiply(matrix1[0][0], matrix2[0][1]) + UTL_MATH::ComplexMultiply(matrix1[0][1],matrix2[1][1]);
	result[1][0] = UTL_MATH::ComplexMultiply(matrix1[1][0], matrix2[0][0]) + UTL_MATH::ComplexMultiply(matrix1[1][1],matrix2[1][0]);
	result[1][1] = UTL_MATH::ComplexMultiply(matrix1[1][0], matrix2[0][1]) + UTL_MATH::ComplexMultiply(matrix1[1][1],matrix2[1][1]);

	return result;
}

SimpleMatrix MATH::multiply2by2Matrix (const SimpleMatrix &firstMtrx, const SimpleMatrix &secondMtrx)
{
    std::array<std::complex<double>, 4> output;
    output[0] = firstMtrx[0] * secondMtrx[0] + firstMtrx[1] * secondMtrx[2];
    output[1] = firstMtrx[0] * secondMtrx[1] + firstMtrx[1] * secondMtrx[3];
    output[2] = firstMtrx[2] * secondMtrx[0] + firstMtrx[3] * secondMtrx[2];
    output[3] = firstMtrx[2] * secondMtrx[1] + firstMtrx[3] * secondMtrx[3];
    
    return output;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::UndersamplingFactor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned short MATH::UndersamplingFactor(const double rate, const double max_rate)
{
	return ((int)(((int)((rate - 1e-6) / max_rate) + 1) / 2) * 2 + 1);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::inverse2by2Matrix()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS3D MATH::inverse2by2Matrix (FloatS3D matrix)
{
	FloatS3D result (2,2,2);

  FloatS1D a11 = matrix[0][0];
  FloatS1D a12 = matrix[0][1];
  FloatS1D a21 = matrix[1][0];
  FloatS1D a22 = matrix[1][1];

	FloatS1D det = UTL_MATH::ComplexMultiply(a11, a22) - UTL_MATH::ComplexMultiply(a12, a21);

	if (det[0] == 0 && det[1] == 0) 
	{
		printf("cannot invert when determinant is 0");
		return UTL_VOID;
	}

	//swap a and d
	FloatS1D temp = a11;
	a11 = a22;
	a22 = temp;
	//invert B and C in
	//[A B]
	//[C D]
	a12[0] *= -1;
  a12[1] *= -1;
	a21[0] *= -1;
	a21[1] *= -1;

  a11 = UTL_MATH::ComplexDivide(a11, det);
  a12 = UTL_MATH::ComplexDivide(a12, det);
  a21 = UTL_MATH::ComplexDivide(a21, det);
  a22 = UTL_MATH::ComplexDivide(a22, det);

  result[0][0] = a11;
  result[0][1] = a12;
  result[1][0] = a21;
  result[1][1] = a22;

  return result;

}

SimpleMatrix MATH::inverse2by2Matrix (const SimpleMatrix &matrix)
{
    // stored as [ a11, a12, a21, a22]
    std::array<std::complex<double>, 4> output;
    auto det = matrix[0] * matrix[3] - matrix[1] * matrix[2];

    if(det == std::complex<double>(0.0, 0.0)) {
        std::cout << "cannot invert when determinant is 0." << std::endl;
        return std::array<std::complex<double>, 4>();
    }

    const auto negOne = std::complex<double>(-1.0, 0.0);

    output[0] = matrix[3] / det;
    output[1] = (negOne * matrix[1]) / det;
    output[2] = (negOne * matrix[2]) / det;
    output[3] = matrix[0] / det;

    return output;
}

FloatS3D MATH::convert2by2StoTmatrix (FloatS3D matrix)
{
	FloatS3D result (2,2,2);
	
  FloatS1D S11 = matrix[0][0];
  FloatS1D S12 = matrix[0][1];
  FloatS1D S21 = matrix[1][0];
  FloatS1D S22 = matrix[1][1];

	FloatS1D DS = UTL_MATH::ComplexMultiply(S11, S22) - UTL_MATH::ComplexMultiply(S21, S12);

	FloatS1D negativeOne (2);
	negativeOne[0] = -1;
	negativeOne[1] = 0;

	FloatS1D one (2);
	one[0] = 1;
	one[1] = 0;

	//[0][1] = 21

  FloatS1D T11 = UTL_MATH::ComplexDivide(UTL_MATH::ComplexMultiply(negativeOne, DS), S21);
  FloatS1D T12 = UTL_MATH::ComplexDivide(S11, S21);
  FloatS1D T21 = UTL_MATH::ComplexDivide(UTL_MATH::ComplexMultiply(negativeOne, S22), S21);
  FloatS1D T22 = UTL_MATH::ComplexDivide(one, S21);

  result[0][0] = T11;
	result[0][1] = T12;
  result[1][0] = T21;
	result[1][1] = T22;

	return result;

}

SimpleMatrix MATH::convert2by2StoTMatrix (const SimpleMatrix &matrix)
{
    auto ds = matrix[0] * matrix[3] - matrix[2] * matrix[1];
    std::array<std::complex<double>, 4> tParams;1.0 / matrix[2];

    const auto negOne = std::complex<double>(-1.0, 0.0);

    tParams[0] = (negOne * ds) / matrix[2];
    tParams[1] = matrix[0] / matrix[2];
    tParams[2] = (negOne * matrix[3]) / matrix[2];
    tParams[3] = 1.0 / matrix[2];

    return tParams;
}

FloatS3D MATH::convert2by2TtoSmatrix (FloatS3D matrix)
{
	FloatS3D result (2,2,2);
	
  FloatS1D T11 = matrix[0][0];
  FloatS1D T12 = matrix[0][1];
  FloatS1D T21 = matrix[1][0];
  FloatS1D T22 = matrix[1][1];

  FloatS1D DT = UTL_MATH::ComplexMultiply(T11, T22) - UTL_MATH::ComplexMultiply(T21, T12);

	FloatS1D negativeOne (2);
	negativeOne[0] = -1;
	negativeOne[1] = 0;

	FloatS1D one (2);
	one[0] = 1;
	one[1] = 0;

  FloatS1D S11 = UTL_MATH::ComplexDivide(T12, T22);
  FloatS1D S12 = UTL_MATH::ComplexDivide(DT, T22);
  FloatS1D S21 = UTL_MATH::ComplexDivide(one, T22);
  FloatS1D S22 = UTL_MATH::ComplexDivide(UTL_MATH::ComplexMultiply(negativeOne, T21), T22);

  result[0][0] = S11;
  result[0][1] = S12;
  result[1][0] = S21;
	result[1][1] = S22;

	return result;

}

SimpleMatrix MATH::convert2by2TtoSMatrix (const SimpleMatrix &matrix)
{
    auto dt = matrix[0] * matrix[3] - matrix[2] * matrix[1];
    std::array<std::complex<double>, 4> sParams;

    const auto negOne = std::complex<double>(-1.0, 0.0);
    const auto one = std::complex<double>(1.0, 0.0);

    sParams[0] = matrix[1] / matrix[3];
    sParams[1] = dt / matrix[3];
    sParams[2] = one / matrix[3];
    sParams[3] = (negOne * matrix[2]) / matrix[3];

    return sParams;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Private members
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MATH::Interpolation()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double MATH::Interpolation(double* frequencies, double* factors, unsigned short num_factors, double frequency, double factor, double low, double high)
{
	if (num_factors > 0 && frequencies && frequency >= frequencies[0] && frequency >= low && frequency <= frequencies[num_factors-1] && frequency <= high)
	{
		unsigned short n;
		for (n = 0 ; n < num_factors ; n++)
			if (frequencies[n] >= frequency)
				break;
		if (n == 0)
			n++;
        if(factors){
            double factor1 = factor / pow(10.0, factors[n-1] / 20.0);
            double factor2 = factor / pow(10.0, factors[n] / 20.0);
            factor = factor1 + (factor2 - factor1) / (frequencies[n] - frequencies[n-1]) * (frequency - frequencies[n-1]);
		}
	}
	return factor;
}



void  MATH::ApplyModCalFactors( FloatS1D& iArray, FloatS1D& qArray,   FloatS1D calArray, const double sampleRate)
{
  // _debug = true;
if(_debug)  std::cout<<"MATH::ApplyModCalFactors. Entering  ApplyModCal." <<std::endl; 

UnsignedS numSamples = iArray.GetSize();

if(_debug)  std::cout<<"MATH::ApplyModCalFactors. iArray numSamples: " << iArray.GetSize() << std::endl;
if(_debug)  std::cout<<"MATH::ApplyModCalFactors. qArray numSamples: " << qArray.GetSize() << std::endl;

UnsignedS numTones = calArray.GetSize()/6;   //6 calfactor per tone including tone
if(_debug)  std::cout<<"Num of Tones: " << numTones << std::endl;
FloatS1D toneArray(numTones);
FloatS1D iOffsetArray(numTones);
FloatS1D qOffsetArray(numTones);
FloatS1D iGainArray(numTones);
FloatS1D qGainArray(numTones);
FloatS1D phaseArray(numTones);

   //parse the cal array
   VP.Pick(calArray,0,6,toneArray,0,1,numTones);
   VP.Pick(calArray,1,6,iOffsetArray,0,1,numTones);
   VP.Pick(calArray,2,6,qOffsetArray,0,1,numTones);
   VP.Pick(calArray,3,6,iGainArray,0,1,numTones);
   VP.Pick(calArray,4,6,qGainArray,0,1,numTones);
   VP.Pick(calArray,5,6,phaseArray,0,1,numTones);


   if(_debug)  
   {
      for (int i =0; i < numTones; ++ i) 
      {
         std::cout<<"MATH::ApplyModCalFactors. Tone: " << toneArray[i]   << "\tiOffset: " << iOffsetArray[i]    <<"\tqOffset: " << qOffsetArray[i]  << "\tiGain: " << iGainArray[i]   << "\tqGain: "<< qGainArray[i] <<"\tPhase: " << phaseArray[i] <<std::endl;
      }
   }

    if(_debug)  std::cout<<"MATH::ApplyModCalFactors.  Before apply I Offset: " << UTL::MATH.Average(iArray)  <<std::endl; 
    if(_debug)  std::cout<<"MATH::ApplyModCalFactors.  Before apply Q Offset: " << UTL::MATH.Average(qArray)  <<std::endl; 
    if(_debug)  std::cout<<"MATH::ApplyModCalFactors.  Before apply I max-min: " << UTL::MATH.Max(iArray) - UTL::MATH.Min(iArray)  <<std::endl; 
    if(_debug)  std::cout<<"MATH::ApplyModCalFactors.  Before apply Q max-min: " << UTL::MATH.Max(qArray) - UTL::MATH.Min(qArray)  <<std::endl; 

   long tone1BinNumber;
   long tone2BinNumber;
   FloatS1D tempPhaseArray;
   FloatS1D interPhaseArray(numSamples);
   FloatS1D tempiGainArray;
   FloatS1D interIGainArray(numSamples);
   FloatS1D tempqGainArray;
   FloatS1D interQGainArray(numSamples);


   FloatS1D tempIOffsetArray;
   FloatS1D interIOffsetArray(numSamples);
   FloatS1D tempQOffsetArray;
   FloatS1D interQOffsetArray(numSamples);

   //initalize arrays
   interPhaseArray =0;
   interIGainArray = 1;
   interQGainArray = 1;
   interIOffsetArray =0;
   //interQOffsetArray;


   //interpolate the complete phase and gain arrays
   IntS start=0;
   for (IntS x=0;x < numTones - 1; ++x ) 
   {  
      //do not process tones outside the nyquist
      if ((toneArray[x] > sampleRate/2))
         continue;


      tone1BinNumber =RFS::MATH::Bin(numSamples, sampleRate,toneArray[x], 0);

      if (toneArray[x+1] > sampleRate/2) 
         tone2BinNumber =RFS::MATH::Bin(numSamples*2, sampleRate,toneArray[x+1], 0);
      else
         tone2BinNumber =RFS::MATH::Bin(numSamples, sampleRate,toneArray[x+1], 0);

      //if not valid bins return no action
      if (tone1BinNumber == tone2BinNumber)  return;
      
      if(_debug)  
         std::cout<<"MATH::ApplyModCalFactors. Tone 1: " <<  toneArray[x]  <<"\tTone1 Bin: "<<tone1BinNumber <<"\tTone 2: " << toneArray[x+1]   <<"\tTone2 Bin: "<<tone2BinNumber<<std::endl;

      if (tone1BinNumber >= tone2BinNumber)
      {
          tone2BinNumber = tone1BinNumber + tone2BinNumber;
      }

      tempPhaseArray = UTL::MATH.GenerateRamp(tone2BinNumber - tone1BinNumber,FloatS(phaseArray[x]),FloatS(phaseArray[x+1]));
      tempiGainArray  = UTL::MATH.GenerateRamp(tone2BinNumber - tone1BinNumber,FloatS(iGainArray[x]),FloatS(iGainArray[x+1]));
      tempqGainArray  = UTL::MATH.GenerateRamp(tone2BinNumber - tone1BinNumber,FloatS(qGainArray[x]),FloatS(qGainArray[x+1]));

      //put these values in the correct segment of phaseArray 
      VP.Pick(tempPhaseArray,0,1,interPhaseArray  ,start,1,tempPhaseArray.GetSize()); 
      VP.Pick(tempiGainArray,0,1,interIGainArray  ,start,1,tempiGainArray.GetSize()); 
      VP.Pick(tempqGainArray,0,1,interQGainArray  ,start,1,tempqGainArray.GetSize()); 

      start= start + tempiGainArray.GetSize();

   }//for x

   if(_debug)  
      for (IntS x=0;x < interIGainArray.GetSize(); ++x ) 
         std::cout<<"MATH::ApplyModCalFactors. Bin: " << x  <<  "\tIPhaseArray : " <<  interPhaseArray[x] << "\tIGainArray: " <<interIGainArray[x] << "\tQGainArray: " <<interQGainArray[x] << std::endl;

     interPhaseArray.Resize(int (numSamples/2));
     interIGainArray.Resize(int (numSamples/2));
     interQGainArray.Resize(int (numSamples/2));

    FloatS1D interIPhaseArray = interPhaseArray;
    FloatS1D interQPhaseArray = interPhaseArray; //used to set size of FloatS1D
    interQPhaseArray = 0.0; //set all values to zero


    FloatS1D iCosArray = UTL::MATH.Cos(interIPhaseArray);
    FloatS1D iSinArray = UTL::MATH.Sin(interIPhaseArray);
    FloatS1D qCosArray = UTL::MATH.Cos(interQPhaseArray);
    FloatS1D qSinArray = UTL::MATH.Sin(interQPhaseArray);


    //Apply the gain.
    iCosArray = interIGainArray * iCosArray;
    iSinArray = interIGainArray * iSinArray;
    qCosArray = interQGainArray * qCosArray;
    qSinArray = interQGainArray * qSinArray;


    //Apply the Phase  
    FloatS1D iCplxArray(numSamples);
    FloatS1D qCplxArray(numSamples);
    VP.Pick(iCosArray, 0, 1, iCplxArray, 0, 2, int( numSamples/2));
    VP.Pick(iSinArray, 0, 1, iCplxArray, 1, 2, int( numSamples/2));

    VP.Pick(qCosArray, 0, 1, qCplxArray, 0, 2, int( numSamples/2));
    VP.Pick(qSinArray, 0, 1, qCplxArray, 1, 2, int( numSamples/2)); 
   
    FloatS1D inIArray1(numSamples+1);
    FloatS1D inQArray1(numSamples+1);

    inIArray1 = UTL::MATH.FFT(iArray);
    inQArray1 = UTL::MATH.FFT(qArray);
    
    FloatS dcINyquist;
    FloatS dcQNyquist;
    dcINyquist = inIArray1[0];
    dcQNyquist = inQArray1[0];

    inIArray1 = UTL::MATH.ComplexMultiply(inIArray1, iCplxArray);
    inQArray1 = UTL::MATH.ComplexMultiply(inQArray1, qCplxArray);

    inIArray1[0] = dcINyquist;
    inQArray1[0] = dcQNyquist;

    iArray = UTL::MATH.InverseFFT(inIArray1);
    qArray = UTL::MATH.InverseFFT(inQArray1);
    //Phase Done


    //Apply Offset
  // iArray  += iOffsetArray[0];
//qArray  += qOffsetArray[0];


   if(_debug)
   {
    std::cout<<"MATH::Apply Mod calFactoes.Iarray Max:  " << UTL::MATH.Max(iArray)<< std::endl;
    std::cout<<"MATH::Apply Mod calFactoes.Iarray Min:  " << UTL::MATH.Min(iArray)<< std::endl;
    std::cout<<"MATH::Apply Mod calFactoes.Qarray Max:  " << UTL::MATH.Max(qArray)<< std::endl;
    std::cout<<"MATH::Apply Mod calFactoes.Qarray Min:  " << UTL::MATH.Min(qArray)<< std::endl;
   }


    //check overrange of DAC 
     FloatS maxVal = 1.0; 
     if (UTL::MATH.Max(iArray)  > maxVal)
     {
        maxVal = UTL::MATH.Max(iArray);
        std::cout<<"MATH::Apply Mod calFactoes.Iarray Max: " << maxVal<< std::endl;
     }
     if (UTL::MATH.Max(qArray)  > maxVal)
     {
        maxVal = UTL::MATH.Max(qArray);
        std::cout<<"MATH::Apply Mod calFactoes.Qarray Max: " << maxVal<< std::endl;
     }
     if (UTL::MATH.Min(iArray)  < -maxVal)
     {
        maxVal = -UTL::MATH.Min(iArray);
        std::cout<<"MATH::Apply Mod calFactoes.Iarray Min: " << maxVal<< std::endl;
     }
     if (UTL::MATH.Min(qArray)  < -maxVal)
     {
        maxVal = -UTL::MATH.Min(qArray);
        std::cout<<"MATH::Apply Mod calFactoes.Qarray Min: " << maxVal<< std::endl;
     }



     if (maxVal > 1) 
     {  
        iArray = iArray/(maxVal + 0.000001);
        qArray = qArray/(maxVal + 0.000001);
        std::cout<<"MATH::Apply Mod calFactoes. WaveForm OverRange. Limiting to +/-1V Peak." <<std::endl;
     }

    if(_debug)  
       std::cout<<"MATH::ApplyModCalFactors. After I Offset: " << UTL::MATH.Average(iArray)  <<std::endl; 
    if(_debug)  
       std::cout<<"MATH::ApplyModCalFactors. After Q Offset: " << UTL::MATH.Average(qArray)  <<std::endl; 
    if(_debug)  
       std::cout<<"MATH::ApplyModCalFactors. After I max-min: " << UTL::MATH.Max(iArray) - UTL::MATH.Min(iArray)  <<std::endl; 
    if(_debug)  
       std::cout<<"MATH::ApplyModCalFactors. After Q max-min: " << UTL::MATH.Max(qArray) - UTL::MATH.Min(qArray)  <<std::endl; 

}//Apply mod Calfactors


// Compute min, max, RMS, standard deviation, and complex average on the a complex array.
// (The phase is ignored, except for cplxAvg, hence the "mag" prefixes.)
// magMean is the magnitude of the average of the real and the average if the imag, not
// the average of the magnitude.
// Mean vs RMS:  Imagine the points bounce back and forth between (a, a) and (-a, -a).
// For a large (or even) number of points cplxAvg will be (0, 0) and magMean will be 0.
// The magintude of any given vector is sqrt(2)*a, which is what magRMS reports.
// Unit test in /vobs/idrivers/rf/reddragon/unit_test/ReddragonEUT/TestReddragonLibEUT.cpp
// Assuming a complex DDC to 0Hz, the cplxAvg and magMean are the CW signal of interest,
// RMS is the signal + noise, and the standard deviation is the noise --> a cheap SNR.
// (Note that this SNR does not decrease as # samples increase, it just has higher confidence.)
// Min and Max check for outliers.
// This function makes one pass through the samples and does not call sqrt() inside the loop.
void MATH::CplxStatsMag(
    const UTL::FloatM1D& cplxArr,
    UTL::FloatM1D& cplxAvg,         // size 2
    UTL::FloatM& magMean,
    UTL::FloatM& magMin,
    UTL::FloatM& magMax,
    UTL::FloatM& magRMS,
    UTL::FloatM& magStdDev)
{
    const int sz1 = cplxArr.GetSize(1);
    const int sz  = sz1/2;
    if (sz1 - sz*2) {
        // Odd array length - Not possible for "complex" array.
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Complex array length cannot be odd", UTL_VOID, NO_SITES, cplxArr, __FILE__, __LINE__);
        return;
    }
    if (!sz) {
        // Zero array length -> divide by 0
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Complex array length 0", UTL_VOID, NO_SITES, cplxArr, __FILE__, __LINE__);
        return;
    }

    bool needCplxAvg(UTL::UTL_VOID != cplxAvg);
    bool needMean(   UTL::UTL_VOID != magMean);
    bool needStdDev( UTL::UTL_VOID != magStdDev);

    const Sites mysites(ActiveSites);
    for (SiteIter sss(mysites.Begin()); !sss.End(); ++sss) {
        double m2_min( std::numeric_limits<double>::infinity());
        double m2_max(-std::numeric_limits<double>::infinity());
        double m2_acc(0);
        double r_acc(0);
        double i_acc(0);
        const double *ppp(0);
        const double *stop(0);
        const UTL::FloatS1D& cplxSite = cplxArr[*sss];
        cplxSite.GetPointers(ppp, stop);
        while (ppp != stop) {
            double r_, i_, m2_;
            r_ = *ppp++;
            r_acc += r_;
            i_ = *ppp++;
            i_acc += i_;
            m2_ = r_*r_+i_*i_;
            m2_acc += m2_;
            if (m2_ < m2_min) m2_min = m2_;
            if (m2_ > m2_max) m2_max = m2_;
        }
        if (UTL::UTL_VOID != magMin) magMin[*sss] = sqrt(m2_min);
        if (UTL::UTL_VOID != magMax) magMax[*sss] = sqrt(m2_max);
        m2_acc /= sz;
        if (UTL::UTL_VOID != magRMS) magRMS[*sss] = sqrt(m2_acc);

        if (needCplxAvg || needMean || needStdDev) {
            r_acc /= sz;
            i_acc /= sz;
            if (needCplxAvg) { cplxAvg[*sss][0] = r_acc; cplxAvg[*sss][1] = i_acc; }
            double mag = sqrt(r_acc*r_acc + i_acc*i_acc);
            if (needMean)   magMean[*sss]   = mag;
            if (needStdDev) magStdDev[*sss] = sqrt(m2_acc-mag*mag);
        }
    } // for (SiteIter)
}

SimpleMatrix MATH::deembedS2p(const SimpleMatrix &port1Network, const SimpleMatrix &dutMeasured, const SimpleMatrix &port2Network)
{
    auto uCalp1 = inverse2by2Matrix(convert2by2StoTMatrix(port1Network));
    auto uCalp2 = inverse2by2Matrix(convert2by2StoTMatrix(port2Network));

    auto gammaTotal = convert2by2StoTMatrix(dutMeasured);

    auto resultMatrixFromUcal = multiply2by2Matrix(multiply2by2Matrix(uCalp1, gammaTotal), uCalp2);
    return convert2by2TtoSMatrix(resultMatrixFromUcal);
}
