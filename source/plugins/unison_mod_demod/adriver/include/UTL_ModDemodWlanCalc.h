#pragma once
#include "UTL_ModDemodBaseCalc.h"
#include "UTL_ModDemodDot11AX.h"
#include "UTL_ModDemodRfWaveformInfo.h"
#include "UTL_ModDemodModulatedWaveformInfo.h"
#include <ostream>

namespace UTL {
    namespace APPS {

/// @brief Wireless LAN calculation object.
//!WlanCalc is a RF calculation object that supports
//! wireless LAN demodulation of 802.11 a/b/g/n/ac/ax/be waveforms, and Spectrum and Envelope measurements. Demodulation results can be retrieved through the demodulation object UTL::APPS::WlanResults::WlanResults.
/*!  
    
  
    The code bellow is an example of a function that loads a WLAN waveform and uses a 
    calc object to calculate EVM measurements. 
    The following example works on both a simulator and a tester. When on a simulator, it will use
    the reference array as the time domain to be analyzed. 
    
    To compile the code example shown bellow the following steps are required:
    <ul>
        <li> add the path and name to your waveform;
        <li> add the measure pin from your adapter board;
        <li> add the source pin from your adapter board.
    </ul>  
    
    Screenshots of the DataViewer and DataAnalysis tabs following the code example illustrate the results after the program has finished.
    */
/*!
\code
#include "UTL_ModDemod.h"
#include "Unison.h"

static BoolS firstRun = true;                               // control variable to load the waveform only on the first run when on a tester
Dot11AxWaveformData waveformObj;                            // creates the waveform object

// This function loads a WLAN waveform on a simulator or a tester.
// Uses the WlanCalc object to perform an EVM measurement then displays and plots the results.
void DocumentationTestWLANCalc( 
                                BoolS enableDebug           // enable/disable plotting and printing settings and the results
                                )
{ 
StringS     pathWave;
StringS     waveformPath;
StringS     waveformName;
// load the waveform
waveformPath = "/pathToWaveform/WaveformName.urf";      // ADD YOUR OWN! Path to the waveform and the name of the waveform.
waveformName = "myWvf";
if ( firstRun )                                         // load the waveform only on the first run 
{
    waveformObj.LoadFromFile(waveformName, waveformPath);
}
//================================================================================
//                  Source Setup                
//================================================================================
PinM   SourcePin        = "RF_SRC";                     // Make sure to add your own source PIN name and that it exists in your adapter board
FloatS frequency        = 5.8GHz;
FloatS level            = 0.0;
VSA.HW.SetSourcePowerMode(RF_POWER_AVERAGE);
VSA.HW.SetSourceSplitMode(true);

VSA.HW.EnableSourceIqCorrection();                      // Enable the IQ correction of the waveform. It can be disabled in the program using VSA.HW.DisableSourceIqCorrection().
                                                     
VSA.HW.SourceWaveform(SourcePin, waveformName, waveformObj,  frequency, level, false);   // Load the waveform into the memory only once on the first run.



//================================================================================
//                   Measure Setup                
//================================================================================
PinM        MeasurePin      = "RF_MSR";                     // Make sure to add your own measure PIN name and that it exists in your adapter board
FloatS      measSampleRate  = waveformObj.refSampleRate; 
FloatS      period          = waveformObj.bbSamples/waveformObj.bbSampleRate;
UnsignedS   samples         = MATH.Round(period*measSampleRate); 

FloatS  LOOffset        = -250MHz;
FloatS  utpAverages     = 1;
FloatS  digFilter       = 900MHz;
FloatS  ifFilter        = 1000MHz;
FloatS  digLO           = MATH.Abs(LOOffset);

VSA.HW.MeasureSetup(MeasurePin, level+waveformObj.bbPeakToAverage, frequency, LOOffset, measSampleRate, samples,  utpAverages, digFilter, ifFilter, -LOOffset);
VSA.HW.StartMeasure();


// =============== Backgrounded Demodulator ===================================================
StringS calcName = "wlanBuffCalc";
WlanCalc calcObj (calcName, MeasurePin );                   // Create a calculation object for the WLAN measurement

// =============== Set Signal Options =====================================================
calcObj.DemodLoadReferenceData(waveformObj, firstRun);      // Load the reference data only when on the first run.

calcObj.SignalDescribeFromWaveform(waveformObj);            // Load the information about the waveform from the .urf object directly
calcObj.SignalSetSampleRate(measSampleRate);                // Set the sample rate of the measure    
 
// =============== Demod Options =========================================================
calcObj.DemodEnable(true);                                  // This is enabled by default
calcObj.DemodEnableEvmVsSymbolResult(true);
calcObj.DemodEnableConstellationResult(true);
calcObj.DemodEnableChannelMagResponseResult(true);
calcObj.DemodEnableMeasuredTimeDomainResult(true);
calcObj.DemodEnablePilotMagVsSymbolResult(true);
calcObj.DemodEnablePilotPhaseVsSymbolResult(true);
calcObj.DemodSetSynchronizationMode(DOT11_FREE_RUN);        // Other options: DOT11_TRIGGERED, DOT11_TRIGGERED_BURST

 
FloatM1D timeDomainM(UTL_VOID);  
if(SYS.TesterSimulated())                                   // If on a simulator use the reference time domain as the input to the demodulator
{
    timeDomainM = waveformObj.refArray;
    timeDomainM.Resize(samples*2);                          // *2 because on a tester we are retrieving a complex measurement
}


// ============== Start the calculations =================================================
VSA.HW.StartCalcs( calcObj, RF_DATA_CALIBRATED, timeDomainM);  // Start the calculation from the calcObj. It accepts up to two calc objects as inputs.
                                                               
// =======================================================================================
// 
// 
// User code for other measurements and tasks while
// demodulation calculations are running on the background. 
// 
//
// =======================================================================================


// ============== Retrieve the results ===================================================
WlanResults wlanRes(calcName, MeasurePin);      // Create a results object (WlanResults) to retrieve and store the results from the demodulation calculation 
                                                // object (WlanCalc) that has the same name (calcName).
                                                // The results object can be created anywhere in the program after the demodulation calculation 
                                                // object (WlanCalc) has been created.

wlanRes.SetDataTimeOut(1s);                     // Extend the time to wait for the results (if needed). 
if (enableDebug)
{  
    calcObj.Print();                            // Prints out all the settings of the WlanCalc object on the Dataviewer 
    wlanRes.Print();                            // Prints out the demodulation calculation results, including the EVM, on the Dataviewer 
    wlanRes.Plot();                             // Plots the measured waveform time domain and displays the 'Summary' demodulation results, inlcuding EVM results, on the DataAnalysis tab
}

// Individual EVM results
FloatM  evmIndB             = wlanRes.DemodGetRmsEvmDb();
IntM    syncSampleLocation  = wlanRes.DemodGetSyncSampleLocation();
std::cout<< "\n WLAN Backgrounded Demod EVM    : "<< evmIndB <<std::endl;
std::cout<< " WLAN Sync Sample Location : "<< syncSampleLocation <<std::endl;

firstRun = false; 

} 

\endcode 
*/
/*!
This is an example of what to expect on the Dataviewer.     
\image html DataViewer_WlanCalc.png
    
    
    
This is an example of what to expect on the DataAnalysis Tab when all the Demod results were enabled.
\image html DataAnalysis_WlanCalc.png
*/
class WlanCalc final : public BaseCalc
{
    public:
        WlanCalc(const StringS &SetupName, const PinM &MeasurePin);
        virtual ~WlanCalc();
        
