/// @file UTL_ModDemodDot11AC.h
/// @brief Measurement Library for 802.11ac
/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodDot11AC.h
//Purpose:       802.11ac Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2012
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           OCt 24, 2012   Created
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_DEMOD_DOT11AC_H_
#define _MOD_DEMOD_DOT11AC_H_

#include "Unison.h"
#include "UTL_ModDemodDot11Ofdm.h"
#include "UTL_ModDemodHardware.h"
    
namespace UTL {
    namespace APPS {

        /// Defines the 802.11ac channel type
        enum DOT11AC_CHAN_TYPE
        {
            DOT11AC_CHAN_UNDEFINED = 0,
            DOT11AC_CHAN_HT_20MHZ=1,      ///< High Throughput 20MHz bandwidth
            DOT11AC_CHAN_NON_HT_20MHZ,     ///< Legacy 20MHz bandwidth     
            DOT11AC_CHAN_HT_40MHZ,        ///< High Throughput 40MHz bandwidth 
            DOT11AC_CHAN_NON_HT_40MHZ,  ///< Non High Throughput 40MHz bandwidth
            DOT11AC_CHAN_HT_GF_20MHZ,   ///< Greenfield 20MHz bandwidth 
            DOT11AC_CHAN_HT_GF_40MHZ,     ///< Greenfield 40MHz bandwidth
            DOT11AC_CHAN_HT_80MHZ,         ///< High Throughput 80MHz bandwidth 
            DOT11AC_CHAN_HT_160MHZ,         ///< High Throughput 160MHz bandwidth
            DOT11AC_CHAN_P      ///< 802.11p Vehicular wireless access
        };
        typedef EnumS <DOT11AC_CHAN_TYPE> Dot11acChannelType;
        
        
                  
        
        
        class ModDemodDot11AC : private ModDemodDot11Ofdm   ,  public ModDemodHw
        {
         public:
            ModDemodDot11AC();
           ~ModDemodDot11AC();
           
