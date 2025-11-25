// Copyright 2023 Cohu
#pragma once

#include <memory>
#include <ostream>
#include <Unison.h>

#include "UTL_ModDemodRfWaveformInfo.h"
#include "UTL_ModDemodHardware.h"

namespace UTL
{
namespace APPS
{
    /**
     * @brief RFSource class is a high level interface for controlling the RF signal generation instruments in the tester. It provides
     * methods for configuring and sourcing Continuous Wave (CW) and Modulated signals. It also allows for connection of triggers, baseband instrument selection, 
     * and IQ calibration options for modulated signal generation.
     * 
     * Each instance of the class acts as an accessor to a globally stored set of RF source settings. The name given in the constructor is used to create and access unique setups.
     * Every new setup name will create a new set of settings, and if the name given already exists, it will be used to access the previously defined setup.
     * 
     */
    class RFSource {
        public:
        ~RFSource();

        /**
         * @brief ostream operator used to print out the settings accessed by the RFSource object
         * 
         * default output stream is piped to the tester dataviewer.
         * 
         * @param os 
         * @param source 
         * @return std::ostream& 
         */
        friend std::ostream& operator<<(std::ostream& os, const RFSource& source);

        /**
         * @brief Print method used to print out the settings accessed by the RFSource object
         * 
         * Output is printed in the tester dataviewer.
         * 
         */
        void Print() const;

        /**
         * @brief Displays all the source settings accessed by the RFSource object in the data analyis tab of TestTool.
         * 
         */
        void Display();

        /**
         * @brief Construct a new RFSource object with a unique name. If no setup with this name exists, a new setup will be created.
         * If a setup with this name does exist, these settings will be retrieved and used by the constructed RFSource object.
         * 
         * @param sourceIdString 
         */
        explicit RFSource(const StringS& sourceIdString);

        /**
         * @brief Initializes all settings in the source to their default values.
         * 
         */
        void Initialize();

        /**
         * @brief Set the RF pin or pins used in the source setup. All pins in the list must be from the same RF instrument
         * 
         * @param Pins 
         */
        void SetPins(const PinML& Pins);

        /**
         * @brief Set the waveform info that will be used to generate a modulated baseband signal.
         * 
         * Each waveform info must be associated with a specific source pin. Multiple source pins can be associated with the same WaveformInfo object, or
         * they can each have different WaveformInfo objects (different data). This will only be used if the setup mode is MODULATED.
         * 
         * @param Pin 
         * @param waveInfo 
         */
        void SetWaveform(const PinM& Pin, const RfModulation::RfWaveformInfo& waveInfo);

        /**
         * @brief Set the Source Mode of the setup. Allows selection between modulated and cw modes.
         * 
         * This setting is configured during the Prepare() and so changing the mode will not have any affect until the next Prepare() is called.
         * 
         * @param mode 
         */
        void SetSourceMode(RfSourceMode mode);

        /**
         * @brief Set the number of playback loops of the waveform data from the baseband source when the setup is in modulated mode.
         * 
         * A value of 0 indicates that the waveform data will loop infinitely, other values will cause the instrument to play out the waveform data for 
         * the specified number of loops every time the StartBasebandSource() is called, or every time the trigger is generated if the setup is using a bus based trigger.
         * 
         * 
         * Setting is configured in Prepare()
         * 
         * @param loops 
         */
        void SetLoops(const IntS& loops);

        /**
         * @brief Set the Split mode of the RF instrument
         * 
         * Enabling split mode will assign a single RF/baseband resource to split the signal between all the ports used in the source Pin.
         * If split mode is not enabled, a separate RF/baseband resource will be assigned to every RF port used in the source Pin.
         * 
         * @param enable 
         */
        void SetSplitMode(const BoolS& enable);

        /**
         * @brief Sets the hardware configuration using the selected user settings and connects any triggers that need to be connected to the RF Source Pins.
         * 
         * In modulation mode, the waveform data is loaded into the instrument only if no previous matching information exists. If IQ calibration is enabled it will be run before loading the 
         * waveform data into the instrument. During IQ calibration the source may be actively outputting an RF signal. Calibration will either pull the calibration data from a previously existing file, if such a file exists for that waveform data, or run a fresh calibration. After Prepare() modulated playback will not start or be armed until calling the StartBasebandSource() method.
         * 
         * In CW mode, Prepare() will set the source output to the requested frequency and level immediately. 
         * 
         * In either mode, updates to the frequency and level can be made by calling the appropriate setter methods followed by a call to UpdateRF().
         * 
         */
        void Prepare();

        /**
         * @brief Sets the hardware configuration using the selected user settings and connects any triggers that need to be connected to the RF Source Pins.
         * 
         * In modulation mode, if the forceLoad flag is false the waveform data is loaded into the instrument only if no previous matching information exists. When the forceLoad flag is true the waveform data will be loaded every time regardless of if the data already exists in memory. If IQ calibration is enabled it will be run before loading the 
         * waveform data into the instrument. During IQ calibration the source may be actively outputting an RF signal. Calibration will either pull the calibration data from a previously existing file, if such a file exists for that waveform data, or run a fresh calibration. After Prepare() modulated playback will not start or be armed until calling the StartBasebandSource() method.
         * 
         * In CW mode, Prepare() will set the source output to the requested frequency and level immediately. 
         * 
         * In either mode, updates to the frequency and level can be made by calling the appropriate setter methods followed by a call to UpdateRF().
         * 
         */
        void Prepare(const BoolS& forceLoad);

