/// @file UTL_ModDemodBQpsk.h
/// @brief Generic BPSK and QPSK Demodulator
/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodDot11.h
//Purpose:       BQpsk Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Aug 30, 2011   Created
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_DEMOD_BQPSK_H_
#define _MOD_DEMOD_BQPSK_H_

#include "Unison.h"
#include "UTL_ModDemodLib.h"
#include "UTL_ModDemodWaveform.h"
namespace UTL {
    namespace APPS {


        class BqpskPlotData;
        
        
        /// @brief Structure of data returned by the BQPSK demodulator
        typedef struct
        {
            FloatM      evm;              ///<RMS EVM expressed in percent
            FloatM      freqError;        ///<Carrier frequency error in Hz
            FloatM      GainImbalance;  ///<I/Q Gain Imbalance error. Ratio of Gain(I)/Gain(Q)
            FloatM      OriginOffset;   ///<I/Q constellation origin offset error, or error due to DC offset. Expressed in dB
            FloatM      PhaseError;     ///<RMS value of the constellation phase error in degrees.
            FloatM      MagError;       ///<RMS value of the constellation magnitude error. 
            
            FloatM1D    constellation;    /// <Constellation array for debug
        } BqpskEvmData;
        
         
        
        /// @brief Defines the format to be demodulated
        enum BQPSK_MOD_TYPE
        {
            MOD_TYPE_BPSK = 1,     ///< BPSK
            MOD_TYPE_QPSK        ///< QPSK
        };
        typedef EnumS <BQPSK_MOD_TYPE> BqpskModType;
        
        /// @brief Enables or disables frequency correction in the demodulation algorithm
        enum BQPSK_FREQ_CORRECTION
        {
            BQPSK_FREQ_CORR_OFF = 0, ///< Frequency correction is disabled
            BQPSK_FREQ_CORR_ON        ///< Frequency correction is enabled
        };
        typedef EnumS <BQPSK_FREQ_CORRECTION> BqpskFreqCorrectionS;
        
        /// @brief Describes the format of data being passed to the demodulator
        enum BQPSK_DATA_TYPE
        {
            BQPSK_DATA_REAL = 0,     ///< Data is real, on carrier
            BQPSK_DATA_COMPLEX        ///< Data is complex, at baseband
        };
        typedef EnumS <BQPSK_DATA_TYPE> BqpskDataTypeS;
        
        /// @brief Generic BPSK and QPSK Demodulator
        class ModDemodBQpsk    
        {
         public:
            ModDemodBQpsk();
            ~ModDemodBQpsk();
        
        
            //Demodulation with user specified receive filter. FilterArray should be the impulse response of the filter
            IntS  BQpskDemod (FloatM1D &measArray, FloatS1D &filterArray, const BqpskModType MOD_TYPE, const FloatS sample_rate,  const UnsignedS oversamplingRatio, const BqpskDataTypeS DATA_TYPE, const BqpskFreqCorrectionS FREQ_CORR,   BqpskEvmData &evmResults,  const BoolS &enablePlots=false, const StringS &plotTag="");
            
            
        private:
            void Plot (const FloatM1D &timeArray, const BqpskPlotData &plotData, const StringS &optionalPlotID);
            ModDemodLib m_pluginAccess;
        
         };
    }; // namespace APPS
};     // namespace UTL

#endif
