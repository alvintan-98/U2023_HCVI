#pragma once 

#include "UTL_ModDemodBaseCalc.h"
#include "UTL_ModDemod5GNR.h"
#include "UTL_ModDemodRfWaveformInfo.h"
#include "UTL_ModDemodModulatedWaveformInfo.h"

namespace UTL {
    namespace APPS {
    
    
/// @brief Nr5gCalc is a RF calculation object that supports NR 5G Demodulation, Spectrum and Envelope based measurements.
/*!  
    
  
    The function bellow is an example of a function that loads a Nr5g waveform and uses a 
    calc object to calculate the EVM measurements. 
    The following example works on both a simulator and a tester. When on a simulator, it will use
    the reference array as the time domain to be analyzed. 
    
    To compile the code example shown bellow the following steps are required:
    <ul>
        <li> add the path and name to your waveform
        <li> add the measure pin from your adapter board
        <li> add the source pin from your adapter board
    </ul> 
    Printscreens of the DataViewer and DataAnalysis tab are shown bellow the code example. 
*/
/*!
\code 
#include "UTL_ModDemod.h"
#include "Unison.h"

static BoolS        firstRun = true;                    // static variable to help with loading the waveform only on the first run when on a tester
NR5GWaveformData    waveform;                           // the waveform object
    
// This function loads a Nr5G waveform on a simulator or a tester.
// Uses the Nr5gCalc object to perform an EVM measurement then displays and plots the results.
void TestNr5GCalcN( 
                    BoolS enableDebug                   // enable/disable plotting and printing settings and the results
                   )
{ 


StringS             pathWave;
StringS             waveformPath;
// load the waveform
waveformPath = "pathToWaveform/waveformName.urf";       // ADD YOUR OWN: path to the waveform and name of the waveform.
if ( firstRun )                                         // load the waveform only on the first run 
{
    waveform.LoadFromFile("waveTag",waveformPath);
}

//================================================================================
//                  Source Setup                
//============================================  ====================================
PinM   SourcePin        = "RF_SRC";                     // ADD YOUR OWN source PIN name and make sure  that it exists in your adapter board
FloatS frequency        = 3.6GHz;
FloatS level            = 0.0;
VSA.NR5G.SetSourcePowerMode(RF_POWER_AVERAGE);
VSA.NR5G.SetSourceSplitMode(true);
  
VSA.NR5G.EnableSourceIqCorrection();                // Enable the IQ correction of the waveform. It can be disabled in the program using VSA.NR5G.DisableSourceIqCorrection().
                                                    
VSA.NR5G.SourceWaveform(SourcePin, "waveTag" , waveform,  frequency, level, false);     // load the waveform only once


//================================================================================
//                   Measure Setup                
//================================================================================
PinM    MeasurePin      = "RF_MSR";                     // ADD YOUR OWN measure PIN name and make sure that it exists in your adapter board
FloatS  measSampleRate  = waveform.refSampleRate; 
FloatS  period          = waveform.bbSamples/waveform.bbSampleRate;
UnsignedS  samples         = MATH.Round(period*measSampleRate); 

FloatS  LOOffset        = -250MHz;
FloatS  utpAverages     = 1;
FloatS  digFilter       = 900MHz;
FloatS  ifFilter        = 1000MHz;
FloatS  digLO           = MATH.Abs(LOOffset);
VSA.NR5G.MeasureSetup(MeasurePin, level+waveform.bbPeakToAverage, frequency, LOOffset, measSampleRate, samples,  utpAverages, digFilter, ifFilter, -LOOffset);
VSA.NR5G.StartMeasure();


// =============== Buffered Demodulator ===================================================
Nr5gCalc calcObj ("nr5gCalc1", MeasurePin );            // Create a calculation object named nr5gCalc1 for the Nr5g measurement

// =============== Set Signal Options =====================================================
calcObj.DemodLoadReferenceData(waveform, firstRun);     // Load the reference data only once on the first run. 
                                                        // Important! Reference is required if performing EVM calculations. Reference is not required when performing ACLR only calculations.


calcObj.SignalDescribeFromWaveform(waveform);           // Load the information about the waveform from the .urf object directly
calcObj.SignalSetSampleRate(measSampleRate);            // Set the sample rate of the measure    
 
// =============== Demod Options =========================================================
calcObj.DemodSetDcOffsetCorrection(true);
calcObj.DemodEnableConstellationResult(true);
calcObj.DemodEnableEvmResult(true);
calcObj.DemodEnableTimeDomainResult(true);
calcObj.DemodSetSyncMode(NR5G_FREE_RUN);                // Other options: NR5G_TRIGGERED, NR5G_TRIGGERED_BURST
calcObj.DemodEnable(true);                              // Enable the Nr5G demodulator.

// =============== ACLR Options =========================================================
calcObj.AclrEnable(true);
if(SYS.TesterSimulated())
    calcObj.AclrEnable(false);
 
FloatM1D timeDomainM(UTL_VOID);  
if(SYS.TesterSimulated())                               // If on a simulator use the reference time domain as the input to the demodulator
{
    timeDomainM = waveform.refArray;
    timeDomainM.Resize(samples*2);                      // *2 because on a tester we are retrieving a complex measurement
}


// ============== Start the calculations =================================================
VSA.NR5G.StartCalcs( calcObj, RF_DATA_CALIBRATED, timeDomainM); // Start the calculation from the calcObj. It can have up to two calc objects


// =======================================================================================
// 
//  
// User code for other measurements and tasks.
// Calculations are running in the background.
// 
// 
// =======================================================================================


// ============== Retrieve the results ===================================================
Nr5gResults nr5gRes1("nr5gCalc1", MeasurePin );         // Create an object to retrieve and store the EVM results for the calculation object called "nr5gCalc1".
                                                        // The result object can be created anywhere in the program after the Nr5gCalc object has been created and StartCalcs has been called.

nr5gRes1.SetDataTimeOut(1s);                            // Extend the time to wait for the results if needed. 
  

// Individual EVM results
FloatM  evmValue = nr5gRes1.DemodGetRmsEvmPercent();
FloatM  iqOffset = nr5gRes1.DemodGetIQOffset();
std::cout<< " Bckgrnd Demod EVM  : "<< evmValue <<std::endl;
std::cout<< " IQOffset           : "<< iqOffset << "\n"<<std::endl;

firstRun = false;

if (enableDebug)
{   
    calcObj.Print();                                    // Prints on the Dataviewer all the settings of the Nr5gCalc object
    std::cout << "   \n " << std::endl;
    nr5gRes1.Print();                                   // Prints the EVM results on the Dataviewer 
    nr5gRes1.Plot();                                    // Plots the received waveform and the EVM results in the DataAnalysis tab
}


} 
\endcode 
*/
/*!
This is an example of what to expect on the Dataviewer.     
\image html Dataviewer_Nr5gCalc.png
    
    
    
This is an example of what to expect on the DataAnalysis Tab when all the Demod results were enabled.
\image html DataAnalysis_Nr5gCalc.png
*/
    class Nr5gCalc final : public BaseCalc
    {
        public:
        Nr5gCalc(const StringS &CalcName, const  PinM &MeasurePin);
        
