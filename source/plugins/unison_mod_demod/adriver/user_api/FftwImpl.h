 
#pragma once
#include "FftInterface.h"
#include <stdio.h>


namespace UTL {
    namespace APPS {
        class wFft: public FftInterface
        {
	
	public:
		wFft() ;
		virtual ~wFft();
	
	
		void Fft(const double *from, double *to, unsigned long size);
		void Fft(const std::complex<double> *from, std::complex<double> *to, unsigned long size);
		void Fft(const std:: vector<std::complex<double> > &from, std::vector<std::complex<double> > &to);

	
		void InverseFft(const double *from, double *to, unsigned long size);
		void InverseFft(const std::complex<double> *from, std::complex<double> *to, unsigned long size);
        void InverseFft(const std::vector<std::complex<double> > &from, std::vector<std::complex<double> > &to);

	
		void ScaledFft(const double *from, double *to, unsigned long size);
		void ScaledFft(const std::complex<double> *from, std::complex<double> *to, unsigned long size) ;
		void ScaledFft(const std:: vector<std::complex<double> > &from, std::vector<std::complex<double> > &to);

	
	
		void MagFft(const double *from, double *to, unsigned long size);
		void PowerFft(const double *from, double *to, unsigned long size);
	
		void PowerFftComplex(const double *from, double *to, unsigned long size); //Hmmmm....
		void PowerFftComplex(const std::vector<std::complex<double> > &from, std::vector<double>&to);
		
		void Cleanup();
		
		
		
		
		//Adding these for the MKL experiments
		void Fft(const float *in, float *out, const int N);
		void ComplexFft(const float *in, float *out, const int N);
 
		void InverseComplexFft(const float *in, float *out, const int N);	
		void InverseFft(const float *in, float *out, const int N);
	
        };

    }; // namespace APPS
};     // namespace UTL
