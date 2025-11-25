
// Copyright Cohu 2023
#pragma once

#include "Unison.h"
#include "UTL_ModDemodBaseRfMeasurement.h"
#include "UTL_ModDemodEnums.h"
#include "UTL_ModDemodRfWaveformInfo.h"
#include "UTL_ModDemodNr5gCalc.h"
#include "UTL_ModDemodNr5gResults.h"
 
namespace UTL {
namespace APPS {

enum class NR5G_DC_CORRECTION{DC_CORRECTION_OFF, DC_CORRECTION_ON};
enum class NR5G_TRANSFORM_PRECODING{TRANSFORM_PRECODING_OFF, TRANSFORM_PRECODING_ON};


/// @brief Nr5gRFMeasurement is a RF measurement object that supports NR 5G Demodulation, Spectrum and Envelope based measurements. This class is meant to ease the setup of a measurement. 
/*!  
    
  
    The function bellow is an example of a function that loads a Nr5g waveform and uses a 
    Nr5gRFMeasurement object to configure the settings for  hardware, the demodulator and
    the waveform to run an EVM measurement, ACLR measurement and a constellation and 
    time domain retrieval. 
    The following example works on both a simulator and a tester. When on a simulator, it will use
    the reference array as the time domain to be analyzed. 
    
    To compile the code example shown bellow the following steps are required:
    <ul>
        <li> add the path and name to your waveform
        <li> add the measure pin from your adapter board
        <li> add the source pin from your adapter board
    </ul>  
*/
/*!
\code 
void TestRfNr5gMeasurements(  )
{
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM    SourcePin       = "RF_SRC";                     // Source pin
     
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RF_MSR";                     // Measure Pin
    FloatS  frequencyHz     = 2.4GHz;                       // Carrier frequency
    FloatS  sourceLevel     = -5dBm ;                       // Level at which to source the signal
    FloatS  msrLevel        = sourceLevel;                  // Level at which to measure the signal
        
    // Load the waveform  
    StringS waveName("nameOfWaveform");
    StringS path = "/Path/To/Waveform/" + waveName;

    RfModulation::RfWaveformInfo wave("WaveIdString");      // Create a general waveform object to load the waveform
    
    if(!wave.IsWaveformLoaded())                            // only load once per unit test run
    {                  
        wave.LoadWaveform(path);
    }

    VSA.HW.EnableSourceIqCorrection();                      // Enable the IQ correction of the waveform
        
    VSA.HW.SourceWaveform(SourcePin, frequencyHz, sourceLevel, wave, true);
    
    // Create the measurement object
    Nr5gRFMeasurement measurement("MeasureObjIdString");
    
    //Describe the signal we intend to measure
    measurement.SignalDescribeFromWaveform(wave);  
    
    //Determine proper hardware settings to support the measurement
    measurement.SetPins(MeasurePin);
    measurement.SetCenterFrequency(frequencyHz);
    measurement.SetReferenceLevel(msrLevel + wave.GetPeakToAverage()[*(ActiveSites.Begin())]);
    
    measurement.DemodSetDcOffsetCorrection(NR5G_DC_CORRECTION::DC_CORRECTION_ON);   // default OFF


    //Enable the basic measurements we want to perform
    measurement.EnableEVMResult(true);                      // default false
    measurement.EnableConstellationResult(true);            // default false
    measurement.EnableTimeDomainResult(true);               // default false
    measurement.EnableAclrNrResult(true);                   // default false
    measurement.EnableAclrUTRA1Result(true);                // default false
    measurement.EnableAclrUTRA2Result(true);                // default false
    

    //Program the hardware and get ready for the measurement
    measurement.Prepare();

    //Arm and capture data with the digitizer
    measurement.StartMeasurement(); 

    //Initiate the data transfer and calculations
    measurement.StartProcessing();

    // . . . 
    // . . . 
    //Results can be retrieved immediately or later in the program.


    FloatM evm, evmDmrs, evmRmsDb, evmRmsPercent;
    evm             = measurement.GetDataEvm(MeasurePin);
    evmDmrs         = measurement.GetDmrsEvm(MeasurePin);
    evmRmsDb        = measurement.GetRmsEvmDb(MeasurePin);
    evmRmsPercent   = measurement.GetRmsEvmPercent(MeasurePin);
    
    
    FloatM1D constArry;
    constArry       = measurement.GetConstellation(MeasurePin);         // retrieve the constellation array
    
    FloatM1D msrDomainArry;
    msrDomainArry   = measurement.GetMeasuredTimeDomain(MeasurePin);    // retrieve the entire measured time domain used for calculations EVM and ACLR
    
    FloatM aclrUtra1ResU, aclrUtra1ResD;
    FloatM aclrUtra2ResU, aclrUtra2ResD;
    FloatM nrAclrResU, nrAclrResD;
    measurement.GetAclrCenterChannelPower(MeasurePin);
    nrAclrResU      = measurement.GetAclrResult(MeasurePin, NR5G_ACLR_EUTRA, UPPER_CHANNEL);        // main ACLR calculations
    nrAclrResD      = measurement.GetAclrResult(MeasurePin, NR5G_ACLR_EUTRA, LOWER_CHANNEL);        // main ACLR calculations
    aclrUtra1ResU   = measurement.GetAclrResult(MeasurePin, NR5G_ACLR_UTRA_1, UPPER_CHANNEL);       // 1st ACLR calculations
    aclrUtra1ResD   = measurement.GetAclrResult(MeasurePin, NR5G_ACLR_UTRA_1, LOWER_CHANNEL);       // 1st ACLR calculations
    aclrUtra2ResU   = measurement.GetAclrResult(MeasurePin, NR5G_ACLR_UTRA_2, UPPER_CHANNEL);       // 2nd ACLR calculations
    aclrUtra2ResD   = measurement.GetAclrResult(MeasurePin, NR5G_ACLR_UTRA_2, LOWER_CHANNEL);       // 2nd ACLR calculations
    
    // debugging functions 
    measurement.Display();
    measurement.Print();
    measurement.PlotResults(MeasurePin);
}
\endcode 
*/
class Nr5gRFMeasurement : public BaseRfMeasurement
{


