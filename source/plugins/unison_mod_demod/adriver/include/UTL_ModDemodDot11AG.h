/** @file UTL_ModDemodDot11AG.h
 * @brief 802.11a/g Measurement API's
 * 
 */
/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodDot11.h
//Purpose:       802.11a/g Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Oct 24, 2011   Created
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_DEMOD_DOT11AG_H_
#define _MOD_DEMOD_DOT11AG_H_

#include "Unison.h"
#include "UTL_ModDemodDot11Ofdm.h"
#include "UTL_ModDemodHardware.h"

namespace UTL {
    namespace APPS {

        class ModDemodDot11AG : private ModDemodDot11Ofdm ,    public ModDemodHw
        {
         public:
            ModDemodDot11AG();
            ~ModDemodDot11AG();
           
            /// @brief Retrieves 802.11a/g waveform parameters from a previously loaded waveform file
            /// 
            /// @param [in] waveIdString User defined string to identify a loaded waveform
            Dot11OfdmWaveformData GetWaveformData(const StringS &waveIdString);
           
           
           
            //    void SourceWaveform( const PinM& SourcePin,  const StringS &waveName,BasicRfWaveform &data, const FloatM& SourceFrequency, const FloatM& SourceLevel, const BoolS& LoadWave, const StringS &syncRef = "", const UnsignedS &loops = 0 );
            //  void SourceWaveform( const PinM& SourcePin, const StringS& UrfTag, const FloatM& SourceFrequency, const FloatM& SourceLevel, const BoolS& LoadWave);
            //     void SourceWaveform( const PinM& SourcePin, const StringS& waveName, const FloatM& SourceFrequency, const FloatM& SourceLevel,FloatM1D iArray, FloatM1D qArray, const FloatS& SampleRate, const BoolS& LoadWave, const StringS &syncRef = "", const UnsignedS &loops = 0 );
            //      void SourceWaveform( const PinM& SourcePin, const StringS& waveName, const FloatM& SourceFrequency, const FloatM& SourceLevel,FloatM1D iArray, FloatM1D qArray, const FloatS& SampleRate, const FloatS& FilterFreq, const BoolS& LoadWave, const StringS &syncRef = "", const UnsignedS &loops = 0 );
          
           
            /// @brief Configures the measure hardware for an 802.11a/g spectral emissions mask measurement. 
            /// 
            /// This API configures the measure hardware to make an 802.11a/g spectral emissions mask measurement. 
            /// 
            /// @param [in] measurePin The RF measure pin on which the measurement will be made
            /// @param [in] measureLevel Peak power of the expected measure signal, specified in dBm. 
            /// @param [in] measureFrequency Nominal center frequency of the expected signal, specified in Hz. 
            /// @param [in] capturePeriod Period of the capture in seconds. 
            void SpectralMaskMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &capturePeriod);
         
