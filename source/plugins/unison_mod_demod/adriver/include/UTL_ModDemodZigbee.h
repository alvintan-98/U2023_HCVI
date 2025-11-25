/// @file UTL_ModDemodZigbee.h 
/// Zigbee 2.4GHz Measurement Class
/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodZigbee.h
//Purpose:       Zigbee Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2012
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Sep 11, 2012   Created
/////////////////////////////////////////////////////////////////// 

#pragma once

#ifndef _MOD_DEMOD_ZIGBEE_H_
#define _MOD_DEMOD_ZIGBEE_H_

#include "Unison.h"
#include "UTL_ModDemodLib.h"
#include "UTL_ModDemodWaveform.h"
#include "UTL_ModDemodHardware.h"

namespace UTL {
    namespace APPS {

        // Forward declarations
        class ZigbeePlotData;
        
        
        /// @brief Enable or disable frequency correction
        enum ZIGBEE_FREQ_CORRECTION
        {
            ZIGBEE_FREQ_CORR_OFF = 0,     ///< Frequency correction is OFF
            ZIGBEE_FREQ_CORR_ON            ///< Frequency correction is ON
        };
        typedef EnumS <ZIGBEE_FREQ_CORRECTION> ZigBeeFreqCorrectionS;
        
        
        
         /// @brief Structure of data returned by the ZIGBEE demodulator
         /// EVM is measured by sampling the I and Q signals at the same point in time for each chip, as shown in the diagram
         /// below.
         /// \image html ZigbeeEvm.png
         /// 
         /// Offset EVM is calculated by sampling the I signal at the beginning of each chip and the Q signal one half chip
         /// delayed, as shown in the diagram below.
         /// \image html ZigbeeOffsetEvm.png
        
        typedef struct
        {
            FloatM      evm;        /// < RMS EVM expressed in percent
            FloatM      offsetEvm;    /// < RMS Offset EVM expressed in percent
            FloatM      freqError;   /// <Carrier frequency error in Hz
            FloatM1D    constellation;    /// <Constellation array for debug
        } ZigbeeEvmData;
        
        class ZigbeeWaveformData: public BasicRfWaveform{};
        
        
        class ZigbeeDemodOptions
        {
        public:
            ZigbeeDemodOptions()
            {
                AnalysisStartSymbol = -1;   //Default -1 the demod will auto select the start symbol
                AnalysisNumSymbols = -1;       //Default -1 the demod will auto select the number of symbols to analyze
                FrequencyCorrection = ZIGBEE_FREQ_CORR_ON;
            
            };
            ~ZigbeeDemodOptions(){};
        
            IntS AnalysisStartSymbol;
            IntS AnalysisNumSymbols;
        
            ZigBeeFreqCorrectionS FrequencyCorrection;
        };
        
        
        class ModDemodZigbee: public ModDemodHw   //  ,   private RfWaveform, private ModDemodLib  
        {
        public:
            ModDemodZigbee();
           ~ModDemodZigbee();
           
            virtual ZigbeeWaveformData GetWaveformData(const StringS &urfTag);
           
            void EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &capturePeriodSeconds,   RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);
            
            IntS GetEvm( const ZigBeeFreqCorrectionS FREQ_CORR, ZigbeeEvmData &evmDataStruct, const BoolS &enablePlots=false, const StringS &plotTag="");
            
            FloatM GetChannelPower(const FloatM &RfFreq,const BoolS &enablePlots=false, const StringS &plotTag="");
        
            /// @brief Demodulates a Zigbee OQPSK signal and measures EVM
            /// @param [in] measArray Complex or real time domain array containing a Zigbee signal. This array can be either complex at baseband or real at
            ///                         IF. To enable the baseband input option for this array the ifFreq input must be set to 0Hz. If the ifFreq input
            ///                         is not equal to 0.0Hz then cap_ary is treated as REAL (IF Mode).
            ///                         For the demdulator to work correctly the capture period must be an integer multiple of 1us, so careful attention must be given
            ///                         when selecting the number of samples in measArray.
            /// @param [in] ifFreq      Specifies the carrier frequency of the capture. IF_FREQ should be set to 0Hz for Baseband mode
            ///                        (recommended mode of operation). When using the IF mode this may be set to the RF subsystem IF.
            /// @param [in] sampleRate Specifies the sample rate of measArray. In Baseband mode it is suggested to use a
            ///                          16MHz sample rate. For IF mode it is suggested to use a 64MHz sample rate.
            /// @param [in]    FREQ_CORR Enables or disables the frequency correction option. See UTL::APPS::ZIGBEE_FREQ_CORRECTION for more details. 
            /// @param [out] evmDataStruct Structure of returned EVM calculation results. See UTL::APPS::ZigbeeEvmData\n
            /// @param [in] enablePlots Optional boolean to enable debug display in the data analysis window. True = display on, False = display off\n
            /// @param [in] plotTag Optional label for the debug display in the data analysis tool. \n
            IntS  Evm        (FloatM1D measArray, const FloatS ifFreq, const FloatS sampleRate, const ZigBeeFreqCorrectionS FREQ_CORR, ZigbeeEvmData &evmDataStruct, const BoolS &enablePlots=false, const StringS &plotTag="");
            
            
            IntS  EvmV2        (FloatM1D measArray, const FloatS ifFreq, const FloatS sampleRate, ZigbeeDemodOptions opts , ZigbeeEvmData &evmDataStruct, const BoolS &enablePlots=false, const StringS &plotTag="");
           
            
            /// @brief Searches for the preamble in an O-QPSK Zigbee signal. This is a debug function
            void PreambleSearch(const FloatS1D &cplx_in, const FloatS &sample_rate, FloatS &pctCorrelation, UnsignedS &PreambleStartSample, FloatS1D &correlArray, UnsignedS N_UTPs=2);
        
        private:
            void Plot (const FloatM1D &timeArray, const ZigbeePlotData &plotData, const StringS &optionalPlotID = ""); 
            
            RfWaveform m_waveAccess;
            ModDemodLib m_pluginLibAccess;
        };
    }; // namespace APPS
};     // namespace UTL

#endif
