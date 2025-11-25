/** @file UTL_ModDemodHardware.h
 * @brief Low level RF Source and Measure API
 * 
 */


/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodHardware.h
//Purpose:       RF Modulation Demodulation Hardware Control
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Nov 17, 2011   Created
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_DEMOD_HW_H_
#define _MOD_DEMOD_HW_H_

#include "Unison.h"
#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodPowerSpectrum.h"
#include "UTL_ModDemodEnvelope.h"
#include "UTL_ModDemodTrigger.h"
#include "UTL_ModDemodIQCorrection.h"
#include "UTL_ModDemodBaseCalc.h"
#include "UTL_ModDemodRfWaveformInfo.h"
 
#include <vector>
namespace UTL {
    namespace APPS {

        #define MD_HW_MSR_SETUP_STRING "LTXC_MD_MEASURE_SETUP"
        #define NIGHTHAWK_TRIGGER_SYNCREF "LTXC_NIGHTHAWK_DUT_TRIGGER"
        
        //Forward declarations
        class BasicRfWaveform;
        class IqCorrectorManager;
        class IqCorrectorEntry;
        
        /// RF Subsystem type  
        enum RF_TYPE{RF_TYPE_NONE = 0,  ///< No RF Subsystem
                     RF_TYPE_32,        ///< DragonRF with DIG-HSB digitizer
                     RF_TYPE_16,        ///< XRF with DIG-HSB digitizer
                     RF_TYPE_NH,        ///< Nighthawk
                     RF_TYPE_32_HB,      ///< DragonRF with DIG-HB digitizer
                     RF_TYPE_RAVEN,      ///< RAVEN
                     RF_TYPE_RED_DRAGON,      ///< RED_DRAGON
                     RF_TYPE_RED_DRAGON_WD      ///< RED_DRAGON
                    };
                     
        /// RF Subsystem type       
        typedef EnumS <RF_TYPE> RfHardwareType;
        
        /// RF Site setup Mode
        /// Sets the site context during hardware setup
        enum RF_SITE_SETUP_MODE{
            RF_SELECTED_SITES,  ///<RF hardware is setup only for the currently selected sites
            RF_LOADED_SITES,    ///<RF hardware is setup for loaded sites
            RF_ACTIVE_SITES     ///<RF hardware is setup for the currently active sites
        };
        /// RF Site Setup Mode
        typedef EnumS<RF_SITE_SETUP_MODE> RfSiteSetupMode;
        
        /// RF Ranging Mode
        /// 
        /// Many of the supported RF subsystems provide source and measure ranging modes
        /// which are optimized for either linearity or SNR. This enumeration allows the user
        /// to select which of these modes to use on either the source or measure. 
        /// Typically high linearity is used for measurements such as IP3, ACLR/ACPR and narrow band modulation analysis.
        /// High SNR mode is most often used for wide bandwidth modulation analysis 
        enum RF_RANGING_MODE
        {   
            RF_RANGE_DEFAULT,       ///<Allow the API to select the appropriate mode based on measurement parameters
            RF_RANGE_HIGH_LINEARITY, ///<High linearity mode
            RF_RANGE_HIGH_SNR,        ///<High SNR mode
            RF_RANGE_ENHANCED_SNR      ///<Enhanced SNR mode
        };         
        /// RF Ranging Mode                        
        typedef EnumS<RF_RANGING_MODE> RfRangingMode;
        
        /// Source Sideband Mode
        enum SIDEBAND_MODE{RF_UPPER_SIDEBAND=0, RF_LOWER_SIDEBAND}; typedef EnumS<SIDEBAND_MODE>   RfSidebandMode;
        
        /// RF Source Power Mode
        /// 
        /// The RF source level may be specified in peak or average power.
        /// The default mode utilized by the RF Source API's in this library is average power.
        /// When average power is selected the source API will retrieve the waveform peak to average ratio
        /// and apply this ratio to the source power level provided by the user. 
        /// When peak power is selected the provided power level will be programmed directly and peak to average
        /// ratio will be ignored. 
        enum SOURCE_POWER_MODE{ RF_POWER_AVERAGE=0,  ///< Average Power Mode
                                RF_POWER_PEAK        ///< Peak Power Mode
                                }; 
        
        /// RF Source Power Mode
        typedef EnumS<SOURCE_POWER_MODE> RfSourcePowerMode;
        
        /// RF Baseband Source
        /// Selects the instrument used for modulated baseband signal generation.
        /// The options are the arbitrary waveform generator integrated in the tester
        /// or the wideband awg option on RedDragon testers.
        /// The default is the integrated system awg.
        enum RF_BASEBAND_SOURCE
        {
            SYSTEM_AWG, 
            EXTERNAL_AWG
        };
        
        /// RF Baseband Source
        typedef EnumS<RF_BASEBAND_SOURCE> RfBasebandSourceS;
        
        enum IQ_CAL_STATUS
        {
            CAL_NOT_RUN,
            CAL_RUN,
            CAL_FAIL,
            CAL_READ_FROM_FILE
        };
        
        typedef EnumM<IQ_CAL_STATUS> IqCalStatusM;
        
        class MeasureFilterCombo

        {
            public:
            MeasureFilterCombo(const FloatS &DigFilterFreq, const FloatS &IfFilterFreq, const FloatS &DiplexerFreq);
            MeasureFilterCombo(const FloatS &DigFilterFreq, const FloatS &IfFilterFreq, const FloatS &DiplexerFreq, const DSPFilterTypeS &digitizerFilterType, const RFFilterTypeS &rfFilterType);
            ~MeasureFilterCombo();
            
            FloatS DigFilterFreq() const;
            FloatS IfFilterFreq() const;
            FloatS DiplexerFreq() const;
            
            DSPFilterTypeS DigFilterType() const;
            RFFilterTypeS RfFilterType() const;
           //@cond INTERNAL 
            private:
            class MeasureFilterComboImpl;
            std::unique_ptr<MeasureFilterComboImpl> m_filterCombo;
            
            MeasureFilterCombo(const MeasureFilterCombo&) = delete;
            MeasureFilterCombo(MeasureFilterCombo&&) = delete;
            MeasureFilterCombo& operator=(const MeasureFilterCombo&) = delete;
            MeasureFilterCombo& operator=(MeasureFilterCombo&&) = delete;
            //@endcond
        };
        
        class SampleRateCombo
        {
            public:
            SampleRateCombo(const FloatS &ConverterRate, const UnsignedS &DecimationRatio);
            ~SampleRateCombo();
            
            FloatS ConverterRate() const;
            UnsignedS DecimationRatio() const;
            FloatS SampleRate() const;

            public:

			SampleRateCombo(const SampleRateCombo& other);
            SampleRateCombo(SampleRateCombo&& other) noexcept;
            SampleRateCombo& operator=(const SampleRateCombo& other);
            SampleRateCombo& operator=(SampleRateCombo&& other) noexcept;
           //@cond INTERNAL 
                   
