///////////////////////////////////////////////////////////////////
// Name:          ModDemodLteData.h
// Purpose:       LTE Demodulation Data Structures
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Aug 10, 2011   Created
///////////////////////////////////////////////////////////////////
#pragma once

#include "Unison.h"

namespace UTL {
    namespace APPS {

        // typedef void (*LTEDemod_t)(double *msr_data, unsigned long MSR_SZ, double *ref_ary, unsigned long REF_SZ, unsigned
        // long BW, unsigned long CP_TYPE, unsigned long DIRECTION,unsigned long TRIGGER,  float F_IF, float SAMPLE_RATE, double
        // &res_array, double *constellation, unsigned long CON_SZ);
        
        class wFft;
        class DemodulatorBase;
        
        typedef struct
        {
            double *msr_ary;
            double *ref_ary;
            double *const_ary;
        
            unsigned long msr_sz;
            unsigned long ref_sz;
            unsigned long const_sz;
        
            double result;
        
            unsigned long bandwidth;
            unsigned long cp_type;
            unsigned long direction;
            unsigned long trigger;
        
            double fs;
            double f_if;
        
            wFft *           fftAlgorithm;
            DemodulatorBase *demod;
        } lte_data_struct;

    }; // namespace APPS
};     // namespace UTL
