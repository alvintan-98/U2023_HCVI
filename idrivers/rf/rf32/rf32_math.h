//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_math.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-03-30 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RF32_MATH_H
#define RF32_MATH_H

#include <vector>
#include "FloatVars.h"
#include "UTLRFUserCal.h"

namespace UTL
{
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // class RF32_MATH
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class RF32_MATH
  {
    public:
  
      // constructor
      RF32_MATH() {};

			// apply hann window
			static void ApplyHannWindow(const unsigned int size, const bool bcomplex, FloatM1D& td_data);
			static void ApplyHannWindow(const unsigned int size, const bool bcomplex, FloatM2D& td_data);

			// array dump
			static void ArrayDump(const char* name, const unsigned int size, double* data);
			static void ArrayDump(const char* name, const unsigned int size, std::vector<double>& data);
			static void ArrayDump(const char* name, const unsigned int size, int* data);
			static void ArrayDump(const char* name, const FloatM1D& data);
			static void ArrayDump(const char* name, const FloatM2D& data);

			// calculate bin
			static signed int Bin(const unsigned int samples, const double rate, const double if_frequency, const double lo_frequency);

			// complex average
			static void ComplexAverage(const unsigned int samples, const double* data, double& real, double& imag);

			// perform DFT
			static void DFT(const unsigned int samples, const double* data, const double frequency, const double rate, double& real, double& imag);

			// perform fft
			static FloatM1D FFT(const bool power, const bool bcomplex, const FloatM1D& td_data);

			// FFT size
			static unsigned int FFTSize(const unsigned int samples, const bool bcomplex, const bool power);

			// calculate power average for noise measurements
			static FloatM PowerAverage(const FloatM1D data, const unsigned int averages, const unsigned short loop = 0);

			// resequence data when undersampling
			static void ResequenceData(const unsigned int modulo, const unsigned int size, FloatM1D& td_data);
			static void ResequenceData(const unsigned int modulo, const unsigned int size, FloatM2D& td_data, const unsigned short pin_index = 0);

			// modulo when undersampling
			static unsigned int ResequencingModulo(const double rate, const double max_rate, const unsigned int samples, const bool bcomplex);

			// native pointer to S1D data
			static double* S1DRef(FloatS1DRef data);

			// build FIR filter
			static void TimeDomainFilter(double* frequencies, double* factors, unsigned short num_factors, unsigned short zone, double rate, double* data, double low, double high);

			// matrix operations
			static FloatS3D multiply2by2Matrix (FloatS3D matrix1, FloatS3D matrix2);
			static FloatS3D inverse2by2Matrix (FloatS3D matrix);
			static FloatS3D convert2by2StoTmatrix (FloatS3D matrix);
			static FloatS3D convert2by2TtoSmatrix (FloatS3D matrix);

			// undersampling factor (1,3,5 or 7)
			static unsigned short UndersamplingFactor(const double rate, const double max_rate);

			// main filter loop
			static double Interpolation(double* frequencies, double* factors, unsigned short num_factors, double frequency, double factor, double low, double high);
  };
}

#endif

