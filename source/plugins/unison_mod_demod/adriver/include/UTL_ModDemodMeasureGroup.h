// Copyright 2023 Cohu
#pragma once

#include <memory>
#include <Unison.h>

namespace UTL
{
namespace APPS
{
    /**
     * @brief MeasureGroup class is a high level interface that allows for grouping of the measurements using the same source setup. This simplifies setup of lists of measurements and speeds up operation by allowing the source prepare to be skipped between measurement setups.
     * 
     * Each instance of the class acts as an accessor to a globally stored set of Measure Group settings. The name given in the constructor is used to create and access unique setups.
     * Every new setup name will create a new set of settings, and if the name given already exists, it will be used to access the previously defined setup.
     * 
     */
    class MeasureGroup {
        public:
        ~MeasureGroup();

        /**
         * @brief Construct a new MeasureGroup object with a unique name. If no setup with this name exists, a new setup will be created.
         * If a setup with this name does exist, these settings will be retrieved and used by the constructed MeasureGroup object.
         * 
         * @param groupIdString 
         */
        explicit MeasureGroup(const StringS& groupIdString);

        /**
         * @brief Add an RFMeasurement from an object derived from BaseRfMeasurement class to the group. The measurement should exist and be fully defined at the time when it is added to the MeasureGroup. RFMeasurements will be put in the list of measurements in the order in which they were first added.
         * 
         * @param MeasureName 
         */
        void AddMeasureSetup(const StringS& MeasureName);

        /**
         * @brief Clears the measurement setups added by the user. Will not have any affect until the next time the Prepare is called.
         * 
         */
        void ClearMeasureSetups();


        /**
         * @brief Set the Source Setup object to be used in the MeasureGroup. The name given must correspond to an existing RFSource setup. This source setup will be used for the signal generation for every measurement in the group. Only frequency and level of the source can be changed during execution of of the group.
         * 
         * @param SourceName 
         */
        void SetSourceSetup(const StringS& SourceName);

        /**
         * @brief Get the group id of the measurement that is currently selected. If no measurement is selected it will return a blank string.
         * 
         * @return StringS 
         */
        StringS GetCurrentSetup() const;

        /**
         * @brief Get the initial frequency of the MeasureGroup. This is the frequency that will be used to set up the source hardware before the first measurement is run. The frequency can be changed later using SourceUpdateRF() method.
         * 
         * IMPORTANT !!!:  If IQ Calibration is enabled, the initial frequency will be used to calibrate the waveform. This calibrate waveform will be used for all the following measurement. 
         * NOTE: When IQ Calibration is enabled, the frequencies used in the MeasureGroup are limited to + and - 200MHz of the initial frequency, that is a 400MHz span centered at the initial frequency. 
         * This frequency restriction is not enabled when IQ Calibration is not used.
         */
        FloatS GetInitFrequency() const;

        /**
         * @brief Get the number of measurements in the current MeasureGroup. Only valid when called after Prepare() 
         * 
         * @return UnsignedS 
         */
        UnsignedS GetSize() const;

        /**
         * @brief Change the current setup to the next measure setup in the list. Prepares the measurement hardware for the next setup if needed.
         * 
         */
        void MoveToNextSetup();

        /**
         * @brief Prepares the source and measure hardware for the MeasureGroup. Sets the current measure setup to the first setup in the list. Only needs to be run once per MeasureGroup execution.
         * When enabling IQ calibration, the Prepare will also load the waveforms for the IQ calibration and set up the source hardware to use the IQ calibration. 
         * IMPORTANT: This method will initiate the IQ calibration, and the corrected waveform generate at the first frequency will be used for all other frequencies. The user should be careful to what frequency is set first. 
         * 
         */
        void Prepare();

        /**
         * @brief Updates the source level and frequency of the hardware. Useful for performing servos or measurements where the source needs to be quickly adjusted.
         * 
         * @param level 
         * @param frequency 
         */
        void SourceUpdateRF(const FloatM& level, const FloatS& frequency);

        /**
         * @brief Updates the source level and frequency of the hardware. Useful for performing servos or measurements where the source needs to be quickly adjusted.
         * 
         * @param level 
         * @param frequency 
         * @param maxLevel 
         */
        void SourceUpdateRF(const FloatM& level, const FloatS& frequency, const FloatS& maxLevel);

        /**
         * @brief Starts the baseband playback of a modulated signal.
         * 
         * If the setup is using a software trigger, the playback will be immediate when the method is called.
         * Otherwise this call will arm the trigger and playback will start when the trigger event is detected.
         * 
         * In CW mode this call will do nothing.
         * 
         */
        void StartBaseband();

        /**
         * @brief Starts the capture of the current setup if software trigger is used, or arms the digitizer for capture if another trigger type is used.
         * 
         */
        void StartMeasurement();

        /**
         * @brief Waits for measure to finish if needed and starts any required processing of measurement calculations for the current setup.
         * 
         * The StartProcessing will wait for the capture to complete if it is not already complete, and will initiate any calculations that have been set up by the measurement.
         * It will also save the envelope power from the hardware if it is enabled, for later retrieval. After the call to start processing any enabled results can be read back until the end of the program or until the measurement is prepared for another capture.
         * 
         */
        void StartProcessing();

        /**
         * @brief 
         * 
         */
        BoolM1D WaitForCapture();
        
        /**
         * @brief Get the Envelope Power of the capture. This can be called any time after the StartMeasurement has initiated the capture. If the capture is still in progress it will wait for the capture to be completed and then read the envelope power from the hardware. If StartProcessing has been called it will pull the value that has been read from the hardware during StartProcessing.
         * 
         * @param Pin 
         * @return FloatM 
         */
        FloatM GetEnvelopePower(const PinM& Pin);

        /**
         * @brief Enables or disables the dynamic range enhancement for the source. This will set the number of loops of the modulated baseband playback. If the dynamic range enhancement is disabled, the number of loops on the source will be set to 1. If it is enabled the loops will be set to whatever loop value was used in the intial source setup. 
         * 
         * This is only for fast switching of the baseband loops after the source hardware has been prepared. The next time the prepare is run for the source the value will revert back to the loop value initially used in the the source setup.
         * 
         * @param enable 
         */
        void EnableSourceDynamicRangeEnhancement(const BoolS& enable);

        /**
         * @brief Enables or disables the dynamic range enhancement for the current measurement. This will set the dynamic range enhancement number for the measurement. If the dynamic range enhancement is disabled, the number of capture averages on the measurement will be set to 1. If it is enabled the number of capture averages will be set to whatever value was used in the intial measurement setup. 
         * 
         * This is only for fast switching of the measurement averages after the measurement hardware has been prepared. The next time the prepare is run for the this measurement the value will revert back to the dynamic range enhancement value initially used in the the measurement setup.
         * 
         * @param enable 
         */
        void EnableMeasureDynamicRangeEnhancement(const BoolS& enable);

        /// @cond INTERNAL
        MeasureGroup(const MeasureGroup& other) = delete;
        MeasureGroup& operator=(MeasureGroup const& other) = delete;
        MeasureGroup(MeasureGroup&& other)  = delete;
        MeasureGroup& operator=(MeasureGroup&& other) = delete;
    
        private:
        class MeasureGroupImpl;
        std::unique_ptr<MeasureGroupImpl> m_impl;
        /// @endcond
    };
} // namespace APPS
} // namespace UTL