        WlanCalc(const WlanCalc&)           = delete;
        WlanCalc(WlanCalc&& other)          = delete;
        WlanCalc& operator=(WlanCalc&)      = delete;
        WlanCalc& operator=(WlanCalc&& a)   = delete;
        
        // WLAN Calculation Setup API

        /// @brief Initializes the calculation object to default values.
        /// Default parameters list:
        /// 
        /// <ul>
        /// <li>Signal Description
        ///     <ul>
        ///     <li>Signal data cyclic prefix Length    = 1/4th;
        ///     <li>Signal PPDU format                  = HESU;
        ///     <li>Signal LTF length                   = 4x;
        ///     <li>Signal bandwidth                    = 80 MHz;
        ///     <li>Signal sample rate                  = 100e6;
        ///     <li>Reference signal sample rate        = 0;
        ///     <li>Reference signal length             = 0;
        ///     </ul>
        /// <li>Demodulation Specific Configuration
        ///     <ul>
        ///     <li>Demod equalizer training        = LONG TRAINING ONLY;
        ///     <li>Demod synchronization mode      = DOT11_FREE_RUN;
        ///     <li>Demod phase tracking            = true;
        ///     <li>Demod magnitude tracking        = false;
        ///     <li>Demod timing tracking           = false;
        ///     <li>Demod debug                     = 0;
        ///     <li>Enable demodulation             = false;
        ///     <li>Expected number complex samples = 0;
        ///     <li>Use precomputed data            = false; 
        ///     <li>Spectrum mask bandwidth         = 240e6;
        ///     <li>Demod equalizer smoothing       = false;
        ///     </ul>
        /// <li>Demodulation Results Settings
        ///     <ul>
        ///     <li>Enable constellation            = false;
        ///     <li>Enable EVM vs symbol            = false;
        ///     <li>Enable pilot mag vs symbol      = false;
        ///     <li>Enable pilot phase vs symbol    = false;
        ///     <li>Enable channel mag response     = false;
        ///     <li>Enable measured time domain     = false;
        ///     <li>Enable spectrum mask            = false;
        ///     </ul>
        /// </ul>
        void Initialize();
        
        
        /// @brief Enable demodulator.
        /// 
        /// Enables demodulation of the signal to calculate modulation metrics such as EVM. 
        /// NOTE: the demodulator object requires a full signal description. 
        /// For more information on how to setup waveform parameters automatically please see also SignalDescribeFromWaveform().
        void DemodEnable(const BoolS enable);
        

