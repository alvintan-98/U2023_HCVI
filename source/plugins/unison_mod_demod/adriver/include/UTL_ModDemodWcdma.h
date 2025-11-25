/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodWcdma.h
//Purpose:       Wcdma Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Oct 6, 2011   Created
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_DEMOD_WCDMA_H_
#define _MOD_DEMOD_WCDMA_H_

#include "Unison.h"
#include "UTL_ModDemodLib.h"
#include "UTL_ModDemodWaveform.h"
#include "UTL_ModDemodHardware.h"
#include "UTL_ModDemodGDemod.h"

namespace UTL {
    namespace APPS {

        /**
         * Structure of data returned by the EVM function
         */
         /// @brief Structure of results returned by the EVM calculation
        class WcdmaEvmData: public GDemodEvmData{};
        
        /// @brief Structure of (W)CDMA waveform data
        class WcdmaWaveformData: public BasicRfWaveform
        {
        public:
         
            FloatM1D    refSpectrum;    /// <Reference Array for the demodulator
            FloatM1D    filter;         /// <Measure filter spectrum array to be applied by the demodulator
            FloatM1D    iIdeal;         /// <Ideal I chips
            FloatM1D    qIdeal;         /// <Ideal Q chips
        
            FloatS      chipRate;       /// <Chip rate of the waveform in Hz. 3.84MHz for WCDMA
            FloatS      refSampleRate;  /// <Sample rate of the reference waveform and filter specified in Hz
            IntS      OversamplingRatio; /// <Oversampling ratio of the reference waveform and filter
            
            UnsignedS numSlots;         /// <Number of 2560 chip WCDMA timeslots in the waveform. 
            
            
            virtual int LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath);
          
            
            
        };
        
        /// @brief Structure containing results of the Wcdma Aclr measurement. 
        typedef struct
        {
            FloatM MainChannelAbsolutePower;            /// <Absolute power of the Main channel in dBm
            FloatM UpperAdjacentRelativePower;          /// <Power of the upper adjacent channel relative to the absolute power of the main channel (dB)
            FloatM UpperAlternateRelativePower;         /// <Power of the upper alternate channel relative to the absolute power of the main channel (dB)
            FloatM LowerAdjacentRelativePower;          /// <Power of the lower adjacent channel relative to the absolute power of the main channel (dB)
            FloatM LowerAlternateRelativePower;         /// <Power of the lower alternate channel relative to the absolute power of the main channel (dB)
        }WcdmaAclrResults;
        
        
        class ModDemodWcdma: public ModDemodHw     
        {
        public:
            ModDemodWcdma();
            ~ModDemodWcdma();
            
            virtual WcdmaWaveformData GetWaveformData(const StringS &urfTag);
            
            
            void AclrMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const UnsignedS &numTimeslots, const UnsignedS &numAdjacentChannels=1, const UnsignedS numDreAverages = 1);
            void PowerMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const UnsignedS &numTimeslots);
            void EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const WcdmaWaveformData &waveformData);
            
         
            FloatM GetChannelPower(const FloatM &RfFreq, const BoolS &enablePlots = false, const StringS &plotTag = "" );
            IntS GetEvm(WcdmaWaveformData &referenceWaveData, WcdmaEvmData &evmResults,  const BoolS &enablePlots = false, const StringS &plotTag = "");
            WcdmaAclrResults GetAclr(const BoolS &enablePlots = false, const StringS &plotTag = "");
            
            
            
            
            IntS Evm(FloatM1D &measure_array, FloatM1D &i_ideal,FloatM1D &q_ideal,FloatM1D &spectrum, FloatM1D &filter, const FloatS &sample_rate, const FloatS &f_if, const IntS &osr , WcdmaEvmData &evmResults, const BoolS &enablePlots = false, const StringS &plotTag = "");
        
            IntS Evm(FloatM1D &measureArray, WcdmaWaveformData &referenceWaveData, WcdmaEvmData &evmResults, const BoolS &enablePlots = false, const StringS &plotTag="");
        private:
            UnsignedS m_numAdjacentChannels;
            
            RfWaveform m_waveAccess;
           // ModDemodLib m_pluginAccess;
            
            ModDemodGDemod m_gdemodAccess;
        
          //  void PlotDemod(const WcdmaEvmData &data, const FloatM1D &timeDomain, const FloatS &sampleRate,  const StringS &optionalPlotID = "");
        };
    }; // namespace APPS
};     // namespace UTL

#endif
