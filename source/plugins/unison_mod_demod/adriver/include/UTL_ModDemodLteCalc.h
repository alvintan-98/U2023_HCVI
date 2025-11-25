#pragma once 

#include "UTL_ModDemodBaseCalc.h"
#include "UTL_ModDemodLtem.h"
#include "UTL_ModDemodRfWaveformInfo.h"
#include "UTL_ModDemodModulatedWaveformInfo.h"

namespace UTL {
    namespace APPS {
    
    
/// @brief LteCalc is a RF calculation object that supports LTE Demodulation, Spectrum and Envelope based measurements.
/*!  
    
  
    The function below is an example of a function that loads a LTE waveform and uses a 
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
 
static BoolS        firstRun = true;                          // static variable to help with loading the waveform only on the first run when on a tester
LteWaveformData    waveformLTE;                               // the waveform object
    
// This function loads a Lte waveform on a simulator or a tester.
// Uses the LteCalc object to perform an EVM measurement then displays and plots the results.
void TestLteCalcN( 
                    BoolS enableDebug                         // enable/disable plotting and printing settings and the results
                   )
{ 

    StringS             waveformPath;
    // load the waveform
    waveformPath = "pathToWaveform/waveformName.urf";       // ADD YOUR OWN: path to the waveform and name of the waveform.
    
    if ( firstRun )                                           // load the waveform only on the first run 
    {
        waveformLTE.LoadFromFile("myWvf",waveformPath);
    }

    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";                     // ADD YOUR OWN source PIN name and make sure  that it exists in your adapter board
    FloatS frequency        = 3.6GHz;
    FloatS level            = 0.0;
    VSA.LTE.SetSourcePowerMode(RF_POWER_AVERAGE);
    VSA.LTE.SetSourceSplitMode(true);
      
    VSA.LTE.EnableSourceIqCorrection();   // Enable the IQ correction of the waveform. It can be disabled in the program using VSA.LTE.DisableSourceIqCorrection().
    
    VSA.LTE.SourceWaveform(SourcePin, "myWvf" , waveformLTE,  frequency, level, false);     // load the waveform only once

    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";                     // ADD YOUR OWN measure PIN name and make sure that it exists in your adapter board
    UnsignedS measOverSamplingRatio = 1;
    FloatS  measSampleRate  = waveformLTE.refSampleRate*measOverSamplingRatio; 
    FloatS  period          = waveformLTE.bbSamples/waveformLTE.bbSampleRate;
    UnsignedS  samples         = MATH.Round(period*measSampleRate); 

    FloatS  LOOffset        = -250MHz;
    FloatS  utpAverages     = 1;
    FloatS  digFilter       = 900MHz;
    FloatS  ifFilter        = 1000MHz;
    FloatS  digLO           = MATH.Abs(LOOffset);
    VSA.LTE.MeasureSetup(MeasurePin, level+waveformLTE.bbPeakToAverage, frequency, LOOffset, measSampleRate, samples,  utpAverages, digFilter, ifFilter, -LOOffset);
    VSA.LTE.StartMeasure();
    
    // =============== Buffered Demodulator ===================================================
    LteCalc calcObj ("LteCalc1", MeasurePin );                 // Create a calculation object named LteCalc1 for the Lte measurement

    // =============== Set Signal Options =====================================================
    calcObj.DemodLoadReferenceData(waveformLTE, firstRun);     // Load the reference data only once on the firs run. 

    calcObj.SignalDescribeFromWaveform(waveformLTE);           // Load the information about the waveform from the .urf object directly
    calcObj.SignalSetSampleRate(measSampleRate);               // Set the sample rate of the measure    

    calcObj.SignalSetChannelBandwidth(waveformLTE.channelBandwidth);
    calcObj.SignalSetCyclicPrefixType(waveformLTE.cyclicPrefixType);
    calcObj.SignalSetLinkDirection(waveformLTE.linkDirection);
    calcObj.SignalSetUdConfiguration(waveformLTE.udConfig);
    calcObj.SignalSetFrameStructure(waveformLTE.frameStructure);   
     
    // =============== Demod Options =========================================================
    calcObj.DemodEnableDcOffsetCorrection(false); //Default false
    calcObj.DemodEnableDataEqualizer(true); //Default true
    calcObj.DemodEnableIqImbalanceCalc(false); // Default false
    calcObj.DemodEnableCfoCorrection(false); // Default false
    calcObj.DemodEnableEvmWindow(false);  // Default false    
    calcObj.DemodEnableConstellationResult(true);
    calcObj.DemodEnableEvmResult(true);
    calcObj.DemodEnableTimeDomainResult(true);
    calcObj.DemodSetSyncMode(LTE_FREE_RUN);                    // Other options: LTE_TRIGGERED
    calcObj.DemodEnable(true);   
    
    // =============== ACLR Options =========================================================
    calcObj.AclrEnable(true);
    if(SYS.TesterSimulated())
        calcObj.AclrEnable(false);
        
    FloatM1D timeDomainM(UTL_VOID);
    if(SYS.TesterSimulated())                                  // If on a simulator use the reference time domain as the input to the demodulator
    {
        timeDomainM = waveformLTE.refArray;                    // Change this to a previous time domain measurement if available 
        timeDomainM.Resize(samples*2);                         // *2 because on a tester we are retrieving a complex measurement
    }
    
    // ============== Start the calculations =================================================
    std::cout<< "========> START MY FUNCTION <========" << std::endl;
    
    VSA.LTE.StartCalcs( calcObj, RF_DATA_CALIBRATED, timeDomainM); // Start the calculation from the calcObj. It can have up to two calc objects
    
    // =======================================================================================
    // 
    //  
    // User code for other measurements and tasks.
    // Calculations are running in the background.
    // 
    // 
    // =======================================================================================

    // ============== Retrieve the results ===================================================
    LteResults LteRes1("LteCalc1", MeasurePin );              // Create an object to retrieve and store the EVM results for the calculation object called "LteCalc1".
                                                              // The result object can be created anywhere in the program after the LteCalc object has been created and StartCalcs has been called.

    LteRes1.SetDataTimeOut(50ms);                             // Extend the time to wait for the results if needed. 

    // Individual EVM results
    FloatM  evmValue = LteRes1.DemodGetRmsEvmPercent();
    std::cout<< " Bckgrnd Demod EVM  : "<< evmValue <<std::endl;
    if (calcObj.DemodIsEnabledIqImbalanceCalc() && calcObj.DemodIsEnabledDcOffsetCorrection())
        std::cout<< " IQOffset           : "<< LteRes1.DemodGetIQOffset() << "\n"<<std::endl;

    firstRun = false;

    if (enableDebug)
    {   
        calcObj.Print();                                      // Prints on the Dataviewer all the settings of the LteCalc object
        std::cout << "   \n " << std::endl;
        LteRes1.Print();                                      // Prints the EVM and ACLR(if enabled) results on the Dataviewer 
        LteRes1.Plot();                                       // Plots the received waveform and the EVM and ACLR(if enabled) results in the DataAnalysis tab
    }

}
\endcode 
*/
/*!
This is an example of what to expect on the Dataviewer.     
\image html Dataviewer_LteCalc.png 
    
This is an example of what to expect on the DataAnalysis Tab when all the Demod results were enabled.
\image html DataAnalysis_LteCalc.png

This is an example of what to expect on the DataAnalysis Tab when ACLR is also enabled.     
\image html DataAnalysis_LteCalc_ACLR.png
*/
    class LteCalc final : public BaseCalc
    {
        public:
        LteCalc(const StringS &CalcName, const  PinM &MeasurePin);
        virtual ~LteCalc();
        
