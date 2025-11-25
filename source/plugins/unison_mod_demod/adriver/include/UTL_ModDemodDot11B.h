/// @file UTL_ModDemodDot11B.h 
/// 802.11b Measurement Class
/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodDot11B.h
//Purpose:       802.11B Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Nov 6, 2012   Created
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_DEMOD_DOT11B_H_
#define _MOD_DEMOD_DOT11B_H_

#include "Unison.h"
#include "UTL_ModDemodBQpsk.h"

namespace UTL {
    namespace APPS {

        class Dot11BWaveformData: public BasicRfWaveform{};
        
        
        /// @brief Defines the 802.11b data rate
        enum DOT11B_DATA_RATE
        {
            DOT11B_1MBPS,   ///< 1MBPS DBPSK
            DOT11B_2MBPS,   ///< 2MBPS DQPSK
            DOT11B_5p5MBPS, ///< 5.5MBPS CCK 
            DOT11B_11MBPS   ///< 11MBPS CCK
        };
        typedef EnumS <DOT11B_DATA_RATE> Dot11BDataRateS;
        
        class ModDemodDot11B : private ModDemodBQpsk
        {
         public:
            ModDemodDot11B();
           ~ModDemodDot11B();
           
            /// @brief 802.11b EVM calculation
            /// 
            /// @param [in] measArray Float array of captured data from the digitizer. \n\n
            /// This array may take one of two forms depending on the DATA_TYPE parameter. If DATA_TYPE = ::BQPSK_DATA_COMPLEX this array is treated as "complex", where the captured data is assumed to be at baseband. The "Complex" array format is defined as a single dimension array of interleaved I/Q pairs.\n\n
            /// If DATA_TYPE = ::BQPSK_DATA_REAL This array is treated as "real", where the captured data is assumed to be a modulated signal on a carrier frequency of @f$samplingrate/4@f$. In this case measArray is simply a single dimension array of real time domain data.\n\n
            /// <em> NOTE: This array should not be odd in length. </em>\n
            /// 
            /// @param [in] filterArray Float array containing the impulse response of the measure filter. \n\n
            /// This array defines the response of the measure filter which will be applied to the captured data during demodulation. The impulse response should be symmetrical, therefore this array should be odd in length.\n\n
            /// 
            /// @param dataRate Specifies the 802.11b data rate of the captured waveform. See UTL::APPS::DOT11B_DATA_RATE for further information.\n
            /// @param sample_rate Specifies the sampling frequency of the captured waveform in Hz. This sampling frequency must be an integer multiple of 11MHz. \n
            /// @param DATA_TYPE Specifies the format of measArray, either real or complex. See UTL::APPS::BQPSK_DATA_TYPE for further information.\n
            /// @param FREQ_CORR Enables or disables frequency correction in the demodulation algorithm. See UTL::APPS::BQPSK_FREQ_CORRECTION for further information.\n
            /// @param [out] evmResults Structure of returned EVM calculation results. See UTL::APPS::BqpskEvmData\n
            /// @param enablePlots Optional boolean to enable debug display in the data analysis window. True = display on, False = display off\n
            /// @param plotTag Optional label for the debug display in the data analysis tool. \n
            IntS Evm(FloatM1D &measArray, FloatS1D &filterArray, const Dot11BDataRateS dataRate, const FloatS sample_rate, const BqpskDataTypeS DATA_TYPE,const BqpskFreqCorrectionS FREQ_CORR,BqpskEvmData &evmResults,  const BoolS &enablePlots=false, const StringS &plotTag="");
             
           
        };
    }; // namespace APPS
};     // namespace UTL

#endif