    public:
    
        //! @brief Constructor for the Nr5gRFMeasurement class
        //! @param [in] measurementIdString - string identifier for the NR5G measurement
        explicit Nr5gRFMeasurement(const StringS &measurementIdString);
        /// @cond INTERNAL
        virtual ~Nr5gRFMeasurement();
        Nr5gRFMeasurement(const Nr5gRFMeasurement&) = delete;
        Nr5gRFMeasurement& operator=(Nr5gRFMeasurement&) = delete;
        Nr5gRFMeasurement(Nr5gRFMeasurement&& other) = delete;
        Nr5gRFMeasurement& operator=(Nr5gRFMeasurement&& other) = delete;
        /// @endcond
     
        friend std::ostream& operator<<(std::ostream& os, const Nr5gRFMeasurement& Nr5gMeasurement);
        
        /// @brief Prints the NR 5G RfMeasurement setup to the dataviewer.
        /// 
        /// <ul>
        /// <li>General Settings
        /// <li>Capture Settings
        /// <li>Signal Characteristics        
        /// <li>Demodulation Settings
        /// </ul>
        void Print();
        
        /// @brief Display the NR 5G RfMeasurement setup in the DataAnalysis tool.
        /// 
        /// <ul>
        /// <li>General Settings
        /// <li>Capture Settings
        /// <li>Signal Characteristics        
        /// <li>Demodulation Settings
        /// </ul>
        void Display();

/////////////////////////////////////////////////////////
//Signal Description
/////////////////////////////////////////////////////////
        
        //! @brief Configure the signal description using the RfModulation::RfWaveformInfo object
        //! NOTE: When calling this api it is unnecessary to call the SignalSetXXX API's to define the signal parameters individually
        /*!
            This API loads the following signal properties from the RfModulation::RfWaveformInfo object, if it is of NR5G type:
            <ul>
                <li>channel bandwidth
                <li>dmrs Add position
                <li>dmrs configuration
                <li>dmrs duration
                <li>dmrs position
                <li>frequency range
                <li>numerology
                <li>pusch mapping type
                <li>transform precoding 
            </ul>
        */
        //! @param [in] waveformInfo - the RfModulation::RfWaveformInfo object.
        void SignalDescribeFromWaveform(RfModulation::RfWaveformInfo &waveformInfo);
        
        //! 
        //! The RfWaveformInfo object contains the reference array. If the reference data changed from the previous 
        //! call to the API, then the new reference data is loaded, otherwise the old reference data is retained.
        //! 
        //! NOTE: Reference data is the minimum requirement to demodulate a measured signal.
        //!
        //! @param [in] waveformInfo      - the RfModulation::RfWaveformInfo object from which the reference array will be loaded
        void SignalLoadReferenceData(RfModulation::RfWaveformInfo &waveformInfo);
        
        /// @brief Set signal bandwidth
        /// 
        /// Define the signal bandwidth of measured waveform. 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] bandwidth - signal channel bandwidth of type UTL::APPS::NR5G_BANDWIDTH.
        void SignalSetChannelBandwidth  (const NR5G_BANDWIDTH           &bandwidth);
        