        /**
         * @brief Updates the level and/or frequency of an output signal that has already been set up using prepare
         * 
         */
        void UpdateRF();

        /**
         * @brief Starts the baseband playback of a modulated signal.
         * 
         * If the setup is using a software trigger, the playback will be immediate when the method is called.
         * Otherwise this call will arm the trigger and playback will start when the trigger event is detected.
         * 
         * In CW mode this call will do nothing.
         * 
         */
        void StartBasebandSource();

        /**
         * @brief Stops playback of the baseband source.
         * 
         */
        void StopBasebandSource();

        /**
         * @brief Set the level of the output signal in dBm. Will not have any effect until Prepare() or UpdateRF() are called.
         * 
         * @param level 
         */
        void SetLevel(const FloatM& level);

        /**
         * @brief Set the level of the output in dBm. Will not have any effect until Prepare() or UpdateRF() are called.
         * 
         * This version also includes a MaxLevel argument which is used to fix the RF source path and RF generator level during Servo loops.
        MaxLevel should be set to the maximum power that is expected during the servo loop.
        The intent of the MaxLevel mode is to achieve best differential linearity as the servo converges on the required input power level.  
        MaxLevel shouldn't change during servo loop, as the SourceLevel argument defines the actual source port power, which is achieved by adjusting internal port attenuation. 
        Note: setting MaxLevel too high (for example 6dB above max required level to reach desired servo output power) can lead to non-optimized EVM performance.
         * 
         * @param level 
         * @param maxLevel 
         */
        void SetLevel(const FloatM& level, const FloatS& maxLevel);

        /**
         * @brief Set the ranging mode of the RF instrument
         * 
         * Driver uses this mode to make ranging decisions in the hardware setup that prioritizes different source metrics: high SNR vs high linearity for example
         * 
         * @param rangingMode 
         */
        void SetRangingMode(const RFPerformanceS& rangingMode);

        /**
         * @brief Set the Frequency of the of the output signal in Hz. Will not have any effect until Prepare() or UpdateRF() are called.
         * 
         * @param frequency 
         */
        void SetFrequency(const FloatS& frequency);

        /**
         * @brief Sets the baseband instrument type used for generating the modulated baseband signal
         * 
         * @param bbOption 
         */
        void SetBasebandSource(const RfBasebandSourceS &bbOption);

        /**
         * @brief Set the Trigger Mode of the setup. 
         * 
         * @param mode 
         */
        void SetTriggerMode(const SourceTriggerMode mode);

        /**
         * @brief Set the trigger sync bus and trigger event
         * 
         * These settings are using in prepare to connect the trigger to the RF Pins of the source. A separate call must be 
         * made after the Prepare() to connect the sync ref itself.
         * 
         * @param syncRef 
         * @param whichEdge 
         */
        void SetSyncBusTrigger(const StringS &syncRef, const DSPTriggerEventS& whichEdge);

        /**
         * @brief Enables or disables the runtime IQ calibration.
         * 
         * @param enable 
         */
        void EnableIQCal(const BoolS& enable);

        /**
         * @brief Disconnects any connected triggers and terminates the RF port
         * 
         */
        void Cleanup();

        /**
         * @brief Disconnects any connected triggers and terminates the port
         * 
         * This version allows the user to choose whether separately whether to disconnect and terminate the port.
         * 
         * @param DisconnectTriggers 
         * @param TerminatePort 
         */
        void Cleanup(const BoolS &DisconnectTriggers, const BoolS &TerminatePort);

        /**
         * @brief Get the the name of the WaveformInfo object used for the specified pin
         * 
         * @param sourcePin 
         * @return StringS 
         */
        StringS GetWaveformName(const PinM& sourcePin) const;

        /**
         * @brief Get the Pins used in the source setup
         * 
         * @return PinML 
         */
        PinML GetPins() const;

        /**
         * @brief Get the Source Mode used in the source setup
         * 
         * @return RfSourceMode 
         */
        RfSourceMode GetSourceMode() const;

        /**
         * @brief Get the Number of loops used in the source setup
         * 
         * @return UnsignedS 
         */
        UnsignedS GetNumLoops() const;

        /**
         * @brief Get the enable state of split mode used in the source setup
         * 
         * @return BoolS 
         */
        BoolS GetSplitModeEnabled() const;

        /**
         * @brief Get the current level of the setup
         * 
         * @return FloatM 
         */
        FloatM GetLevel() const;

        /**
         * @brief Get the current frequency of the setup
         * 
         * @return FloatS 
         */
        FloatS GetFrequency() const;

        /**
         * @brief Get the Baseband Source type used in the setup
         * 
         * @return RfBasebandSourceS 
         */
        RfBasebandSourceS GetBasebandSource() const;

        /**
         * @brief Get the Source Trigger Mode used in the setup
         * 
         * @return SourceTriggerMode 
         */
        SourceTriggerMode GetSourceTriggerMode() const;
    
        /// @cond INTERNAL 
        RFSource(const RFSource& other) = delete;
        RFSource& operator=(RFSource const& other) = delete;
        RFSource(RFSource&& other)  = delete;
        RFSource& operator=(RFSource&& other) = delete;
    
        private:
        class RFSourceImpl;
        std::unique_ptr<RFSourceImpl> m_impl;
        /// @endcond
    };
} // namespace APPS
} // namespace UTL