/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/


#include "rfnh.h"
#include "rfnh_data.h"

// envision
#include "fftw/mathConstants.h"

using namespace std;
using namespace FFTW_NS;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// LOCAL STORAGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// storage for hann window
static double* RFNHHannWindow = NULL;
static unsigned int RFNHHannWindowSize = 0;



double RFNHBlackmanWindow[2][RFNH_FILTER_SAMPLES];


/***************************************************
 * RFNH_MATH::ApplyHannWindow()
 ****************************************************/
void RFNH_MATH::ApplyHannWindow(unsigned int size, const bool complex, double* data, const bool dump)
{
	// build window if needed
	if (RFNHHannWindowSize != size)
	{
		if (RFNHHannWindow != NULL)
			delete [] RFNHHannWindow;
		RFNHHannWindow = new double[size]();
		double power_scale = 0.0;
		double arg = 2.0 * MLIB_PI / (double)size;
		for(unsigned int i = 0 ; i < size ; i++)
		{
			RFNHHannWindow[i] = 0.5 - 0.5 * cos(arg * (double)i);
			power_scale += RFNHHannWindow[i] * RFNHHannWindow[i];
		}
		power_scale = sqrt((double)size / power_scale);
		for(unsigned int i = 0 ; i < size ; i++)
			RFNHHannWindow[i] *= power_scale;
		RFNH_MATH::ArrayDump("HANN", size, RFNHHannWindow);
	}

	// apply it
	for (unsigned int i = 0 ; i < size ; i++)
		data[i] *= RFNHHannWindow[i / (complex ? 2 : 1)];
	RFNH_MATH::ArrayDump("TD:HAN", size, data);
}

/***************************************************
 * RFNH_MATH::ArrayDump()
 ****************************************************/
void RFNH_MATH::ArrayDump(const char* name, const unsigned int samples, double* data)
{
	double array_min = +1e20;
	double array_max = -1e20;
	for (unsigned int i = 0 ; i < samples ; i++)
	{
		if (data[i] < array_min)
			array_min = data[i];
		if (data[i] > array_max)
			array_max = data[i];
	}
	logStatus("IN:: ArrayDump: %s[%ld]=%.6f/%.6f [%.6f %.6f %.6f...%.6f %.6f %.6f]\n", 
		  name, samples, array_min, array_max, data[0], data[1], data[2], data[samples-3], data[samples-2], data[samples-1]);
}

void RFNH_MATH::ArrayDump(const char* name, const unsigned int samples, vector<double>& data)
{
	double array_min = +1e20;
	double array_max = -1e20;
	for (unsigned int i = 0 ; i < samples ; i++)
	{
		if (data[i] < array_min)
			array_min = data[i];
		if (data[i] > array_max)
			array_max = data[i];
	}
	logStatus("IN:: ArrayDump: %s[%ld]=%.6f/%.6f [%.6f %.6f %.6f...%.6f %.6f %.6f]\n", 
		  name, samples, array_min, array_max, data[0], data[1], data[2], data[samples-3], data[samples-2], data[samples-1]);
}

/***************************************************
 * RFNH_MATH::Bin()
 ****************************************************/
signed int RFNH_MATH::Bin(const unsigned int samples, const double rate, const double if_frequency, const double lo_frequency)
{
    if(0.0 == rate)
        return 0;
        
    if(0 == samples)
        return 0;
        
	double frequency = if_frequency - lo_frequency;
    if(0 == frequency)
        return 0;

	double alias = fmod(fabs(frequency), rate / 2.0);
	signed int bin = (signed int)(alias / (rate / samples));
//	return (((signed int)alias % 2 == 0) ? bin : (signed int)samples / 2 - bin) * (short)(frequency / fabs(frequency));
	return (((signed int)alias % 2 == 0) ? bin : (signed int)samples / 2 - bin);    //Bin should never be negative
}

/***************************************************
 * RFNH_MATH::FFT()
 ****************************************************/
