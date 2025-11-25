#pragma once

#ifdef USING_GUI
#include "KfftImpl.h"
#else
#include "FftwImpl.h"
#endif

#include <vector>
#include <complex>
#include <string>
#include <map>

namespace UTL{
namespace APPS{

///\brief Specify the format of saved data files
enum FileDataFormat{BigEndianSingle=0, 	///<Big endian single precision float
					LittleEndianSingle, ///<Little endian single precision float
					BigEndianDouble, 	///<Big endian double precision float
					LittleEndianDouble, ///<Little endian double precision float
					Ascii,				///<Text formatting, one number per line
           			AsciiCsv ,     		///<Text formatting, csv delimited
           			AsciiTab      		///<Text formatting, tab delimited. Data is treated as complex I/Q pairs
					};


class GenMath
{
	public:
		GenMath(FftInterface *fftAlgorithm);
		~GenMath();
		
		enum COSINE_WINDOW_TYPE{WINDOW_HANN, WINDOW_HAMMING, WINDOW_BLACKMAN, WINDOW_FLATTOP};
		enum WINDOW_SYMMETRY_TYPE{PERIODIC, SYMMETRIC}; //periodic window used for spectral analysis. Symmetric may be used for filter design
		
		int GetFloatArray(const std::string &file_path, std::vector<double> &data, FileDataFormat data_format);
		
		double NormalizeToRss(std::vector< std::complex<double> > &cplxdata);
		double NormalizeToAveragePower(std::vector< std::complex<double> > &cplxdata);

		void FrequencyCorrection(std::vector< std::complex<double> > &cplxBurst, const double &sampleRate, const double &freqCorrection);
		void FrequencyCorrectionOutOfPlace(const std::vector< std::complex<double> > &inputCplxOriginal, std::vector< std::complex<double> > &cplxBurst, const double &sampleRate, const double &freqCorrection);
		
		void BuildRosenfeldWindow(std::vector<double> &windowArray);
		void BuildRosenfeldWindow(std::vector<double> &windowArray, const int &windowLength);
		
		void BuildCosineWindow(std::vector<double> &windowArray, const int &windowLength, const COSINE_WINDOW_TYPE &type = WINDOW_HANN, const WINDOW_SYMMETRY_TYPE &symmetry = PERIODIC);
		
		//Builds a window with raised cosine tapering at the beginning and end, window is flat elsewhere
		void BuildFlatWindow(std::vector<double> &windowArray, const int &totalWindowLength, const int &taperSamples);
		double Max(std::vector<double> &array);
		void MultVectorByScalar(std::vector<double> &array, const double &scalar);
		
		void BuildRRCFilterFrequencyResponse(std::vector< std::complex<double> > &cplxFilter, const double &sampleRate, const double &alpha, const unsigned &osr, const unsigned &numPoints);
		void BuildRRCFilterFrequencyMagResponse(std::vector< double > &Filter, const double &sampleRate, const double &alpha, const unsigned &osr, const unsigned &numPoints);
	
		void BuildRRCFilterImpulse(std::vector< double > &filterImpulse, const unsigned &osr);
		
		void BuildGaussianWindow(const double &sigma, std::vector<double> &windowArray);
		void BuildGaussianImpulse(const double &btProd, const double &samplingRate, const double &oversamplingRatio, std::vector<double> &filterCoefficients);

		void GaussianNoise(const double& mean, const double &sigma, std::vector<double>& noise_array);

		void CcdfCalc(double* i_wave, double* q_wave, unsigned long nelm, double *x, double *y);
		
		unsigned long FindTargetIndex(double *y, unsigned long nelm, const double &targetValue);

		//Print CCDF result at 10%, 1%, 0.1% and 0.001%
		void PrintCcdfTable(double *x, double *y, unsigned long nelm);

		int GetBinNumberReal(const double& signal_freq, const double& sample_rate, const int& num_samples);

		void PhaseUnwrapRad(const std::vector<double> &in_ary, const double &limit, std::vector<double> &out_ary );
		void PhaseProfile(std::vector< std::complex<double> > &cplxArray, std::vector<double> &phaseProfile);
		void PhaseProfileWrapped(std::vector< std::complex<double> > &cplxArray, std::vector<double> &phaseProfile);
		