           /// @brief Retrieves 802.11ac waveform parameters from a previously loaded waveform file
           /// 
           /// @param [in] waveIdString User defined string to identify a loaded waveform
           Dot11OfdmWaveformData GetWaveformData(const StringS &waveIdString);
           
          
           void EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const Dot11OfdmWaveformData &waveformData, const Dot11acChannelType chanType, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);
           void EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,const FloatS &waveformPeriod, const Dot11acChannelType chanType, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);
           void EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,const FloatS &waveformRepeatPeriod, FloatS &totalCapturePeriod, const Dot11acChannelType chanType, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);
        
        
            /// @brief Returns the digitized time domain data
            /// 
            /// Returns the digitized time domain data. 
            /// 
            /// @param calibrated Specifies if the time domain is scaled by the RF subsystem calfactors (true) or is provided without calibration scaling (false)
            /// @param raw Specifies if the time domain data is provided directly from the digitizer (true) or resequenced in the case of undersampling (false)
            FloatM1D GetMeasureTimeDomain(const BoolS &calibrated=true, const BoolS &raw = false);
           
            IntS GetEvm(const Dot11OfdmWaveformData &waveformData, const Dot11PilotTracking PILOT_TRACK, const Dot11EqualizerTraining EQ_TRAIN,OfdmEvmData &evmResults, const BoolS &enablePlots = false , const StringS &plotTag = "");
            IntS GetEvm(const Dot11OfdmWaveformData &waveformData, const Dot11PilotTracking PILOT_TRACK, OfdmEvmData &evmResults, const BoolS &enablePlots = false , const StringS &plotTag = "");
          
          
            RfPowerSpectrum GetMeasurePowerSpectrum(const FloatS &desiredRbw);
            FloatS ChannelTypeToBandwidth(const Dot11acChannelType &chanType);
        
           
           
            
           
             /// @brief Calculate the channel power of the measured 802.11ac signal
            /// 
            /// This API will calculate the total channel power for an 802.11ac signal from an EvmMeasureSetup or SpectralMaskMeasureSetup. A call to Measure() must
            /// be made prior to calling this function. 
            /// 
            /// @param [in] RfFreq Center frequency of the 802.11 signal, specified in Hz. 
            /// @param [in] BurstDetect Enable burst detection for asynchronously captured signals
            /// @param [in] enablePlots Optional boolean to enable debug display in the data analysis window. True = display on, False = display off\n
              /// @param [in] plotTag Optional label for the debug display in the data analysis tool. \n
             FloatM GetChannelPower(const FloatM &RfFreq, const BoolS &BurstDetect = true, const BoolS &enablePlots = false, const StringS &plotTag = "");
             
           
           
               /// @brief Reconstructs an undersampled time domain array
            /// 
            /// @param  measArray Float array of undersampled time domain data
            /// @param  stride    Unsigned undersampling factor (3, 5, 7, 9, etc)
            //Resequences an undersampled time domain array
            IntS  ResequenceTimeDomain         (FloatM1D &measArray, const UnsignedS stride);
            
            
            /// @brief Reconstructs an undersampled time domain array and downconverts to baseband
            /// 
            /// @param [in] measArray Float array of undersampled time domain data
            /// @param [out] complexOutArray Complex array of reconstructed time domain data at baseband
            /// @param  ifBin FFT bin of the IF carrier signal
            /// @param  stride    Unsigned undersampling factor (3, 5, 7, 9, etc)
            //Resequences an undersampled time domain array, downconverts to baseband
            IntS  ResequenceTimeDomainToComplex(FloatM1D &measArray, FloatM1D &complexOutArray, const UnsignedS ifBin, const UnsignedS stride);
        
        
         
            /// @brief 802.11ac EVM Calculation With Data Analysis Display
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
            /// @param chanType Defines the type of 802.11 Channel. See ::DOT11AC_CHAN_TYPE for further information.\n
            /// @param PILOT_TRACK Defines how the pilot subcarriers are utilized during demodulation. See ::DOT11_TRACKING for further information.\n
            /// @param ifFreq Float variable which defines the carrier frequency of the digitized capture waveform.\n\n
            /// ifFreq should be set to 0.0 when the capture waveform is at baseband. This will be the case when using the DDC (digital downconverter) of the digitizer to downconvert the RF subsystem IF directly to DC. NOTE: This is the recommended mode of operation.\n\n
            /// The capture may also be made at IF if the DDC is not available. In this case ifFreq should be equal to the IF of the RF subsystem. It is recommended to place the IF at 0.25*FS.\n\n
            /// <em> NOTE: The demodulator assumes that the RF subsystem LO has been placed below the carrier frequency. Negative IF's passed to the demodulator will not invert the spectrum. </em>\n
            /// @param sampleRate    Float variable which specifies the digitizer sample rate
            /// @param EQ_TRAIN Defines how the equalizer is calculated. See ::DOT11_EQUALIZER_TRAINING for further information\n
            /// @param TRIGGER Defines the trigger mode of the measurement. See ::DOT11_TRIGGER for further information\n
            /// @param [out] evmResults Structure of results returned from the demodulator. \n
            /// @param enablePlots Optional boolean to enable debug display in the data analysis window. True = display on, False = display off\n
            /// @param plotTag Optional label for the debug display in the data analysis tool. \n
        
        
           IntS  Evm  (FloatM1D &measArray, FloatM1D &refArray,const Dot11acChannelType chanType,  const Dot11PilotTracking PILOT_TRACK, const FloatS ifFreq, const FloatS sampleRate, const Dot11EqualizerTraining EQ_TRAIN, const Dot11Trigger TRIGGER, OfdmEvmData &evmResults,  const BoolS &enablePlots = false , const StringS &plotTag = "");
        
        
        private:
            Dot11acChannelType m_chanTypeCache;
            UnsignedS   m_ratCache;
            UnsignedS   m_offsetBinCache;
            UnsignedS   m_nReseqCplxCache;
            FloatS      m_FsReseqCache;
            FloatS      m_FsMeasureCache;
        
        };
    }; // namespace APPS
};     // namespace UTL

#endif