void RFNH_MATH::FFT(const bool power, const bool complex, const unsigned int td_size, double* td_data, const unsigned int fd_size, double* fd_data, const bool dump)
{
	// perform fft
	if (!complex)
		if (!power)
			RFFT(td_data, fd_data, td_size);
		else
			Pwrfft(td_size, false, td_data, fd_data);
	else
		if (!power)
			CFFT(td_data, fd_data, td_size);
		else
			cPwrfft(td_size, false, td_data, fd_data);
	RFNH_MATH::ArrayDump("FD:FFT", fd_size, fd_data);
}

#ifdef BOB //Not needed in NH
/***************************************************
 * RFNH_MATH::ResequenceData()
 ****************************************************/
void RFNH_MATH::ResequenceData(const unsigned int size, const unsigned int modulo, double* data, const bool dump)
{
	// reszequence data
	double t_data[size];
	t_data[0] = data[0];
	for (unsigned int i = 1 ; i < size ; i++)
		t_data[i] = data[((uint64_t)i * (uint64_t)modulo) % (uint64_t)size];
	for (unsigned int i = 1 ; i < size ; i++)
		data[i] = t_data[i];
	RFNH_MATH::ArrayDump("TD:RES", size, data);
}

/***************************************************
 * RFNH_MATH::ResequencingModulo()
 ****************************************************/
unsigned int RFNH_MATH::ResequencingModulo(const double rate, const double max_rate, const unsigned int samples, const bool complex)
{
	// check for undersampling
	if (rate > max_rate && !complex)
	{
		unsigned short undersampling_factor = RFNH_UNDERSAMPLING_FACTOR(rate);
		for (unsigned int step = 1 ; step <= ((undersampling_factor - 1) * samples + 1) ; step += samples)
			if (step % undersampling_factor == 0)
				return (step / undersampling_factor);
	}

	// default
	return 1;
}
#endif
/***************************************************
 * RFNH_MATH::TimeDomainFilter()
 ****************************************************/
void RFNH_MATH::TimeDomainFilter (FACTOR_TYPE* factors, double rate, double low_frequency, double high_frequency, double* data)

{
	// define # of taps
	unsigned short taps = RFNH_FILTER_SAMPLES;

	// calculate the fourier frequency
	double fourier_frequency = rate / (double)taps;

	// build filter
	fftw_complex t_data1[taps];
	t_data1[0].re = 1.0;
	t_data1[0].im = 0.0;
	t_data1[taps/2].re = 1.0;
	t_data1[taps/2].im = 0.0;
	for (unsigned short i = 1 ; i < (taps / 2) ; i++)
	{
		t_data1[i].re = FilterLoop(factors, i * fourier_frequency, low_frequency, high_frequency, 1.0, true);
		t_data1[i].im = 0.0;
		t_data1[taps-i].re = t_data1[i].re;
		t_data1[taps-i].im = -t_data1[i].im;
	}
	fftw_plan plan = fftw_create_plan(taps, FFTW_BACKWARD, FFTW_ESTIMATE);
	fftw_complex t_data2[taps];
	fftw_one(plan, t_data1, t_data2);
	fftw_destroy_plan(plan);
	double t_data3[RFNH_FILTER_SAMPLES];
	for (unsigned short i = 0 ; i < taps ; i++)
		t_data3[i] = t_data2[i].re / (double)taps;
	ArrayShift(taps, -1 * (signed int)taps / 2, t_data3, t_data3);      
	ArrayMultiply(RFNH_FILTER_SAMPLES, RFNHBlackmanWindow[0], t_data3, data);
}

/***************************************************
 * RFNH_MATH::TimeDomainFilter()
 ****************************************************/
void RFNH_MATH::TimeDomainFilter (FACTOR_TYPE* factors, double rate, double low_frequency, double high_frequency, double ddc_lo_freq, double dig_if_freq, double* data)

