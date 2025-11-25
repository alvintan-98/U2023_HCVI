// Copyright Cohu 2023
#pragma once

#include <memory>

#include <Unison.h>
#include "UTL_ModDemodEnums.h"
#include "UTL_ModDemodRfWaveformInfo.h"

namespace UTL
{
namespace APPS
{
    class BaseRfMeasurement
    {
        public:
        /// @cond INTERNAL
        BaseRfMeasurement(const BaseRfMeasurement&) = delete;
        BaseRfMeasurement& operator=(const BaseRfMeasurement&) = delete;
        BaseRfMeasurement(BaseRfMeasurement&& other) = delete;
        BaseRfMeasurement& operator=(BaseRfMeasurement&& other) = delete;
        virtual ~BaseRfMeasurement();
        /// @endcond

        /////////////////////////////////
        // Basic Control
        /////////////////////////////////
        
        /**
         * @brief Initialize the measurement to initial settings.
         * 
         * Sets the measurement back to the initial state from first creation. See derived calcs for list of initial settings
         * 
         */
        void Initialize();
        
        /**
         * @brief Display the settings of the measurement in tables shown in the data analysis tab in the test tool.
         * 
         * Note: recommended use is after prepare to properly see some of the parameters that are only calculated during the prepare stage.
         * 
         */
        void Display();
     
        /**
         * @brief Prepares the measurement for execution.
         * 
         * Calculates the correct RF and DSP settings based on the measurement parameters given by the user during setup. 
         * Also connects the trigger to the RF measure pins if using a bus based trigger or envelope trigger. The user is responsible for connecting the trigger
         * to the sync line.
         * 
         */
        void Prepare();

        /**
         * @brief Starts the capture if software trigger is used, or arms the digitizer for capture if another trigger type is used.
         * 
         *  
         */
        void StartMeasurement();

        /**
         * @brief Blocking call that waits for the RF measurement to complete. Returns true if measurement has timed out, and false if not.
         * 
         * Can be called to handle timeouts during runtime, for cases when timeout occurence is an expected runtime outcome (ex. retransmission required) or if the measurement does not require a call to start processing. Not required to be called before StartProcessing, if timeout is detected in startprocessing a unison error will be thrown.
         * 
         * @return BoolM1D 
         */
        BoolM1D WaitForCapture();

        /**
         * @brief Waits for measure to finish if needed and starts any required processing of measurement calculations.
         * 
         * The StartProcessing will wait for the capture to complete if it is not already complete, and will initiate any calculations that have been set up by the measurement.
         * It will also save the envelope power from the hardware if it is enabled, for later retrieval. After the call to start processing any enabled results can be read back until the end of the program or until the measurement is prepared for another capture.
         * 
         */
        void StartProcessing();

        /**
         * @brief Starts required processing of measurement calculations using the time domain array provided by the user.
         * 
         * WARNING Meant to be used as a debug tool only, in order to isolate the behavior of the proccessing calculations from the hardware measurement. It is not
         * meant for use in production code.
         * 
         * Expects a complex interleaved IQ time domain array. If the sample rate does not match the sample rate calculated in the measurement prepare, the time domain
         * will be resampled to the required rate.
         * 
         * @param pin 
         * @param sampleRate 
         * @param timeDomain 
         */
        void StartProcessing(const PinM& pin,  const FloatS& sampleRate, const FloatM1D& timeDomain);

        /**
         * @brief Specifies the frequency at which the RF hardware is tuned. It does not act immediately on the hardware, the parameter is simply stored internally.  
         * 
         */
        void SetCenterFrequency(const FloatS &centerFrequencyHz);
        
        /**
         * @brief Set the Pins to be used for the measurement
         * 
         * @param pins 
         */
        void SetPins(const PinML &pins);
        
        /**
         * @brief Set the Calibration Mode for the readback of the data. Also enable or disable the IF equalization filter.
         * 
         * @param calibrationMode Calibration mode for the data readback, calibrated or raw readings from the digitizer
         * @param enableIFEqualization Enable or disable the IF equalization filter
         */
        void SetCalibrationMode(const RF_DATA_MODE calibrationMode, const BoolS enableIFEqualization);
        
        /**
         * @brief Set the Reference Level of the measurement and performance mode used for measure ranging
         * 
         * @param refLevelDbm The peak level expected at the port. Used to setup the receiver path
         * @param performanceMode The performance mode used for ranging decisions in the receiver
         */
        void SetReferenceLevel(const FloatM &refLevelDbm, const RF_PERFORMANCE performanceMode);

        /**
         * @brief Set the Reference Level of the measurement
         * 
         * @param refLevelDbm The peak level expected at the port. Used to setup the receiver path
         */
        void SetReferenceLevel(const FloatM &refLevelDbm);
        
