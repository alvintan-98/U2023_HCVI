//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf_math.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once

//
#include "BasicVars.h"
#include "typeinfo"

// c++
#include <vector>
#include <complex>
#include <array>

namespace RFS
{
    const int FILTER_SAMPLES = 192;
    using SimpleMatrix = std::array<std::complex<double>, 4>;
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // class RF_MATH
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class MATH
    {
      public:

        // constructor
        MATH() {};

        // windows
        static void BuildBlackmanWindow();
        static void BuildHannWindow(int size);
        static void ApplyHannWindow(int size, bool bcomplex, UTL::FloatM1D& td_data);
        static void ApplyHannWindow(int size, bool bcomplex, UTL::FloatM2D& td_data);

        // dump
        static void ArrayDump(const char* name, const unsigned long size, double* data);
        static void ArrayDump(const char* name, const unsigned long size, int* data);
        static void ArrayDump(const char* name, const unsigned long size, std::vector<double>& data);
        static void ArrayDump(const char* name, const UTL::FloatM1D& data);
        static void ArrayDump(const char* name, const UTL::FloatM2D& data);

        // calculate bin
        static long Bin(const unsigned long samples, const double rate, const double if_frequency, const double lo_frequency);

        // complex average
        static void ComplexAverage(const unsigned long samples, const double* data, double& real, double& imag);

        // FTs
        static void DFT(const unsigned long samples, const double* data, const double frequency, const double rate, double& real, double& imag);
        static void ComplexDFT(const unsigned long samples, const double* data, const double frequency, const double rate, double& real, double& imag);
        static UTL::FloatM1D FFT(const bool power, const bool bcomplex, const UTL::FloatM1D& td_data);
        static unsigned long FFTSize(const unsigned long samples, const bool bcomplex, const bool power);

        // calculate power average for noise measurements
        static UTL::FloatM PowerAverage(const UTL::FloatM1D data, int averages, int loop, int samples, int bin1, int bin2, int spur_limit, double offset, double band);

        // resequence data when undersampling
        static void ResequenceData(const unsigned long modulo, const unsigned long size, UTL::FloatM1D& td_data);

        // modulo when undersampling
        static unsigned long ResequencingModulo(const double rate, const double max_rate, const unsigned long samples, const bool bcomplex);

        // native pointer to S1D data
        static double* S1DRef(UTL::FloatS1DRef data);

        // build FIR filter
        static void TimeDomainFilter(double* frequencies, double* factors, unsigned short num_factors, unsigned short zone, double rate, double* data, double low, double high);
        static void TimeDomainFilterWDSP(double* frequencies, double* factors, unsigned short num_factors, unsigned short zone, double rate, double* data, double low, double high);
        
        //TimeDomainFilterLeastSquares is the actual algorithm, which requires normalized frequencies and correct weight
       // BuildFilterCoefficients will calculate the proper weight and normalized frequency based on additional parameters then call TimeDomainFilterLeastSquares to solve for the coefficients

        static void TimeDomainFilterLeastSquares (double* frequencies, double* factors, double *weights, unsigned short num_factors, double rate, double *data,  int numTaps);
        static bool  BuildFilterCoefficients(std::vector<double> &freqsnyquist, std::vector<double> &correctionfactorsnyquist, const int numCalfactors, const double adcClockFrequency, const int decimationRatio, const double ddcLo, const double rfLoOffset, const int filterCombo, double *coeffs, int numTaps);
        static void FirFilterDebug(double *coefficients, int numTaps, double digFs, std::vector<double> &calfactors, std::vector<double> &frequencies, int numCalFactors, int portNumber, double rf_measure_freq);


        // matrix operations
        static UTL::FloatS3D multiply2by2Matrix(UTL::FloatS3D matrix1, UTL::FloatS3D matrix2);
        static UTL::FloatS3D inverse2by2Matrix(UTL::FloatS3D matrix);
        static UTL::FloatS3D convert2by2StoTmatrix(UTL::FloatS3D matrix);
        static UTL::FloatS3D convert2by2TtoSmatrix(UTL::FloatS3D matrix);

        static SimpleMatrix multiply2by2Matrix (const SimpleMatrix &firstMtrx, const SimpleMatrix &secondMtrx);
        static SimpleMatrix inverse2by2Matrix (const SimpleMatrix &matrix);
        static SimpleMatrix convert2by2StoTMatrix (const SimpleMatrix &matrix);
        static SimpleMatrix convert2by2TtoSMatrix (const SimpleMatrix &matrix);

        static SimpleMatrix deembedS2p(const SimpleMatrix &port1Network, const SimpleMatrix &dutMeasured, const SimpleMatrix &port2Network);

        // undersampling factor (1,3,5 or 7)
        static unsigned short UndersamplingFactor(const double rate, const double max_rate);

        // main filter loop
        static double Interpolation(double* frequencies, double* factors, unsigned short num_factors, double frequency, double factor, double low, double high);

        //static void debug(const char*,...);

        //Apply the offset gain and phase to the Waveforms being modulated
        //This supresses the Carrier and image frequencies.
        static void  ApplyModCalFactors(UTL::FloatS1D& iArray,UTL::FloatS1D& qArray,   UTL::FloatS1D calArray, const double sampleRate);

        // Compute basic stats on a complex waveform
        static void CplxStatsMag(
            const UTL::FloatM1D& cplxArr,   // e.g. complex time series from downconversion to 0Hz
            UTL::FloatM1D& cplxAvg,         // cplxAvg[0] = avg real, cplxAvg[1] = avg imag
            UTL::FloatM& magMean,           // Mean magnitude (magnitude of cplxAvg)
            UTL::FloatM& magMin,            // Minimum magnitude
            UTL::FloatM& magMax,            // Maximum magnitude
            UTL::FloatM& magRMS,            // Root Mean Square of magnitude
            UTL::FloatM& magStdDev);        // Standard Deviation of magnitude

      private:
        static double _blackman[2][FILTER_SAMPLES];
        static double* _hann;
        static int _hann_size;
        static bool _debug;
    };
}