        /// @cond INTERNAL
        virtual ~Nr5gCalc();        
        Nr5gCalc(const Nr5gCalc&) = delete;
        Nr5gCalc& operator=(Nr5gCalc&) = delete;
        Nr5gCalc(Nr5gCalc&& other) = delete;
        Nr5gCalc& operator=(Nr5gCalc&& a) = delete;
        /// @endcond
        
        /// @brief Prints object properties information
        /// 
        /// Prints out object information using std::cout.
        friend std::ostream& operator<<(std::ostream& os, const Nr5gCalc& nr5gCalc);
   
        ///////////////////////////////////////// 
        // General Setup API
        //////////////////////////////////////// 
    
        //!Initializes the calculation to default settings
        /// Default parameters list:
        /// 
        /// <ul>
        /// <li>Signal Description
        ///     <ul>
        ///     <li>channel bandwidth           = 100 MHz;
        ///     <li>DMRS add pos                = 1;
        ///     <li>DMRS configuration          = NR5G_DMRS_CONFIG_TYPE1;
        ///     <li>DMRS duration               = NR5G_DMRS_SINGLE_SYMBOL;
        ///     <li>DMRS position               = NR5G_DMRS_POS2;
        ///     <li>frequency range             = NR5G_FR1;
        ///     <li>numerology                  = NR5G_30KHZ_SCS;
        ///     <li>push mapping type           = NR5G_PUSCH_TYPEA;
        ///     <li>transform precoding enabled = true;
        ///     </ul>
        /// <li>Demodulation Settings
        ///     <ul>
        ///     <li>enable/disable the calc     = true;
        ///     <li>DC offset correction        = false;
        ///     <li>debug flag                  = 0;
        ///     <li>synchronication mode        = NR5G_FREE_RUN;
        ///     <li>enable precompute           = true;
        ///     <li>resampler mode              = NR5G_DOWNSAMPLE_ONLY;
        ///     </ul>
        /// <li>Results Settings
        ///     <ul>
        ///     <li>enable constellation result = false;
        ///     <li>enable EVM results          = true;
        ///     <li>enable time domain result   = false;
        ///     </ul>
        /// </ul>
        void Initialize();
                 

        
        //Enable Power Measurement
//        void EnablePower();
//        void DisablePower();
        