			private:
            class SampleRateComboImpl;
            std::unique_ptr<SampleRateComboImpl> m_sampleRateCombo;
            //@endcond
        };
        
        /// @brief EnvelopePowerMeasureSetup is a class whose object can used as input to the MeasureSetup API for envelope power measurement
        /*! 
         *  The EnvelopePowerMeasureSetup object can be instantiated with either of the following pair of inputs:
         *   -# Time gate start and time gate duration in seconds
         *   -# Hold and Window length in samples.
         */
        class EnvelopePowerMeasureSetup
        {
            public:
            /// @brief Constructor that accepts time gate start and duration(in seconds) as inputs
            /// 
            /// @param [in] timeGateStart Start of the envelope power measurement window in seconds
            /// @param [in] timeGateDuration Duration of the envelope power measurement window in seconds
            /// @param [in] decimation Decimation ratio. Valid power decimation values are 1(default),2, or 4. The total combined decimation of the capture memory path and power meter path cannot exceed the total decimation supported by the instrument.
            EnvelopePowerMeasureSetup(const FloatS &timeGateStart, const FloatS &timeGateDuration, const UnsignedS decimation = 1);
            /// @brief Constructor that accepts hold and window length(in samples) as inputs
            /// 
            /// @param [in] holdSamples Number of samples to hold before accumulation. For the WDSP, hold must be a modulo 8 value.
            /// @param [in] windowSamples The window size in samples. For the WDSP, window size must be a modulo 8 value.
            /// @param [in] decimation Decimation ratio. Valid power decimation values are 1(default),2, or 4. The total combined decimation of the capture memory path and power meter path cannot exceed the total decimation supported by the instrument.
            EnvelopePowerMeasureSetup(const UnsignedS &holdSamples, const UnsignedS &windowSamples, const UnsignedS decimation = 1);
            ~EnvelopePowerMeasureSetup();
            
            FloatS TimeGateStart() const;
            FloatS TimeGateDuration() const;
            UnsignedS Hold() const;
            UnsignedS Window() const;
            UnsignedS Decimation() const;
            
            public:

			EnvelopePowerMeasureSetup(const EnvelopePowerMeasureSetup& other);
            EnvelopePowerMeasureSetup(EnvelopePowerMeasureSetup&& other) noexcept;
            EnvelopePowerMeasureSetup& operator=(const EnvelopePowerMeasureSetup& other);
            EnvelopePowerMeasureSetup& operator=(EnvelopePowerMeasureSetup&& other) noexcept;
           //@cond INTERNAL 
                   
			private:
            class EnvelopePowerMeasureSetupImpl;
            std::unique_ptr<EnvelopePowerMeasureSetupImpl> m_EnvelopePowerMeasureSetup;
            //@endcond
            
            
        };      
        
        /// RF Hardware Control
        class ModDemodHw
        {
        
        public:
            ModDemodHw();
            ~ModDemodHw();
            
             ModDemodHw& operator=(const ModDemodHw& that);
             ModDemodHw(const ModDemodHw& that);
            
            /// @brief Returns the RF Instrument connected to the system
            RfHardwareType GetHardwareType();
            
            /// @brief Enable/Disable warning printout to the Dataviewer
            /// 
            /// Warning messages are printed to the Dataviewer by default. These warnings
            /// include messages related to acquisition timeouts, measurement overrange, 
            /// missing waveform parameters, invalid settings, etc. This API allows
            /// for these messages to be disabled if desired. 
            void EnableHardwareWarningMessages(const bool& enableWarnings=true);
            
            /// @brief Defines the multisite hardware setup mode for the RF Source hardware
            /// 
            /// Defines if the source hardware will be setup across loaded sites or selected sites. 
            /// Default is loaded sites. 
            void SetSourceSiteMode(const RfSiteSetupMode &mode);
            
            void SetSourceRangingMode(const RfRangingMode &mode);
            RfRangingMode GetSourceRangingMode();
            
            /// @brief Returns the site setup mode for the source
            RfSiteSetupMode GetSourceSiteMode();
            
            /// @brief Returns the site setup mode for the measure
            RfSiteSetupMode GetMeasureSiteMode();
            
            /// @brief Defines the multisite hardware setup mode for the RF measure hardware
            /// const DSPFilterTypeS &digitizerFilterType
            /// Defines if the source hardware will be setup across loaded sites or selected sites. 
            /// Default is loaded sites. 
            void SetMeasureSiteMode(const RfSiteSetupMode &mode);
            
            
            void SetMeasureTimeDomainCorrection(const BoolS &enable){m_measureTimeDomainCorrectionEnabled=enable;};
            BoolS GetMeasureTimeDomainCorrection(){return(m_measureTimeDomainCorrectionEnabled);};
            
            /// @brief Defines the ranging mode to be used for the measurement
            void SetMeasureRangingMode(const RfRangingMode &mode);
            
            RfRangingMode GetMeasureRangingMode();
            
            /// @brief Configures the RF measure hardware to make an aquisition
            /// 
            /// This API configures the RF measure hardware and digitizer to make a non-complex waveform capture. 
            /// 
            /// @param [in] measurePin   RF measure pins to be used for the measurement.
            /// @param [in] measureLevel Expected signal level into the RF measure port, in dBm.
            /// @param [in] measureFrequency Center frequency of the signal to be measured, in Hz.
            /// @param [in] rfLoOffset Frequency of the measure LO relative to the programmed center frequency (measureFrequency), in Hz.
            /// @param [in] sampleRate Sampling frequency of the measure digitizer, in Hz.
            /// @param [in] numSamples Number of samples to acquire with the digitizer. 
            /// @param [in] numAverages Number of waveform periods to average.
            /// @param [in] filterDigitizer Cutoff frequency of the digitizer low pass filter in Hz. Note, this will select the physical filter which is nearest and above the specified cutoff frequency. 
            /// @param [in] filterIfPath Cutoff frequency of the IF Path low pass filter in Hz. Note, this will select the physical filter which is nearest and above the specified cutoff frequency.
            /// @param [in] trigger Optional
            void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &rfLoOffset, const FloatS &sampleRate, const UnsignedS &numSamples, const UnsignedS &numAverages, const FloatS &filterDigitizer, const FloatS &filterIfPath, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE); //10 params
            