{
	// define # of taps
	unsigned short taps = RFNH_FILTER_SAMPLES / 2;

	// calculate the fourier frequency
	double fourier_frequency = rate / (double)taps;

	// build filter
	fftw_complex t_data1[taps];
	t_data1[0].re = FilterLoop(factors, ddc_lo_freq, low_frequency, high_frequency, 2.0, true);
	t_data1[0].im = 0.0;
	t_data1[taps/2].re = 1.0;
	t_data1[taps/2].im = 0.0;
	for (unsigned short i = 1 ; i < (taps / 2) ; i++)
	{
		t_data1[i].re = FilterLoop(factors, ddc_lo_freq + i*fourier_frequency, low_frequency, high_frequency, 1.0, true);
		t_data1[i].im = 0.0;
		t_data1[taps/2+i].re = FilterLoop(factors, ddc_lo_freq - (taps/2-i)*fourier_frequency, low_frequency, high_frequency, 1.0, true);
		t_data1[taps/2+i].im = 0.0;
	}
	fftw_plan plan = fftw_create_plan(taps, FFTW_BACKWARD, FFTW_ESTIMATE);
	fftw_complex t_data2[taps];
	fftw_one(plan, t_data1, t_data2);
	fftw_destroy_plan(plan);
	double t_data3[RFNH_FILTER_SAMPLES];
	for (unsigned short i = 0 ; i < taps ; i++)
	{
		t_data3[2*i] = t_data2[i].re / (double)taps;
		t_data3[2*i+1] = t_data2[i].im / (double)taps;
	}
	ArrayShift(2 * taps, -2 * (signed int)taps / 2, t_data3, t_data3);      
	double t_data4[RFNH_FILTER_SAMPLES];
	ZeroPack(taps, 1, RFNHBlackmanWindow[1], t_data4);
	if (dig_if_freq != 0.0)
	{
		double f_harm = dig_if_freq / fourier_frequency;
		double two_pi_f_harm_samples = 2.0 * MLIB_PI * f_harm / ((double)RFNH_FILTER_SAMPLES / 2.0);
		double t_data5[RFNH_FILTER_SAMPLES];
		for (unsigned short i = 0; i < (RFNH_FILTER_SAMPLES / 2) ; i++)
		{
			double cos_lo = cosl(two_pi_f_harm_samples * (double)i);
			double sin_lo = sin(two_pi_f_harm_samples * (double)i);
			t_data5[2*i] = t_data3[2*i] * cos_lo - t_data3[2*i+1] * sin_lo;
			t_data5[2*i+1] = t_data3[2*i] * sin_lo + t_data3[2*i+1] * cos_lo;
		}
		ComplexMultiply (RFNH_FILTER_SAMPLES, t_data4, t_data5, data);  
	}
	else
		ComplexMultiply	(RFNH_FILTER_SAMPLES, t_data4, t_data3, data);  
}

/***************************************************
 * RFNH_MATH::FilterLoop()
 ****************************************************/
double RFNH_MATH::FilterLoop(FACTOR_TYPE* factors, double frequency, double low, double high, double factor, bool magnitude)
{
	if (frequency >= factors[0] && frequency >= low && frequency <= high)
	{
		double p1 = 0.0, p2 = 0.0, p3 = 0.0, f1 = 0.0, f2 = 0.0;
		for (unsigned short i = 0 ; i < 256 ; i += 2)
		{
			double new_factor = pow(10.0, factors[i+1] / (magnitude ? 20.0 : 10.0));
			if (factors[i] == frequency)
				return factor / new_factor;
			else if (factors[i] < frequency)
			{
				p1 = factor / new_factor;
				f1 = factors[i];
			}
			else if (factors[i] > frequency)
			{
				p2 = factor / new_factor;
				f2 = factors[i];
			}
			if (f1 > 0.0 && f2 > 0.0)
				return p1 + (p2 - p1) / (f2 - f1) * (frequency - f1);
		}
	}
	return factor;
}

