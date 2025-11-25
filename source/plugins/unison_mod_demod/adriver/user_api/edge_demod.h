#pragma once

namespace UTL {
    namespace APPS {

        class FftInterface;
        
        namespace EdgeDemod
        {
        
        #ifdef UNISON_LIB
            int UnisonDspInfo(std::string &build_date, std::string &build_time, int &version, std::string &notes); 
        #endif

        #ifdef UNISON
            int EdgeDemodScaledDbl(double *meas_ary, unsigned long MSR_SZ, double F_if, double sample_rate, int osr, double *i_ary, unsigned long I_SZ, double *q_ary, unsigned long Q_SZ, double *filter, unsigned long FILTER_SZ, double *spectrum, unsigned long SPECTRUM_SZ, double* results, double *constellation, unsigned long CONSTELLATION_SZ, FftInterface *fftAlgo, bool extendedResults=false);
        #endif

        int EdgeSworfs(const double *meas_ary
                , unsigned long MSR_SZ
                , const double *filterFft_ary
                , unsigned long FILTER_SZ
                , const double *freqOffset_ary
                , unsigned long FREQOFFSET_SZ
                , double F_if
                , double sample_rate
                , int osr
                , int numFreqs
                , FftInterface *fftAlgo
                , double *results
                , unsigned long RESULTS_SZ);
        int edgeSworfsCalc(float *in_ary
                    , unsigned long nelm
                    , float *msr_Filter_fft
                    , float *f_offset_ary
                    , float * result
                    , float F_if
                    , float F_sampling
                    , int osr
                    , int num_freqs
                    , FftInterface *fftAlgo);
        int Butterworth_filter(float *in_ary, unsigned long nelm, float F_3db, float F_sampling, int filter_order);
        int Orfs_msr_filter (float *in_ary, unsigned nelm, float F_3db_baseband, int filter_order, float F_sampling,int which_one);

        }; //namespace EdgeDemod

    }; // namespace APPS
};     // namespace UTL
