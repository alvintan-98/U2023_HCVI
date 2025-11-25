#pragma once

namespace UTL {
    namespace APPS {
        class FftInterface;
        
        struct BQPSK_evm_results
        {
            float evm_rms;
            float frequency_measured;
        };
        
        
        struct _BqpskData {
            double *decimatedCplxMeasured;		//Decimated, Demodulated I/Q at symbol period
            unsigned decimatedCplxMeasuredSize;
        
            double *CplxMeasured;	//Demodulated I/Q at the oversampled rate
            unsigned CplxMeasuredSize;
        
            double *decimatedCplxIdeal;
            unsigned decimatedCplxIdealSize;
        
        
        
            double *evmVsSymbol;
            unsigned evmVsSymbolSize;
        
            double *magErrorVsSymbol;
            unsigned magErrorVsSymbolSize;
        
            double *phaseErrorVsSymbol;
            unsigned phaseErrorVsSymbolSize;
            //-
        
            double evmRmsPct;
            double frequencyError;
            double IQGainImbalance;
            double IQOriginOffset;
            double rmsPhaseError;
            double rmsMagError;
        
        };
        typedef struct _BqpskData BqpskData;
        
        int DemodBqpskDbl(double * carrier_sig,unsigned long sig_len, double * filter_taps,unsigned long fil_len, int data_rate,int oversampling,int data_complex, BqpskData *data, int freq_correction, int burst_detect, bool bypass_filter, FftInterface *fftAlgo);
        
    }; // namespace APPS
};     // namespace UTL