        /// @brief Prints out WLAN settings.
        /// 
        /// Prints out the following WLAN calculation settings for debuging:
        /// <ul>
        /// <li>Signal description
        /// <li>Demodulation specific configuration
        /// <li>Demodulation results settings
        /// </ul>
        void Print();
        
        /// @brief Prints out object debug information
        /// 
        /// Prints out object information using std::cout for debug purposes only.
        friend std::ostream& operator<<(std::ostream& os, const WlanCalc& wlanc); 


        // Signal Description 
        // The following methods are used to describe the signal that will be analyzed
        // SEE ALSO DescribeSignalFromWaveform API below which can be used to setup these parameters automatically from the waveform data
        
        /// @brief Set data signal cyclic prefix
        /// 
        /// Define cyclic prefix of measured waveform. 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] dataCyclicPrefixLength Cyclic prefix type.
        void SignalSetDataCyclicPrefix(const DOT11AX_CYCLIC_PREFIX_INTERVAL dataCyclicPrefixLength);

        /// @brief Set PPDU format
        /// 
        /// Define the PPDU format of measured waveform. 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] ppduFormat PPDU format type.
        void SignalSetPpduFormat(const DOT11AX_PPDU_FORMAT ppduFormat);

        /// @brief Set LTF length
        /// 
        /// Define the LTF length of measured waveform. 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] ltfLength LTF length type.
        void SignalSetLtfLegnth(const DOT11AX_HE_LTF_LENGTH ltfLength);

        /// @brief Set signal bandwidth
        /// 
        /// Define the signal bandwidth of measured waveform. 
        /// NOTE: This method is called automatically when SignalDescribeFromWaveform() is used.
        /// 
        /// @param [in] signalBandwidth Signal bandwidth type.
        void SignalSetBandwidth(const DOT11AX_SIGNAL_BANDWIDTH signalBandwidth);
        

        /// @brief Configure the signal description parameters
        /// 
        /// Configure the signal description parameters using the waveform object only. 
        /// NOTE: if this API is called, there is no need for calling any of the SignalSet...() API's to define signal parameters individually.
        /// 
        /// @param [in] waveformData Waveform data object.
        void SignalDescribeFromWaveform(const Dot11AxWaveformData &waveformData); //!Configure the signal description from the wave
        
