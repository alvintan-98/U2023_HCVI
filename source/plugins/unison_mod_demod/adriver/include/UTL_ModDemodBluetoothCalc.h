#pragma once
#include "UTL_ModDemodBaseCalc.h"
#include <ostream>

namespace UTL {
    namespace APPS {

enum BLUETOOTH_TYPE
{
    BLUETOOTH_LE_1M = 0,           ///< Bluetooth LE 1M
    BLUETOOTH_LE_2M                ///< Bluetooth LE 2M
};
typedef EnumS <BLUETOOTH_TYPE> BluetoothType;

/// @brief Bluetooth LE calculation object.
//!BluetoothCalc is a RF calculation object that supports Bluetooth LE (BLE) demodulation. Demodulation results can be retrieved through the demodulation object UTL::APPS::BluetoothResults::BluetoothResults.
/*!  
    
  
    The code bellow is an example of a function that loads a BLE waveform and uses a 
    calc object to calculate Modulation Characteristics and/or Drift parameters, described above.
    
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

static BoolS firstRun = true;                           // control variable to load the waveform only on the first run when on a tester
BluetoothWaveformData waveformObj;                      // creates the waveform object

// This function loads a Bluetooth waveform on a simulator or a tester.
// Uses the BluetoothCalc object to perform measurements then displays and plots the results.
void DocumentationTestBluetoothCalc( 
                                BoolS enableDebug       // enable/disable plotting and printing settings and the results
                                )
{ 
StringS     pathWave;
StringS     waveformPath;
StringS     waveformName;

// Load the waveform
waveformPath = "/pathToWaveform/WaveformName.urf";      // ADD YOUR OWN! Path to the waveform and the name of the waveform.
waveformName = "myWvf";
if ( firstRun )                                         // load the waveform only on the first run 
{
    waveformObj.LoadFromFile(waveformName,waveformPath);
}
//================================================================================
//                  Source Setup                
//================================================================================
PinM   SourcePin        = "RF_SRC";                     // Make sure to add your own source PIN name and that it exists in your adapter board
FloatS frequency        = 5.8GHz;
FloatS level            = 0.0;
VSA.HW.SetSourcePowerMode(RF_POWER_AVERAGE);
VSA.HW.SetSourceSplitMode(true);
                                                    
VSA.HW.SourceWaveform(SourcePin, waveformName, waveformObj,  frequency, level, false);   // Load the waveform into the memory only once on the first run.


//================================================================================
//                   Measure Setup                
//================================================================================
PinM       MeasurePin      = "RF_MSR";                     // Make sure to add your own measure PIN name and that it exists in your adapter board
FloatS     period          = waveformObj.GetBaseBandPeriodMax();
FloatS     LOOffset        = -250MHz;
FloatS     measSampleRate  = 32e6; 
UnsignedS  samples         = period*measSampleRate;
IntS       utpAverages     = 1;

MeasureFilterCombo filters(900MHz, 1GHz, 800MHz);
VSA.HW.MeasureSetup(MeasurePin, level+waveformObj.bbPeakToAverage, frequency, LOOffset, measSampleRate, samples, utpAverages, filters, -LOOffset);

VSA.HW.StartMeasure();


// =============== Backgrounded Demodulator ===================================================
StringS calcName = "myCalcName";
BluetoothCalc calcObj(calcName, MeasurePin );        // Create a calculation object for the BLE measurement

// =============== Set Signal Options =====================================================
calcObj.SignalSetSampleRate(measSampleRate);         // Set the sample rate of the measure    

// =============== Demod Options =========================================================
calcObj.DemodEnable(true);                           // This is enabled by default
calcObj.DemodEnableMeasuredTimeDomainResult(true);


FloatM1D timeDomainM(UTL_VOID);  
if(SYS.TesterSimulated())                            // If on a simulator provide the input time domain to the demodulator
{
    VSA.Math.InterleaveComplex(waveformObj.iArray, waveformObj.qArray, timeDomainM);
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
BluetoothResults resultsObj(calcName, MeasurePin);      // Create a results object (BluetoothResults) to retrieve and store the results from the demodulation calculation 
                                                        // object (BluetoothCalc) that has the same name (calcName).
                                                        // The results object can be created anywhere in the program after the demodulation calculation 
                                                        // object (BluetoothCalc) has been created.

resultsObj.SetDataTimeOut(1s);                          // Extend the time to wait for the results (if needed). 
if (enableDebug)
{  
    calcObj.Print();                                    // Prints out all the settings of the BluetoothCalc object on the Dataviewer 
    resultsObj.Print();                                 // Prints out the demodulation calculation results on the Dataviewer 
    resultsObj.Plot();                                  // Plots the measured waveform time domain and displays the 'Summary' demodulation results in the DataAnalysis tab
}

// Rretrieving individual BLE results
UnsignedM numBurstsAnalyzed = resultsObj.DemodGetNumBurstsAnalyzed();
FloatM f0Avg = resultsObj.DemodGetF0Average();
std::cout<< " BLE Demod -- Number of bursts analyzed    : " << numBurstsAnalyzed <<std::endl;
std::cout<< " BLE Demod -- F0 Average    : "                << f0Avg <<std::endl;

firstRun = false; 

}

\endcode 
*/
/*!
This is an example of the print outs on the Dataviewer.     
\image html ble_DataViewer.png
    
    
    
This is an example of the DataAnalysis Tab.
\image html ble_DataAnalysis.png
*/
class BluetoothCalc final : public BaseCalc
{
    public:
        BluetoothCalc(const StringS &SetupName, const PinM &MeasurePin);
        virtual ~BluetoothCalc();
        
