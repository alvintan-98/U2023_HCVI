///////////////////////////////////////////////////////////////////
// Name:          ModDemodDot11nData.h
// Purpose:       802.11 Demodulation Data Structures
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Aug 22, 2011   Created
// 1.2           Oct 3, 2011    Added the deshuffle calls
///////////////////////////////////////////////////////////////////
#pragma once

#include "Dot11n_DSP.h"
#include "Unison.h"

class FftInterface;

namespace UTL {
    namespace APPS {

        typedef void (*DOT11nDemod_t)(double *msr_data, unsigned long MSR_SZ, double *ref_ary, unsigned long REF_SZ,
                                      int channel_type, int amp_track, double F_if, double FS, int equalizer_training,
                                      int TRIGGER, double *results, double *constellation, unsigned long CON_SZ,
                                      unsigned char debug_switch, OfdmData *odata, FftInterface *fftAlgo);
        typedef void (*Deshuffle_t)(double *msr_data, unsigned long MSR_SZ, unsigned long bin_stride, FftInterface *fftAlgo);
        typedef void (*DeshuffleCplx_t)(double *msr_data, unsigned long MSR_SZ, double *cplx_out, unsigned long CPLX_SZ,
                                        unsigned long if_bin, unsigned long bin_stride, FftInterface *fftAlgo);
        
        typedef struct
        {
            double *msr_ary;
            double *ref_ary;
            double *const_ary;
        
            unsigned long msr_sz;
            unsigned long ref_sz;
            unsigned long const_sz;
        
            double result[2];
        
            int           channel_type;
            int           amp_track;
            double        F_if;
            double        FS;
            int           equalizer_training;
            int           trigger;
            unsigned char debug_switch;
        
            OfdmData *odata;
        
            void *demod_function;
        
        } dot11_data_struct;
        
        typedef struct
        {
            double *msr_ary;
        
            unsigned long msr_sz;
            unsigned long bin_stride;
        
            void *demod_function;
        
            FftInterface *fftAlgo;
        
        } deshuffle_data_struct;
        
        typedef struct
        {
            double *msr_ary;
            double *cplx_ary;
        
            unsigned long msr_sz;
            unsigned long cplx_sz;
            unsigned long if_bin;
            unsigned long bin_stride;
        
            FftInterface *fftAlgo;
        
            void *demod_function;
        
        } deshufflecplx_data_struct;

    }; // namespace APPS
};     // namespace UTL