        LteCalc(const LteCalc&) = delete;
        LteCalc& operator=(LteCalc&) = delete;
        LteCalc(LteCalc&& other) = delete;
        
        LteCalc& operator=(LteCalc&& a) = delete;
        
        /// @brief Prints object properties information
        /// 
        /// Prints out object information using std::cout.
        friend std::ostream& operator<<(std::ostream& os, const LteCalc& LteCalc);
   
        ///////////////////////////////////////// 
        // General Setup API
        //////////////////////////////////////// 
    
        //!Initializes the calculation to default settings
        /// Default parameters list:
        /// 
        /// <ul>
        /// <li>Signal Description
        ///     <ul>
        ///     <li>channelBandiwdth            = LTE_BW_20MHZ;
        ///     <li>cyclicPrefixType            = LTE_NCP;
        ///     <li>linkDirection               = LTE_UPLINK;
        ///     <li>udConfig                    = LTE_TDD_UD_CONFIG_1;
        ///     <li>frameStructure              = LTE_FRAME_TDD;
        ///     </ul>
        /// <li>Demodulation Settings
        ///     <ul>
        ///     <li>Enable Calc                   = true;    
        ///     <li>Enable DC Offset Correction   = false;   
        ///     <li>Enable Data Equalizer         = false;   
        ///     <li>Enable IQ Imbalance Calc      = true;    
        ///     <li>Enable Freq Offset Correction = false;   
        ///     <li>Enable EVM Window             = true;       
        ///     <li>Debug Flag                    = false;        
        ///     <li>Sync Mode                     = LTE_FREE_RUN; 
        ///     </ul>
        /// <li>Results Settings
        ///     <ul>
        ///     <li>Enable Constellation result = false;
        ///     <li>Enable EVM results          = true;
        ///     <li>Enable TimeDomain result    = false;
        ///     </ul>
        /// </ul>
        void Initialize();
                 

        
        //Enable Power Measurement
//        void EnablePower();
//        void DisablePower();
        
