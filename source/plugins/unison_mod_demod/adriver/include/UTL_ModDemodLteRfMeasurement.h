
// Copyright Cohu 2023
#pragma once

#include "Unison.h"
#include "UTL_ModDemodBaseRfMeasurement.h"
#include "UTL_ModDemodEnums.h"
#include "UTL_ModDemodRfWaveformInfo.h"
#include "UTL_ModDemodLteCalc.h"
#include "UTL_ModDemodLteResults.h"
 
namespace UTL {
namespace APPS {

 

enum class LTE_SYNC_MODE{FREE_RUN, TRIGGERED_BURST};  // TODO(jkondel) need better names for this, need triggered burst, trigger mode, etc
enum class LTE_EQ_MODE{DMRS, DMRS_AND_DATA};
enum class LTE_CFO_MODE{CFO_OFF, CFO_ON};
enum class LTE_EVM_WINDOW{WINDOW_MODE_ON, WINDOW_MODE_OFF};
enum class LTE_DC_CORRECTION{DC_CORRECTION_OFF, DC_CORRECTION_ON};
enum class LTE_IQ_IMBALANCE_CALC{IQ_IMBALANCE_OFF, IQ_IMBALANCE_ON};


 
class LteRFMeasurement : public BaseRfMeasurement
{


    public:
    
        /**
         * @brief Construct a new Lte RF Measurement object
         * 
         * Constructor takes a unique string as a setup name. If this string does not already have a measurement associated with it
         * a new measurement setup is created a linked to the name. If a measurement setup with the name already exists, the previous setup
         * is retreived and used.
         * 
         * @param measurementIdString the unique name of the measurement.
         */
        explicit LteRFMeasurement(const StringS &measurementIdString);
        /// @cond INTERNAL
        virtual ~LteRFMeasurement();
        LteRFMeasurement(const LteRFMeasurement&) = delete;
        LteRFMeasurement& operator=(LteRFMeasurement&) = delete;
        LteRFMeasurement(LteRFMeasurement&& other) = delete;
        LteRFMeasurement& operator=(LteRFMeasurement&& other) = delete;
        /// @endcond
     
        /**
         * @brief Operator excepting ostream and LteMeasurement. Used to output all the settings of the measurement to the dataviewer.
         * 
         * This outputs the same settings as Display() but outputs to the dataviewer rather than the analysis tab
         * 
         * @param os 
         * @param LteMeasurement 
         * @return std::ostream& 
         */
        friend std::ostream& operator<<(std::ostream& os, const LteRFMeasurement& LteMeasurement);
        
        /**
         * @brief Prints the settings of the measurement.
         * 
         * This outputs the same settings as Display() but outputs to the dataviewer rather than the analysis tab.
         * 
         */
        void Print() const;
        

/////////////////////////////////////////////////////////
//Signal Description
/////////////////////////////////////////////////////////

        /**
         * @brief Set the signal parameters from the RfWaveformInfo data.
         * 
         * Sets the signal information for the measurement using the data contained in the RfWaveformInfo object, 
         * including loading reference data from the waveform if it exists.
         * 
         * Parameters set include:
         * Period
         * Reference Data
         * Channel bandwidth
         * cyclic prefix type
         * link direction
         * frame type
         * uplink downlink configuration
         * 
         * @param waveformInfo The waveform information object containing the waveform data
         */
        void SignalDescribeFromWaveform(const RfModulation::RfWaveformInfo &waveformInfo);
        
        /**
         * @brief Load Reference data from an RfWaveformInfo object. 
         * 
         * Reference data is only loaded if the existing baseband data saved in the setup does not match the data contained in the passed in waveform info.
         * This is tested using a precomputed hash of the baseband data stored in the setup.
         * 
         * @param waveformInfo 
         */
        void SignalLoadReferenceData(const RfModulation::RfWaveformInfo &waveformInfo);

        /**
         * @brief Load reference data from an array into the setup to be used for evm measurements.
         * 
         * If the force load flag is true the data will be loaded into the setup. If flag is false the data will not be loaded.
         * Typically flag should only be set on first run or on load to reduce test time.
         * 
         * @param refArray data to be used as a reference for demodulation
         * @param refSampleRate sample rate of the reference data
         * @param forceReload flag which determines whether data is loaded into setup
         */
        void SignalLoadReferenceData(const FloatM1D &refArray, const FloatS &refSampleRate, const BoolS &forceReload);
        