        /**
         * @brief Set the Dynamic Range Enhancement setting
         * 
         * @param numAvgs number of cycles of the measurement used to time domain average the signal to improve SNR for coherent measurements.
         */
        void SetDynamicRangeEnhancement(const IntS &numAvgs);


        /**
         * @brief Sets the signal period of the measurement.
         * 
         * Used to set the number of samples in the capture. This is required if the signal is not described using a waveformInfo object.
         * 
         * If the signal is described using a waveformInfo object, the period will be set using the waveform info. The SignalSetPeriod can be used to override the period, whichever call is last before the prepare will have priority.
         * 
         * 
         * @param signalPeriod 
         */
        void SignalSetPeriod(const FloatS signalPeriod);

        /**
         * @brief Get the Center Frequency of the measurement.
         * 
         * @return FloatS 
         */
        FloatS         GetCenterFrequency() const;

        /**
         * @brief Get the Pins used in the measurement.
         * 
         * @return PinML 
         */
        PinML          GetPins()            const;

        /**
         * @brief Get the Calibration Mode used for the data readback
         * 
         * @return RF_DATA_MODE 
         */
        RF_DATA_MODE   GetCalibrationMode() const;

        /**
         * @brief Get the Fir Equalization status. Returns true if enabled and false if disabled.
         * 
         * @return BoolS 
         */
        BoolS          GetIFEqualizationEnabled()   const;

        /**
         * @brief Get the Ref Level of the measurement.
         * 
         * @return FloatS 
         */
        FloatM         GetRefLevel()        const;

        /**
         * @brief Get the Performance Mode of the measurement.
         * 
         * @return RF_PERFORMANCE 
         */
        RF_PERFORMANCE GetPerformanceMode() const;

        /**
         * @brief Get the Dynamic Range Enhancement (utp averages) to be used for the measurement.
         * 
         * @return IntS 
         */
        IntS           GetDynamicRangeEnhancement() const;

        /**
         * @brief Get the Signal Period of the measurement.
         * 
         * @return FloatS 
         */
        FloatS         GetSignalPeriod()    const;

        /////////////////////////////////////////////////////////
        //Trigger Control
        //////////////////////////////////////////////////////////

        /**
         * @brief Set the Trigger Mode of the measurement.
         * 
         * The measurement can be run using a software trigger or another one of the options listed by the UTL::APPS::MeasureTriggerMode.
         * 
         * If software trigger is used the capture will start immediately when StartMeasurement is called, otherwise the capture will be armed and waiting for the specified trigger. A bus based trigger setup requires the SetSyncBusTrigger to be called with the appropriate arguments, an envelope trigger setup requires a call to SetEnvelopeTrigger.
         * 
         * @param mode trigger type to be used when preparing the measurement.
         */
        void SetTriggerMode(const MeasureTriggerMode mode);

        /**
         * @brief Set the Sync Bus Trigger settings. Settings only take effect if the Mode is UTL::APPS::MeasureTriggerMode::TRIGGER_BUS
         * 
         * @param syncRef The name of the sync reference associated with the trigger
         * @param whichEdge The edge type used to trigger.
         * @param delaySeconds The delay between when the trigger is received and when the first sample is saved to capture memory. Can be negative. See specific instrument info for restrictions.
         */
        void SetSyncBusTrigger(const StringS &syncRef, const DSPTriggerEventS whichEdge, FloatS delaySeconds);

        /**
         * @brief Set the Envelope Trigger settings. Settings only take effect if the Mode is UTL::APPS::MeasureTriggerMode::TRIGGER_ENVELOPE
         * 
         * @param dBmThreshold  The threshold in envelope power at which the capture will be triggered.
         * @param whichEdge The edge type used to trigger.
         * @param delaySeconds The delay between when the trigger is received and when the first sample is saved to capture memory. Can be negative. See specific instrument info for restrictions.
         */
        void SetEnvelopeTrigger(const FloatS &dBmThreshold, const DSPTriggerEventS whichEdge, FloatS delaySeconds);
        
        /**
         * @brief Get the Trigger Mode of the setup
         * 
         * @return MeasureTriggerMode 
         */
        MeasureTriggerMode GetTriggerMode()       const;

        /**
         * @brief Set the sites context used during hardware setup
         * 
         * The default is RF_LOADED_SITES in order to included sites that may be disabled
         * during the time of the measurement setup. See RfSiteSetupMode for more options.
         * 
         * 
         * @param mode site mode used during prepare
         */
        void SetSiteMode(const SiteContextTypeS &mode);

        /**
         * @brief Get the Site mode used during prepare
         * 
         * @return site mode used during prepare
         */
        SiteContextTypeS GetSiteMode() const;

        /**
         * @brief Set the timeout for the capture
         * 
         * Sets the timeout for the capture. This does not need to be set normally. 
         * If it is not set the measurement will calculate an appropriate timeout based on the capture length.
         * 
         * @param timeout 
         */
        void SetCaptureTimeout(const FloatS& timeout);