        /// @brief Prints the Nr5G calculation setup to the dataviewer.
        /// 
        /// <ul>
        /// <li>Signal Settings
        /// <li>Demodulator Settings
        /// <li>Results settings        
        /// <li>ACLR Settings
        /// </ul>
        void Print();
        
        // For printing debug with cout
        //ostream& operator<<(ostream& os, const Nr5gCalc& nr5gC);
        //**************************************************************
        
        
        //***********************************
        //Signal Description 
        //***********************************
        // The following methods are used to describe the signal that will be analyzed
        // SEE ALSO DescribeSignalFromWaveform API below which can be used to setup these parameters automatically from the waveform data
    
        /// @brief Set signal bandwidth
        /// 
        /// Define the signal bandwidth of measured waveform. 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - signal channel bandwidth of type NR5GBandwidth. See UTL::APPS::NR5G_BANDWIDTH for enum values.
        void SignalSetChannelBandwidth(const NR5GBandwidth  &value);
        /// @brief Set signal DMRS AddPos
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - DMRS add position of type IntS.
        void SignalSetDmrsAddPos(const IntS value);
        /// @brief Set signal DMRS configuration
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - DMRS configuration of type NR5GDmrsConfig. See UTL::APPS::NR5G_DMRS_CONFIG for enum values.
        void SignalSetDmrsConfiguration(const NR5GDmrsConfig &value);            
        /// @brief Set signal DMRS duration
        ///  
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        ///  
        /// @param [in] value - DMRS duration of type NR5GDmrsDuration. See UTL::APPS::NR5G_DMRS_DURATION for enum values.
        void SignalSetDmrsDuration(const NR5GDmrsDuration &value);
        /// @brief Set signal DMRS position
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - DMRS position of type NR5GDmrsPosition. See UTL::APPS::NR5G_DMRS_TYPEA_POS for enum values.
        void SignalSetDmrsPosition(const NR5GDmrsPosition &value);
        /// @brief Set signal frequency range
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - frequency range of type NR5GFreqRange. See UTL::APPS::NR5G_FREQ_RANGE for enum values.
        void SignalSetFrequencyRange(const NR5GFreqRange &value);
        /// @brief Set signal numerology
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - numerology of type NR5GNumerology. See UTL::APPS::NR5G_NUMEROLOGY for enum values.
        void SignalSetNumerology(const NR5GNumerology &value);
        /// @brief Set signal PUSCH mapping type
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - type of the PUSCH mapping, of type NR5GPuschMapping. See UTL::APPS::NR5G_PUSCH_MAPPING_TYPE for enum values.
        void SignalSetPuschMappingType(const NR5GPuschMapping &value);
        /// @brief Enable/disable signal transform precoding
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - enables or disables the precoding, of type BoolS.
        void SignalSetTransformPrecodingEnabled(const BoolS &value);  
                
