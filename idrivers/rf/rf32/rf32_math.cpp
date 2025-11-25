//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_math.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2012-03-30 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "rf32.h"
#include "rf32_math.h"

// envision
#include "fftw/mathConstants.h"

using namespace std;
using namespace FFTW_NS;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// LOCAL STORAGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// storage for hann window
static double* RF32HannWindow = NULL;
static unsigned int RF32HannWindowSize = 0;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern double RF32BlackmanWindow[2][RF32_FILTER_SAMPLES];


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MATH::ApplyHannWindow()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MATH::ApplyHannWindow(const unsigned int size, const bool bcomplex, FloatM1D& data)
{
	// build window if needed
	if (RF32HannWindowSize != size)
	{
		if (RF32HannWindow)
			delete [] RF32HannWindow;
		RF32HannWindow = new double[size];
		double power_scale = 0.0;
		double arg = 2.0 * MLIB_PI / (double)size;
		for(unsigned int i = 0 ; i < size ; ++i)
		{
			RF32HannWindow[i] = 0.5 - 0.5 * cos(arg * (double)i);
			power_scale += RF32HannWindow[i] * RF32HannWindow[i];
		}
		power_scale = sqrt((double)size / power_scale);
		for(unsigned int i = 0 ; i < size ; ++i)
			RF32HannWindow[i] *= power_scale;
		if (RF32DebugActive) RF32_MATH::ArrayDump("HANN", size, RF32HannWindow);
	}

	// apply it
	unsigned int complex_factor = bcomplex ? 2 : 1;
	for (unsigned int i = 0 ; i < size ; ++i)
		data.SetValue(i, data[i] * RF32HannWindow[i / complex_factor]);
	if (RF32DebugActive) RF32_MATH::ArrayDump("TD:HAN", data);
}

void RF32_MATH::ApplyHannWindow(const unsigned int size, const bool bcomplex, FloatM2D& data)
{
	// build window if needed
	if (RF32HannWindowSize != size)
	{
		if (RF32HannWindow)
			delete [] RF32HannWindow;
		RF32HannWindow = new double[size];
		double power_scale = 0.0;
		double arg = 2.0 * MLIB_PI / (double)size;
		for(unsigned int i = 0 ; i < size ; ++i)
		{
			RF32HannWindow[i] = 0.5 - 0.5 * cos(arg * (double)i);
			power_scale += RF32HannWindow[i] * RF32HannWindow[i];
		}
		power_scale = sqrt((double)size / power_scale);
		for(unsigned int i = 0 ; i < size ; ++i)
			RF32HannWindow[i] *= power_scale;
		if (RF32DebugActive) RF32_MATH::ArrayDump("HANN", size, RF32HannWindow);
	}

	// apply it
	unsigned int complex_factor = bcomplex ? 2 : 1;
	for (unsigned int i = 0 ; i < size ; ++i)
		data.SetValue(0, i, data[0][i] * RF32HannWindow[i / complex_factor]);
	if (RF32DebugActive) RF32_MATH::ArrayDump("TD:HAN", data[0]);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MATH::ArrayDump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MATH::ArrayDump(const char* name, const unsigned int samples, double* data)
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
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "%s[%ld]=%.6f/%.6f [%.6f %.6f %.6f...%.6f %.6f %.6f]\n", name, samples, array_min, array_max, data[0], data[1], data[2], data[samples-3], data[samples-2], data[samples-1]);
}

void RF32_MATH::ArrayDump(const char* name, const unsigned int samples, int* data)
{
	int array_min = 0x7FFFFFFF;
	int array_max = 0x80000000;
	for (unsigned int i = 0 ; i < samples ; i++)
	{
		if (data[i] < array_min)
			array_min = data[i];
		if (data[i] > array_max)
			array_max = data[i];
	}
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "%s[%ld]=%ld/%ld [%ld %ld %ld...%ld %ld %ld]\n", name, samples, array_min, array_max, data[0], data[1], data[2], data[samples-3], data[samples-2], data[samples-1]);
}

void RF32_MATH::ArrayDump(const char* name, const unsigned int samples, vector<double>& data)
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
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "%s[%ld]=%.6f/%.6f [%.6f %.6f %.6f...%.6f %.6f %.6f]\n", name, samples, array_min, array_max, data[0], data[1], data[2], data[samples-3], data[samples-2], data[samples-1]);
}

