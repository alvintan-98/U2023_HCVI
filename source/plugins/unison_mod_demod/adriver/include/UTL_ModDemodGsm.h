///////////////////////////////////////////////////////////////////
//Name:          UTL_ModDemodGsm.h
//Purpose:       GSM Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2014
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Oct 30, 2014   Created
///////////////////////////////////////////////////////////////////
#pragma once

#include "Unison.h"
#include "UTL_ModDemodHardware.h"
#include "UTL_ModDemodTrigger.h"

namespace UTL {
    namespace APPS {

        typedef struct
        {
            FloatM      evmPercent;
            FloatM      rmsPhaseErrorDegrees;
            FloatM      rmsMagnitudeError;
            FloatM      frequencyErrorHz;
            FloatM      originOffset;
            FloatM1D    constellation;
            FloatM1D    constellationIdeal;
        } GsmDemodData;
        
        enum GSM_RESULTS_VALUES{GSM_RMS_EVM_PCT=0, GSM_RMS_PHASE_ERR_DEG, GSM_RMS_MAG_ERR, GSM_CFO_HZ, GSM_PK_PHASE_ERR_DEG};
        
        typedef struct
        {
            GsmDemodData results;
            FloatM1D cplxMeasure;
            FloatM1D evmVsSymbol;
            FloatM1D phaseErrorVsTime;
            FloatM1D magErrorVsTime;
            FloatM1D cplxIdeal;
        
            FloatS sampleRate;
        
        }GsmPlotData;
        
        class ModDemodGsm: public ModDemodHw   
        {
        public:
            ModDemodGsm();
           ~ModDemodGsm();
           
            void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const UnsignedS &numSymbols, const UnsignedS &oversamplingRatio = 16,  RfTriggerSource &trigger =NO_RF_TRIGGER_SOURCE);
           
            void GetGsmDemodulationResults(GsmDemodData &results,  const BoolS &enablePlots = false, const StringS &plotTag = "");
           
            void GsmDemodulation(FloatM1D &cplxTimeDomain, const FloatS &sampleRate, GsmDemodData &results, const BoolS &enablePlots = false, const StringS &plotTag = "");
            
            
            //This version of the API returns the results into a FloatM1D array. See enum GSM_RESULTS_VALUES for indexing this array. 
            void GsmDemodulation(FloatM1D &cplxTimeDomain, const FloatS &sampleRate, FloatM1D &results, FloatM1D &constellation, const BoolS &enablePlots = false, const StringS &plotTag = "");

            
        private:
            void  DemodT1(FloatM1D &cplxTimeDomain, const FloatS &sampleRate, const FloatS &symRate  , const FloatS &filterBeta , GsmDemodData &results,const BoolS &enablePlots = false, const StringS &plotTag = "", FloatM1D &moreResults=UTL_VOID);
            void  PlotDemodData(GsmPlotData &data, const StringS &plotTag);
        };
    }; // namespace APPS
};     // namespace UTL