        /**
         * @brief Get the timeout used for the capture
         * 
         * If the user has set a timeout, it will return the user's timeout.
         * Otherwise it will return the timeout calculated by the measurement. If the value is calculated, it is only guaranteed to be valid when calling after prepare
         * 
         * @return FloatS 
         */
        FloatS          GetCaptureTimeout() const;
        
        /** @brief Set the timeout to wait for the calculation to finish.
         *
         *  Sets the timeout for the calculations to finish, if it is not already finished when any results are read back.
         *
         *  @param timeout
        **/
        void SetDataTimeout(const FloatS &timeout);
        
        /**
         * @brief Get the timeout used for waiting for the calculation to finish.
         * 
         * If the user has set a data timeout, it will return the currently set timeout.
         * 
         * 
         * @return FloatS 
         */
        FloatS          GetDataTimeout() const;


        /////////////////////////////////
        //Power Configuration
        ////////////////////////////////

        /**
         * @brief Sets the time window of the capture that is used for envelope power calculation.
         * 
         * 
         * 
         * @param dataStartTime Start time relative to the start of the capture. Capture start corresponds to 0.0
         * @param dataDuration Length of the window used for the power calculation. Max is the capture period.
         */
        void PowerSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration);

        /**
         * @brief Sets the time window of the capture that is used for envelope power calculation.
         * 
         * The time window is set using the data from the waveform info provided by the user. If the waveform is 100% continuous, 
         * the window is set to the full size of the capture. If the waveform has one or multiple bursts, the window will be set
         * to start 10 us before the burst start and end 10 us after burst stop.
         * 
         * @param waveformInfo 
         */
        void PowerSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo);