        /// @brief Prints the LTE calculation setup to the dataviewer.
        /// 
        /// <ul>
        /// <li>Signal Settings
        /// <li>Demodulator Settings
        /// <li>Results settings        
        /// <li>ACLR Settings
        /// </ul>
        void Print();
        
        // For printing debug with cout
        //ostream& operator<<(ostream& os, const LteCalc& LteC);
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
        /// @param [in] value - signal channel bandwidth of type LteBandwidth. See UTL::APPS::LTE_BANDWIDTH for enum values.
        void SignalSetChannelBandwidth(const LteBandwidth  &value);         

        /// @brief Set Cyclic Prefix Type
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - cycle prefix type of type LteCpType. See UTL::APPS::LTE_CP_TYPE for enum values.
        void SignalSetCyclicPrefixType(const LteCpType &value);
        
        /// @brief Set Link Direction
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - link direction of type LteLinkDirection. See UTL::APPS::LTE_LINK_DIRECTION for enum values.
        void SignalSetLinkDirection(const LteLinkDirection &value);    
        
        /// @brief Set LTE Uplink/Downlink configurations for Frame structure type 2 (TDD)
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - link direction of type LteUdConfig. See UTL::APPS::LTE_UD_CONFIG for enum values.
        void SignalSetUdConfiguration(const LteUdConfig &value);
        
        /// @brief Set LTE Frame Structure
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - link direction of type LteFrameStructure. See UTL::APPS::LTE_FRAME_STRUCTURE for enum values.
        void SignalSetFrameStructure(const LteFrameStructure &value);

        /// @brief Set LTE Subcarrier spacing
        /// 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] value - Subcarrier spacing in Hz. Default is 15 kHz. If using to demodulate NB-IoT waveforms there are different options that can be set. See UTL::APPS::LTE_SUBCARRIER_SPACING for enum options.
        void SignalSetSubcarrierSpacing(const LteSubcarrierSpacing value);
        
        //! @brief Configure the signal description from the LteWaveformData waveform data object directly
        //! NOTE: When calling this API it is unnecessary to call the SignalSetXXX API's to define the signal parameters individually
        /*!
            This API loads the following signal properties from the LteWaveformData object:
            <ul>
                <li>channel bandwidth
                <li>cyclic prefix type
                <li>link direction
                <li>uplink/downlink config
                <li>frame structure
            </ul>
        */        
        void SignalDescribeFromWaveform(const LteWaveformData &waveformData); //!Configure the signal description from the wave                
        
        //! @brief Configure the signal description from the LtemWaveformData waveform data object directly
        //! NOTE: When calling this API it is unnecessary to call the SignalSetXXX API's to define the signal parameters individually
        /*!
            This API loads the following signal properties from the LtemWaveformData object:
            <ul>
                <li>channel bandwidth
                <li>cyclic prefix type
                <li>link direction
                <li>uplink/downlink config
                <li>frame structure
            </ul>
        */        
        void SignalDescribeFromWaveform(const LtemWaveformData &waveformData); //!Configure the signal description from the wave        
        
        //! @brief Configure the signal description using the RfModulation::RfWaveformInfo waveform object 
        //! NOTE: When calling this API it is unnecessary to call the SignalSetXXX API's to define the signal parameters individually
        /*!
            This API loads the following signal properties from the RfModulation::RfWaveformInfo object, if it is of LTE type:
            <ul>
                <li>channel bandwidth
                <li>cyclic prefix type
                <li>link direction
                <li>uplink/downlink config
                <li>frame structure
            </ul>
        */
        //! @param [in] rfWaveInfo - the RfModulation::RfWaveformInfo object.       
        void SignalDescribeFromWaveform(const RfModulation::RfWaveformInfo &rfWaveInfo); //!Configure the signal description from the wave
                
