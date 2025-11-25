///////////////////////////////////////////////////////////////////
// Name:          ModDemodSpectrumData.h
// Purpose:       Spectral Analysis Data structures
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Nov 6, 2012   Created
///////////////////////////////////////////////////////////////////
#pragma once

namespace UTL {
    namespace APPS {

        class wFft;
        typedef struct
        {
            double * in_ary;
            unsigned in_sz;
        
            double * out_ary;
            unsigned out_sz;
        
            unsigned time_size; // size of output
            unsigned overlap_n; // num points to overlap
        
            unsigned vbw; // video bandwidth in bins
        
            bool real;
        
            void *demod_function;
        
            int detectorMode;
        
            wFft *fftAlgorithm;
        
        } spectrum_data_struct;
        
        typedef void (*SpecEstCplx_t)(double *in_ary, unsigned long in_sz, unsigned long time_size, unsigned long overlap_n,
                                      unsigned long vbw, double *out_array, unsigned long out_sz, int detectorType);

    }; // namespace APPS
};     // namespace UTL
