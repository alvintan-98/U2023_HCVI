#pragma once

namespace UTL {
    namespace APPS {

        class FftInterface;
        
        #ifdef UNISON_LIB
            int UnisonDspInfo(std::string &build_date, std::string &build_time, int &version, std::string &notes);
        #endif

        #ifdef UNISON
            int GDemodDbl(double *meas_ary, unsigned long MSR_SZ, double F_if, double sample_rate, int osr, double *i_ary, unsigned long I_SZ, double *q_ary, unsigned long Q_SZ, double *filter, unsigned long FILTER_SZ, double *spectrum, unsigned long SPECTRUM_SZ, double* results, double *constellation, unsigned long CONSTELLATION_SZ, FftInterface *fftAlgo);
        #endif

    }; // namespace APPS
};     // namespace UTL