        //!Specify the sample rate of the signal as acquired by the digitizer.
        void SignalSetSampleRate(const FloatS &captureSampleRate);
        
    
        // GET signal parameters
        //! Get signal bandwidth
        LteBandwidth       SignalGetChannelBandwidth() const;
        //! Get signal cyclix prefix type
        LteCpType          SignalGetCyclicPrefixType() const;
        //! Get signal link direction
        LteLinkDirection   SignalGetLinkDirection() const;
        //! Get signal uplink/downlink configuration
        LteUdConfig        SignalGetUdConfiguration() const; 
        //! Get signal frame structure
        LteFrameStructure  SignalGetFrameStructure() const;                     
        //! Get signal sample rate
        FloatS             SignalGetSampleRate() const;
        //! Get signal subcarrier spacing
        LteSubcarrierSpacing SignalGetSubcarrierSpacing() const;
        
        //***************************************************************
        
        
        // ************************************
        //Demodulation Specific Configuration
        // ************************************
        // The following methods are used to configure demodulation
        // These parameters are ignored if demodulation is disabled
                
        //! @brief Loads reference data from the input refArray, sampled at the input sampling rate refSampleRate, if
        //! forceReload is set to true.
        //!
        //! NOTE: Reference data is the minimum requirement to demodulate a measured signal.
        //!
        //! @param [in] refArray        - FloatM1D array containing the reference
        //! @param [in] refSampleRate   - the sample rate of the reference
        //! @param [in] forceReload     - if true will reload the waveform 
        void DemodLoadReferenceData(const FloatM1D &refArray, const FloatS &refSampleRate, const BoolS &forceReload);
        //! @brief Loads reference data from the LteWaveformData waveform object, if forceReload is set to true. 
        //!
        //! NOTE: Reference data is the minimum requirement to demodulate a measured signal.
        //!
        //! @param [in] waveform        - the waveform object from which the reference array will be loaded
        //! @param [in] forceReload     - if true will reload the waveform 
        void DemodLoadReferenceData(const LteWaveformData &waveform, const BoolS &forceReload);  
        //! @brief Loads reference data from the LtemWaveformData waveform object, if forceReload is set to true. 
        //! 
        //! NOTE: Reference data is the minimum requirement to demodulate a measured signal.
        //!
        //! @param [in] waveform        - the waveform object from which the reference array will be loaded
        //! @param [in] forceReload     - if true will reload the waveform 
        void DemodLoadReferenceData(const LtemWaveformData &waveform, const BoolS &forceReload);
        //! @brief Loads reference data from the RfModulation::RfWaveformInfo waveform object. 
        //! 
        //! The RfWaveformInfo object contains the reference array. If the reference data changed from the previous 
        //! call to the API, then the new reference data is loaded, otherwise the old reference data is retained.
        //! 
        //! NOTE: Reference data is the minimum requirement to demodulate a measured signal.
        //!
        //! @param [in] rfWaveInfo      - the RfModulation::RfWaveformInfo object from which the reference array will be loaded
        void DemodLoadReferenceData(const RfModulation::RfWaveformInfo &rfWaveInfo);

        //! @brief Set the value of the enableDcOffsetCorrection flag of the LTE demodulator
        //! @param [in] value   - TRUE to enable the DC Offset Correction, false otherwise
        void DemodEnableDcOffsetCorrection(const BoolS &value);        
        //! @brief Set the value of the enableDataEqualizer flag of the LTE demodulator
        //! @param [in] value   - TRUE to enable the Data Equalizer, false otherwise
        void DemodEnableDataEqualizer(const BoolS &value);
        //! @brief Set the value of the enableIqImbalanceCalc flag of the LTE demodulator
        //! @param [in] value   - TRUE to enable IQ Imbalance Calculations, false otherwise
        void DemodEnableIqImbalanceCalc(const BoolS &value);
        //! @brief Set the value of the enableCfoCorrection flag of the LTE demodulator
        //! @param [in] value   - TRUE to enable Center Frequency Offset correction, false otherwise
        void DemodEnableCfoCorrection(const BoolS &value);
        //! @brief Set the value of the enableEvmWindow flag of the LTE demodulator
        //! @param [in] value   - TRUE to enable EVM Window, false otherwise
        void DemodEnableEvmWindow(const BoolS &value);             
        //! @brief Set the value of the debug flag of the LTE demodulator
        //! @param [in] value   - TRUE to enable debug flag, false otherwise        
        void DemodSetDebugFlag(const BoolS &value);
        