        /// @brief Set signal DMRS AddPos
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - DMRS add position of type IntS.
        void SignalSetDmrsAddPos        (const IntS                     &value);
        
        /// @brief Set signal DMRS configuration
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - DMRS configuration of type UTL::APPS::NR5G_DMRS_CONFIG.
        void SignalSetDmrsConfiguration (const NR5G_DMRS_CONFIG         &value);  
        
        /// @brief Set signal DMRS configuration
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - DMRS configuration of type UTL::APPS::NR5G_DMRS_DURATION.
        void SignalSetDmrsDuration      (const NR5G_DMRS_DURATION       &value);
        
        /// @brief Set signal DMRS position
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - DMRS position of type UTL::APPS::NR5G_DMRS_TYPEA_POS.
        void SignalSetDmrsPosition      (const NR5G_DMRS_TYPEA_POS      &value);
        
        /// @brief Set signal frequency range
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - frequency range of type UTL::APPS::NR5G_FREQ_RANGE.
        void SignalSetFrequencyRange    (const NR5G_FREQ_RANGE          &value);
        
        /// @brief Set signal numerology
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - numerology of type UTL::APPS::NR5G_NUMEROLOGY.
        void SignalSetNumerology        (const NR5G_NUMEROLOGY          &value);
        
        /// @brief Set signal PUSCH mapping type
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - type of the PUSCH mapping, see UTL::APPS::NR5G_PUSCH_MAPPING_TYPE for enum values.
        void SignalSetPuschMappingType  (const NR5G_PUSCH_MAPPING_TYPE  &value);
        
        /// @brief Enable/disable signal transform precoding
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - enables or disables the precoding.
        void SignalSetTransformPrecoding(const NR5G_TRANSFORM_PRECODING &value);
        
        
        // GET signal parameters
        //! Retrieve the signal bandwidth
        NR5G_BANDWIDTH              GetSignalChannelBandwidth()             const;
        //! Retrieve the signal DMRS add Position
        IntS                        GetSignalDmrsAddPos()                   const;
        //! Retrieve the signal DMRS configuration.
        NR5G_DMRS_CONFIG            GetSignalDmrsConfiguration()            const;
        //! Retrieve the signal DMRS duration
        NR5G_DMRS_DURATION          GetSignalDmrsDuration()                 const;
        //! Retrieve the signal DMRS position
        NR5G_DMRS_TYPEA_POS         GetSignalDmrsPosition()                 const;
        //! Retrieve the signal frequency range
        NR5G_FREQ_RANGE             GetSignalFrequencyRange()               const;
        //! Retrieve the signal numerology
        NR5G_NUMEROLOGY             GetSignalNumerology()                   const;
        //! Retrieve signal PUSCH mapping type
        NR5G_PUSCH_MAPPING_TYPE     GetSignalPuschMappingType()             const;
        //! Retrieve the status of the signal transform precoding (enabled/disabled)
        NR5G_TRANSFORM_PRECODING    GetSignalTransformPrecoding()           const;
        
    
         
///////////////////////////////
//Demodulation Configuration
///////////////////////////////
        
        //! Set status of the demodulator DC Offset correction (enabled/disabled)
        //! @param [in] value   - enable use: DC_CORRECTION_ON, disable use : DC_CORRECTION_OFF.
        void DemodSetDcOffsetCorrection (const NR5G_DC_CORRECTION &value);
        //! @brief Set the resampling mode. 
        //! @param [in] mode - type of resampling, see UTL::APPS::ResamplingMode for more details.
        void DemodSetResamplingMode     (const ResamplingMode &mode);
        //! @brief Set NR5G synchronization mode.
        //! 
        //! Specify the synchronization mode that will be used during demodulation.
        //! 
        //! @param [in] value - Synchronization mode of type UTL::APPS::NR5G_SYNC_MODE. 
        void DemodSetSyncMode           (const NR5G_SYNC_MODE &value);
        //! @brief Set the value of the debug flag of the NR5G demodulator
        void DemodSetDebugFlag(const IntS &value);

