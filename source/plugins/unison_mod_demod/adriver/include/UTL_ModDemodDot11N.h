/// @file UTL_ModDemodDot11N.h
/// @brief Measurement Library for 802.11n
/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodDot11N.h
//Purpose:       802.11n Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Aug 30, 2011   Created
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_DEMOD_DOT11N_H_
#define _MOD_DEMOD_DOT11N_H_

#include "Unison.h"
#include "UTL_ModDemodDot11Ofdm.h"

namespace UTL {
    namespace APPS {

        /// Defines the 802.11N channel type
        enum DOT11N_CHAN_TYPE
        {
            DOT11N_CHAN_HT_20MHZ = 1,        ///< High Throughput 20MHz bandwidth
            DOT11N_CHAN_NON_HT_20MHZ = 2,      ///< Legacy 20MHz bandwidth     
            DOT11N_CHAN_HT_40MHZ = 3,         ///< High Throughput 40MHz bandwidth 
            DOT11N_CHAN_NON_HT_40MHZ = 4,    ///< Non High Throughput 40MHz bandwidth
            DOT11N_CHAN_HT_GF_20MHZ = 5,     ///< Greenfield 20MHz bandwidth 
            DOT11N_CHAN_HT_GF_40MHZ = 6         ///< Greenfield 40MHz bandwidth
        };
        typedef EnumS <DOT11N_CHAN_TYPE> Dot11nChannelType;
        
        
        class ModDemodDot11N : private ModDemodDot11Ofdm
        {
         public:
            ModDemodDot11N();
           ~ModDemodDot11N();
           
               /// @brief 802.11n EVM Calculation
            /// 
            /// 
            /// @param [in] measArray Float array of captured data from the digitizer. \n\n
            /// This array may take one of two forms depending on the iFfreq parameter. If ifFreq = 0.0 this array is treated as "complex", where the captured data is assumed to be at baseband. The "Complex" array format is defined as a single dimension array of interleaved I/Q pairs. (IQIQIQIQIQ)\n\n
            /// If ifFreq != 0.0 This array is treated as "real", where the captured data is assumed to be a modulated signal on carrier frequency IF. In this case measArray is simply a single dimension array of real time domain data.\n\n
            /// Although there is no limit placed on the max size of this array (aside from physical memory limitations of the workstation), the demodulator is designed to operate over a maximum of 140 symbols. In the situation where measArray contains more than 140 symbols worth of data, only the first 140 symbols will be utilized in the evm calculation. measArray must also be at least as long as refArray and should <b>NOT</b> be odd in length.\n\n
            /// 
            /// @param [in] refArray Float array of reference data corresponding to the baseband source waveforms.\n\n
            /// Like measArray, this input array may take one of two forms depending on the value of iFfreq. If iFfreq = 0.0 this array is treated as "complex", where the reference data is assumed to be at baseband. The "complex" data format is defined as a single dimension array of interleaved I/Q pairs.\n\n
            /// If ifFreq!=0.0 this array is treated as "real", where the reference data is assumed to be a modulated signal on carrier frequency ifFreq. In this case ref_array is simply a single dimension array of real time domain data. \n\n
            /// The length of active data in this array defines the number of symbols that will be measured in measArray. For example, if refArray contains 10 symbols and measArray contains 20 symbols, EVM will only be measured over the first 10 symbols. Generally this reference array will be provided along with the baseband source waveforms. It is not a requirement that the reference and capture arrays be the same length, so make sure the correct reference waveforms are being used for a given set of baseband source waveforms. \n\n
            /// 
            /// @param chanType Defines the type of 802.11 Channel. See UTL::APPS::DOT11N_CHAN_TYPE for further information.\n
            /// @param PILOT_TRACK Defines how the pilot subcarriers are utilized during demodulation. See UTL::APPS::DOT11_TRACKING for further information.\n
            /// @param ifFreq Float variable which defines the carrier frequency of the digitized capture waveform.\n\n
            /// ifFreq should be set to 0.0 when the capture waveform is at baseband. This will be the case when using the DDC (digital downconverter) of the digitizer to downconvert the RF subsystem IF directly to DC. NOTE: This is the recommended mode of operation.\n\n
            /// The capture may also be made at IF if the DDC is not available. In this case ifFreq should be equal to the IF of the RF subsystem. It is recommended to place the IF at 0.25*FS.\n\n
            /// <em> NOTE: The demodulator assumes that the RF subsystem LO has been placed below the carrier frequency. Negative IF's passed to the demodulator will not invert the spectrum. </em>\n
            /// @param sampleRate    Float variable which specifies the digitizer sample rate
            /// @param EQ_TRAIN Defines how the equalizer is calculated. See UTL::APPS::DOT11_EQUALIZER_TRAINING for further information\n
            /// @param TRIGGER Defines the trigger mode of the measurement. See UTL::APPS::DOT11_TRIGGER for further information\n
            /// @param [out] evmResults Structure of results returned from the demodulator. See UTL::APPS::OfdmEvmData for further information \n
            /// @param enablePlots Optional boolean to enable debug display in the data analysis window. True = display on, False = display off\n
            /// @param plotTag Optional label for the debug display in the data analysis tool. \n
            IntS  Evm  (FloatM1D &measArray, FloatM1D &refArray, const Dot11nChannelType chanType, const Dot11PilotTracking PILOT_TRACK, const FloatS ifFreq, const FloatS sampleRate, const Dot11EqualizerTraining EQ_TRAIN, const Dot11Trigger TRIGGER,  OfdmEvmData &evmResults,  const BoolS &enablePlots = false , const StringS &plotTag = "");
        };
    }; // namespace APPS
};     // namespace UTL

#endif
