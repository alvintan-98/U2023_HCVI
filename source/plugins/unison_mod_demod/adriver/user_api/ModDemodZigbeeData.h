///////////////////////////////////////////////////////////////////
// Name:          ModDemodZigbeeOqpsk.h
// Purpose:       ZigBee Demodulation Data Structures
// Author:        James Kondel
// Copyright:     (c) LTXC 2012
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Sep 11, 2012   Created
///////////////////////////////////////////////////////////////////
#pragma once

#include "Unison.h"
#include "ZigBee.h"

namespace UTL {
    namespace APPS {

        ///*
        // *  Data structure used to hold debug arrays for demod calc
        // */
        // typedef struct {
        //    double  *decimatedCplxMeasured;          // Decimated, Demodulated I/Q at symbol period
        //    unsigned decimatedCplxMeasuredSize;
        //
        //    double  *CplxMeasured;                   // Demodulated I/Q at the oversampled rate
        //    unsigned CplxMeasuredSize;
        //
        //    double  *decimatedCplxIdeal;
        //    unsigned decimatedCplxIdealSize;
        //
        //    double  *syncSearchArray;
        //    unsigned syncSearchArraySize;
        //
        //    double  *evmVsSymbol;
        //    unsigned evmVsSymbolSize;
        //
        //    double  *magErrorVsSymbol;
        //    unsigned magErrorVsSymbolSize;
        //
        //    double  *phaseErrorVsSymbol;
        //    unsigned phaseErrorVsSymbolSize;
        //
        //    double evmRmsPct;
        //    double offsetEvmRmsPct;
        //    double frequencyError;
        //    double IQGainImbalance;
        //    double IQOriginOffset;
        //    double rmsPhaseError;
        //    double rmsMagError;
        //} ZigbeeDebugData;
        
        class FftInterface;
        
        typedef struct
        {
            double *in_array;
            double *out_data;
            double *constellation;
            double *dbg_data;
        
            unsigned IN_SZ;
            double   IF_freq;
            double   FS;
            short    FREQ_CORRECT;
        
            int AnalysisStartSymbol;
            int AnalysisNumSymbols;
        
            unsigned OUT_SZ;
            unsigned CON_SZ;
        
            void *demod_function;
        
            FftInterface *fftAlgo;
        
            int calcVersion;
        
            ZigbeeDebugData *myDebugStruct;
        } zigbee_data_struct;
        
        typedef void (*ZigbeeOqpskDemod_t)(double *in_array, unsigned IN_SZ, double IF_freq, double FS, short FREQ_CORRECT,
                                           double *out_data, unsigned OUT_SZ, double *dbg_data, double *constellation,
                                           unsigned CON_SZ, ZigbeeDebugData *plotData, FftInterface *fftAlgo);

    }; // namespace APPS
};     // namespace UTL