        //! @brief Retrieve the status of the DC Offset Correction. 
        //! The function returns the type of resampling, see UTL::APPS::ResamplingMode for more details. 
        NR5G_DC_CORRECTION  GetDemodDcOffsetCorrection()    const;
        //! @brief Retrieve the resampling mode. 
        //! The function returns the type of resampling, see UTL::APPS::ResamplingMode for more details. 
        ResamplingMode      GetDemodResamplingMode()        const;
        //! @brief Retrieve the synchronization mode. 
        //! The function returns the type of synchronization, see UTL::APPS::NR5G_SYNC_MODE for more details. 
        NR5G_SYNC_MODE      GetDemodSyncMode()              const;
        //! @brief Retrieve the value of the debug flag of the NR5G demodulator
        IntS                GetDemodDebugFlag()             const;
        //! @brief Retrieve the start time of the capture in seconds.
        FloatM              GetDemodGateStart()             const;
        //! @brief Retrieve the time duration of the capture in seconds.
        FloatS              GetDemodGateDuration()          const;
        
        //! @brief Set the start time and duration of the capture in miliseconds.
        //! @ param [in] dataStartTime  - start time of the analyzed capture in s
        //! @ param [in] dataDuration   - duration of the analyzed capture in s
        void DemodSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration);
        //! @brief Set the start time and duration of the capture in seconds.
        //! @param [in] waveformInfo    - the waveform object from which the start time and duration of the capture are extracted
        void DemodSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo);
        //! @brief Set the time window of the capture that is used for demodulation calculations.
        //! The time window is set using the data from the waveform info provided by the user. The start and stop of the time gate will be set to the start and stop of the first detected burst, or the start and stop of the capture of the waveform is continuous. The gate offsets can be used to adjust the start and stop of the gate relative to the initial gate start and stop. 
        //! @param [in] waveformInfo    - the waveform object from which the start time and duration of the capture are extracted
        //! @param [in] gateStartOffset - Offset from the initial gate start setting
        //! @param [in] gateStopOffset  - Offset from the initial gate stop setting
        void DemodSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &gateStartOffset, const FloatM &gateStopOffset);

        
//////////////////////////////////
//ACLR Configuration
/////////////////////////////////
        //! @brief Set the start time(s) and duration(s) of the capture for the ACLR calculations.
        //! 
        //! @param [in] dataStartTime   - start time of the analyzed capture in s
        //! @param [in] dataDuration    - duration in s of the analyzed capture
        void ACLRSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration);
        //! @brief Set the time window of the capture for the ACLR calculations directly from the Waveform information.
        //! @param [in] waveformInfo    - the waveform from which the start time and duration of the analyzed capture for the ACLR measurements are extracted.
        void ACLRSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo);
        //! @brief Set the time window of the capture for the ACLR calculations directly from the Waveform information.
        //! The time window is set using the data from the waveform info provided by the user. The start and stop of the time gate will be set to the start and stop of the first detected burst, or the start and stop of the capture of the waveform is continuous. The gate offsets can be used to adjust the start and stop of gate relative to the initial gate start and stop. 
        //! @param [in] waveformInfo    - the waveform from which the start time and duration of the analyzed capture for the ACLR measurements are extracted.
        //! @param [in] gateStartOffset - Offset from the initial gate start setting
        //! @param [in] gateStopOffset  - Offset from the initial gate stop setting 
        void ACLRSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &gateStartOffset, const FloatM &gateStopOffset);

        //! @brief Retrieve the start time(s) of the capture for the ACLR calculations.
        FloatM GetACLRGateStart() const;
        //! @brief Retrieve the duration(s) of the capture for the ACLR calculations.
        FloatS GetACLRGateDuration() const;
        
///////////////////////////////
//Harmonics Configuration
///////////////////////////////

//TODO:: Implement harmonic apis


///////////////////////////////
//Results Control
///////////////////////////////
        //! @brief Enable/Disable the calculation and saving of the ACLR NR results.
        void EnableAclrNrResult(const BoolS &enableAclrNr);
        //! @brief Enable/Disable the calculations and savings of the ACLR UTRA1 results.
        void EnableAclrUTRA1Result(const BoolS &enableUTRA1);
        //! @brief Enable/Disable the calculations and savings of the ACLR UTRA2 results.
        void EnableAclrUTRA2Result(const BoolS &enableUTRA2);
        
        //! @brief Enable/Disable the calculations and savings of the EVM results. 
        //! NOTE: Demodulation requires a full signal description. See SignalDescribeFromWaveform() for more details.
        void EnableEVMResult(const BoolS &enableEvm);
        
        //! @brief Enable/Disable the constellaton results. 
        void EnableConstellationResult(const BoolS &enableConst);
        //! @brief Enable/Disable the time domain results.
        void EnableTimeDomainResult(const BoolS& value);

        //! Returns the enabled/disabled status of the EVM calculation and results
        BoolS GetDemodEnabled() const;
        //! Returns the enabled/disabled status of the ACLR NR calculation and results
        BoolS GetAclrNrEnabled() const;
        //! Returns the enabled/disabled status of the ACLR UTRA 1st channel calculation and results
        BoolS GetAclrUTRA1Enabled() const;
        //! Returns the enabled/disabled status of the ACLR UTRA 2nd channel calculation and results
        BoolS GetAclrUTRA2Enabled() const;
        
        //! Returns the enabled/disabled status of the constellation calculation and result
        BoolS GetConstellationResultEnabled() const;
        //! Returns the enabled/disabled status of the time domain calculation and result
        BoolS GetTimeDomainResultEnabled() const;
    
