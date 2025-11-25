///////////////////////////////////////////////////////////////////
// Name:          ModDemodGDemodData.h
// Purpose:       GDemod Demodulation Data Structures
// Author:        James Kondel
// Copyright:     (c) LTXC 2014
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Sep 5, 2014   Created
///////////////////////////////////////////////////////////////////
#pragma once

#include "Unison.h"

namespace UTL {
    namespace APPS {

        class FftInterface;
        
        typedef void (*GDemod_t)(double *meas_ary, unsigned long MSR_SZ, double F_if, double sample_rate, int osr,
                                 double *i_ary, unsigned long I_SZ, double *q_ary, unsigned long Q_SZ, double *filter,
                                 unsigned long FILTER_SZ, double *spectrum, unsigned long SPECTRUM_SZ, double *results,
                                 double *constellation, unsigned long CONSTELLATION_SZ, FftInterface *fftAlgo);
        
        typedef struct
        {
        
            double *meas_ary;
            double *i_ary;
            double *q_ary;
            double *filter;
            double *spectrum;
            double  results[2];
            double *constellation;
        
            unsigned long MSR_SZ;
            unsigned long I_SZ;
            unsigned long Q_SZ;
            unsigned long FILTER_SZ;
            unsigned long SPECTRUM_SZ;
            unsigned long CONSTELLATION_SZ;
        
            double F_if;
            double sample_rate;
            int    osr;
        
            FftInterface *fftAlgo;
        
            void *demod_function;
        
        } gdemod_data_struct;

    }; // namespace APPS
};     // namespace UTL