        /// @brief Configure the signal description parameters
        /// 
        /// Configure the signal description parameters using the RfModulation::RfWaveformInfo object, if it is of DOT11 type. 
        /// NOTE: if this API is called, there is no need for calling any of the SignalSet...() API's to define signal parameters individually.
        ///  
        /// @param [in] rfWaveInfo - the RfModulation::RfWaveformInfo object.       
        void SignalDescribeFromWaveform(const RfModulation::RfWaveformInfo &rfWaveInfo); //!Configure the signal description from the info object
        
        /// @brief Set the signal sample rate.
        /// 
        /// Specify the signal sample rate of the signal as acquired by the digitizer.
        /// 
        /// @param [in] captureSampleRate Sample rate in Hz of the complex capture time domain
        void SignalSetSampleRate(const FloatS captureSampleRate);


        // Demodulation Specific Configuration
        // // The following methods are used to configure demodulation
        // // These parameters are ignored if demodulation is disabled
        
        
        /// @brief Set WLAN equalizer training mode.
        /// 
        /// Specify how the channel response will be calculated during demodulation.
        /// 
        /// @param [in] equalizerTraining Equalizer training mode
        void DemodSetEqualizerTraining(const DOT11_EQUALIZER_TRAINING equalizerTraining);
        
         
        /// @brief Set WLAN synchronization mode.
        /// 
        /// Specify the synchronization mode that will be used during demodulation.
        /// 
        /// @param [in] syncMode Synchronization mode.
        void DemodSetSynchronizationMode(const DOT11_TRIGGER syncMode);
        
        /// @brief Enables/Disable data symbol phase tracking
        /// 
        /// Enables/Disable data symbol phase tracking using the pilot subcarriers. This setting is enabled by default per 802.11 standard for EVM measurement.
        void DemodSetPhaseTracking(const BoolS enable);
        
        /// @brief Enables/Disable data symbol magnitude tracking 
        /// 
        /// Enables/Disable data symbol magnitude tracking using the pilot subcarriers. This setting is disabled by default for EVM measurement. 
        void DemodSetMagTracking(const BoolS enable);
        
        /// @brief Enables/Disable data symbol timing tracking 
        /// 
        /// Enables/Disable data symbol timing tracking using the pilot subcarriers. This setting is disabled by default for EVM measurement.
        /// NOTE: This method was previously called sample clock compensation.  
        void DemodSetTimingTracking(const BoolS enable);
        
        /// @brief  Loads reference data 
        /// 
        /// Loads reference data from a waveform object if forceReload is set to true. Preprocessing of the reference data takes place on the first run if the reference waveform is sucessfully loaded. 
        /// NOTE: Reference data is the minimum requirement to demodulate a measured signal.
        void DemodLoadReferenceData(const Dot11AxWaveformData &waveformData, const BoolS forceReload);

        /// @brief  Loads reference data 
        /// 
        /// Loads reference data from a waveform object if forceReload is set to true. There is no preprocessing of the reference data if this method is called. 
        /// NOTE: Reference data is the minimum requirement to demodulate a measured signal.
        void DemodLoadReferenceData(const FloatM1D &refArray, const FloatS refSampleRate, const BoolS forceReload);
        
        //! @brief Loads reference data from the RfModulation::RfWaveformInfo waveform object. 
        //! 
        //! The RfWaveformInfo object contains the reference array. If the reference data changed from the previous 
        //! call to the API, then the new reference data is loaded, otherwise the old reference data is retained.
        //! 
        //! NOTE: Reference data is the minimum requirement to demodulate a measured signal.
        //!
        //! @param [in] rfWaveInfo      - the RfModulation::RfWaveformInfo object from which the reference array will be loaded        
        void DemodLoadReferenceData(const RfModulation::RfWaveformInfo &rfWaveInfo);
        
        /// @brief Sets debug mode
        /// 
        /// Define debug mode level to be used while the demodulator is executed.
        /// 
        /// @param [in] debugLevel Debug level
        void DemodSetDebug(const int debugLevel);    

