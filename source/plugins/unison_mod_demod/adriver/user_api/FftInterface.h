 
#pragma once

#include <complex>
#include <vector>


namespace UTL {
    namespace APPS {

        class FftInterface
        {
        	
        public:
        	FftInterface(){};
        	virtual ~FftInterface(){};
        	
        	virtual void Fft(const double *from, double *to, unsigned long size) = 0;
        	virtual void Fft(const std::complex<double> *from, std::complex<double> *to, unsigned long size) = 0;
         virtual void Fft(const std:: vector<std::complex<double> > &from, std::vector<std::complex<double> > &to) = 0;

        	
        	
        	virtual void InverseFft(const double *from, double *to, unsigned long size) = 0;
        	virtual void InverseFft(const std::complex<double> *from, std::complex<double> *to, unsigned long size) = 0;
        	virtual void InverseFft(const std:: vector<std::complex<double> > &from, std::vector<std::complex<double> > &to) = 0;
        	
        	
        	virtual void ScaledFft(const double *from, double *to, unsigned long size) = 0;
        	virtual void ScaledFft(const std::complex<double> *from, std::complex<double> *to, unsigned long size) = 0;
         virtual void ScaledFft(const std:: vector<std::complex<double> > &from, std::vector<std::complex<double> > &to) = 0;

        	
        	virtual void MagFft(const double *from, double *to, unsigned long size) = 0;
        	virtual void PowerFft(const double *from, double *to, unsigned long size) = 0;
        	
        	virtual void PowerFftComplex(const double *from, double *to, unsigned long size) = 0; //Hmmmm....
         virtual void PowerFftComplex(const std::vector<std::complex<double> > &from, std::vector<double>&to) = 0;

        	
        	
        	virtual void Cleanup() = 0; //any cleanup duties required by the fft algorithm on exit
        	
        	
        	//Adding for MKL experiments without float interface
        	virtual void Fft(const float *in, float *out, const int N) = 0;  //Note this will be scaled
         	
        	
        	virtual void ComplexFft(const float *in, float *out, const int N)= 0;
         	
        	
        	virtual void InverseComplexFft(const float *in, float *out, const int N)= 0;	
        	virtual void InverseFft(const float *in, float *out, const int N)= 0;
        
        	
        };

    }; // namespace APPS
};     // namespace UTL
        
        
        
        
        
        
        
        