        /**
         * @brief Set the channel bandwidth of the signal.
         * 
         * @param bandwidth 
         */
        void SignalSetChannelBandwidth(const LTE_BANDWIDTH& bandwidth);

        /**
         * @brief Set the cyclic prefix type of the signal.
         * 
         * @param cpType 
         */
        void SignalSetCyclicPrefixType(const LTE_CP_TYPE& cpType);

        /**
         * @brief Set the link direction of the signal.
         * 
         * @param linkDirection 
         */
        void SignalSetLinkDirection(const LTE_LINK_DIRECTION& linkDirection);

        /**
         * @brief Set the frame type of the signal
         * 
         * @param frameType 
         */
        void SignalSetFrameType(const LTE_FRAME_STRUCTURE& frameType);

        /**
         * @brief Set the uplink/downlink configuration of the signal
         * 
         * @param udConfig 
         */
        void SignalSetUplinkDownlinkConfiguration(const LTE_UD_CONFIG& udConfig);

        /**
         * @brief Get the Signal Bandwidth set in the measurement.
         * 
         * @return LTE_BANDWIDTH 
         */
        LTE_BANDWIDTH GetSignalBandwidth() const;

        /**
         * @brief Get the Signal Cyclic Prefix Type set in the measurement.
         * 
         * @return LTE_CP_TYPE 
         */
        LTE_CP_TYPE GetSignalCyclicPrefixType() const;

        /**
         * @brief Get the Signal Link Direction set in the measurement
         * 
         * @return LTE_LINK_DIRECTION 
         */
        LTE_LINK_DIRECTION GetSignalLinkDirection() const;

        /**
         * @brief Get the Signal Frame Type set in the measurement
         * 
         * @return LTE_FRAME_STRUCTURE 
         */
        LTE_FRAME_STRUCTURE GetSignalFrameType() const;

        /**
         * @brief Get the Signal Uplink Downlink Configuration set in the measurement.
         * 
         * @return LTE_UD_CONFIG 
         */
        LTE_UD_CONFIG GetSignalUplinkDownlinkConfiguration() const ;
         
///////////////////////////////
//Demodulation Configuration
///////////////////////////////

        /**
         * @brief Set the syncronization mode to be used by the demodulation.
         * 
         * The FREE_RUN option will search the entire capture for a valid signal, and can syncronize even
         * in cases where the signal wraps across the stop and stop of the capture.
         * 
         * In TRIGGER_BURST mode the demodulator expects the burst or start of waveform to occur at the beginning of the capture
         * with no wraparound. 
         * 
         * @param syncMode 
         */
        void DemodSetSyncMode(const LTE_SYNC_MODE &syncMode);

        /**
         * @brief Set the mode used in the demodulator for equalization of the data.
         * 
         * Determines which symbols in the LTE resource grid are used to build the equalizer for demodulation.
         * Options are to use DMRS symbols only or to use DRMS and Data symbols.
         * 
         * @param eqMode 
         */
        void DemodSetDataEqualizer(const LTE_EQ_MODE& eqMode);

        /**
         * @brief Enables or disables carrier frequency offset correction in the demodulator.
         * 
         * @param cfoMode 
         */
        void DemodSetCFOCorrection(const LTE_CFO_MODE& cfoMode);

        /**
         * @brief Enables or disables EVM window calculation in the demodulator.
         * 
         * In windowed mode the demodulator will calculate the EVM of each symbol at at different spots within the cyclic prefix of the symbol
         * and reports the highest value. For more information see the 3GPP Technical Specification 36 101
         * 
         * @param windowMode 
         */
        void DemodSetEvmWindow(const LTE_EVM_WINDOW& windowMode);

        /**
         * @brief Selects the resampling mode used for the reference array in the demodulator.
         * 
         * The LTE demodulator supports resampling of the reference array if the sample rate does not match the capture sample rate.
         * The available options are full resampling, downsampling only, and no resampling. The measurement
         * will throw a Unison error if the sample rates of the capture and reference are not supported by the chosen mode 
         * (for example if the the capture rate and reference rate are not equal and the mode is NO_RESAMPLING)
         * 
         * @param resampMode 
         */
        void DemodSetResamplingMode(const ResamplingMode& resampMode);

        /**
         * @brief Enables or disables DC offset correction in the demodulator.
         * 
         * @param dcCorr 
         */
        void DemodSetDcOffsetCorrection(const LTE_DC_CORRECTION& dcCorr);