        /// @brief Sets the number of offset samples 
        /// 
        /// Configure the number of samples from the beginning of the capture to the start of the data to be used by the demodulator.
        /// 
        /// @param [in] OffsetSamples Number of offset samples
        void DemodSetOffsetSamples(const UnsignedM &OffsetSamples);
        
        /// @brief Sets the number of measurement samples 
        /// 
        /// Configure the number of measurement samples to be captured and used by the demodulator.
        /// 
        /// @param [in] CalcSamples Number of measurement samples
        void DemodSetCalcSamples(const UnsignedS &CalcSamples);
        
        /// @brief Enable/Disable equalizer smoothing
        /// 
        /// Enable/Disable equalizer smoothing. The default window size is 13 subcarriers. Please see also DemodSetEqualizerSmoothingWindowSize().
        /// 
        /// This setting is disabled by default.
        void DemodEnableEqualizerSmoothing(const BoolS enable);

        /// @brief Set equalizer smoothing window size
        /// 
        /// If the equalizer smoothing is enabled, sets the window size used for smoothing in number of subcarriers.
        /// 
        /// @param [in] numSubcarriers Number of subcarriers used for smoothing. Minumum is 3, default is 13. If even, it is rounded down to first odd number.
        void DemodSetEqualizerSmoothingWindowSize(IntS numSubcarriers);

        // Demodulation Results Settings
        // The following methods are used to specify which results the demod should calculate

        /// @brief Enable/Disable WLAN constellation
        /// 
        /// Enable/Disable WLAN constellation. NOTE: If set to true it can be plotted by Plot().
        void DemodEnableConstellationResult(const BoolS enable);

        /// @brief Enable/Disable WLAN EVM vs. Symbol
        /// 
        /// Enable/Disable WLAN EVM vs. Symbol. NOTE: If set to true it can be plotted by Plot().
        void DemodEnableEvmVsSymbolResult(const BoolS enable); 

        /// @brief Enable/Disable WLAN Pilot Magnitude vs. Symbol
        /// 
        /// Enable/Disable WLAN Pilot Magnitude vs. Symbol. NOTE: If set to true it can be plotted by Plot().
        void DemodEnablePilotMagVsSymbolResult(const BoolS enable);

        /// @brief Enable/Disable WLAN Pilot Phase vs. Symbol
        /// 
        /// Enable/Disable WLAN Pilot Phase vs. Symbol. NOTE: If set to true it can be plotted by Plot().
        void DemodEnablePilotPhaseVsSymbolResult(const BoolS enable);

        /// @brief Enable/Disable WLAN Channel Magnitude Response
        /// 
        /// Enable/Disable WLAN Channel Magnitude Response. NOTE: If set to true it can be plotted by Plot().
        void DemodEnableChannelMagResponseResult(const BoolS enable);
        
        /// @brief Enable/Disable WLAN Measured Time Domain
        /// 
        /// Enable/Disable WLAN Measured Time Domain. NOTE: If set to true it can be plotted by Plot().
        void DemodEnableMeasuredTimeDomainResult(const BoolS enable);


        
        // GET -- Signal Description 
        
        /// Retrieve signal data cyclic prefix.
        DOT11AX_CYCLIC_PREFIX_INTERVAL SignalGetDataCyclicPrefix()const;

        /// Retrieve signal PPDU format.
        DOT11AX_PPDU_FORMAT SignalGetPpduFormat()const;

        /// Retrieve signal LTF length.
        DOT11AX_HE_LTF_LENGTH SignalGetLtfLegnth()const;

        /// Retrieve signal bandwidth.
        DOT11AX_SIGNAL_BANDWIDTH SignalGetBandwidth()const;
        
        /// Retrieve reference signal sample rate.
        FloatS SignalGetSampleRate()const;

        /// Retrieve reference signal sample rate.
        FloatS SignalGetRefSampleRate()const;

        /// Retrieve reference signal length in samples.
        FloatS SignalGetRefLength()const;

