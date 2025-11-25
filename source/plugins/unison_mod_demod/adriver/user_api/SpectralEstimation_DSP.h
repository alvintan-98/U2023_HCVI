/***************************************************************************
                          SpectralEstimation_DSP.h  -  description
                             -------------------
    begin               : Tues Jan 17, 2012  by JKondel
    * 				 
 ***************************************************************************/

#include <string>
 
namespace UTL {
    namespace APPS {

        typedef double M_FLOAT;
        	
        class wFft;
        //#ifdef __cplusplus	//If unison we are going to expose the call directly
         
        int SpectrumAverageCplxDouble(double *in_ary, unsigned long IN_SZ, unsigned long time_size_c, unsigned long n_overlap,  unsigned long vbw,  double *out_array, unsigned long OUT_SZ, int detectorType = 0, wFft *m_fft = NULL);
        int SpectrumAverageDouble(double *in_ary, unsigned long IN_SZ, unsigned long time_size, unsigned long n_overlap,  unsigned long vbw,  double *out_array, unsigned long OUT_SZ, int detectorType = 0, wFft *m_fft= NULL);
        		 //   SpectrumAverageDouble(double*,        unsigned long,       unsigned long,           unsigned long,            unsigned long,       double*,           unsigned long,       int)
        
        int SpectrumAverageBuff(const M_FLOAT *in_ary, unsigned long IN_SZ, unsigned long time_size_c, unsigned long n_overlap,   unsigned long vbw,   M_FLOAT *out_array, unsigned long OUT_SZ, int detectorType = 0, wFft *m_fft= NULL);
        int SpectrumAverageBuff(const M_FLOAT *in_ary, unsigned long IN_SZ, unsigned long time_size_c, unsigned long n_overlap,   unsigned long vbw,   M_FLOAT *out_array, unsigned long OUT_SZ, int *max_hold_segments, int detectorType = 0, wFft *m_fft= NULL);
        int SpectrumAverageRealBuff(const M_FLOAT *in_ary, unsigned long IN_SZ, unsigned long time_size, unsigned long n_overlap,   unsigned long vbw, M_FLOAT *out_array, unsigned long OUT_SZ, int detectorType = 0, wFft *m_fft= NULL);
        
        int SpectrumAverage(M_FLOAT *in_ary, unsigned long IN_SZ, unsigned long time_size_c, unsigned long n_overlap,   unsigned long vbw,   M_FLOAT *out_array, unsigned long OUT_SZ, int detectorType = 0, wFft *m_fft= NULL);
        int SpectrumAverageReal(M_FLOAT *in_ary, unsigned long IN_SZ, unsigned long time_size, unsigned long n_overlap,   unsigned long vbw, M_FLOAT *out_array, unsigned long OUT_SZ, int detectorType = 0, wFft *m_fft= NULL);
        /****************************************
        Misc Debug Functions
        *****************************************/
        void log (char * buf);
        void Warn (char * buf);
        int Dump_array(float *array, unsigned long sz);
        int Dump_array2(float *array, unsigned long sz);
        
    }; // namespace APPS
};     // namespace UTL
