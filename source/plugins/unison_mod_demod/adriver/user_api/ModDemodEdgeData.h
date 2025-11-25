///////////////////////////////////////////////////////////////////
// Name:          ModDemodEdgeData.h
// Purpose:       EDGE Demodulation Data Structures
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Sep 30, 2011   Created
///////////////////////////////////////////////////////////////////
#pragma once

#include "Unison.h"

namespace UTL {
    namespace APPS {
        class FftInterface;
        
        typedef void (*EDGEDemod_t)(double *meas_ary, unsigned long MSR_SZ, double F_if, double sample_rate, int osr,
                                    double *i_ary, unsigned long I_SZ, double *q_ary, unsigned long Q_SZ, double *filter,
                                    unsigned long FILTER_SZ, double *spectrum, unsigned long SPECTRUM_SZ, double *results,
                                    double *constellation, unsigned long CONSTELLATION_SZ, FftInterface *fftAlgo, bool extendedresults);
        
        typedef struct
        {
        
            double *meas_ary;
            double *i_ary;
            double *q_ary;
            double *filter;
            double *spectrum;
            double  results[7];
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
            
            bool extendedresults;
        
            void *demod_function;
        
        } edge_data_struct;


        typedef struct
        {
            const double *measArray;
            const double *filterFftArray;
            const double *freqOffsetArray;
            double *results;
        
            unsigned long MSR_SZ;
            unsigned long FILTER_SZ;
            unsigned long FREQOFFSET_SZ;
            unsigned long RESULTS_SZ;
        
            double F_if;
            double sample_rate;
            int    osr;
            int    numFreqs;
        
            FftInterface *fftAlgo;
        } sworfs_data_struct;

    }; // namespace APPS
};     // namespace UTL
