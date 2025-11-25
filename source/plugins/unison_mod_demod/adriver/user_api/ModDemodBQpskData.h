///////////////////////////////////////////////////////////////////
// Name:          ModDemodBQpskData.h
// Purpose:       BQpsk Demodulation Data Structures
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Oct 24, 2012   Created
///////////////////////////////////////////////////////////////////
#pragma once

#include "demod_BQPSK.h"

namespace UTL {
    namespace APPS {

        class FftInterface;
        
        typedef struct
        {
            double * carrier_sig;
            unsigned sig_len;
        
            double * filter_taps;
            unsigned fil_len;
        
            int data_rate;
            int oversampling;
            int data_complex;
        
            BqpskData *data;
        
            int  freq_correction;
            int  burst_detect;
            bool bypass_filter;
        
            FftInterface *fftAlgo;
        
            void *demod_function;
        
        } bqpsk_data_struct;
        
        typedef void (*BQpskDemod_t)(double *carrier_sig, unsigned long sig_len, double *filter_taps, unsigned long fil_len,
                                     int data_rate, int oversampling, int data_complex, BqpskData *data, int freq_correction,
                                     int burst_detect, bool bypass_filter, FftInterface *fftAlgo);

    }; // namespace APPS
};     // namespace UTL