void RF32_MATH::ArrayDump(const char* name, const FloatM1D& data)
{
	unsigned int size = data.GetSize(1);
	for (SiteIter site = ActiveSites.Begin() ; !site.End() ; ++site)
	{
		RF32_DEBUG(RF_DEBUG_INFO, "%s[SITE_%d][%ld]=%.12f/%.12f [%.12f %.12f %.12f...%.12f %.12f %.12f]\n", name, (int)(*site), size, (double)UTL_MATH::Min(data[*site]), (double)UTL_MATH::Max(data[*site]), 
							 (double)data[*site][0], (double)data[*site][1], (double)data[*site][2], (double)data[*site][size-3], (double)data[*site][size-2], (double)data[*site][size-1]);
	}
}

void RF32_MATH::ArrayDump(const char* name, const FloatM2D& data)
{
	unsigned int size = data.GetSize(1);
	unsigned int num_pins = data.GetSize(2);
	for (unsigned short pin_index = 0 ; pin_index < num_pins ; pin_index++)
		for (SiteIter site = ActiveSites.Begin() ; !site.End() ; ++site)
		{
			RF32_DEBUG(RF_DEBUG_INFO, "%s[SITE_%d][%d][%ld]=%.12f/%.12f [%.12f %.12f %.12f...%.12f %.12f %.12f]\n", name, (int)(*site), pin_index, size, (double)UTL_MATH::Min(data[*site][pin_index]), 
								 (double)UTL_MATH::Max(data[*site][pin_index]), (double)data[*site][pin_index][0], (double)data[*site][pin_index][1], (double)data[*site][pin_index][2], 
								 (double)data[*site][pin_index][size-3], (double)data[*site][pin_index][size-2], (double)data[*site][pin_index][size-1]);
		}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MATH::Bin()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
signed int RF32_MATH::Bin(const unsigned int samples, const double rate, const double if_frequency, const double lo_frequency)
{
	double frequency = if_frequency - lo_frequency;
	signed int bin = (signed int)(fmod(fabs(frequency), rate / 2.0) / (rate / samples));
	if ((signed int)(fabs(frequency) / (rate / 2.0)) % 2)
		bin = samples / 2 - bin;
	bin *= (signed int)(frequency / fabs(frequency));
	return bin;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MATH::ComplexAverage()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MATH::ComplexAverage(const unsigned int samples, const double* data, double& real, double& imag)
{
	// calculate real and imaginary
	for (unsigned int i = 0 ; i < samples ; i++)
	{
		real += data[i*2];
		imag += data[i*2+1];
	}
	real /= (double)(samples);
	imag /= (double)(samples);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MATH::DFT()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MATH::DFT(const unsigned int samples, const double* data, const double frequency, const double rate, double& real, double& imag)
{
	// calculate real and imaginary
	double theta = M_PI * 2.0 * frequency / rate;
	double wpreal = cos(theta), wpimag = sin(theta);
	double wreal = 1.0, wimag = 0.0;
	for (unsigned int i = 0 ; i < samples ; i++)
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
// RF32_MATH::FFT()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatM1D RF32_MATH::FFT(const bool power, const bool bcomplex, const FloatM1D& td_data)
{
	ProfilerContext	pc( "NoTest" );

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
// RF32_MATH::FFTSize()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned int RF32_MATH::FFTSize(const unsigned int samples, const bool bcomplex, const bool power)
{
	return samples * (bcomplex ? 2 : 1) / (power ? 2 : 1) + (power && !bcomplex ? 1 : 0);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MATH::PowerAverage()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatM RF32_MATH::PowerAverage(const FloatM1D data, const unsigned int averages, const unsigned short loop)
{
	// storage for power average
	FloatM power_average = 0.0;

	// local storage for fft
	FloatM1D fft(RF32_NOISE_SAMPLES / 2 + 1);

	// calculate pointer to time domain slice
	unsigned int start = loop * averages * RF32_NOISE_SAMPLES;

	// spur power limit
	FloatM spur_power_limit;
	
	// for each average
	for (unsigned int average = 0 ; average < averages ; average++)
	{
		{
			ProfilerContext	pc( "NoTest" );

			// perform power fft (and slice it)
			fft = (RF32_MATH::FFT(true, false, data.Slice(start, start + RF32_NOISE_SAMPLES - 1)) / 2.0).Slice(RF32_NOISE_FIRST_BIN, RF32_NOISE_LAST_BIN);
			if (RF32DebugActive) RF32_MATH::ArrayDump("FD:FFT", fft);
		}

		// calculate power average (only first time)
		if (average == 0)
		{
			ProfilerContext	pc( "NoTest" );

			spur_power_limit = UTL_MATH::Average(fft) + 6.0 * UTL_MATH::RMS(fft);
		}

		// remove spurs
		FloatM spur_count = 1;
		fft.SetValue(RF32_NOISE_LO_OFFSET_INDEX, 0.0);
		for (SiteIter site = ActiveSites.Begin() ; !site.End() ; ++site)
		{
			bool spurs_exist = true;
			while ((spur_count[*site] < RF32_NOISE_SPUR_LIMIT) && spurs_exist)
			{
				unsigned int max_bin = RF32_NOISE_FIRST_BIN;
				for (unsigned int bin = 0 ; bin <= (RF32_NOISE_LAST_BIN-RF32_NOISE_FIRST_BIN) ; ++bin)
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
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "AVERAGE=%d SITE=%d SPURS=%d LIMIT=%f\n", average, *site, (unsigned int)spur_count[*site], (double)spur_power_limit[*site]);
		}


		// add ffts
        //power_average += (UTL_MATH::Sum(fft) / (RF32_NOISE_BANDWIDTH - spur_count));
		{
			ProfilerContext	pc( "NoTest" );

			power_average += (UTL_MATH::Sum(fft) / (RF32_NOISE_BANDWIDTH * ( RF32_NOISE_LAST_BIN-RF32_NOISE_FIRST_BIN +1 - spur_count)));
		}



		// increment pointer to time domain slice
		start += RF32_NOISE_SAMPLES;
	}

	// return power average
	return power_average/averages;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MATH::ResequenceData()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MATH::ResequenceData(const unsigned int modulo, const unsigned int size, FloatM1D& data)
{
	// resequence data
	FloatM1D t_data(size);
	FloatM t_0 = data[0];
	t_data.SetValue(0, data[0]);
	for (unsigned int i = 1 ; i < size ; ++i)
		t_data.SetValue(i, data[((unsigned long long)i * (unsigned long long)modulo) % (unsigned long long)size]);
	data = t_data;
	data.SetValue(0, t_0);
	if (RF32DebugActive) RF32_MATH::ArrayDump("TD:RES", data);
}

void RF32_MATH::ResequenceData(const unsigned int modulo, const unsigned int size, FloatM2D& data, const unsigned short pin_index)
{
	// resequence data
	double* t_data = new double[size];
	double *p_data, *dummy;
	for (SiteIter site = ActiveSites.Begin() ; !site.End() ; ++site)
	{
		FloatS1DRef ref = data[*site][pin_index];
		ref.GetPointers(p_data, dummy); 
		t_data[0] = p_data[0];
		for (unsigned int i = 1 ; i < size ; ++i)
			t_data[i] = p_data[((unsigned long long)i * (unsigned long long)modulo) % (unsigned long long)size];
		for (unsigned int i = 1 ; i < size ; ++i)
			p_data[i] = t_data[i];
	}
	delete [] t_data;
	if (RF32DebugActive) RF32_MATH::ArrayDump("TD:RES", size, p_data);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MATH::ResequencingModulo()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned int RF32_MATH::ResequencingModulo(const double rate, const double max_rate, const unsigned int samples, const bool bcomplex)
{
	// check for undersampling
	if (rate > max_rate && !bcomplex)
	{
		unsigned short undersampling_factor = RF32_MATH::UndersamplingFactor(rate, max_rate);
		for (unsigned int step = 1 ; step <= ((undersampling_factor - 1) * samples + 1) ; step += samples)
			if (step % undersampling_factor == 0)
			{
				if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "RESEQUENCE: FACTOR=%d MODULO=%d\n", undersampling_factor, step/undersampling_factor);
				return (step / undersampling_factor);
	}
	}

	// default
	return 1;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MATH::S1DRef()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double* RF32_MATH::S1DRef(FloatS1DRef data)
{
	double *p_s1d, *dummy;
	data.GetPointers(p_s1d, dummy);
	return p_s1d;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MATH::TimeDomainFilter()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MATH::TimeDomainFilter (double* frequencies, double* factors, unsigned short num_factors, unsigned short zone, double rate, double* data, double low, double high)
{
	// define # of taps
	unsigned short taps = RF32_FILTER_SAMPLES;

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
	double t_data3[RF32_FILTER_SAMPLES];
	for (unsigned short i = 0 ; i < taps ; i++)
		t_data3[i] = t_data2[i].re / (double)taps;
	ArrayShift(taps, -1 * (signed int)taps / 2, t_data3, t_data3);      
	ArrayMultiply(RF32_FILTER_SAMPLES, RF32BlackmanWindow[0], t_data3, data);
}


FloatS3D RF32_MATH::multiply2by2Matrix (FloatS3D matrix1, FloatS3D matrix2)
{
	//2 by 2 matrix of FloatS1D's (which stand for each complex number's pair)
	FloatS3D result (2,2,2);

	result[0][0] = MATH.ComplexMultiply(matrix1[0][0], matrix2[0][0]) + MATH.ComplexMultiply(matrix1[0][1],matrix2[1][0]);
	result[0][1] = MATH.ComplexMultiply(matrix1[0][0], matrix2[0][1]) + MATH.ComplexMultiply(matrix1[0][1],matrix2[1][1]);
	result[1][0] = MATH.ComplexMultiply(matrix1[1][0], matrix2[0][0]) + MATH.ComplexMultiply(matrix1[1][1],matrix2[1][0]);
	result[1][1] = MATH.ComplexMultiply(matrix1[1][0], matrix2[0][1]) + MATH.ComplexMultiply(matrix1[1][1],matrix2[1][1]);

	return result;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MATH::UndersamplingFactor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned short RF32_MATH::UndersamplingFactor(const double rate, const double max_rate)
{
	return ((int)(((int)((rate - 1e-6) / max_rate) + 1) / 2) * 2 + 1);
}

FloatS3D RF32_MATH::inverse2by2Matrix (FloatS3D matrix)
{
	FloatS3D result (2,2,2);

	FloatS1D det = MATH.ComplexMultiply(matrix[0][0], matrix[1][1]) - MATH.ComplexMultiply(matrix[0][1], matrix[1][0]);

	if (det[0] == 0 && det[1] == 0) 
	{
		printf("cannot invert when determinant is 0");
		return UTL_VOID;
	}

	//swap a and d
	FloatS1D temp = matrix[0][0];
	matrix[0][0] = matrix[1][1];
	matrix[1][1] = temp;
	//invert B and C in
	//[A B]
	//[C D]
	matrix[0][1][0] = -1 * matrix[0][1][0];
	matrix[1][0][0] = -1 * matrix[1][0][0];
	matrix[0][1][1] = -1 * matrix[0][1][1];
	matrix[1][0][1] = -1 * matrix[1][0][1];


	result[0][0] = MATH.ComplexDivide(matrix[0][0], det);
	result[0][1] = MATH.ComplexDivide(matrix[0][1], det);
	result[1][0] = MATH.ComplexDivide(matrix[1][0], det);
	result[1][1] = MATH.ComplexDivide(matrix[1][1], det);

	return result;

}

FloatS3D RF32_MATH::convert2by2StoTmatrix (FloatS3D matrix)
{
	FloatS3D result (2,2,2);
	
	FloatS1D DS = MATH.ComplexMultiply(matrix[0][0], matrix[1][1]) - MATH.ComplexMultiply(matrix[0][1], matrix[1][0]);

	FloatS1D negativeOne (2);
	negativeOne[0] = -1;
	negativeOne[1] = 0;

	FloatS1D one (2);
	one[0] = 1;
	one[1] = 0;

	//[0][1] = 21

	result[0][0] = MATH.ComplexDivide(MATH.ComplexMultiply(negativeOne, DS), matrix[0][1]);
	result[0][1] = MATH.ComplexDivide(MATH.ComplexMultiply(negativeOne, matrix[1][1]), matrix[0][1]);
	result[1][0] = MATH.ComplexDivide(matrix[0][0], matrix[0][1]);
	result[1][1] = MATH.ComplexDivide(one, matrix[0][1]);

	return result;

}

FloatS3D RF32_MATH::convert2by2TtoSmatrix (FloatS3D matrix)
{
	FloatS3D result (2,2,2);
	
	FloatS1D DT = MATH.ComplexMultiply(matrix[0][0], matrix[1][1]) - MATH.ComplexMultiply(matrix[0][1], matrix[1][0]);

	FloatS1D negativeOne (2);
	negativeOne[0] = -1;
	negativeOne[1] = 0;

	FloatS1D one (2);
	one[0] = 1;
	one[1] = 0;

	//[0][1] = 21

	result[0][0] = MATH.ComplexDivide(matrix[1][0], matrix[1][1]);
	result[0][1] = MATH.ComplexDivide(one, matrix[1][1]);
	result[1][0] = MATH.ComplexDivide(DT, matrix[1][1]);
	result[1][1] = MATH.ComplexDivide(MATH.ComplexMultiply(negativeOne, matrix[0][1]), matrix[1][1]);

	return result;

}




//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Private members
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MATH::Interpolation()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RF32_MATH::Interpolation(double* frequencies, double* factors, unsigned short num_factors, double frequency, double factor, double low, double high)
{
	if (num_factors > 0 && frequency >= frequencies[0] && frequency >= low && frequency <= frequencies[num_factors-1] && frequency <= high)
	{
		unsigned short n;
		for (n = 0 ; n < num_factors ; n++)
			if (frequencies[n] >= frequency)
				break;
		if (n == 0)
			n++;
		double factor1 = factor / pow(10.0, factors[n-1] / 20.0);
		double factor2 = factor / pow(10.0, factors[n] / 20.0);
		factor = factor1 + (factor2 - factor1) / (frequencies[n] - frequencies[n-1]) * (frequency - frequencies[n-1]);
	}
	return factor;
}