		void Correlate(const std::vector< std::complex<double> > &syncSequence, const std::vector< std::complex<double> > &searchArray, std::vector<double> &correlOut);
		
		void InterleaveComplex( std::vector<double> &i, std::vector<double> &q, std::vector<std::complex<double> > &cplx);
		void DeinterleaveComplex(  std::vector< std::complex<double> >&cplxBurst, std::vector<double> &iArray, std::vector<double> &qArray);
		
		void FftShift(std::vector<double> &spectrumIn, std::vector<double> &spectrumOut);
 
		void QuadraturePhaseCorrection(std::vector< std::complex<double> > &cplx, const double &phasedeg);
		void CarrierRotation(std::vector< std::complex<double> > &cplx, const double &phasedeg);
		void LeastSquaresFit (const std::vector<double> &y_values, const std::vector<double> &x_values, double &slope, double &intercept );
		void LeastSquaresFitWeighted(std::vector<double> &y_values, std::vector<double> &x_values, std::vector<double> &weights, double &gain, double &offset);

		void IntFrac(const double& value, double& frac_val, int& int_val);
		void Integrate(const std::vector<double> in_wave, std::vector<double> &out_wave);
		
		void InterleavedToComplex(const std::vector<double> &interleaved, std::vector<std::complex<double> > &cplx);
		void ComplexToInterleaved(const std::vector<std::complex<double> >&cplx, std::vector<double> &interleaved);
		
		std::string FloatToString(const float &value);
		std::string DoubleToString(const double &value);
		std::string IntToString(const int &value);
		std::string UnsignedToString(const unsigned &value);
		double StringToDouble( const char *string_val);
		long int StringToLongInt(const char *string_val);
		unsigned long StringToUnsignedLong(const char *string_val);
		unsigned  StringToUnsigned(const char *string_val);
		int StringToInt(const std::string &string_val);
		int StringToInt(const char *string_val);
		void RemoveSpecialChars(std::string &datastring);
		std::vector<std::string>  SplitCsvString(const std::string &st );
		std::vector<std::string>  SplitString(const std::string &st );
		
		float   byteswapperFloat(float data);
		double  byteswapperDouble(double data);
		unsigned long  byteswapperUlong(unsigned long data);
		unsigned short byteswapperUshort(unsigned short data);

		void PolyFit(const std::vector<double> &yValues, const std::vector<double> &xValues, const unsigned &numCoeffs, std::vector<double> &coefficients);
		double PolyValue(const std::vector<double> &coefficients, const double &xValue);

		bool IsPowerOfTwo(const unsigned& value);
		void PrimeFactorization(const unsigned &value, std::vector<unsigned> &factors);
		bool IsGoodFftSize(const unsigned &value);
		unsigned FindFftSize(const unsigned &value, const bool &allowLargerSize);
		
		template <class T> std::vector<T> upsample( std::vector<T> &data, const int &ratio, const bool &zoh)
		{
			size_t dataSize = data.size();
			std::vector<T> dataUp(dataSize*ratio);
			typename std::vector<T>::iterator itout= dataUp.begin();
			typename std::vector<T>::iterator itin = data.begin();
			double fillValue = 0.0;
			int fillLen = 1;
			if(zoh)fillLen = ratio;
			for(;itin!=data.end();++itin)
			{
				std::fill(itout, itout+fillLen, *itin);
				itout+=ratio;
			}
			return(dataUp);
		}
			
		//find all primes up to value
		void Primes(const unsigned &value, std::vector<unsigned> &primes);

		unsigned LargestPrimeLessThanValue(const unsigned &value);
 
		void ResamplingRatio(const double &startSampleRate, const double &desiredSampleRate, unsigned &upsampleRatio, unsigned &downsampleRatio);
		unsigned FindFftSizeExclude5(const unsigned &value, const bool &allowLargerSize);
		unsigned FindFftSizeExclude3(const unsigned &value, const bool &allowLargerSize);

		void ApplyTenLog10(std::vector<double> &data);

	private:
		std::map<unsigned, unsigned> m_FftSizeMap;

	private:
		FftInterface *m_FftAlgo;
		
		void CMul (double *v1, long i1, double *v2,long i2,double *v3,long i3, long nel);
};

}} //namespaces


 