        BluetoothCalc(const BluetoothCalc&)           = delete;
        BluetoothCalc(BluetoothCalc&& other)          = delete;
        BluetoothCalc& operator=(BluetoothCalc&)      = delete;
        BluetoothCalc& operator=(BluetoothCalc&& a)   = delete;
        
        // Bluetooth Calculation Setup API

        /// @brief Initializes the calculation object to default values.
        /// Default parameters list:
        /// 
        /// <ul>
        /// <li>Signal Description
        ///     <ul>
        ///     <li>Signal sample rate                       = 0;
        ///     <li>Symbol rate                              = 1M samples per sec (BTLE_SYM_RATE_1M);
        ///     </ul>
        /// <li>Demodulation Specific Configuration
        ///     <ul>
        ///     <li>Enable demodulation                      = true;
        ///     <li>Demod debug level                        = 0;
        ///     <li>Expected number of complex samples       = 0;
        ///     <li>Burst start offset                       = 0;
        ///     <li>Number of bursts to analyze              = All detected;
        ///     <li>Enable packet length mask                = false;
        ///     </ul>
        /// <li>Demodulation Results Settings
        ///     <ul>
        ///     <li>Enable demod measured time domain result = false;
        ///     </ul>
        /// </ul>
        void Initialize();
        
        
        /// @brief Enable demodulator.
        /// 
        /// Enables demodulation of the signal to calculate modulation parameters. 
        /// NOTE: the demodulator object requires a full signal description. 
        /// For more information on how to setup waveform parameters automatically please see also SignalDescribeFromWaveform().
        void DemodEnable(const BoolS enable);
        

        /// @brief Prints out Bluetooth settings.
        /// 
        /// Prints out the following Bluetooth calculation settings for debuging:
        /// <ul>
        /// <li>Signal description
        /// <li>Demodulation specific configuration
        /// <li>Demodulation results settings
        /// </ul>
        void Print();
        
        /// @brief Prints object debug information
        /// 
        /// Prints out object information using std::cout for debug purposes only.
        friend std::ostream& operator<<(std::ostream& os, const BluetoothCalc& Bluetoothc);


        // Signal Description 
        // The following methods are used to describe the signal that will be analyzed
        // SEE ALSO DescribeSignalFromWaveform API below which can be used to setup these parameters automatically from the waveform data
        
