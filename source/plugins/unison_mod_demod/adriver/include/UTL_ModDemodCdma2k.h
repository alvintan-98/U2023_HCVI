/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodCdma2k.h
//Purpose:       CDMA2k Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2014
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Sep 6, 2014   Created
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_DEMOD_CDMA2k_H_
#define _MOD_DEMOD_CDMA2k_H_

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
        class Cdma2kEvmData: public GDemodEvmData{};

        /// @brief Structure of  CDMA2k waveform data
        class Cdma2kWaveformData: public BasicRfWaveform
        {
        public:
 
            FloatM1D    refSpectrum;    /// <Reference Array for the demodulator
            FloatM1D    filter;         /// <Measure filter spectrum array to be applied by the demodulator
            FloatM1D    iIdeal;         /// <Ideal I chips
            FloatM1D    qIdeal;         /// <Ideal Q chips

            FloatS      chipRate;       /// <Chip rate of the waveform in Hz. 1.2288MHz for CDMA2k
            FloatS      refSampleRate;  /// <Sample rate of the reference waveform and filter specified in Hz
            IntS      OversamplingRatio; /// <Oversampling ratio of the reference waveform and filter
            
            virtual int LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath);
        };

        /// @brief Structure containing results of the Cdma2k Aclr measurement. 
        typedef struct
        {
            FloatM MainChannelAbsolutePower;            /// <Absolute power of the Main channel in dBm
            FloatM UpperAdjacentRelativePower;          /// <Power of the upper adjacent channel relative to the absolute power of the main channel (dB)
            FloatM UpperAlternateRelativePower;         /// <Power of the upper alternate channel relative to the absolute power of the main channel (dB)
            FloatM LowerAdjacentRelativePower;          /// <Power of the lower adjacent channel relative to the absolute power of the main channel (dB)
            FloatM LowerAlternateRelativePower;         /// <Power of the lower alternate channel relative to the absolute power of the main channel (dB)
        } Cdma2kAclrResults;
        
        class ModDemodCdma2k: public ModDemodHw     
        {
        public:
            ModDemodCdma2k();
            ~ModDemodCdma2k();
            
            virtual Cdma2kWaveformData GetWaveformData(const StringS &urfTag);
            
            
            void AclrMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &capturePeriod, const UnsignedS numDreAverages = 1);
            void PowerMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,const FloatS &capturePeriod);
            void EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const Cdma2kWaveformData &waveformData);
            
         
            FloatM GetChannelPower(const FloatM &RfFreq, const BoolS &enablePlots = false, const StringS &plotTag = "" );
            IntS GetEvm(Cdma2kWaveformData &referenceWaveData, Cdma2kEvmData &evmResults,  const BoolS &enablePlots = false, const StringS &plotTag = "");
            Cdma2kAclrResults GetAclr(const BoolS &enablePlots = false, const StringS &plotTag = "");
            
            
            
            
            IntS Evm(FloatM1D &measure_array, FloatM1D &i_ideal,FloatM1D &q_ideal,FloatM1D &spectrum, FloatM1D &filter, const FloatS &sample_rate, const FloatS &f_if, const IntS &osr , Cdma2kEvmData &evmResults, const BoolS &enablePlots = false, const StringS &plotTag = "");
        
            IntS Evm(FloatM1D &measureArray, Cdma2kWaveformData &referenceWaveData, Cdma2kEvmData &evmResults, const BoolS &enablePlots = false, const StringS &plotTag="");
        private:
            UnsignedS m_numAdjacentChannels;
            
            RfWaveform m_waveAccess;
            
            ModDemodGDemod m_gdemodAccess;
            
            FloatS m_chipRate; 
        
          //  void PlotDemod(const WcdmaEvmData &data, const FloatM1D &timeDomain, const FloatS &sampleRate,  const StringS &optionalPlotID = "");
        
        };
    }; // namespace APPS
};     // namespace UTL

#endif
