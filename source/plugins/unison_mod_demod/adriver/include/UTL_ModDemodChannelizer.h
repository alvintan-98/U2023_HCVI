/// @file UTL_ModDemodChannelizer.h
/// @brief Signal Channelizer Object
/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodChannelizer.h
//Purpose:       RF Channelization
//Author:        James Kondel
//Copyright:     (c) LTXC 2015
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Apr 3, 2015   Created
/////////////////////////////////////////////////////////////////// 
#pragma once

#include "Unison.h"
#include <set>

#include "UTL_ModDemodLib.h"

#include "UTL_ModDemodPowerSpectrum.h"

namespace UTL {
    namespace APPS {

        class RfChannelizer;
        
        class ChannelParameters
        {
        public:
            FloatS centerFrequency;
            FloatS channelBandwidth;
            FloatS sampleRate;
        };
        
        
        
        
        /// @brief RF Signal Channelization object
        /// 
        /// The Channelizer is a general purpose downconverter and resampling object intended to break up
        /// a signal spectrum into a number of independent channels, each centered at baseband.
        /// It may accept signals which are both entirely real or complex baseband. The channelizer will also
        /// accept signals which have been undersampled. For the undersampled case the channelizer will resequence the time domain signal samples to 
        /// reconstruct the original signal spectrum prior to channelization.
        ///  
        /// In addition to signal channelization this object may also be used for many general purpose processing tasks:
        /// Sample rate change (upsample, downsample, resample), 
        /// Signal filtering, 
        /// Downconversion to baseband,
        /// Spectrum shifting, etc. 
        /// 
        /// The channelizer object must first be instantiated with the sample rate and signal type (real, complex) specified. At this point any number of independent channels
        /// may be added to the object for processing using the AddChannel method. The user is responsible for keeping track of the channel ID, which is an integer value 
        /// returned by the AddChannel method which identifies a particular channel. After calling the Channelize method this channel ID is then passed as an argument to the RetrieveTimeDomain
        /// method to extract the time domain signal for the desired channel. 
        /// 
         
        class Channelizer
        {
        
        public:
            /// @brief Constructor for the signal channelizer
            /// 
            /// At the very least the channelizer must know the sample rate of the time domain data to be processed and
            /// also if the data is complex (interleaved real/imag pairs). Optionally the startFrequency of the spectrum may be 
            /// specified so that all following frequency parameters will be referenced to this startFreq. Additionally, a sampling ratio may be
            /// specified for the case where the capture is undersampled.
            /// 
            /// @param sampleRate Sample rate of the waveform to be processed
            /// @param isComplex Set true to indicate that the waveform to be processed is complex. Set false if the waveform is real
            /// @param startFreq This parameter indicates the starting frequency of the waveform to be processed. Default is 0Hz. All frequency parameters of the channelizer object are referenced to this startFreq value
            /// @param samplingRatio This parameter sets the sampling ratio for undersampled waveforms. This parameter should be set to 1 if the waveform is not undersampled. For the undersampled case it may be set to 3, 5, 7, etc depending on how the undersampling is accomplished. 
           /// 
            Channelizer(const FloatS &sampleRate, const BoolS &isComplex, const FloatS &startFreq = 0, const IntS &samplingRatio = 1);
            
            /// @brief Copy constructor
            Channelizer(const Channelizer& that);
            
            /// @brief Copy assignment operator
            Channelizer& operator=(const Channelizer& that);
            
            /// @brief Destructor
            ~Channelizer();
            
            //Add a channel to the channelizer, return value is the channel ID
            /// @brief Method for adding an output channel to the channelizer
            /// 
            IntS AddChannel(const FloatS &centerFrequency, const FloatS &channelBandwidth, const FloatS &sampleRate);
            
            /// @brief Method for removing an output channel
            void RemoveChannel(const  IntS &ChannelID);
            
            /// @brief Print the current channels to the dataviewer
            void PrintChannels();
        
            void EnableErrorChecking(const BoolS &enable);
        
            /// @brief Process the time domain signal 
            void Channelize(FloatM1D &timeDomain);
            
            
            /// @brief Extract the time domain data for a specific channel after processing
            void RetrieveTimeDomain(const  IntS &ChannelID, FloatM1D &timeDomain );
            
            /// @brief Extract the raw complex spectrum for the input time domain signal
            void RetrieveTotalSpectrum(FloatM1D &spectrum);
            
            /// @brief Get the RfPowerSpectrum representation of the input time domain signal
            RfPowerSpectrum GetTotalPowerSpectrum();
            
            void  RetrieveTotalSpectrum(RfPowerSpectrum &spec);
             
        private:
            void Cleanup();
            void CleanupChannelizers();
        
            std::map<IntS, ChannelParameters> m_channelMap;
            std::map<IntS, int> m_channelIdMap;
            std::set<SITE> m_sites;
            
            IntS m_carrierId;
            
            FloatS m_SampleRate;
            FloatS m_effectiveSampleRate;
            FloatS m_StartFreq;
            IntS m_SamplingRatio;
            BoolS m_isComplex;
            
            std::vector<RfChannelizer*> m_channelizers;
            
            
            ModDemodLib m_pluginAccess;
        
        };
        
        
        
        
        
    }; // namespace APPS
};     // namespace UTL