            /// @brief Configures the RF measure hardware to make an aquisition
            /// 
            /// This API configures the RF measure hardware and digitizer to make a non-complex waveform capture. 
            /// 
            /// @param [in] measurePin   RF measure pins to be used for the measurement.
            /// @param [in] measureLevel Expected signal level into the RF measure port, in dBm.
            /// @param [in] measureFrequency Center frequency of the signal to be measured, in Hz.
            /// @param [in] rfLoOffset Frequency of the measure LO relative to the programmed center frequency (measureFrequency), in Hz.
            /// @param [in] srCombo SampleRateCombo object.
            /// @param [in] numSamples Number of samples to acquire with the digitizer. 
            /// @param [in] numAverages Number of waveform periods to average.
            /// @param [in] filterDigitizer Cutoff frequency of the digitizer low pass filter in Hz. Note, this will select the physical filter which is nearest and above the specified cutoff frequency. 
            /// @param [in] filterIfPath Cutoff frequency of the IF Path low pass filter in Hz. Note, this will select the physical filter which is nearest and above the specified cutoff frequency.
            /// @param [in] trigger Optional
            void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &rfLoOffset, const SampleRateCombo &srCombo, const UnsignedS &numSamples, const UnsignedS &numAverages, const FloatS &filterDigitizer, const FloatS &filterIfPath, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE); 
            
            
            /// @brief Configures the RF measure hardware to make an acquisition
            /// 
            /// This API configures the RF measure hardware and digitizer to make a complex waveform capture. 
            /// 
            /// @param [in] measurePin   RF measure pins to be used for the measurement.
            /// @param [in] measureLevel Expected signal level into the RF measure port, in dBm.
            /// @param [in] measureFrequency Center frequency of the signal to be measured, in Hz.
            /// @param [in] rfLoOffset Frequency of the measure LO relative to the programmed center frequency (measureFrequency), in Hz.
            /// @param [in] sampleRate Sampling frequency of the measure digitizer, in Hz.
            /// @param [in] numSamples Number of samples to acquire with the digitizer. 
            /// @param [in] numAverages Number of waveform periods to average.
            /// @param [in] filterDigitizer Cutoff frequency of the digitizer low pass filter in Hz. Note, this will select the physical filter which is nearest and above the specified cutoff frequency. 
            /// @param [in] filterIfPath Cutoff frequency of the IF Path low pass filter in Hz. Note, this will select the physical filter which is nearest and above the specified cutoff frequency.
            /// @param [in] digLoFrequency Frequency of the digitizer digital downconverter LO signal, in Hz; 
            /// @param [in] trigger Optional
            void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &rfLoOffset, const FloatS &sampleRate, const UnsignedS &numSamples, const UnsignedS &numAverages,  const FloatS &filterDigitizer, const FloatS &filterIfPath, const FloatS &digLoFrequency, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE); 
            
            /// @brief Configures the RF measure hardware to make an acquisition
            /// 
            /// This API configures the RF measure hardware and digitizer to make a complex waveform capture. 
            /// 
            /// @param [in] measurePin   RF measure pins to be used for the measurement.
            /// @param [in] measureLevel Expected signal level into the RF measure port, in dBm.
            /// @param [in] measureFrequency Center frequency of the signal to be measured, in Hz.
            /// @param [in] rfLoOffset Frequency of the measure LO relative to the programmed center frequency (measureFrequency), in Hz.
            /// @param [in] srCombo SampleRateCombo object.
            /// @param [in] numSamples Number of samples to acquire with the digitizer. 
            /// @param [in] numAverages Number of waveform periods to average.
            /// @param [in] filterDigitizer Cutoff frequency of the digitizer low pass filter in Hz. Note, this will select the physical filter which is nearest and above the specified cutoff frequency. 
            /// @param [in] filterIfPath Cutoff frequency of the IF Path low pass filter in Hz. Note, this will select the physical filter which is nearest and above the specified cutoff frequency.
            /// @param [in] digLoFrequency Frequency of the digitizer digital downconverter LO signal, in Hz; 
            /// @param [in] trigger Optional
            void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &rfLoOffset, const SampleRateCombo &srCombo, const UnsignedS &numSamples, const UnsignedS &numAverages,  const FloatS &filterDigitizer, const FloatS &filterIfPath, const FloatS &digLoFrequency, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE); 
            
            /// @brief Configures the RF measure hardware to make an acquisition
            /// 
            /// This API configures the RF measure hardware and digitizer to make a complex waveform capture. 
            /// 
            /// @param [in] measurePin   RF measure pins to be used for the measurement.
            /// @param [in] measureLevel Expected signal level into the RF measure port, in dBm.
            /// @param [in] measureFrequency Center frequency of the signal to be measured, in Hz.
            /// @param [in] rfLoOffset Frequency of the measure LO relative to the programmed center frequency (measureFrequency), in Hz.
            /// @param [in] sampleRate Sampling frequency of the measure digitizer, in Hz.
            /// @param [in] numSamples Number of samples to acquire with the digitizer. 
            /// @param [in] numAverages Number of waveform periods to average.
            /// @param [in] filterDigitizer Cutoff frequency of the digitizer low pass filter in Hz. Note, this will select the physical filter which is nearest and above the specified cutoff frequency. 
            /// @param [in] filterIfPath Cutoff frequency of the IF Path low pass filter in Hz. Note, this will select the physical filter which is nearest and above the specified cutoff frequency.
            /// @param [in] digLoFrequency Frequency of the digitizer digital downconverter LO signal, in Hz;
            /// @param [in] envPwrMeasSetup EnvelopePowerMeasureSetup object 
            /// @param [in] trigger Optional
            void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &rfLoOffset, const FloatS &sampleRate, const UnsignedS &numSamples, const UnsignedS &numAverages,  const FloatS &filterDigitizer, const FloatS &filterIfPath, const FloatS &digLoFrequency, const EnvelopePowerMeasureSetup &envPwrMeasSetup, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE); 

                           
            void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &rfLoOffset, const FloatS &sampleRate, const UnsignedS &numSamples, const UnsignedS &numAverages,  const FloatS &filterDigitizer, const DSPFilterTypeS &digitizerFilterType, const FloatS &filterIfPath, const FloatS &digLoFrequency, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE); 
            void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &rfLoOffset, const SampleRateCombo &srCombo, const UnsignedS &numSamples, const UnsignedS &numAverages,  const FloatS &filterDigitizer, const DSPFilterTypeS &digitizerFilterType, const FloatS &filterIfPath, const FloatS &digLoFrequency, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);           
            void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &rfLoOffset, const FloatS &sampleRate, const UnsignedS &numSamples, const UnsignedS &numAverages,  const FloatS &filterDigitizer, const DSPFilterTypeS &digitizerFilterType, const FloatS &filterIfPath, const FloatS &digLoFrequency, const EnvelopePowerMeasureSetup &envPwrMeasSetup, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);           
           
            void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &rfLoOffset, const FloatS &sampleRate, const UnsignedS &numSamples, const UnsignedS &numAverages,  const FloatS &filterDigitizer, const DSPFilterTypeS &digitizerFilterType, const FloatS &filterIfPath,  RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE); 
            void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &rfLoOffset, const SampleRateCombo &srCombo, const UnsignedS &numSamples, const UnsignedS &numAverages,  const FloatS &filterDigitizer, const DSPFilterTypeS &digitizerFilterType, const FloatS &filterIfPath,  RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);            
            
            void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &rfLoOffset, const FloatS &sampleRate, const UnsignedS &numSamples, const UnsignedS &numAverages, const MeasureFilterCombo &filtCombo, const FloatS &digLoFrequency, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE); 
            void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &rfLoOffset,  const SampleRateCombo &srCombo, const UnsignedS &numSamples, const UnsignedS &numAverages, const MeasureFilterCombo &filtCombo, const FloatS &digLoFrequency, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE); 
            void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &rfLoOffset, const FloatS &sampleRate, const UnsignedS &numSamples, const UnsignedS &numAverages, const MeasureFilterCombo &filtCombo, const FloatS &digLoFrequency, const EnvelopePowerMeasureSetup &envPwrMeasSetup, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);
            
            /// @brief Configures the RF measure hardware to make an acquisition
            void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &captureBandwidth, const FloatS &capturePeriod, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE); 
            
            /// @brief Configures the RF measure hardware to make an acquisition
            void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &captureBandwidth, const FloatS &capturePeriod, const UnsignedS &numAverages, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE); 
            
            /// @brief Sets and enables the measurement time gate
            /// 
            /// This defines the subset of the acquired signal to be read back from the measure digitizer.
            /// NOTE: The time gate parameters are reset after execution of any MeasureSetup API. 
            /// Therefore the time gate must be reprogrammed after each call to MeasureSetup 
            /// 
            /// @param [in] offsetSamples Samples offset relative to the beginning of the capture where the data readback should begin
            /// @param [in] readbackSamples Number of samples to readback from the digitizer
            /// @param [in] enforceArraySizeOptimization Allow the library to override the readbackSamples parameter and select a number of samples greater than or equal to readbackSamples
            ///             which has been selected for optimized post processing speed. 
            void SetMeasureReadbackTimeGate(const UnsignedM &offsetSamples, const UnsignedS &readbackSamples, const bool &enforceArraySizeOptimization = true);
        
        
            /// @brief Sets and enables the measurement time gate
            /// 
            /// This defines the subset of the acquired signal to be read back from the measure digitizer.
            /// NOTE: The time gate parameters are reset after execution of any MeasureSetup API. 
            /// Therefore the time gate must be reprogrammed after each call to MeasureSetup 
            /// 
            /// @param [in] offsetPeriodSeconds Period of time in seconds, relative to the beginning of the capture, where data readback should begin
            /// @param [in] readbackPeriodSeconds Period of time in seconds to readback from the digitizer. 
            void SetMeasureReadbackTimeGate(const FloatM &offsetPeriodSeconds, const FloatS &readbackPeriodSeconds);
  
            
            /// @brief Initiates and completes a capture with the RF measure hardware. 
            /// 
            /// Initiates a previously setup RF measurement (see MeasureSetup). 
            /// This API will wait for (numSamples/sampleRate) * numAverages * 1.5 for the capture to complete. 
            /// 
            /// @return Returns true if the capture completed, false if the capture timed out.
            BoolM Measure();
            
            
          /// @brief Initiates a capture with the RF measure hardware
            /// 
            /// Initiates a previously setup RF measurement (see MeasureSetup).
            /// This API will NOT WAIT for the capture to complete and MUST be followed 
            /// with a call to WaitForMeasure();
            /// 
            /// NOTE: Trigger parameters to this API are deprecated and have been replaced with RfTriggerSource objects.
            /// In time these arguments may be removed. Please use the default arguments for new code (ex: StartMeasure())
            void StartMeasure(const StringS &syncRef = "", const RfTriggerEdgeMode &triggerEdge = RF_RISING_EDGE );
            
            /// @brief Initiates a capture with the RF measure hardware
            /// 
            /// Initiates a previously setup RF measurement (see MeasureSetup).
            /// This API will NOT WAIT for the capture to complete and MUST be followed 
            /// with a call to WaitForMeasure();
            /// 
            /// NOTE: Trigger parameters to this API are deprecated and have been replaced with RfTriggerSource objects.
            /// In time these arguments may be removed. Please use the default arguments for new code (ex: StartMeasure())
            void StartMeasure(const FloatM &rfTriggerLevel, const FloatS &filterPeriod,  const FloatM &triggerDelay, const RfTriggerEdgeMode &triggerEdge = RF_RISING_EDGE);
            
            /// @brief Waits for a measurement initiated with the StartMeasure API to complete. 
            BoolM WaitForMeasure(const FloatS &timeoutPeriod);
            
            /// @brief Initiates and completes a capture with the RF measure hardware. 
            /// 
            /// Initiates a previously setup RF measurement (see MeasureSetup). 
            /// This API will wait for a user specified amount of time for the capture to complete. 
            /// 
            /// @param [in] timeout Time in seconds that the API will wait for the capture to complete.
            /// 
            /// @return Returns true if the capture completed, false if the capture timed out.
            BoolM Measure(const FloatS &timeout);
            
        
            /// @brief Returns the period in seconds of the most recent capture
            FloatS GetMeasurePeriod();
            
            /// @brief Returns the time domain waveform of the most recent capture
            /// 
            /// @param [in] calibrated Time domain scaling by the RF calibration factor will be applied if set true
            /// 
            /// @return Returns a FloatM1D array of time domain data, either complex or real depending on measure setup. 
            virtual FloatM1D GetMeasureTimeDomain(const BoolS &calibrated=true);
            
            virtual FloatM1D GetMeasureUserComplexTimeDomain(const FloatS &userSampleRate, const FloatS &signalCenterFrequency, const FloatS &signalBandwidth, const BoolS &calibrated = true);
            
            /// @brief Allows setting of the time domain array cache internal to the ModDemodHw class. Useful for simulation
            virtual void SetMeasureTimeDomain(const FloatM1D &timeDomain);
            virtual void SetMeasureTimeDomain(const FloatM1D &timeDomain, const FloatS &sampleRate, const BoolS &isComplex = false);
            
            /// @brief Returns the RF calibration factor in dB. This can be used to calibrate time domain data (after converting to linear scale) or directly applied to power measurement results. 
            /// 
            /// Returns the RF calibration factor in dB which can be used to calibrate the raw uncalibrated time domain data or other custom measurements. 
            /// This value is a single factor which represents the scale factor for the entire receiver chain from the RF port to the digitizer. 
            /// It is a combination of both the RF and IF calibration factors provided by the system for the currently selected measurement setup. 
            /// 
            /// @return Returns the RF calibration factor in dB
            FloatM   GetMeasureCalfactor();
            
            /// @brief Returns a RfPowerSpectrum object created from the captured signal. 
            /// 
            /// Creates and returns a RfPowerSpectrum object from the captured signal. This spectrum object will be created
            /// with the same resolution bandwidth as specified by the MeasureSetup.\n
            virtual RfPowerSpectrum GetMeasurePowerSpectrum(  );
            
            /// @brief Returns a RfPowerSpectrum object created from the captured signal. 
            /// 
            /// Creates and returns a RfPowerSpectrum object from the captured signal. The spectrum object will be created
            /// with the specified resolution bandwidth, or as close to the specified resolution bandwidth as possible given the 
            /// capture parameters.
            /// @param [in] desiredRbw Desired resolution bandwidth specified in Hz. 
            /// @param [in] allowCompensationForHiSideLo Optional
            /// @param [in] percentOverlap Optional
            /// @param [in] detectorMode Optional
            /// 
            /// @return Returns a RfPowerSpectrum object. 
            virtual RfPowerSpectrum GetMeasurePowerSpectrum(const FloatS &desiredRbw, const BoolS &allowCompensationForHiSideLo = true, const FloatS &percentOverlap = 0.9, const SpectrumDetectorMode &detectorMode = SPECTRUM_DET_AVG);
            
            /// @brief Returns a RfEnvelope object created from the captured signal. 
            /// 
            /// Creates and returns a RfEnvelope object from the captured signal. 
            /// 
            /// @return Returns a RfEnvelope object.
            RfEnvelope GetMeasureEnvelope();
            
         
            /// @brief Dumps hardware status to dataviewer
            virtual void PrintHardwareSetup();
         
            /// @brief Get measure pin used on previously setup measurement
            PinM GetMeasurePinCache(){return(m_MeasurePinCache);};
            
            /// @brief Get number of samples used on previously setup measurement
            UnsignedS GetMeasureNumSamplesCache(){return(m_NumSamplesCache);};
            
            /// @brief Get complex data flag from previously setup measurement
            BoolS   GetMeasureIsComplexCache(){return(m_IsComplexCache);};
            
            /// @brief Get sample rate used on previously setup measurement
            FloatS  GetMeasureSampleRateCache(){return(m_SampleRateCache);};
            
            /// @brief Get number of DRE averages used on the previously setup measurement
            UnsignedS GetMeasureNumAveragesCache(){return(m_NumAveragesCache);};
            
            /// @brief Get RF frequency used on the previously setup measurement
            FloatS  GetMeasureFreqCache(){return(m_MeasureFreqCache);};
            
            /// @brief Get LO offset used on the previously setup measurement
            FloatS  GetMeasureLoOffsetCache(){return(m_loOffsetCache);};
            
            /// @brief Get Digitizer LO used on the previously setup measurement
            FloatS  GetMeasureDigLoFreqCache(){return(m_DigLoFreqCache);};
            
            /// @brief Get the trigger source type used on the previously setup measurement
            RfTriggerSourceType GetMeasureTriggerSourceTypeCache(){return(m_MeasureTriggerSourceType);};
            
            /// @brief Get the time gate offset samples used on the previously setup measurement
            UnsignedM GetMeasureReadbackOffsetSampleCache(){return(m_OffsetSamples);};
            
            /// @brief Get the time gate readback samples used on the previously setup measurement
            UnsignedS GetMeasureReadbackSamplesCache(){return(m_ReadbackSamples);};
            
            /// @brief Get the RF setup name used on the previously setup measurement
            StringS GetMeasureCurrentSetupCache(){return(m_CurrentMeasureSetupNameCache);};
           
            /// @brief Get the status of the overrange flag retrieved after the measurement was completed
            BoolM GetMeasureOverrangeCache(){return(m_measureOverrange);};
            
            /// @brief Get the boolean which indicates if a high-side lo configuration was used for the measurement (lo higher in frequency than the carrier)
            BoolS GetMeasureHighSideLoCache(){return(m_HighSideLoCache);};
            /////////////////// 
              
            /// @brief Get the pin utilized on the previously setup RF source
            PinM GetSourcePinCache(){return(m_SourcePinCache);};
                
            /// @brief Get the RF setup name used on the previously setup RF source
            StringS GetSourceCurrentSetupCache(){return(m_CurrentSourceSetupNameCache);};
                
            /// @brief Get the power mode used on the previously setup RF source
            RfSourcePowerMode GetSourcePowerModeCache(){return(m_SourcePowerMode);};
                
            /// @brief Get the status of the RF source split mode used on the previously setup RF source
            BoolS GetSourceSplitModeCache(){return(m_SourceSplitMode);};
            
            /// @brief Get the source level used on the previously setup RF source
            FloatM GetSourceLevelCache(){return(m_SourceLevelCache);};
                
            /// @brief Get the source frequency used on the previously setup RF source
            FloatM GetSourceFrequencyCache(){return(m_SourceFrequencyCache);};
                
            /// @brief Get the waveform name used on the previously setup RF source
            StringS GetSourceCurrentWaveNameCache(){return(m_WaveNameCache);};
                
            /// @brief Get the status of modulation mode for the previously setup RF source
            BoolS GetSourceModulatedCache(){return(m_SourceModulatedCache);};
                
            /// @brief Get the status of the trigger connection for the previously setup RF source
            BoolS GetSourceTriggerConnectedCache(){return(m_SourceTriggerConnected);};
            
            /// @brief Returns the envelope power reading from the digitizer.
            /// 
            /// Envelope power is the average power(in dBm) of the part of the signal from the Digitizer reading covered by the EnvelopePowerMeasureSetup object.
            FloatM GetMeasureEnvelopePower();
            
            /// @brief Print a table of stored waveform parameters to the Dataviewer
            void PrintSourceWaveformTable();
            
            
            /// @brief Source a CW Signal
            /// 
            /// @param [in] SourcePin RF pin where the signal is desired
            /// @param [in] SourceLevel RF Source level in dBm
            /// @param [in] SourceFreq RF Source frequency in Hz
            void SourceCw( const PinM& SourcePin,const FloatM& SourceLevel,const FloatM& SourceFreq);
            
            /// @brief Source two tone waveform
            /// 
            /// Note: This uses the modulator to produce the multitone
            virtual void SourceTwoTone(const PinM& SourcePin, const FloatM &SourceLevel, const FloatM& SourceFreq, const FloatS& ToneSpacing, const BoolS& LoadWave = true );
            
            /// @brief Defines the output power mode for the SourceWaveform API's
            /// 
            /// Defines the operation of the SourceLevel argument to the SourceWaveform API's. RF_POWER_AVERAGE will add the peak to average
            /// ratio of the waveform to the user defined SourceLevel so that the total average power of the signal is equivalent to the 
            /// user specified value. RF_POWER_PEAK does not add the peak to average ratio of the waveform to the output power, so that the
            /// user specified power value defines the peak power of the output waveform. 
            /// 
            /// @param [in] powerMode Rf power setting mode. Either Peak power or average power
            void SetSourcePowerMode(const RfSourcePowerMode &powerMode);
            
            /// @brief Retrieves the source power mode
            RfSourcePowerMode GetSourcePowerMode();
            
            /// @brief Enables/Disables RF source split mode
            void  SetSourceSplitMode(const BoolS &splitEnabled);
            
            /// @brief Enables/Disables RF source split mode and Port Expander split mode (PORTEXP instrument required)
            void  SetSourceSplitMode(const BoolS &splitEnabled, const BoolS &portExpSplitEnabled);
            
            /// @brief Enables/Disables RF Source Modulated level control
            /// 
            /// To enable the modulated level control feature this method must be called before executing the SourceWaveform statement. 
            /// When this feature is enabled, the modulated source signal on the RF source port will be measured simultaneously by the 
            /// receiver on the same port. The measurement is used to esablish a source power adjustment to achieve the programmed output
            /// power on the RF source port. 
            /// 
            /// This feature applies only to DragonRF systems with the Hummingbird digitizer
            /// 
            /// Modulated signals with bandwidths greater than 100MHz require the 400MSps converter license for the Hummingbird digitizer. Additionally, 
            /// the tester must be configured such that there are sufficient digitizers available to make all measurements in parallel across all sites. 
            /// 
            /// The level control feature is only capable of leveling signals at powers which are greater than -30dBm and will only run when the waveform is loaded into AWG memory. 
            /// 
            /// @param [in] modulatedAlcEnabled Enables the modulated level control if set true
            void SetSourceModLevelControl(const BoolS &modulatedAlcEnabled);
            
            void ResetSourceModLevelControl();
            
            /// @brief Retrieves the source ALC state
            BoolS GetSourceModLevelControl();
            
            /// @brief Get the status of RF source split mode. 
            BoolS GetSourceSplitMode();
            
            /// @brief Get the status of RF source Port Expander split mode (PORTEXP instrument required)
            BoolS GetSourcePortExpSplitMode();
            
            /// @brief Sets an IQ correction object for the RF source
            void SetIqCorrectionObject(IqCorrector &corrector);
            
            /// @brief Removes the IQ correction object from the RF source
            void UnSetIqCorrectionObject();
            
            
            /// @brief Allows adjusting RF Souce level after a call to SourceWaveform. 
            /// Useful in RF Servo Loops;
            virtual void SetSourceLevel(const FloatM& SourceLevel);
            
            
            /// @brief Allows adjusting the RF Source level after a call to SourceWaveform.
            /// This version also includes a MaxLevel argument which is used to fix the RF source path and RF generator level during Servo loops.
            /// MaxLevel should be set to the maximum power that is expected during the servo loop.
            /// The intent of the MaxLevel mode is to achieve best differential linearity as the servo converges on the required input power level.  
            /// MaxLevel shouldn't change during servo loop, as the SourceLevel argument defines the actual source port power, which is achieved by adjusting internal port attenuation. 
            /// Note: setting MaxLevel too high (for example 6dB above max required level to reach desired servo output power) can lead to non-optimized EVM performance.
            virtual void SetSourceLevel(const FloatM& SourceLevel, const FloatS &MaxLevel);
            
            /// @brief Allows adjusting RF Source level and/or frequency after a call to SourceWaveform or SourceCw.
            void SetSource(const FloatM &SourceLevel, const FloatM &SourceFrequency, const FloatS &MaxLevel);
            
            /// @brief Allows adjusting RF Source level and/or frequency after a call to SourceWaveform or SourceCw.
            void SetSource(const FloatM &SourceLevel, const FloatM &SourceFrequency);
        
            virtual void SourceWaveform( const PinM& SourcePin, const StringS& UrfTag, const FloatM& SourceFrequency, const FloatM& SourceLevel, const BoolS& LoadWave, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE, const UnsignedS &loops = 0);   
            
          
            /// @brief Source Modulated Waveform
            /// 
            /// Sources a waveform on the specified RF SourcePin. 
            /// @param [in] SourcePin RF Pin on which the signal will be sourced
            /// @param [in] waveName Unique name to identify the waveform
            /// @param [in] wave BasicRfWaveform object containing the waveform data to be source from the RF port
            /// @param [in] SourceFrequency RF Carrier frequency
            /// @param [in] SourceLevel RF output power. Specified as average power by default, or peak power if SetSourcePowerMode is called with the RF_POWER_PEAK option
            /// @param [in] LoadWave True to load the waveform data into AWG memory, false if the waveform has already been loaded previously. 
            /// @param [in] trigger Trigger object which defines the trigger behavior of the AWG
            /// @param [in] loops Number of times that the waveform should repeat. A value of 0 indicates an infinitely looping waveform
            virtual  void SourceWaveform( const PinM &SourcePin, const StringS& waveName, const BasicRfWaveform &wave, const FloatM &SourceFrequency, const FloatM &SourceLevel, const BoolS &LoadWave,   RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE, const UnsignedS &loops = 0); 
            
            /// @brief Source Modulated Waveform
            /// 
            /// Sources a waveform on the specified RF SourcePin. 
            /// @param [in] SourcePin RF Pin on which the signal will be sourced
            /// @param [in] waveName Unique name to identify the waveform
            /// @param [in] SourceFrequency RF Carrier frequency
            /// @param [in] SourceLevel RF output power. Specified as average power by default, or peak power if SetSourcePowerMode is called with the RF_POWER_PEAK option
            /// @param [in] iArray Array of "I" time domain data to be loaded into AWG memory
            /// @param [in] qArray Array of "Q" time domain data to be loaded into AWG memory
            /// @param [in] SampleRate Sampling rate of the I and Q arrays
            /// @param [in] LoadWave True to load the waveform data into AWG memory, false if the waveform has already been loaded previously. 
            /// @param [in] trigger Trigger object which defines the trigger behavior of the AWG
            /// @param [in] loops Number of times that the waveform should repeat. A value of 0 indicates an infinitely looping waveform
            virtual  void SourceWaveform( const PinM& SourcePin, const StringS& waveName, const FloatM& SourceFrequency, const FloatM& SourceLevel,FloatM1D iArray, FloatM1D qArray, const FloatS& SampleRate, const BoolS& LoadWave,   RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE, const UnsignedS &loops = 0) ;   //, const UnsignedS &zeroPaddingSamples=0);    
            
              /// @brief Source Modulated Waveform
            /// 
            /// Sources a waveform on the specified RF SourcePin. 
            /// @param [in] SourcePin RF Pin on which the signal will be sourced
            /// @param [in] waveName Unique name to identify the waveform
            /// @param [in] SourceFrequency RF Carrier frequency
            /// @param [in] SourceLevel RF output power. Specified as average power by default, or peak power if SetSourcePowerMode is called with the RF_POWER_PEAK option
            /// @param [in] iArray Array of "I" time domain data to be loaded into AWG memory
            /// @param [in] qArray Array of "Q" time domain data to be loaded into AWG memory
            /// @param [in] SampleRate Sampling rate of the I and Q arrays
            /// @param [in] FilterFreq Specify the baseband filter of the AWG
            /// @param [in] LoadWave True to load the waveform data into AWG memory, false if the waveform has already been loaded previously. 
            /// @param [in] trigger Trigger object which defines the trigger behavior of the AWG
            /// @param [in] loops Number of times that the waveform should repeat. A value of 0 indicates an infinitely looping waveform
            virtual  void SourceWaveform( const PinM& SourcePin, const StringS& waveName, const FloatM& SourceFrequency, const FloatM& SourceLevel,FloatM1D iArray, FloatM1D qArray, const FloatS& SampleRate, const FloatS& FilterFreq, const BoolS& LoadWave, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE, const UnsignedS &loops = 0);    //, const UnsignedS &zeroPaddingSamples=0); 
            
              
            virtual void DeleteSourceWaveforms();  
              
            /// @brief Returns the peak to average ratio stored for a previously loaded source waveform.
            /// 
            /// Returns the peak to average ratio in dB stored for a previously loaded source waveform. Will return UTL_VOID if the waveform is not found
            FloatM GetSourceWaveformPeakToAverageRatio(const StringS &waveName);
            
            /// @brief Starts the modulated RF source
            /// 
            /// This API is used to start or arm the modulated RF source. It is often used after calling SourceWaveform with a 
            /// trigger object enabled. 
            virtual void StartSource();
            
            /// @brief Stops currently running waveform on the specified RF pin
            virtual void StopSourceWaveform(const PinM& SourcePin);
             
            /// @brief Terminates the specified RF pin  
            virtual void Terminate(const PinM &PinVal);
            
            BoolS InventoryUnitPresent(const StringS &iuString);
            
            /// @brief Set the instrument used for modulated signal generation
            void SetBasebandHardware(RfBasebandSourceS option);
            
            /// @brief Get the current modulated baseband source instrument
            RfBasebandSourceS GetBasebandHardware();
            
            
            /// @brief Method to delete all calc  and results objects and their associated settings and data
            void ClearCalcs();
            
            /// @brief Method to delete the results of calculations. Settings, setup data, and calc objects will remain intact.
            void ClearCalcsResults();
            
            void PrintCalcProfile();
            
            /// @brief The StartCalcs will initiate a backgrounded calculation using data captured from an RF measurement.
            /// 
            /// The StartCalcs will read the time domain from the RF signal capture into memory and then initiate the provided calc
            /// on that data. The StartCalcs will block execution until the data transfer is complete and then program execution
            /// will continue with the calculation running in the background. The settings of the calc provided will be used for the
            /// readback, including the pin, number of calc samples, and offset samples. The calc samples and offset will be used to
            /// determine readback samples from the capture. If there are multiple calcs with different samples and offset settings,
            /// the readback will use the minimum required offset and readback samples to satisfy all calcs. Time domain plots from 
            /// results will have a plot bar overlaid on the capture to indicate which segment of the readback samples are being used 
            /// in the calculation. Results from the calculations will be available by creating a corresponding results object with the
            /// same unique string id and pin.
            /// 
            /// @param [in] calc Calc object that will run calculation on captured data
            /// @param [in] DataMode Mode of the data returned from the digitizer, calibrated or raw
            /// @param [in] SimData data array for use on a simulator. On a tester this should be set to UTL_VOID
            void StartCalcs(BaseCalc &calc, const RFDataModeS &DataMode, const FloatM1D &SimData);
            
            /// @brief The StartCalcs will initiate a backgrounded calculation using data captured from an RF measurement.
            /// 
            /// The StartCalcs will read the time domain from the RF signal capture into memory and then initiate the provided calc
            /// on that data. The StartCalcs will block execution until the data transfer is complete and then program execution
            /// will continue with the calculation running in the background. The settings of the calc provided will be used for the
            /// readback, including the pin, number of calc samples, and offset samples. The calc samples and offset will be used to
            /// determine readback samples from the capture. If there are multiple calcs with different samples and offset settings,
            /// the readback will use the minimum required offset and readback samples to satisfy all calcs. Time domain plots from 
            /// results will have a plot bar overlaid on the capture to indicate which segment of the readback samples are being used 
            /// in the calculation. Results from the calculations will be available by creating a corresponding results object with the
            /// same unique string id and pin.
            ///   
            /// @param [in] calc Calc object that will run calculation on captured data
            /// @param [in] calc2 Additional calc object that will run calculation in parallet to first
            /// @param [in] DataMode Mode of the data returned from the digitizer, calibrated or raw
            /// @param [in] SimData data array for use on a simulator. On a tester this should be set to UTL_VOID
            void StartCalcs(BaseCalc &calc, BaseCalc &calc2, const RFDataModeS &DataMode, const FloatM1D &SimData);

            /// @brief The StartCalcs will initiate a backgrounded calculation based on user time domain data array.
            ///  
            /// The StartCalcs will write the input time domain array into memory and then initiate the provided calc on that data. 
            /// The StartCalcs will block execution until the data transfer is complete and then program execution will continue with
            /// the calculation running in the background. The settings of the calc provided will be used for the readback, including
            /// the pin, number of calc samples, and offset samples. The calc samples and offset will be used to determine readback 
            /// samples from the input time domain array. If there are multiple calcs with different samples and offset settings, the
            /// readback will use the minimum required offset and readback samples to satisfy all calcs. Time domain plots from results
            /// will have a plot bar overlaid on the capture to indicate which segment of the readback samples are being used in the 
            /// calculation. Results from the calculations will be available by creating a corresponding results object with the unique
            /// string id and pin. 
            /// 
            /// NOTE: Use this API without hardware setup(no Source and Measure setups), but a measure pin still needs to be defined 
            /// for calc setup
            ///   
            /// @param [in] calc Calc object that will run calculation on user time domain data
            /// @param [in] userData known time series data array from user
            /// @param [in] userDataSampleRate sample rate at which the data in userData is sampled at
            /// @param [in] isComplex true(default) indicates user array has complex(interleaved I and Q) data and false indicates real data
            void StartCalcs(BaseCalc &calc, const FloatM1D &userData, const FloatS userDataSampleRate, const BoolS isComplex = true);

            IntS GetDigitizerType (  );

            /// @brief Sets an IQ correction object for the RF source
            void EnableSourceIqCorrection();
            
            void DisableSourceIqCorrection();
            
            FloatM GetCalResidualError(const StringS &waveName, const PinM &SourcePin, const FloatM &SourceFrequency);
            
            IqCalStatusM GetCalStatus(const StringS &waveName, const PinM &SourcePin, const FloatM &SourceFrequency);
            
            void SetCalDbg(int dbg);

            /// @brief Sets the expected attenuation of the user DSA in the next Source or Measure setup (Port Expander Instrument required)
            /// 
            /// Sets the expected user DSA value to be used in the next source or measure setup.
            /// 
            /// The RF driver will still be configured to supply/expect the user level at DUT, compensating for this added user attenuation.
            /// Only available for the Port Expander ports, RF33 to RF64. Works with both measure and sourcing with the PortExp default/mux path 
            /// (when sourcing with PortExp split mode on, the driver will ignore these user values and pick its own settings to reach the desired 
            /// level at DUT for each site).
            /// 
            /// The following ModDemodHw APIs support User Attenuation: SourceCw(), SourceWaveform(), SourceTwoTone(), SetSource(), MeasureSetup()
            /// 
            /// After a source or measure call utilizes the selected user DSA level, the cache for those pins is reset back to 0.0dB. Therefore, any 
            /// subsequent source or measure setups will go back to the default user DSA values of 0.0dB, unless another SetAttenUser() call is made.
            /// 
            /// @param [in] RfPin RF Pin to apply the user DSA attenuation to in the next RF setup
            /// @param [in] UserAtten  Desired attenuation to configure the user DSA, in dB
            void SetAttenUser (const PinM& RfPin, const FloatM& UserAtten);
            
            FloatM GetAttenUser (const PinM& RfPin);
            
            /**
             * @brief Source Modulated Waveform
             * 
             * @param [in] SourcePin RF Pin on which the signal will be sourced
             * @param [in] SourceFrequency  RF Carrier frequency
             * @param [in] SourceLevel RF output power. Specified as average power by default, or peak power if SetSourcePowerMode is called with the RF_POWER_PEAK option
             * @param [in] Info Waveform Info object that provides access to modulated wave data and parameters needed to source waveform
             * @param [in] LoadWave True to load the waveform data into AWG memory, false if the waveform has already been loaded previously. 
             * @param [in] trigger Trigger object which defines the trigger behavior of the AWG
             * @param [in] loops Number of times that the waveform should repeat. A value of 0 indicates an infinitely looping waveform
             */
            void SourceWaveform( const PinM& SourcePin, const FloatM& SourceFrequency, const FloatM& SourceLevel, const RfModulation::RfWaveformInfo& Info, const BoolS& LoadWave, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE, const UnsignedS &loops = 0);
              

        private:
            RF_TYPE  RfSubsystem;
            bool     m_SimulationMode;
            RF_SITE_SETUP_MODE m_SourceSetupMode;
            RF_SITE_SETUP_MODE m_MeasureSetupMode;
                
            RfRangingMode m_MeasureRangingMode;
            RfRangingMode m_SourceRangingMode;
                 
            bool m_warningsEnabled;
                
            //Measure Cache
            PinM m_MeasurePinCache;
            UnsignedS m_NumSamplesCache;
            BoolS m_IsComplexCache;
            FloatS m_SampleRateCache;
            UnsignedS m_NumAveragesCache;
            FloatM1D m_DigitizerWaveformCache;
            BoolS m_MeasureIsComplete;
            FloatS m_MeasureFreqCache;
            FloatS m_loOffsetCache;
            BoolS m_envelopeTriggerCache;
            BoolS m_dutTriggerCache;
            FloatS m_DigLoFreqCache;
            RfTriggerSourceType m_MeasureTriggerSourceType;
            UnsignedM m_OffsetSamples;
            UnsignedS m_ReadbackSamples;
            StringS m_CurrentMeasureSetupNameCache;
            BoolM m_measureOverrange;
            BoolS m_HighSideLoCache;
            BoolS m_measureTimeDomainCorrectionEnabled;
                
            //Static calfactors, not accounting for IF flatness
            FloatM m_IfCalfactor;
            FloatM m_RfCalfactor;
                
            //Source Cache
            PinM m_SourcePinCache; 
            StringS m_CurrentSourceSetupNameCache;
            RfSourcePowerMode m_SourcePowerMode;
            BoolS m_SourceSplitMode;
            FloatM m_SourceLevelCache;
            FloatM m_SourceFrequencyCache;
            StringS m_WaveNameCache;
            BoolS m_SourceModulatedCache;
            BoolS m_SourceTriggerConnected;
         
         
            BoolS m_SourceAlcEnabled;
            
            std::vector <float> DiplexerCutoffFreqs;
            int NumDiplexerFilters(){return(DiplexerCutoffFreqs.size());};
            unsigned MaxDREAverages;
               
                
             //   BoolS1D SourceGenerators;
              //  BoolS   LoGeneratorPresent;
                
            void DisconnectTriggers();
                
            std::map<StringS, FloatM> m_WaveNameToParMap;
            std::map<StringS,   std::map<int, double> > m_WaveNameToPowerCorrectionMap;
                
            unsigned m_CalDateFromFile;
                
            void SetupSourceWaveform(const PinM& SourcePin,  StringS &waveName, const FloatM& SourceFrequency,  FloatM1D iArray, FloatM1D qArray, const FloatS& SampleRate, const FloatS& FilterFreq,const FloatM &powerdbm, FloatM &powerCorrection, const FloatM &waveformParDb = UTL_VOID, const BoolS& LoadWave = true);
            void SourceWaveform( const PinM& SourcePin, const StringS& waveName, const FloatM& SourceFrequency, const FloatM& SourceLevel,FloatM1D iArray, FloatM1D qArray, const FloatS& SampleRate, const FloatS& FilterFreq, const FloatM& waveformParDb, const BoolS& LoadWave, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE, const UnsignedS &loops = 0) ;   //, const UnsignedS &zeroPaddingSamples=0); 
        
            FloatM SourcePowerAlc(const PinM& SourcePin, const FloatM& SourceFrequency,  FloatM1D iArray, FloatM1D qArray, const FloatS& SampleRate, const FloatS& FilterFreq,const FloatM &powerdbm, const StringS &waveName);
        
            void WriteAlcFile();
            void ReadAlcFile();
                
            UnsignedM  GetSourceChanNum (PinM Pin, IntM eraseSize);
            UnsignedS  PortIsOdd   (const UnsignedS sPort);
            UnsignedM  GetGenNums ( PinM SRC );
            UnsignedS  GetDragonRfCalDate ( );
            
            
            // internal version that returns bool to determines if call to Unison necessary
            FloatM GetAttenUser (const PinM& RfPin, bool IsNewRFSetup, bool deleteCache, bool& requiresUnisonCall);
        
            FloatM ComputeSourceLevel(const StringS &waveName, const FloatM &userProgrammedValue);
            

            IqCorrector *m_IqCorrector;
            int m_IqCorrectorIndex;
            
			SiteContextType GetSrcSiteContext();
			SiteContextType GetMsrSiteContext();

            
        protected:
            FloatS ComputeDigitizerSampleClock(const FloatS &sampleRate);
                 
        
        };
    }; // namespace APPS
};     // namespace UTL

#endif