        /**
         * @brief Sets the time gate of the capture data that will be used for the Demodulator.
         * 
         * The measurement will use the time gates of all enabled measurement types to determine the data
         * needed to be read back from the digitizer and only read back that part of the capture for optimal test time.
         * 
         * @param dataStartTime Start time relative to the start of the capture. Capture start corresponds to 0.0
         * @param dataDuration Length of the window used for the power calculation. Max is the capture period.
         */
        void DemodSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration);

        /**
         * @brief Sets the time window of the capture that is used for demodulation calculations.
         * 
         * The time window is set using the data from the waveform info provided by the user. If the waveform is 100% continuous, 
         * the window is set to the full size of the capture. If the waveform has one or multiple bursts, the window will be set
         * to start 10 us before the burst start and end 10 us after burst stop.
         * 
         * @param waveformInfo 
         */
        void DemodSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo);

        /**
         * @brief Sets the time window of the capture that is used for demodulation calculations.
         * 
         * 
         * The time window is set using the data from the waveform info provided by the user. The start and stop of the time gate will be set
         * to the start and stop of the first detected burst, or the start and stop of the capture if the waveform is continuous. The gate offsets can be 
         * used to adjust the start and stop of gate relative to the initial gate start and stop.
         * 
         * @param waveformInfo Waveform info object used to find the gate start and stop
         * @param gateStartOffset Offset from the initial gate start setting
         * @param gateStopOffset Offset from the initial gate stop setting
         */
        void DemodSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &gateStartOffset, const FloatM &gateStopOffset);

        /**
         * @brief Get the time gate start time of the demodulation calculation.
         * 
         * @return FloatM 
         */
        FloatM GetDemodGateStart() const;

        /**
         * @brief Get the time gate duration time of the demodulation calculation.
         * 
         * @return FloatS 
         */
        FloatS GetDemodGateDuration() const;

        /**
         * @brief Get the Demod Syncronization mode.
         * 
         * 
         * @return LTE_SYNC_MODE 
         */
        LTE_SYNC_MODE GetDemodSyncMode() const;

        /**
         * @brief Get the demodulation data equalizer mode.
         * 
         * @return LTE_EQ_MODE 
         */
        LTE_EQ_MODE GetDemodDataEqualizer() const;

        /**
         * @brief Get the demodulation carrier offset correction mode.
         * 
         * @return LTE_CFO_MODE 
         */
        LTE_CFO_MODE GetDemodCFOCorrection() const;

        /**
         * @brief Get the demodulation evm window mode.
         * 
         * @return LTE_EVM_WINDOW 
         */
        LTE_EVM_WINDOW GetDemodEvmWindow() const;

        /**
         * @brief Get the demodulator resampling mode.
         * 
         * @return ResamplingMode 
         */
        ResamplingMode GetDemodResamplingMode() const;

        /**
         * @brief Get the demodulator dc offset correction mode.
         * 
         * @return LTE_DC_CORRECTION 
         */
        LTE_DC_CORRECTION GetDemodDcOffsetCorrection() const;

        /**
         * @brief Get the demodulator IQ imbalance enable state
         * 
         * @return BoolS 
         */
        BoolS GetDemodIqImbalanceEnabled() const;
        
//////////////////////////////////
//ACLR Configuration
/////////////////////////////////
        
        /**
         * @brief Sets the time gate of the capture data that will be used for the ACLR calculation.
         * 
         * The measurement will use the time gates of all enabled measurement types to determine the data
         * needed to be read back from the digitizer and only read back that part of the capture for optimal test time.
         * 
         * @param dataStartTime Start time relative to the start of the capture. Capture start corresponds to 0.0
         * @param dataDuration Length of the window used for the power calculation. Max is the capture period.
         */
        void ACLRSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration);

        /**
         * @brief Sets the time window of the capture that is used for the ACLR calculation.
         * 
         * The time window is set using the data from the waveform info provided by the user. If the waveform is 100% continuous, 
         * the window is set to the full size of the capture. If the waveform has one or multiple bursts, the window will be set
         * to start 10 us before the burst start and end 10 us after burst stop.
         * 
         * @param waveformInfo 
         */
        void ACLRSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo);

        /**
         * @brief Sets the time window of the capture that is used for the ACLR calculation.
         * 
         * The time window is set using the data from the waveform info provided by the user. The start and stop of the time gate will be set
         * to the start and stop of the first detected burst, or the start and stop of the capture if the waveform is continuous. The gate offsets can be 
         * used to adjust the start and stop of gate relative to the initial gate start and stop.
         * 
         * @param waveformInfo Waveform info object used to find the gate start and stop
         * @param gateStartOffset Offset from the initial gate start setting
         * @param gateStopOffset Offset from the initial gate stop setting
         */
        void ACLRSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &gateStartOffset, const FloatM &gateStopOffset);

        /**
         * @brief Get the time gate start time for the ACLR calculation
         * 
         * @return FloatM 
         */
        FloatM GetACLRGateStart() const;

        /**
         * @brief Get the time gate duration used for the ACLR calculation.
         * 
         * @return FloatS 
         */
        FloatS GetACLRGateDuration() const;
        