///////////////////////////////
//Results Readback
//////////////////////////////
    //! Return the EVM of the symbols in dB.
    FloatM GetDataEvm(const PinM &pin)         const;
    //! Return DMRS EVM.
    FloatM GetDmrsEvm(const PinM &pin)         const;
    //! Return the execution time of the NR5G demodulator in s.
    //! Only returns execution time when EVM result is enabled.
    FloatM GetExecutionTime(const PinM &pin)   const;
    //! Return the IQ Offset in dB.
    FloatM GetIQOffset(const PinM &pin)        const;
    //! Return the EVM value in dB.
    FloatM GetRmsEvmDb(const PinM &pin)        const;
    //! Return the EVM value in percentage.
    FloatM GetRmsEvmPercent(const PinM &pin)   const;
    
    
    /// @brief Retrieves the captured signal constellation array.
    /// 
    /// Returns the captured signal constellation array if the constellation is enabled in the NR5G calculation object using UTL::APPS::Nr5gRFMeasurement::EnableConstellationResult(). 
    FloatM1D GetConstellation(const PinM &pin);
    /// @brief Retrieves the Time Domain array of the captured signal.
    /// 
    /// Returns the Time Domain array of the captured signal in a complex way, with I and Q parts interleaved IF the Measured Time Domain is enabled in the NR5G calculation object using UTL::APPS::Nr5gRFMeasurement::EnableTimeDomainResult().
    /// 
    FloatM1D GetMeasuredTimeDomain(const PinM &pin);
    
    /// @brief Returns the ACLR(Adjacent Channel Leakage Power Ratio) result in dBc 
    /// 
    /// The ACRL is computed as the difference in dB between the mean power centered on the selected channel and the mean power of the adjcent channel.
    /// If the channel selected is UPPER_CHANNEL or LOWER_CHANNEL, results for that channel will be used.
    /// if DUAL_CHANNEL is chosen the result returned will be the one for the whichever channel
    /// has worse performance (a higher absolute power) 
    FloatM GetAclrResult(const PinM &pin, const Nr5gAclrChannelType &ChannelType, const AclrChannel &Channel) ;
    
    /// @brief Returns the absolute ACLR(Adjacent Channel Leakage Power Ratio) result in dBm 
    /// 
    /// The result returned is computed as the absolute mean power of the requested channel.
    /// If the channel selected is UPPER_CHANNEL or LOWER_CHANNEL, results for that channel will be used. If DUAL_CHANNEL is chosen the result returned will be the one for the whichever channel has worse performance (a higher absolute power) 
    FloatM GetAclrAbsResult(const PinM &pin, const Nr5gAclrChannelType &ChannelType, const AclrChannel &Channel) ;
    
    /// @brief retrieves the measured power of the center channel in the ACLR measurement in dB
    FloatM GetAclrCenterChannelPower(const PinM &pin) ;
        
//////////////////////////////
//Debugging
/////////////////////////////
    /// @brief Plots the arrays enabled in the NR5G measurement object.
    /// 
    /*!  Prints in the DataAnalysis tab the EVM in dB and % if the EVM measurement was enabled in the NR5G measurement object using UTL::APPS::Nr5gRFMeasurement::EnableEVMResult().
        
        Plots in the DataAnalysis tab
        <ul>
            <li> the constellation - if it was enabled in the NR5G measurement object using UTL::APPS::Nr5gRFMeasurement::EnableConstellationResult()
            <li> the envelope and spectrum - if the Measured Time Domain is enabled in the NR5G measurement object using UTL::APPS::Nr5gRFMeasurement::EnableTimeDomainResult()
        </ul>

    */ 
    void PlotResults(const PinM &pin);
    /// @cond INTERNAL
    protected:
        class Nr5gRFMeasurementImpl;
    private:
        auto meas() -> Nr5gRFMeasurementImpl*;
        auto meas() const -> Nr5gRFMeasurementImpl const*;
    /// @endcond

};


}//Namespace UTL
}//Namespace APPS

