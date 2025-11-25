#pragma once
	
#include <string>

namespace UTL {
    namespace APPS {

        typedef struct _ZigbeeDebugData ZigbeeDebugData;
        struct _ZigbeeDebugData {
        	double *decimatedCplxMeasured;		//Decimated, Demodulated I/Q at symbol period
        	unsigned decimatedCplxMeasuredSize;
        	
        	double *CplxMeasured;	//Demodulated I/Q at the oversampled rate
        	unsigned CplxMeasuredSize;
        	
        	double *decimatedCplxIdeal;
        	unsigned decimatedCplxIdealSize;
        	
        	double *syncSearchArray;
        	unsigned syncSearchArraySize;
        	
        	//-
        	double *evmVsSymbol;	//Do we want to show the individual I/Q components here????
        	unsigned evmVsSymbolSize;
        	
        	double *magErrorVsSymbol;		
        	unsigned magErrorVsSymbolSize;
        	
        	double *phaseErrorVsSymbol;
        	unsigned phaseErrorVsSymbolSize;
        	//-
        	
        	double evmRmsPct;
        	double offsetEvmRmsPct;
        	double frequencyError;
        	double IQGainImbalance;			 
        	double IQOriginOffset;		 
        	double rmsPhaseError;
        	double rmsMagError;
        	
        	int symStart;
        	int symStop;
        	
        	
        };
        
        class FftInterface;
        
        namespace ZigBeeDemod
        {
        #ifndef UNISON 
            int CallZigBee(LTX_CADENCE_C_STRUCT * p);
        #endif

        #ifdef UNISON
            int UnisonDspInfo(std::string &build_date, std::string &build_time, int &version, std::string &notes);
            int ZigBeeOqpskDbl(double *in_array,unsigned   IN_SZ, double IF_freq, double FS, short FREQ_CORRECT, int analysisStartSymbol, int analysisNumSymbols, double *out_data, unsigned OUT_SZ, double *dbg_data , int calcNum, double *constellation, unsigned CON_SZ, ZigbeeDebugData *zigbeedata, FftInterface *fftAlgo);
        #endif
        }//namesapce

    }; // namespace APPS
};     // namespace UTL
