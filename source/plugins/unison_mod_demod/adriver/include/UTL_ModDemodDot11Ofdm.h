/// @file UTL_ModDemodDot11Ofdm.h
/// @brief OFDM Demodulation Library for 802.11a/g/n/j/p/ac
/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodDot11Ofdm.h
//Purpose:       802.11a/g/n Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Aug 30, 2011   Created
//1.2           Oct 3, 2011    Added the deshuffle calls
//1.3           Oct 24, 2012    Changed to ModDemodDot11Ofdm  
//1.4           Jun 14, 2013    Had Pilot tracking enums out of order...
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_DEMOD_DOT11OFDM_H_
#define _MOD_DEMOD_DOT11OFDM_H_

#include "Unison.h"
#include "UTL_ModDemodLib.h"
#include "UTL_ModDemodWaveform.h"
#include "UTL_ModDemodHardware.h"

namespace UTL {
    namespace APPS {

        class OfdmPlotData;
        
        
        /// @brief Structure of data returned by the 802.11 OFDM demodulator
        class  OfdmEvmData
        {
            public:
            OfdmEvmData(){ enableEvmVsSymbol = false;enableConstellation=true;};
             
            FloatM      evm;        ///<RMS EVM expressed in percent
            FloatM      evmdB;    ///<RMS EVM expressed in dB  
            
            FloatM      peakSymbolEvm; ///<RMS Peak of EVM vs Symbol expressed in percent
            FloatM      peakSymbolEvmdB; ///<RMS Peak of EVM vs Symbol expressed in dB
            UnsignedM   peakSymbolEvmLocation; /// <Symbol location where the peak of EVM vs Symbol occurs
            
            FloatM1D    constellation;    ///<Constellation array for debug
            
            FloatM1D    evmVsSymbol;    ///<EVM vs Data Symbol Array. NOTE: will only be available if enableEvmVsSymbol=true;
            
            BoolS enableConstellation;
            BoolS enableEvmVsSymbol;
            
        };
        
        /// @brief Defines the 802.11 channel type
        enum DOT11_CHAN_TYPE
        {
            CHAN_UNDEFINED = 0, 
            CHAN_HT_20MHZ,          ///< High Throughput 20MHz bandwidth
            CHAN_NON_HT_20MHZ,  ///< Legacy 20MHz bandwidth. 802.11a/g 
            CHAN_HT_40MHZ,             ///< High Throughput 40MHz bandwidth
            CHAN_NON_HT_40MHZ,  ///< Non High Throughput 40MHz bandwidth
            CHAN_HT_GF_20MHZ,   ///< Greenfield 20MHz bandwidth
            CHAN_HT_GF_40MHZ,     ///< Greenfield 40MHz bandwidth
            CHAN_HT_80MHZ,             ///< High Throughput 80MHz bandwidth (802.11ac)
            CHAN_HT_160MHZ,            ///< High Throughput 160MHz bandwidth (802.11ac)
            CHAN_P              ///< 802.11p Vehicular wireless access
         
        
        };
        typedef EnumS <DOT11_CHAN_TYPE> Dot11ChannelType;
        
        ///// @brief Structure of 802.11 OFDM Waveform Data
        class Dot11OfdmWaveformData:public BasicRfWaveform
        {
        public:
            FloatM1D    refArray;       ///<Reference waveform array for the demodulator
            FloatS      refSampleRate;  ///<Sample rate of the reference waveform specified in Hz
            Dot11ChannelType channelType; ///<802.11 channel type (bandwidth and frame configuration) of the waveform
            
            
            /// @brief Load the waveform data from disk
            virtual int LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath);
          
          
        };
        
        
        
        
        /// Defines the synchronization used while capturing the signal
        enum DOT11_TRIGGER
        {
            DOT11_FREE_RUN =0,  ///< Capture is made asynchronously. Synchronization fields may be anywhere in the capture.
            DOT11_TRIGGERED,          ///< Capture was triggered. Synchronization fields are guaranteed to be at the beginning of the waveform. 
            DOT11_TRIGGERED_BURST     ///< Capture is triggered. Sync fields are at the beginning of the capture. Assumes the waveform is an RF burst and the demod will not wrap around the end of the capture in the analysis. 
        };
        typedef EnumS <DOT11_TRIGGER> Dot11Trigger;
        
        /// Controls the pilot tracking algorithm used during demodulation
        enum DOT11_TRACKING
        {
            AMP_OFF_PHASE_ON = 0,    ///< Track pilot Phase, but not amplitude.
            AMP_ON_PHASE_ON,           ///< Track the amplitude and phase of the pilots.
            AMP_OFF_PHASE_OFF,      ///< Pilot tracking off.
            AMP_ON_PHASE_OFF      ///< Track the pilot amplitude only. 
        };
        typedef EnumS <DOT11_TRACKING> Dot11PilotTracking;
        
        /// Controls how the equalizer is estimated during demodulation
        enum DOT11_EQUALIZER_TRAINING
        {
            LONG_TRAINING_ONLY = 0,    ///< Equalizer uses the Long Training Sequence.
            LONG_TRAINING_AND_DATA,    ///< Equalizer uses the Long Training Sequence and Data subcarriers. (DEBUG ONLY)
            LONG_TRAINING_PPDU         ///< Equalizer uses the PPDU specific LTF (VHT-LTF, HE-LTF, EHT-LTF)
        };
        typedef EnumS <DOT11_EQUALIZER_TRAINING> Dot11EqualizerTraining;
        
        class ModDemodDot11Ofdm  // :private ModDemodLib , private RfWaveform 
        {
         public:
         