        /// Retrieve the number of offset samples from the beginning of the capture to the start of the data used for demodulation.
        UnsignedM DemodGetOffsetSamples();

        /// Retrieve the number of measurement samples used for demodulation.
        UnsignedS DemodGetCalcSamples();
        

        // // GET -- Demodulation Specific Configuration
        
        /// Retrieve equalizer training mode setting.
        DOT11_EQUALIZER_TRAINING DemodGetEqualizerTraining()const;

        /// Retrieve synchronization mode setting.
        DOT11_TRIGGER DemodGetSynchronizationMode()const;

        /// Retrieve phase tracking setting.
        BoolS DemodGetPhaseTracking()const;

        /// Retrieve magnitude tracking setting.
        BoolS DemodGetMagTracking()const;
        
        /// Retrieve timing tracking setting.
        BoolS DemodGetTimingTracking()const;

        /// Retrieve debug level setting.
        int DemodGetDebug()const;

        /// Retrieve demodulator setting.
        BoolS DemodIsEnabledDemodulation()const;
            
        // // GET -- Demodulation Results Settings

        /// Retrieve constellation results setting.
        BoolS DemodIsEnabledConstellationResult()const;

        /// Retrieve EVM vs. Symbol results setting.
        BoolS DemodIsEnabledEvmVsSymbolResult()const; 

        /// Retrieve Pilot Magnitude vs. Symbol results setting.
        BoolS DemodIsEnabledPilotMagVsSymbolResult()const;

        /// Retrieve Pilot Phase vs. Symbol results setting.
        BoolS DemodIsEnabledPilotPhaseVsSymbolResult()const;

        /// Retrieve Channel Magnitude Response results setting.
        BoolS DemodIsEnabledChannelMagResponseResult() const;

        /// Retrieve measured time domain setting.
        BoolS DemodIsEnabledMeasuredTimeDomainResult() const;

        /// Retrieve equalizer smoothing setting.
        BoolS DemodIsEnabledEqualizerSmoothing() const;

        /// Retrieve equalizer smoothing setting.
        IntS DemodGetEqualizerSmoothingWindowSize() const;
        
        // Spectral Mask Settings
        
        /// @brief Enables/Disable WLAN spectral mask
        /// 
        /// Enables/Disable WLAN spectral mask calculation as defined by the IEEE standard. Mask calculation can be requested together with EVM calculation, 
        /// as long as the measured waveform sample rate is at least equal to the reference waveform sample rate.
        void SpectrumEnableMask(const BoolS enable);

        /// @brief Specify WLAN spectral mask bandwidth
        /// 
        /// User specifies a bandwidth value over which the mask will be calculated. The maximum value allowed is the mask bandwidth specified in the IEEE Standard. In case the input value exceeds the maximum allowed, it automatically falls back to the standard-defined value.
        void SpectrumSetMaskBandwidth(const FloatS value);

        /// Retrieve spectrum mask setting.
        BoolS SpectrumIsEnabledMask() const;

        /// Retrieve spectrum mask bandwidth currently set.
        FloatS SpectrumGetMaskBandwidth() const;

        /// Retrieve spectrum mask bandwidth from IEEE Standard, based on the bandwidth of the waveform currently loaded.
        FloatS SpectrumStandardMaskBandwidth();

        /// Sets the number of offset samples from the beginning of the measurement to the start of the data used for calculation.
        void SpectrumMaskSetOffsetSamples(const UnsignedM &OffsetSamples);
        
        /// Returns the number of offset samples from the beginning of the measurement to the start of the data used for calculation.
        UnsignedM SpectrumMaskGetOffsetSamples() const;

        /// Sets the number of measurement samples used for calculation.
        void SpectrumMaskSetCalcSamples(const UnsignedS &CalcSamples);
        
        /// Returns the number of measurement samples used for calculation.
        UnsignedS SpectrumMaskGetCalcSamples() const;

    
    private:
        class WlanCalcImpl;
        auto calc() -> WlanCalcImpl*;
        auto calc() const -> WlanCalcImpl const*; 
    
}; // WlanCalc


    } // APPS
} // UTL