        //! Returns the enabled/disabled status of DC Offset Correction
        bool DemodIsEnabledDcOffsetCorrection() const;
        //! Returns the enabled/disabled status of Data Equalizer
        bool DemodIsEnabledDataEqualizer() const;
        //! Returns the enabled/disabled status of IQ Imbalance Calc
        bool DemodIsEnabledIqImbalanceCalc() const;
        //! Returns the enabled/disabled status of Center frequency offset correction
        bool DemodIsEnabledCfoCorrection() const;
        //! Returns the enabled/disabled status of EVM Window calculations
        bool DemodIsEnabledEvmWindow() const;

        //! @brief Sets the resampling mode, see UTL::APPS::LTE_RESAMPLE_MODE for more details.
        void DemodSetResamplingMode(const LteResampleMode &mode);
        
        //! Returns the type of resampling, see UTL::APPS::LTE_RESAMPLE_MODE for more details. 
        LteResampleMode DemodGetResamplingMode() const;          
         
        /// @brief Set LTE synchronization mode.
        /// 
        /// Specify the synchronization mode that will be used during demodulation.
        /// 
        /// @param [in] value - trigger mode of type UTL::APPS::LtemTrigger. See UTL::APPS::LTE_TRIGGER for exact enumarator values. 
        void DemodSetSyncMode(const LtemTrigger &value);

        
        //! Returns the synchronization mode to be used for demodulation.
        LtemTrigger DemodGetSyncMode() const;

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
        
        //! @brief Enable/Disable the LTE demodulator
        //! Enables demodulation of the signal to calculate modulation metrics such as EVM. 
        //! NOTE: Demodulation requires a full signal description. 
        void DemodEnable(const BoolS value); 
        //! Enable/Disable the saving of the EVM results
        void DemodEnableEvmResult(const BoolS value);
//        void EnableDemodChannelMagResponseResult();
        //! Enable/Disable the saving of the constellation array. It can be plotted if it is enabled.
        void DemodEnableConstellationResult(const BoolS value);
//        void EnableDemodEvmVsSymbolResult();
//        void EnableDemodIqOffsetResult();
//        void EnableDemodPowerVsSymbolResult();

        //! @brief Enable/Disable the retrieval of the analyzed time domain. 
        //!
        //! NOTE: When enabled, this might slow down the runtime of the demodulator.
        //!
        //! @param [in] value    - TRUE to enable retrieval of analyzed time domain, false otherwise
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
        
        //! Enable/Disable the ACLR calculation for the LTE Demodulator. Enables all ACLR measurements (EUTRA, UTRA1, UTRA2) if bandwidth allows.
        void AclrEnable(const BoolS &value);
        //! Sets the number of measure samples used for calculation
        void AclrSetCalcSamples(const UnsignedS &CalcSamples);
        //! Sets the number of offset samples from the beginning of the capture to the start of the data used for calculation
        void AclrSetOffsetSamples(const UnsignedM &aclrOffsetSamples);
        
        //! Returns the true if any of the aclr bands are enabled, and false otherwise
        BoolS AclrIsEnabled() const;
        //! Returns the number of measure samples used for calculation
        UnsignedS AclrGetCalcSamples() const;
        //! Returns the number of offset samples from the beginning of the capture to the start of the calc
        UnsignedM AclrGetOffsetSamples() const;

        //! Enable/Disable the EUTRA ACLR measurement. Only executes correctly if there is enough bandwidth
        void AclrEnableEUTRA(const BoolS &value);
        //! Enable/Disable the UTRA1 ACLR measurement. Only executes correctly if there is enough bandwidth
        void AclrEnableUTRA1(const BoolS &value);
        //! Enable/Disable the UTRA2 ACLR measurement. Only executes correctly if there is enough bandwidth
        void AclrEnableUTRA2(const BoolS &value);

        //! Returns activation status of EUTRA measurement 
        BoolS AclrIsEUTRAEnabled() const;

        //! Returns activation status of UTRA1 measurement 
        BoolS AclrIsUTRA1Enabled() const;

        //! Returns activation status of UTRA2 measurement 
        BoolS AclrIsUTRA2Enabled() const;

        private:
        class LteCalcImpl;
        auto calc() -> LteCalcImpl*;
        auto calc() const  -> LteCalcImpl const*;
            
    };
    
  }
}