            /// @brief Constructor
            /// 
            /// Within the constructor RF parameters specific to WLAN OFDM are registered with the waveform engine.
            /// The following parameters are registered:
            /// - "Dot11ChannelType" / RF_UNSIGNED { 1 = CHAN_HT_20MHZ, 2 = CHAN_NON_HT_20MHZ, 3 = CHAN_HT_40MHZ, 4 = CHAN_NON_HT_40MHZ, 5 = CHAN_HT_GF_20MHZ, 6 = CHAN_HT_GF_40MHZ, 7 = CHAN_HT_80MHZ, 8 = CHAN_HT_160MHZ, 9 = CHAN_P}
            /// 
            ModDemodDot11Ofdm();
           ~ModDemodDot11Ofdm();
           
           
           
           /// @brief Retrieves 802.11 waveform parameters from a previously loaded wavefrm file
           /// 
           /// @param [in] waveIdString User defined string to identify a loaded waveform
           virtual Dot11OfdmWaveformData GetWaveformData(const StringS &waveIdString);
           
           
        
            /// @brief OFDM Demodulator supporting 802.11a/g/n/j/p/ac
            /// 
            /// This demodulator supports the following:
            /// -    802.11 VHT, HT and Non-HT Modes
            /// -    BPSK, QPSK, 16QAM, 64QAM and 256QAM Modulation schemes
            /// -    20MHz, 40MHz, 80MHz and 160MHz bandwidths
            /// -    Baseband or IF input waveform options
            /// -    Continuous or triggered demodulation
            /// -  Debug Display in the data analysis tool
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
            /// @param CHAN_TYPE Defines the type of 802.11 Channel. See UTL::APPS::DOT11_CHAN_TYPE for further information.\n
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
            IntS  OfdmDemod               (FloatM1D &measArray, FloatM1D &refArray, const Dot11ChannelType CHAN_TYPE, const Dot11PilotTracking PILOT_TRACK, FloatS ifFreq, const FloatS sampleRate, const Dot11EqualizerTraining EQ_TRAIN, const Dot11Trigger TRIGGER, OfdmEvmData &evmResults, const BoolS &enablePlots = false, const StringS &plotTag = "");
        
            /// @brief Reconstructs an undersampled time domain array
            /// 
            /// @param  measArray Float array of undersampled time domain data
            /// @param  stride    Unsigned undersampling factor (3, 5, 7, 9, etc)
            IntS  Deshuffle         (FloatM1D &measArray, const UnsignedS stride);
            
            /// @brief Reconstructs an undersampled time domain array and downconverts to baseband
            /// 
            /// @param [in] measArray Float array of undersampled time domain data
            /// @param [out] complexOutArray Complex array of reconstructed time domain data at baseband
            /// @param  ifBin FFT bin of the IF carrier signal
            /// @param  stride    Unsigned undersampling factor (3, 5, 7, 9, etc)
            IntS  DeshuffleToComplex(FloatM1D &measArray, FloatM1D &complexOutArray, const UnsignedS ifBin, const UnsignedS stride);
        
            /// @brief Reconstructs an undersampled time domain array and downconverts to baseband
            /// 
            /// This version allows for folding the signal around DC
            /// 
            /// @param [in] measArray Float array of undersampled time domain data
            /// @param [out] complexOutArray Complex array of reconstructed time domain data at baseband
            /// @param  ifBin FFT bin of the IF carrier signal
            /// @param  stride    Unsigned undersampling factor (3, 5, 7, 9, etc)
            IntS  DeshuffleToComplex2(FloatM1D &measArray, FloatM1D &complexOutArray, const UnsignedS ifBin, const UnsignedS stride);
        
        //    /// @brief Display the characteristics of a previously loaded 802.11 RF waveform file (.urf)
        //    /// 
        //    /// @param waveIdString Tag identification string of a previously loaded waveform file
        //    void PlotRfWaveform(const StringS &waveIdString);
              
        
        
            private:
                void Plot (const OfdmPlotData &plotData, const StringS &optionalPlotID);
                void ComputeDebugResults(const FloatM1D &ltfMeas, const FloatM1D &ltfRef, const UnsignedM &numSymbols, const FloatM &sampleRate,   FloatM &magImb, FloatM1D &equalizerMag, FloatM1D &equalizerPhase);
        
                void GatherLeastSquares(const FloatM1D &yvals,const FloatM1D &xvals, const FloatM1D &envelope,FloatM &slope, FloatM &intercept);
        
            /*These are the channel Types and numbers
            "Dot11ChannelType", RF_UNSIGNED
                0  CHAN_UNDEFINED = 0, 
                1  CHAN_HT_20MHZ,          ///< High Throughput 20MHz bandwidth
                2  CHAN_NON_HT_20MHZ,  ///< Legacy 20MHz bandwidth. 802.11a/g 
                3  CHAN_HT_40MHZ,             ///< High Throughput 40MHz bandwidth
                4  CHAN_NON_HT_40MHZ,  ///< Non High Throughput 40MHz bandwidth
                5  CHAN_HT_GF_20MHZ,   ///< Greenfield 20MHz bandwidth
                6  CHAN_HT_GF_40MHZ,     ///< Greenfield 40MHz bandwidth
                7  CHAN_HT_80MHZ,             ///< High Throughput 80MHz bandwidth (802.11ac)
                8  CHAN_HT_160MHZ,            ///< High Throughput 160MHz bandwidth (802.11ac)
                9  CHAN_P              ///< 802.11p Vehicular wireless access
        
        
        
        
            */
                void RegisterRfWaveParameters();
                
                ModDemodLib m_pluginAccess;
                RfWaveform m_waveAccess;
                
        
        };
    }; // namespace APPS
};     // namespace UTL

#endif