///////////////////////////////
//Results Control
///////////////////////////////

        /**
         * @brief Enables or disables the EUTRA ACLR result calculation
         * 
         * <table>
         * <tr><th> Channel Bandwidth <th>1.4 MHz  <th> 3.0 MHz <th> 5 MHz <th> 10 MHz <th> 15 MHz <th> 20 MHz
         * <tr><td> E-UTRA BW <td> 1.08 MHz <td> 2.7 MHz <td> 4.5 MHz <td> 9.0 MHz <td> 13.5 MHz <td>18 MHz
         * <tr><td> Adj Channel Offset <td> +-1.4 MHz <td> +-3 MHz <td> +-5 MHz <td> +-10 MHz <td> +-15 MHz <td> +-20 MHz
         * </table>
         * 
         * @param enableEUTRA 
         */
        void EnableAclrEUTRAResult(const BoolS &enableEUTRA);

        /**
         * @brief Enables or disables the first UTRA band ACLR result calculation
         * 
         * <table>
         * <tr><th> Channel Bandwidth  <th> 1.4 MHz  <th> 3.0 MHz <th> 5 MHz <th> 10 MHz <th> 15 MHz <th> 20 MHz
         * <tr><td> UTRA1 BW          <td> 3.84 MHz <td> 3.84 MHz <td> 3.84 MHz <td> 3.84 MHz <td> 3.84 MHz <td> 3.84 MHz
         * <tr><td> Adj Channel Offset (MHz) <td> 0.7 + BWUtra/2,-0.7 - BWUtra/2 <td> 1.5 + BWUtra/2,-1.5 - BWUtra/2 <td> 2.5 + BWUtra/2,-2.5 - BWUtra/2 <td> 5 + BWUtra/2,-5 - BWUtra/2 <td> 7.5 + BWUtra/2,-7.5 - BWUtra/2 <td> 10 + BWUtra/2,-10 - BWUtra/2
         * </table>
         * 
         * @param enableUTRA1 
         */
        void EnableAclrUTRA1Result(const BoolS &enableUTRA1);

        /**
         * @brief Enables or disables the second UTRA band ACLR calculation
         * 
         * <table>
         * <tr><th> Channel Bandwidth  <th> 1.4 MHz  <th> 3.0 MHz <th> 5 MHz <th> 10 MHz <th> 15 MHz <th> 20 MHz
         * <tr><td> UTRA1 BW          <td> 3.84 MHz <td> 3.84 MHz <td> 3.84 MHz <td> 3.84 MHz <td> 3.84 MHz <td> 3.84 MHz
         * <tr><td> Adj Channel Offset (MHz) <td> N/A <td> N/A <td> 2.5 + 3*BWUtra/2,-2.5 - 3*BWUtra/2 <td> 5 + 3*BWUtra/2,-5 - 3*BWUtra/2 <td> 7.5 + 3*BWUtra/2,-7.5 - 3*BWUtra/2 <td> 10 + 3*BWUtra/2,-10 - 3*BWUtra/2
         * </table>
         * 
         * @param enableUTRA2 
         */
        void EnableAclrUTRA2Result(const BoolS &enableUTRA2);
    
        /**
         * @brief Enables or disables evm result calculation
         * 
         * @param enableEvm 
         */
        void EnableEVMResult(const BoolS &enableEvm);

        /**
         * @brief Enables or disbles IQ Imbalance result calculation
         * 
         * @param enableIQimbalance 
         */
        void EnableIqImbalanceResult(const BoolS &enableIQimbalance);

        /**
         * @brief Enables or disables constellation result. Only valid if EVM result is enabled.
         * 
         * @param value 
         */
        void EnableConstellationResult(const BoolS& value);

        /**
         * @brief Enable or disable time domain result. To be available for readback.
         * 
         * @param value 
         */
        void EnableTimeDomainResult(const BoolS& value);

        /**
         * @brief Get the demod enable state.
         * 
         * @return BoolS 
         */
        BoolS GetDemodEnabled() const;
    
