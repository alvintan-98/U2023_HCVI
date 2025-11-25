/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#ifndef RFNH_MATH_H
#define RFNH_MATH_H

#include <vector>
#include "UTLRFUserCal.h"

namespace UTL
{
  /********************************************************
   *
   **********************************************************/
  class RFNH_MATH
  {
  public:
    
    // constructor
    RFNH_MATH() {};
    
			// apply hann window
			static void ApplyHannWindow(unsigned int size, const bool complex, double* data, const bool dump = true);

			// array dump
			static void ArrayDump(const char* name, const unsigned int size, double* data);
			static void ArrayDump(const char* name, const unsigned int size, std::vector<double>& data);

			// calculate bin
			static signed int Bin(const unsigned int samples, const double rate, const double if_frequency, const double lo_frequency);

			// perform fft
			static void FFT(const bool power, const bool complex, const unsigned int td_size, double* td_data, const unsigned int fd_size, double* fd_data, const bool dump = true);

#ifdef BOB //Not needed in NH
			// resequence data when undersampling
			static void ResequenceData(const unsigned int size, const unsigned int modulo, double* data, const bool dump = true);

			// modulo when undersampling
			static unsigned int ResequencingModulo(const double rate, const double max_rate, const unsigned int samples, const bool complex);
#endif
			// time domain filter
			static void TimeDomainFilter (FACTOR_TYPE* factors, double rate, double low_frequency, double high_frequency, double* data);
			static void TimeDomainFilter (FACTOR_TYPE* factors, double rate, double low_frequency, double high_frequency, double ddc_lo_freq, double dig_if_freq, double* data);

	  private:

			// main filter loop
			static double FilterLoop(FACTOR_TYPE* factors, double frequency, double low, double high, double factor, bool magnitude);
  };
}

#endif