            /// @brief Configures the measure hardware for an 802.11a/g EVM measurement. 
            /// 
            /// This API configures the measure hardware to make an 802.11a/g EVM measurement given the parameters specified in the Dot11OfdmWaveformData struct. 
            /// The Dot11OfdmWaveformData structure is a container for 802.11a/g waveform parameters such as reference arrays, baseband arrays, sample rates, etc. 
            /// This structure may be populated from a previously loaded RF Waveform file by calling the GetWaveformData API within this class. 
            /// 
            /// @param [in] measurePin The RF measure pin on which the measurement will be made. 
            /// @param [in] measureLevel Peak power of the expected measure signal, specified in dBm
            /// @param [in] measureFrequency Center frequency of the expected signal, specified in Hz. 
            /// @param [in] waveformData Dot11OfdmWaveformData Structure containing 802.11a/g waveform parameters. 
            /// 
            void EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const Dot11OfdmWaveformData &waveformData);
          
          
            /// @brief Configures the measure hardware for an 802.11a/g channel power measurement. 
            /// 
            /// This API configures the measure hardware to make an 802.11a/g channel power measurement. 
            /// 
            /// @param [in] measurePin The RF measure pin on which the measurement will be made
            /// @param [in] measureLevel Peak power of the expected measure signal, specified in dBm. 
            /// @param [in] measureFrequency Nominal center frequency of the expected signal, specified in Hz. 
            /// @param [in] capturePeriod Period of the capture in seconds. 
            void PowerMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &capturePeriod);
        
            /// @brief Retrieves the EVM measurement result. 
            /// 
            /// Retrieves the EVM measurement result for a measurement previously configured with the EvmMeasureSetup API. 
            /// A call to Measure() must first be made before calling this API. 
            /// 
            /// @param [in] waveformData  Dot11OfdmWaveformData Structure containing 802.11a/g waveform parameters. 
            /// @param [in] PILOT_TRACK Defines how the pilot subcarriers are utilized during demodulation. See UTL::APPS::DOT11_TRACKING for further information.\n
            /// @param [in] EQ_TRAIN Defines how the equalizer is calculated. See UTL::APPS::DOT11_EQUALIZER_TRAINING for further information\n
            /// @param [out] evmResults Structure of results returned from the demodulator. See UTL::APPS::OfdmEvmData for further information \n
            /// @param [in] enablePlots Optional boolean to enable debug display in the data analysis window. True = display on, False = display off\n
            /// @param [in] plotTag Optional label for the debug display in the data analysis tool. \n
            IntS GetEvm(const Dot11OfdmWaveformData &waveformData, const Dot11PilotTracking PILOT_TRACK, const Dot11EqualizerTraining EQ_TRAIN,OfdmEvmData &evmResults, const BoolS &enablePlots = false , const StringS &plotTag = "");
           
        //    /// @brief Calculate the channel power of the measured 802.11a/g signal
        //    /// 
        //    /// This API will calculate the total channel power for an 802.11a/g signal from an EvmMeasureSetup or SpectralMaskMeasureSetup. A call to Measure() must
        //    /// be made prior to calling this function. 
        //    /// 
        //    /// @param [in] RfFreq Center frequency of the 802.11 signal, specified in Hz. 
        //    /// @param [in] enablePlots Optional boolean to enable debug display in the data analysis window. True = display on, False = display off\n
        //      /// @param [in] plotTag Optional label for the debug display in the data analysis tool. \n
        //     FloatM GetChannelPower(const FloatM &RfFreq, const BoolS &enablePlots = false, const StringS &plotTag = "");
             
            /// @brief Calculate the channel power of the measured 802.11a/g signal
            /// 
            /// This API will calculate the total channel power for an 802.11a/g signal from an EvmMeasureSetup or SpectralMaskMeasureSetup. A call to Measure() must
            /// be made prior to calling this function. 
            /// 
            /// @param [in] RfFreq Center frequency of the 802.11 signal, specified in Hz. 
            /// @param [in] BurstDetect  Enables burst detection for non-continuous acquisitions
            /// @param [in] enablePlots Optional boolean to enable debug display in the data analysis window. True = display on, False = display off\n
              /// @param [in] plotTag Optional label for the debug display in the data analysis tool. \n
             FloatM GetChannelPower(const FloatM &RfFreq, const BoolS &BurstDetect = false, const BoolS &enablePlots = false, const StringS &plotTag = "");
             
             
             BoolM GetSpectralMaskResult(const FloatM &RfFreq,const BoolS &enablePlots = false, const StringS &plotTag = "");
             
             /// @brief Returns the channel integration bandwidth for an 802.11a/g signal. 
             FloatS GetChannelBandwidth();
           
               /// @brief 802.11a/g EVM calculation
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
            IntS  Evm  (FloatM1D &measArray, FloatM1D &refArray, const Dot11PilotTracking PILOT_TRACK, const FloatS ifFreq, const FloatS sampleRate, const Dot11EqualizerTraining EQ_TRAIN, const Dot11Trigger TRIGGER, OfdmEvmData &evmResults, const BoolS &enablePlots = false , const StringS &plotTag = "");
        };
    }; // namespace APPS
};     // namespace UTL

#endif
