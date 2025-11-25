#include <complex>


namespace LTXC
{
	//-----------------------------------------------------------------------------
	//!
	//! This is the interface definitions for a general purpose math/DSP library.
	//!
	//-----------------------------------------------------------------------------

	namespace Math
	{
	
		enum UP_SAMPLE_TYPE
        {
    		UP_SAMPLE_IDEAL, 
    		UP_SAMPLE_ZERO_ORDER_HOLD,
    		UP_SAMPLE_ZERO_PAD,
        };
		enum WINDOWINGTYPE
		{
			BARTLETT,
			BLACKMAN,
			BLACKMANHARRIS,
			HAMMING,
			HANNING,
			BLACKMAN3TERM,
			ROSENFELD
		};

		void FftComplexPower(const double *from, double *to, unsigned int n, const double *init = 0);
		
		void GenerateRamp(double startValue, double endValue, double *dataBegin, double *dataEnd);
		void GenerateTriangle(double sv,double pv,unsigned int ps,double* dataBegin,double* dataEnd);
		void GenerateSine(double pointsPerCycle,double amplitude,double phase,bool sinx_corr,double* dataBegin,double* dataEnd);
		void UpSample(int small_size,int big_size,const double *small_ary,double *big_ary,UP_SAMPLE_TYPE which);
		void Decimate(int small_size,int big_size,double *small_ary,const double *big_ary);
		void UTPAverage(int small_size,int big_size,double *small_ary,const double *big_ary);
		void MeasureFrequency(double f_sampl, double offset, const double *in_arr, int lengt,
								double *out_arr,  double *out_res, double* out_ph_arr = 0);
		

		void Windowing(WINDOWINGTYPE wndName, double* result_from, unsigned int NumberOfSamples);

		double Pearson(int n, const double* X, const double* Y, double& result);

		double PearsonN(const double* array1From, const double* array1To, 
							 const double* array2From, const double* array2To, 
							 double* resultFrom, double* resultTo, int start, bool bPeriodic);

		void Convolution(const double* signalFrom, const double* signalTo,
						 const double* filterFrom, const double* filterTo,
							  double* resultFrom, double* resultTo, bool bOpen);		

		bool 	ComplexMultiply( const std::complex<double>* array1_from, const std::complex<double>* array2_from, 
								 std::complex<double>* result_from, unsigned int count );
		int 	ComplexDivide( const std::complex<double>* array1_from, const std::complex<double>* array2_from, 
							   std::complex<double>* result_from, unsigned int count );
		
		double SettlingTimeCalc(int calc_type, const double *time_domain, unsigned int ary_sz, double sample_freq, int smooth_sz,
		                        double settled_pct, double * output_vs_time);
	};
};