        //! @brief Configure the signal description from the NR5GWaveformData waveform data object directly
        //! NOTE: When calling this API it is unnecessary to call the SignalSetXXX API's to define the signal parameters individually
        /*!
            This API loads the following signal properties from the NR5GWaveformData object:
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
        void SignalDescribeFromWaveform(const NR5GWaveformData &waveformData); //!Configure the signal description from the wave
        
        //! @brief Configure the signal description from the NR5GWaveformDataPc waveform data object directly
        //! NOTE: When calling this api it is unnecessary to call the SignalSetXXX API's to define the signal parameters individually
        /*!
            This API loads the following signal properties from the NR5GWaveformData object:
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
        void SignalDescribeFromWaveform(const NR5GWaveformDataPc &waveformData); //!Configure the signal description from the wave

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
        //! @param [in] rfWaveInfo - the RfModulation::RfWaveformInfo object.       
        void SignalDescribeFromWaveform(const RfModulation::RfWaveformInfo &rfWaveInfo); //!Configure the signal description from the wave

        //!Specify the sample rate of the signal as acquired by the digitizer.
        void SignalSetSampleRate(const FloatS &captureSampleRate);
        
    
        // GET signal parameters
        //! Get signal bandwidth
        NR5GBandwidth       SignalGetChannelBandwidth() const;
        //! Get signal DMRS AddPos
        IntS                SignalGetDmrsAddPos() const;
        //! Get signal DMRS configuration
        NR5GDmrsConfig      SignalGetDmrsConfiguration() const;            
        //! Get signal DMRS duration
        NR5GDmrsDuration    SignalGetDmrsDuration() const;
        //! Get signal DMRS position
        NR5GDmrsPosition    SignalGetDmrsPosition() const;
        //! Get signal frequency range
        NR5GFreqRange       SignalGetFrequencyRange() const;
        //! Get signal numerology
        NR5GNumerology      SignalGetNumerology() const;
        //! Get signal PUSCH mapping type
        NR5GPuschMapping    SignalGetPuschMappingType() const;
        //! Get status of the signal transform precoding (enabled/disabled)
        BoolS               SignalGetTransformPrecodingEnabled() const;
        //! Get signal sample rate
        FloatS              SignalGetSampleRate() const;
    
        
        //***************************************************************
        
        
        // ************************************
        //Demodulation Specific Configuration
        // ************************************
        // The following methods are used to configure demodulation
        // These parameters are ignored if demodulation is disabled
                
        //! @brief Loads reference data from input refArray, sampled at the input sample rate `refSampleRate`, if forceReload is true.
        //! 
        //!
        //! NOTE: Reference data is the minimum requirement to demodulate a measured signal.
        //! NOTE: Reference is not needed for ACLR only measurements.
        //!
        //! @param [in] refArray        - FloatM1D array containing the reference
        //! @param [in] refSampleRate   - the sample rate of the reference
        //! @param [in] forceReload     - if true will reload the waveform 
        void DemodLoadReferenceData(const FloatM1D &refArray, const FloatS &refSampleRate, const BoolS &forceReload);  
        //! @brief Loads reference data from the LteWaveformData waveform object. 
        //!
        //! Loads reference data from a waveform object if forceReload is set to true. 
        //! Preprocessing of the reference data takes place on the first run if the reference waveform is sucessfully loaded. 
        //!
        //! NOTE: Reference data is the minimum requirement to demodulate a measured signal.
        //! NOTE: Reference is not needed for ACLR only measurements.        
        //!
        //! @param [in] waveform        - the waveform object from which the reference array will be loaded
        //! @param [in] forceReload     - if true will reload the waveform 
        void DemodLoadReferenceData(const NR5GWaveformData &waveform, const BoolS &forceReload);
        //! @brief Loads reference data from the RfModulation::RfWaveformInfo waveform object. 
        //! 
        //! The RfWaveformInfo object contains the reference array. If the reference data changed from the previous 
        //! call to the API, then the new reference data is loaded, otherwise the old reference data is retained.
        //! 
        //! NOTE: Reference data is the minimum requirement to demodulate a measured signal.
        //! NOTE: Reference is not needed for ACLR only measurements.        
        //!
        //! @param [in] rfWaveInfo      - the RfModulation::RfWaveformInfo object from which the reference array will be loaded
        void DemodLoadReferenceData(const RfModulation::RfWaveformInfo &rfWaveInfo);

//        //! Loads reference data from the waveform 
//        void DemodLoadReferenceData(const NR5GWaveformDataPc &waveformPc, const BoolS forceReload);
//        //! Loads reference data from the waveform and can enable the precompute of the FFT of the reference array
//        void DemodLoadReferenceData(const NR5GWaveformData &waveform, const BoolS forceReload, const BoolS precomputeData);
//        //! Loads reference data from the waveform and can enable the precompute of the FFT of the reference array
//        void DemodLoadReferenceData(const NR5GWaveformDataPc &waveformPc, const BoolS forceReload, const BoolS precomputeData);

        //! Set status of the demodulator DC Offset correction (enabled/disabled)
        //! @param [in] value   - TRUE to enable the DC Offset Correction, false otherwise
        void DemodSetDcOffsetCorrection(const BoolS &value);
        //! @brief Set the value of the debug flag of the NR5G demodulator
        void DemodSetDebugFlag(const IntS &value);
        
        //! @brief Set the resampling mode. 
        //! @param [in] mode - type of resampling, see UTL::APPS::NR5G_RESAMPLE_MODE for more details. 
        void DemodSetResamplingMode(const NR5GResampleMode &mode);
        
        //! @brief Retrieve the resampling mode. 
        //! The function returns the type of resampling, see UTL::APPS::NR5G_RESAMPLE_MODE for more details. 
        NR5GResampleMode DemodGetResamplingMode() const; 

//        void SetDemodResamplingMode(const DEMOD_RESAMPLING_MODE resampleMode); //!RESAMPLE_REFERENCE, RESAMPLE_CAPTURE_IDEAL, RESAMPLE_CAPTURE_DOWNSAMPLE_ONLY
         
         
        /// @brief Set NR5G synchronization mode.
        /// 
        /// Specify the synchronization mode that will be used during demodulation.
        /// 
        /// @param [in] value - Synchronization mode of type UTL::APPS::NR5GSyncMode. See UTL::APPS::NR5G_SYNC_MODE for exact enumarator values. 
        void DemodSetSyncMode(const NR5GSyncMode &value);

        //! Sets the number of offset samples from the beginning of the capture to the start of the data used for calculation
        void DemodSetOffsetSamples(const UnsignedM &OffsetSamples);
        //! Returns the number of offset samples from the beginning of the capture to the start of the calc
        UnsignedM DemodGetOffsetSamples();
        
        //! Sets the number of measure samples used for calculation
        void DemodSetCalcSamples(const UnsignedS &CalcSamples);
        //! Returns the number of measure samples used for calculation
        UnsignedS DemodGetCalcSamples();
        
        //! @brief Enable/Disable spectrum optimization
        void DemodEnableSpectrumOptimization(const BoolS enableSpectrumOpt);
        //! Returns TRUE or FALSE if the spectrum optimization was enabled or not. 
        BoolS DemodIsSpectrumOptimizationEnabled() const;
        
        //**********************************************************
        // Demodulation Results Settings
        //**********************************************************
        // The following methods are used to specify which results the demod should calculate
        
        //! @brief Enable/Disable the Nr5G demodulator
        //! Enables demodulation of the signal to calculate modulation metrics such as EVM. 
        //! NOTE: Demodulation requires a full signal description. See SignalDescribeFromWaveform() for more details.
        void DemodEnable(const BoolS value); 
        //! Enable/Disable the saving of the EVM results
        //! NOTE: If DemodEnableEvmResult is true, then DemodEnable must also be true.
        //! NOTE: When EVM is enabled, you can retrieve the data EVM, DMRS EVM, IQ Offset, and Demodulation Execution Time.
        void DemodEnableEvmResult(const BoolS value);
//        void EnableDemodChannelMagResponseResult();
        //! Enable/Disable the saving of the constellation array. It can be plotted if it is enabled.
        void DemodEnableConstellationResult(const BoolS value);
//        void EnableDemodEvmVsSymbolResult();
//        void EnableDemodIqOffsetResult();
//        void EnableDemodPowerVsSymbolResult();

        //! @brief Enable/Disable the retrieval of the analyzed time domain. 
        //! NOTE: when enabled, this might slow down the runtime of the demodulator. 
        void DemodEnableTimeDomainResult(const BoolS value); 
        
        
        //! Returns TRUE or FALSE if the constellation result was enabled or not. 
        BoolS DemodIsConstellationResultEnabled(); // name DemodIs
        //! Returns TRUE or FALSE if the demodulator was enabled or not. 
        BoolS DemodIsEnabled(); 
        //! Returns TRUE or FALSE if the EVM results were enabled or not. 
        BoolS DemodIsEvmResultEnabled();
        //! Returns TRUE or FALSE if the analyzed time domain was set to be saved or not.
        BoolS DemodIsTimeDomainResultEnabled();
        
        //*****************************************
        // Aclr Specific settings
        //******************************************
        
        //! Enable/Disable all ACLR measurements for the Nr5g Demodulator. Enables : ACLR NR, UTRA1 and UTRA2.
        void AclrEnable(const BoolS &value);
        
        //! Enable the ACRL NR measurement (the main ACLR measurement)
        void AclrEnableNr(const BoolS &value);

        //! Enable the ACRL UTRA1 measurement (the ACLR measurement on the 1st UTRA channel)
        void AclrEnableUTRA1(const BoolS &value);

        //! Enable the ACRL UTRA2 measurement (the ACLR measurement on the 2nd UTRA channel)
        void AclrEnableUTRA2(const BoolS &value);

        //! Sets the number of measure samples used for ACLR calculation
        void AclrSetCalcSamples(const UnsignedS &CalcSamples);
        
        //! Sets the number of offset samples from the beginning of the capture to the start of the data used for calculation
        void AclrSetOffsetSamples(const UnsignedM &aclrOffsetSamples);
        
        //! Returns true if any of the ACLR bands are enabled, false otherwise.
        BoolS AclrIsEnabled() const;
        
        //! Returns true if the ACLR NR band measurement is enabled, false otherwise.
        BoolS AclrNrIsEnabled() const;
        
        //! Returns true if the ACLR UTRA1 band measurement is enabled, false otherwise.
        BoolS AclrUTRA1IsEnabled() const;
        
        //! Returns true if the ACLR UTRA2 band measurement is enabled, false otherwise.
        BoolS AclrUTRA2IsEnabled() const;
        
        //! Returns the number of measure samples used for the ACLR for calculation
        UnsignedS AclrGetCalcSamples() const;
        
        //! Returns the number of offset samples from the beginning of the capture to the start of the calc
        UnsignedM AclrGetOffsetSamples() const;
        

        private:
        class Nr5gCalcImpl;
        auto calc() -> Nr5gCalcImpl*;
        auto calc() const  -> Nr5gCalcImpl const*;
            
    };
    
  }
}