        /// @brief Set the signal sample rate.
        /// 
        /// Specify the signal sample rate of the signal as acquired by the digitizer.
        /// 
        /// @param [in] captureSampleRate Sample rate in Hz of the complex capture time domain
        void SignalSetSampleRate(const FloatS captureSampleRate);

        /// @brief Set the signal type.
        /// 
        /// Specify the signal type of the signal as acquired by the digitizer.
        /// 
        /// @param [in] btType Bluetooth signal type enum of the complex capture time domain
        void SignalSetType(const BLUETOOTH_TYPE btType);


        // Demodulation Specific Configuration
        // // The following methods are used to configure demodulation
        // // These parameters are ignored if demodulation is disabled

        /// @brief Sets debug mode
        /// 
        /// Define debug mode level to be used while the demodulator is executed.
        /// 
        /// @param [in] debugLevel Debug level
        void DemodSetDebug(const IntS debugLevel);    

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

        /// @brief Sets the burst number where the analysis begins.
        /// 
        /// Configure the burst number (0 based) where the analysis will begin. The default is 0, which will 
        /// start the analysis on the first detected burst in the capture.
        /// 
        /// @param [in] BurstStartOffset Number of offset samples 
        void DemodSetBurstStartOffset(const IntS BurstStartOffset);

        /// @brief Sets the number of bursts to analyze
        /// 
        /// Configure the number of bursts to be analyzed by the demodulator. The default will make the demodulator to analyze all bursts detected in the capture.
        /// 
        /// @param [in] numBursts Number of bursts to analyze
        void DemodSetNumBurstsToBeAnalyzed(const IntS numBursts);

        /// @brief Enable/disable packet PDU length mask
        /// 
        /// Enable/disable the packet PDU length mask used by the demodulator during the PDU decoding.
        /// 
        /// @param [in] enable Enable/disable packet PDU length mask
        void DemodEnablePacketLengthPduMask(const BoolS enable);
        

        // Demodulation Results Settings
        // The following methods are used to specify which results the demod should calculate
        
        /// @brief Enable/Disable Bluetooth Measured Time Domain
        /// 
        /// Enable/Disable Bluetooth Measured Time Domain. NOTE: If set to true it can be plotted by Plot().
        /// 
        /// @param [in] enable Enable/disable time domain measurement
        void DemodEnableMeasuredTimeDomainResult(const BoolS enable);
        
        // GET -- Signal Description 
        
        /// Retrieve input signal sample rate 
        FloatS SignalGetSampleRate()const;

        /// Retrieve input signal type
        BLUETOOTH_TYPE SignalGetType()const;

        /// Retrieve input signal symbol rate value
        FloatS SignalGetSymbolRate()const;

        /// Retrieve the number of offset samples from the beginning of the capture to the start of the data used for demodulation.
        UnsignedM DemodGetOffsetSamples();

        /// Retrieve the number of measurement samples used for demodulation.
        UnsignedS DemodGetCalcSamples();

        /// Retrieve the number of offset samples for the burst start setting.
        IntS DemodGetBurstStartOffset()const;

        /// Retrieve the number of bursts to analyze setting.
        IntS DemodGetNumBurstsToBeAnalyzed()const;

        /// Retrieve packet PDU length mask setting
        BoolS DemodIsEnabledPacketLengthPduMask()const;
        

        // // GET -- Demodulation Specific Configuration

        /// Retrieve debug level setting.
        IntS DemodGetDebug()const;

        /// Retrieve demodulator setting.
        BoolS DemodIsEnabledDemodulation()const;
            
        // // GET -- Demodulation Results Settings

        /// Retrieve measured time domain setting.
        BoolS DemodIsEnabledMeasuredTimeDomainResult() const;
    
    private:
        class BluetoothCalcImpl;
        auto calc() -> BluetoothCalcImpl*;
        auto calc() const -> BluetoothCalcImpl const*; 
    
}; // BluetoothCalc




    } // APPS
} // UTL
