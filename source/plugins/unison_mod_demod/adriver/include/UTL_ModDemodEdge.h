///////////////////////////////////////////////////////////////////
//Name:          UTL_ModDemodEdge.h
//Purpose:       Edge Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Aug 30, 2011   Created
///////////////////////////////////////////////////////////////////

#pragma once

#ifndef _MOD_DEMOD_EDGE_H_
#define _MOD_DEMOD_EDGE_H_

#include "Unison.h"
#include "UTL_ModDemodLib.h"
#include "UTL_ModDemodWaveform.h"
#include "UTL_ModDemodHardware.h"

namespace UTL {
    namespace APPS {


        /**
         * Structure of data returned by the EVM function
         */
         
        typedef struct
        {
            FloatM      evm;
            FloatM      originOffset;
            FloatM1D    constellation;
        } EdgeEvmData;
        
        enum EDGE_RESULTS_VALUES {EDGE_RMS_EVM_PCT=0,EDGE_ORIGIN_OFFSET_DB, EDGE_PHASE_ERR_DEG, EDGE_MAG_ERR_DB, EDGE_IQ_MAG_IMBALANCE_DB, EDGE_EVM_95TH_PCT, EDGE_EVM_PK_PCT};
               
        class EdgeWaveformData: public BasicRfWaveform
        {
        public:
         
            FloatM1D    refSpectrum;
            FloatM1D    filter;
            FloatM1D    iIdeal;
            FloatM1D    qIdeal;
        
            FloatS      chipRate;
            FloatS      refSampleRate;
            IntS        refOversamplingRatio;
            
            UnsignedS sliceSize;
            
            virtual int LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath);
        };
        
        
        class ModDemodEdge: public ModDemodHw
        {
        public:
            ModDemodEdge();
           ~ModDemodEdge();
           
            EdgeWaveformData GetWaveformData(const StringS &urfTag);
        
         
            IntS Evm (FloatM1D &measArray, FloatM1D &iIdeal, FloatM1D &qIdeal, FloatM1D &spectrum, FloatM1D &filter, FloatS sampleRate, FloatS ifFreq, IntS osr , EdgeEvmData &evmResults);
        
            IntS Evm(FloatM1D &measureArray, EdgeWaveformData &referenceWaveData, EdgeEvmData &evmResults);
            
            
            IntS Evm (FloatM1D &measArray, FloatM1D &iIdeal, FloatM1D &qIdeal, FloatM1D &spectrum, FloatM1D &filter, FloatS sampleRate, FloatS ifFreq, IntS osr , FloatM1D &evmResults, FloatM1D &constellation);

            IntS Evm(FloatM1D &measureArray, EdgeWaveformData &referenceWaveData, FloatM1D &evmResults, FloatM1D &constellation);
            
            /// @brief Calculates the SWORFS (Switching Output RF Spectrum) of an EDGE waveform.
            /// 
            /// This is the recommended API to be used for standard-compliant SWORFS measurements. 
            /// It is the most simple API, requiring only the multisite measurement array, the measurement sample rate, and the results array, which is populated by the calculation. 
            /// All the parameters, including filter and frequency offset list are defined by the standard.
            /// NOTE 1: If loading a URF file containing a complex baseband waveform, please load it using RfModulation::RfWaveformInfo
            /// NOTE 2: Please set the measurement to use sample rate Fs = 26e6/3 and the DIG LO to digLo = Abs(rfLo) - (Fs/4), where Fs/4 = 2.16667e6, similar to the setup used for GSM/EDGE.
            /// 
            /// @param [in] measArray input measurement array
            /// @param [in] sampleRate measurement sample rate
            /// @param [out] sworfsResults sworfs results array from negative frequency offset values to positive values, e.g. [-600 kHz, -400 kHz, -200 kHz, 0, 200 kHz, 400 kHz, 600 kHz]
            /// @return an integer representing the status
            IntS Sworfs (const FloatM1D &measArray, FloatS sampleRate, FloatM1D &sworfsResults);

            /// @brief Calculates the SWORFS (Switching Output RF Spectrum) of an EDGE waveform.
            /// 
            /// Calculates SWORFS using a frequency offset array provided by the user.
            /// NOTE 1: If loading a URF file containing a complex baseband waveform, please load it using RfModulation::RfWaveformInfo
            /// NOTE 2: Please set the measurement to use sample rate Fs = 26e6/3 and the DIG LO to digLo = Abs(rfLo) - (Fs/4), where Fs/4 = 2.16667e6, similar to the setup used for GSM/EDGE.
            /// 
            /// @param [in] measArray input measurement array
            /// @param [in] sampleRate measurement sample rate
            /// @param [in] freqOffsetArray frequency offset array
            /// @param [in] sworfsResBw filter resolution bandwidth
            /// @param [in] sworfsVideoBw video resolution bandwidth
            /// @param [out] sworfsResults sworfs results array from negative frequency offset values to positive values, e.g. [-600 kHz, -400 kHz, -200 kHz, 0, 200 kHz, 400 kHz, 600 kHz]
            /// @return an integer representing the status
            IntS Sworfs (const FloatM1D &measArray, FloatS sampleRate, const FloatS1D &freqOffsetArray, FloatS sworfsResBw, FloatS sworfsVideoBw, FloatM1D &sworfsResults);
            
            /// @brief Calculates the SWORFS (Switching Output RF Spectrum) of an EDGE waveform.
            /// 
            /// Calculates SWORFS using a frequency offset array provided by the user and a predefined filter array. If the user would like to provide its own digital downconverter IF frequency, 
            /// frequency offset list and filter array this API can be used. However, this API is more complex and requires knowledge about the data structure expected for the multisite frequency offset list.
            /// NOTE 1: The user is highly recommended to use a simplified API that does not require frequency offset and filter parameters input parameters, it uses those defined by the standard.
            /// NOTE 2: If loading a URF file containing a complex baseband waveform, please load it using RfModulation::RfWaveformInfo
            /// 
            /// @param [in] measArray input measurement array
            /// @param [in] filterFft filter array
            /// @param [in] ifFreq measurement IF frequency
            /// @param [in] sampleRate measurement sample rate
            /// @param [in] osr oversampling ratio
            /// @param [in] numFreqs number of frequency offset values
            /// @param [in] freqOffsetArray frequency offset array where each frequency offset value is a triplet of frequency offset value, resolution bandwidth value and video resolution bandwidth.
            /// @param [out] sworfsResults sworfs results array from negative frequency offset values to positive values, e.g. [-600 kHz, -400 kHz, -200 kHz, 0, 200 kHz, 400 kHz, 600 kHz]
            /// @return an integer representing the status
            IntS Sworfs (const FloatM1D &measArray, const FloatM1D &filterFft, FloatS ifFreq, FloatS sampleRate, IntS osr, IntS numFreqs, const FloatM1D &freqOffsetArray, FloatM1D &sworfsResults);
        
        private:
            ModDemodLib m_pluginLibAccess;
            RfWaveform m_waveformCacheAccess;
        
        };
    }; // namespace APPS
};     // namespace UTL

#endif
