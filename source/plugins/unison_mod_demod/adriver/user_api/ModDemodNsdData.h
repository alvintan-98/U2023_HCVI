///////////////////////////////////////////////////////////////////
// Name:          ModDemodNsdData.h
// Purpose:       Noise Spectral Density Data Structures
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Nov 30, 2011   Created
///////////////////////////////////////////////////////////////////
#pragma once

#include "Unison.h"

namespace UTL {
    namespace APPS {

        typedef void (*NSD_t)(double *time_ch1, double *time_ch2, unsigned long in_size, unsigned long correlations,
                              double sample_rate, double vbw, unsigned char window_on, unsigned char dsb_ssb,
                              unsigned long return_what, double *return_array, unsigned long return_sz);
        
        typedef struct
        {
        
            double *time_ch1;
            double *time_ch2;
            double *return_array;
        
            unsigned long in_size;
            unsigned long correlations;
            double        sample_rate;
            double        vbw;
            unsigned char window_on;
            unsigned char dsb_ssb;
            unsigned long return_what;
            unsigned long return_sz;
        
            void *demod_function;
        
        } nsd_data_struct;

    }; // namespace APPS
};     // namespace UTL