///////////////////////////////
//Results Readback
//////////////////////////////

        /**
         * @brief Get the Rms Evm in percent
         * 
         * If the Evm Window option of the demodulator is enabled this value is calculated at the end of the EVM window, otherwise it is taken in the center.
         * Only valid if EnableEvmResult is set true.
         * 
         * @param pin 
         * @return FloatM 
         */
        FloatM GetRmsEvmPercent(const PinM &pin) const;

        /**
         * @brief Get the Rms Evm in Db.
         * 
         * If the Evm Window option of the demodulator is enabled this value is calculated at the end of the EVM window, otherwise it is taken in the center.
         * Only valid if EnableEvmResult is set true.
         * 
         * @param pin 
         * @return FloatM 
         */
        FloatM GetRmsEvmDb(const PinM &pin) const;

        /**
         * @brief Get the RMS Error Vector Magnitude of the data portions of the signal only. 
         * 
         * If the Evm Window option of the demodulator is enabled this value is calculated at the end of the EVM window, otherwise it is taken in the center.
         * Only valid if EnableEvmResult is set true.
         * 
         * @param pin 
         * @return FloatM 
         */
        FloatM GetDataEvm(const PinM &pin)         const;

        /**
         * @brief Get IQ offset result in Db
         * 
         *  Represents the magnitude of the carrier leakage. Note: This result is only available when DC offset correction is enabled for uplink signals.
         * 
         * @param pin 
         * @return FloatM 
         */
        FloatM GetIQOffset(const PinM &pin)        const;

        /**
         * @brief Get the Gain Imbalance result
         * 
         * Represents the magnitude imbalance between I and Q. Note: This result is only available when IQ imbalance calculation is enabled for uplink signals.
         * Only valid if EnableEvmResult is set true. 
         * 
         * @param pin 
         * @return FloatM 
         */
        FloatM GetGainImbalance(const PinM &pin)   const;

        /**
         * @brief Get the Quadrature Error result
         * 
         * Represents the phase imbalance between I and Q. Note: This result is only available when IQ imbalance calculation is enabled for uplink signals.
         * 
         * Only valid if EnableEvmResult is set true.
         * 
         * @param pin 
         * @return FloatM 
         */
        FloatM GetQuadratureError(const PinM &pin)   const;
        
        /**
         * @brief Get the Carrier Frequency Offset result in Hz
         * 
         * 
         * Only valid if EnableEvmResult is set true.
         * 
         * @param pin 
         * @return FloatM 
         */
        FloatM GetCarrierFrequencyOffset(const PinM &pin)   const;  

        /**
         * @brief Get the Rms Mag Error result.
         * 
         * 
         * If the enableEvmWindow option of the demodulator is enabled this value is calculated at the end of the EVM window, otherwise it is taken in the center.
         * Only valid if EnableEvmResult is set true.
         * 
         * @param pin 
         * @return FloatM 
         */
        FloatM GetRmsMagError(const PinM &pin)   const;

        /**
         * @brief Get the Rms Phase Error result
         * 
         * If the enableEvmWindow option of the demodulator is enabled this value is calculated at the end of the EVM window, otherwise it is taken in the center.
         * Only valid if EnableEvmResult is set true.
         * 
         * @param pin 
         * @return * FloatM 
         */
        FloatM GetRmsPhaseError(const PinM &pin)   const;

        /**
         * @brief Get the Max Data Evm 
         * 
         * 
         * Only valid if EnableEvmResult is set true.
         * 
         * @param pin 
         * @return * FloatM 
         */
        FloatM GetMaxDataEvm(const PinM &pin)   const;

        /**
         * @brief Get the symbol number in the capture where the max data evm is calculated.
         * 
         * Only valid if EnableEvmResult is set true.
         * 
         * @param pin 
         * @return * FloatM 
         */
        FloatM GetMaxDataEvmLocation(const PinM &pin)   const;

        /**
         * @brief Overall RMS EVM in percent measured at the beginning of the 3GPP EVM timing window.
         * 
         *  Is populated only if the EVM window is enabled.
         * 
         * @param pin 
         * @return * FloatM 
         */
        FloatM GetRmsEvmHiWindow(const PinM &pin)   const;

        /**
         * @brief Overall RMS EVM in percent measured at the end of the 3GPP EVM timing window. 
         * 
         * Is populated only if the EVM window is enabled.
         * 
         * @param pin 
         * @return FloatM 
         */
        FloatM GetRmsEvmLoWindow(const PinM &pin)   const;

        /**
         * @brief RMS Mag error measured at the beginning of the 3GPP evm window.
         * 
         * Is populated only if the EVM window is enabled.
         * 
         * @param pin 
         * @return FloatM 
         */
        FloatM GetMagErrorHiWindow(const PinM &pin)   const;

        /**
         * @brief RMS Mag error measured at the end of the 3GPP evm window. Is populated only if the EVM window is enabled.
         * 
         * @param pin 
         * @return FloatM 
         */
        FloatM GetMagErrorLoWindow(const PinM &pin)   const;    

        /**
         * @brief RMS phase error in degrees measured at the beginning of the 3GPP evm window. 
         * 
         * Is populated only if the EVM window is enabled.
         * 
         * @param pin 
         * @return FloatM 
         */
        FloatM GetPhaseErrorHiWindow(const PinM &pin)   const;

        /**
         * @brief RMS phase error in degrees measured at the end of the 3GPP evm window. 
         * 
         * Is populated only if the EVM window is enabled.
         * 
         * @param pin 
         * @return FloatM 
         */
        FloatM GetPhaseErrorLoWindow(const PinM &pin)   const;

        /**
         * @brief Get the execution time of the demodulation calculation.
         * 
         * The demodulation calculation is performed in a separate thread in the background, so 
         * the time can be hard to measure with standard Unison timer api's
         * This returns the real time taken
         * to complete the demodulation to be used for accurate benchmarking.
         * 
         * @param pin 
         * @return FloatM 
         */
        FloatM GetExecutionTime(const PinM &pin)   const;

        /**
         * @brief Get the Constellation of symbols returned from the demodulation.
         * 
         * Only valid if EnableEVMResult is set to true.
         * 
         * @param pin 
         * @return FloatM1D 
         */
        FloatM1D GetConstellation(const PinM &pin);

        /**
         * @brief Get the Measured Time Domain used for the demodulation.
         * 
         * Only valid if EnableEVMResult is set true.
         * 
         * @param pin 
         * @return FloatM1D 
         */
        FloatM1D GetMeasuredTimeDomain(const PinM &pin);

        /**
         * @brief Get the Power of the requested channel and sideband realtive to the center channel. Units of Db
         * 
         * @param pin Pin of requested result.
         * @param ChannelType Channel type requested in the measurement. Must be enabled in measurement.
         * @param Channel Upper or lower sideband of measurement.
         * @return FloatM 
         */
        FloatM GetAclrResult(const PinM &pin, const LteAclrChannelType &ChannelType, const AclrChannel &Channel);

        /**
         * @brief Get the absolute Power of the requested channel and sideband. Units of Dbm
         * 
         * @param pin Pin of requested result.
         * @param ChannelType Channel type requested in the measurement. Must be enabled in measurement.
         * @param Channel Upper or lower sideband of measurement.
         * @return FloatM 
         */
        FloatM GetAclrResultAbs(const PinM &pin, const LteAclrChannelType &ChannelType, const AclrChannel &Channel);

        /**
         * @brief Get the Aclr Center Channel Power. 
         * 
         * Only valid if one of the aclr bands is enabled.
         * 
         * @param pin 
         * @return FloatM 
         */
        FloatM GetAclrCenterChannelPower(const PinM &pin);
        FloatM GetExecutionTime(const PinM &pin);
        
//////////////////////////////
//Debugging
/////////////////////////////

        /**
         * @brief Plots results of the measurement that was run.
         * 
         * Only shows the results that were enabled in the measurement. If the demodulator was run, 
         * results from the demodulation will be show, as well as a symbol constellation and time domain
         * if they were enabled.
         * 
         * If an ACLR measurement was enabled, the resulting spectrum and measurement bands will be shown.
         * 
         * @param pin 
         */
        void PlotResults(const PinM &pin);
 
    private:
        /// @cond INTERNAL
        class LteRFMeasurementImpl;
        auto meas() -> LteRFMeasurementImpl*;
        auto meas() const -> LteRFMeasurementImpl const*;
        /// @endcond
};


}//Namespace UTL
}//Namespace APPS