        /**
         * @brief Sets the time window of the capture that is used for envelope power calculation.
         * 
         * The time window is set using the data from the waveform info provided by the user. The start and stop of the time gate will be set
         * to the start and stop of the first detected burst, or the start and stop of the capture if the waveform is continuous. The gate offsets can be 
         * used to adjust the start and stop of gate relative to the initial gate start and stop.
         * 
         * @param waveformInfo Waveform info object used to find the gate start and stop
         * @param gateStartOffset Offset from the initial gate start setting
         * @param gateStopOffset Offset from the initial gate stop setting
         */
        void PowerSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &gateStartOffset, const FloatM &gateStopOffset);

        /**
         * @brief Enables or disables the power result calculation.
         * 
         * @param enablePower Power measurement enabled if true, disabled if false.
         */
        void EnablePowerResult(const BoolS enablePower);

        /**
         * @brief Enables or disables digitizer overrange checking for the capture. Can be disabled for slight test time improvement. 
         * 
         * @param enableOverrange Overrange check enabled if true, disabled if false.
         */
        void EnableOverrangeResult(const BoolS enableOverrange);

        /**
         * @brief Get the Power Gate Start time
         * 
         * @return FloatM 
         */
        FloatM GetPowerGateStart() const;

        /**
         * @brief Get the Power Gate Duration time.
         * 
         * @return FloatS 
         */
        FloatS GetPowerGateDuration() const;

        /**
         * @brief Get the power result enable state.
         * 
         * @return BoolS true if enabled, false if disabled.
         */
        BoolS  GetPowerEnabled()     const;

        /**
         * @brief Get the overrange enable state.
         * 
         * @return BoolS true if enabled, false if disabled.
         */
        BoolS  GetOverrangeEnabled() const;

        ///////////////////////////////
        //Results Readback
        //////////////////////////////

        /**
         * @brief Get the Envelope Power of the capture. This can be called any time after the StartMeasurement has initiated the capture. If the capture is still in progress it will wait for the capture to be completed and then read the envelope power from the hardware. If StartProcessing has been called it will pull the value that has been read from the hardware during StartProcessing.
         * 
         * @param pin 
         * @return FloatM 
         */
        FloatM GetEnvelopePower(const PinM& pin);
        
        /**
         * @brief Enable the Spectral Optimization. Default value is false.
         *
         * Enables the optimization of the spectrum measurements for each standard by using a smaller sample rate for the measured time domain. 
         *
         * When the spectral optimization is enabled it will make the calculation faster (smaller measurement sample rate) while trading in accuracy.
         * In our experiments we have observed between 0.0001dB up to 0.2dB loss in accuracy over all types of affected measurements.  
         *
         * These are the new sample rates for each standard: 
         * - " - "     : no measure sample rate change 
         * - " 0 "     : the sample rate is 0 because there is no such measurement for the specificed waveform bandwidth
         * - " x MHz " : new sample rate used for the specificed measurement and bandwidth
         * 
         * NR5g: 
         * <table>
         * <tr><th> Channel Bandwidth <th> EVM <th> Power <th> NR ACLR <th> UTRA 1st channel <th> UTRA 2nd channel 
         * <tr><td> 5 MHz   <td> - <td> -   <td> 15.36 MHz <td> 15.36 MHz <td> -  
         * <tr><td> 10 MHz  <td> - <td> -   <td> 30.72 MHz <td>  -  <td> 30.72 MHz 
         * <tr><td> 15 MHz  <td> 15.36 MHz <td> 15.36 MHz <td> - <td>  -  <td> -  
         * <tr><td> 20 MHz  <td> - <td> - <td> 61.44 MHz <td> 30.72 MHz <td> - 
         * <tr><td> 25 MHz  <td> - <td> - <td> - <td> - <td> -  
         * <tr><td> 30 MHz  <td> 30.72 MHz <td> 30.72 MHz <td> - <td> - <td> -  
         * <tr><td> 35 MHz  <td> - <td> - <td> 122.88 MHz <td> - <td> 61.44 MHz
         * <tr><td> 40 MHz  <td> - <td> - <td> 122.88 MHz <td> - <td> 61.44 MHz 
         * <tr><td> 45 MHz  <td> - <td> - <td> - <td> 61.44 MHz <td> - 
         * <tr><td> 50 MHz  <td> - <td> - <td> - <td> 61.44 MHz <td> -  
         * <tr><td> 60 MHz  <td> 61.44 MHz <td> 61.44 MHz <td> - <td> - <td> -  
         * <tr><td> 70 MHz  <td> - <td> - <td> 245.76 MHz <td> - <td> - 
         * <tr><td> 80 MHz  <td> - <td> - <td> 245.76 MHz <td> - <td> -  
         * <tr><td> 90 MHz  <td> - <td> - <td> - <td> - <td> 122.88 MHz 
         * <tr><td> 100 MHz  <td> - <td> - <td> - <td> 122.88 MHz <td> 122.88 MHz 
         * </table>
         * 
         * LTE: 
         * <table>
         * <tr><th> Channel Bandwidth <th> EVM <th> Power <th> EUTRA <th> UTRA TDD 1st ch <th> UTRA TDD 2nd ch <th> UTRA FDD 1st ch <th> UTRA FDD 2nd ch 
         * <tr><td> 0.2MHz   <td> - <td> - <td> - <td> 0 <td> 0 <td> 0 <td> 0  
         * <tr><td> 1.4 MHz  <td> - <td> - <td> -  <td>  -  <td> 0 <td> - <td> 0 
         * <tr><td> 3 MHz    <td> - <td> - <td> -  <td>  -  <td> 0 <td> - <td> 0   
         * <tr><td> 5 MHz    <td> - <td> - <td> 15.36 MHz <td> - <td> -  <td>  15.36 MHz <td> -
         * <tr><td> 10 MHz   <td> - <td> - <td> 30.72 MHz <td> 15.36 MHz <td> -  <td>  - <td> 30.72 MHz
         * <tr><td> 15 MHz   <td> 15.36 MHz <td> 15.36 MHz <td> - <td> - <td> -  <td> - <td> -
         * <tr><td> 20 MHz   <td> - <td> - <td> 61.44 MHz <td> - <td> 30.72 MHz <td>  30.72 MHz <td> -
         * </table>
         *
        */
        void EnableSpectrumOptimization(const BoolS enableSpectrumOptimization);
        
        /**
        *   @brief Retrieve the enabled status of the Spectrum Optimization. Default value false.
        * 
        *   @return BoolS true if enabled, false if disabled. 
        */
        BoolS GetSpectrumOptimizationEnabled() const;

        /**
         * @brief Cleanup after the measurement is finished. 
         * 
         * The default cleanup will disconnect triggers from the RF pins, set the source to -120 dBm
         * and terminate the source port.
        */
        void Cleanup();

        /**
         * @brief Cleanup after the measurement is finished. 
         * 
         * The options allow the user to choose whether to disconnect triggers from the RF pins, and whether to set the source to -120 dBm
         * and terminate the source port.
         * 
         * @param DisconnectTriggers Disconnects triggers from measure setup if true
         * @param TerminatePort Terminates source port and sets to low level if true
         */
        void Cleanup(const BoolS &DisconnectTriggers, const BoolS &TerminatePort);
        
        /// @cond INTERNAL
        protected:
        class BaseRfMeasurementImpl;
        BaseRfMeasurementImpl* meas() { return m_impl.get(); }
        BaseRfMeasurementImpl const* meas() const { return m_impl.get(); }

        explicit BaseRfMeasurement(std::unique_ptr<BaseRfMeasurementImpl> impl);

        private:
        std::unique_ptr<BaseRfMeasurementImpl> m_impl;
        /// @endcond
    };
}
}