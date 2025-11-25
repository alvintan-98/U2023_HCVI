#include <Demod_Test_StartCalcs.h>

#include <UTL_ModDemodWlanCalc.h>
#include <UTL_ModDemodWlanResults.h>

#include "support_lib/rf/rfUnitTestDebug.h"
#include "Routines.h"

TMResultM testStartCalcsFromArray()
{
    TMResultM  localTMResult(TM_PASS);
    BoolS enableDebug(false);
    BoolS firstRun(true);

    StringS     pathWave;
    StringS     waveformName("dot11ax_hesu_mcs4_bw20MHz_ltf4x_gi0p8us_fs80MHz_ref25MHz_seed1_90.4us_200us_cp40");    
    StringS     waveformPath("./waveforms/" + waveformName + ".urf");      // ADD YOUR OWN! Path to the waveform and the name of the waveform.
    if ( firstRun )                                         // load the waveform only on the first run 
    {
        waveform.LoadFromFile("myWvf",waveformPath);
    }
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";                     // Make sure to add your own source PIN name and that it exists in your adapter board
    FloatS frequency        = 5.8GHz;
    FloatS level            = 0.0;
    VSA.DOT11.AX.SetSourcePowerMode(RF_POWER_AVERAGE);
    VSA.DOT11.AX.SetSourceSplitMode(true);
    VSA.DOT11.AX.EnableSourceIqCorrection();                // Enable the IQ correction of the waveform. It can be disabled in the program using VSA.DOT11.AX.DisableSourceIqCorrection().
                                                         
    VSA.DOT11.AX.SourceWaveform(SourcePin, "myWvform" , waveform,  frequency, level, true);   // Load the waveform into the memory only once on the first run.
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";                     // Make sure to add your own measure PIN name and that it exists in your adapter board
    FloatS  measSampleRate  = waveform.refSampleRate; 
    FloatS  period          = waveform.bbSamples/waveform.bbSampleRate;
    FloatS  samples         = MATH.Round(period*measSampleRate); 
    FloatS  LOOffset        = -250MHz;
    FloatS  utpAverages     = 1;
    FloatS  digFilter       = 900MHz;
    FloatS  ifFilter        = 1000MHz;
    FloatS  digLO           = MATH.Abs(LOOffset);
    VSA.DOT11.AX.MeasureSetup(MeasurePin, level+waveform.bbPeakToAverage, frequency, LOOffset, measSampleRate, samples,  utpAverages, digFilter, ifFilter, -LOOffset); // level+waveform.bbPeakToAverage+3
    
    RF.OpenAutoCalLoadBoard();
    RF.ConnectAutoCalLoadBoard(SourcePin, MeasurePin, RF_AUTOCAL_THRU);
    
    VSA.DOT11.AX.StartMeasure();
    // =============== Buffered Demodulator ===================================================
    WlanCalc wlCalcObj ("wlanBuffCalc", MeasurePin );        // Create a calculation object for the WLAN measurement
    // =============== Set Signal Options =====================================================
    wlCalcObj.DemodLoadReferenceData(waveform, firstRun);    // Load the reference data only when on the first run.
    wlCalcObj.SignalDescribeFromWaveform(waveform);          // Load the information about the waveform from the .urf object directly
    wlCalcObj.SignalSetSampleRate(measSampleRate);           // Set the sample rate of the measure    
     
    // =============== Demod Options =========================================================
    wlCalcObj.DemodEnable(true);                             // This is enabled by default
    wlCalcObj.DemodEnableEvmVsSymbolResult(true);
    wlCalcObj.DemodEnableConstellationResult(true);
    wlCalcObj.DemodEnableChannelMagResponseResult(true);
    wlCalcObj.DemodEnableMeasuredTimeDomainResult(true);
    wlCalcObj.DemodEnablePilotMagVsSymbolResult(true);
    wlCalcObj.DemodEnablePilotPhaseVsSymbolResult(true);
    wlCalcObj.DemodSetSynchronizationMode(DOT11_FREE_RUN);   // Other options: DOT11_TRIGGERED, DOT11_TRIGGERED_BURST
    wlCalcObj.DemodSetDebug(0);
    //wlCalcObj.DemodSetCalcSamples(); // 
    //wlCalcObj.DemodSetOffsetSamples(); //

    // ============== Start the calculations =================================================
    
    FloatM1D digitizerCaptureM;
    RF.ReadTimeDomain(MeasurePin, RF_DATA_RAW, digitizerCaptureM, UTL_VOID);
    
    // Non Banckground calcs to check again background calcs; OFDM demod
    /*
    Dot11axDemodOptions opts;
    opts.enablePilotPhaseTracking = true;
    OfdmEvmData results;
    results.enableConstellation = true;
    
    VSA.DOT11.AX.OfdmDemod(digitizerCaptureM, waveform, measSampleRate, opts, results, true);
    results.evm.Print();
    FloatM1D ofdmDemodSymbols = results.constellation;
    */
 
    //StartCalcs    
    VSA.DOT11.AX.StartCalcs(wlCalcObj, RF_DATA_CALIBRATED, UTL_VOID);
    StringS BuffName = wlCalcObj.GetCalcNames()[0] + "_MODDEMOD_CAPTURE";
                                                                
    // =======================================================================================
    // 
    // User code for other measurements and tasks.
    // Calculations are running in the background.
    //

    // =======================================================================================
    // ============== Retrieve the results ===================================================
    WlanResults wlanRes("wlanBuffCalc", MeasurePin);        // Create an object to retrieve and store the EVM results for the calculation object called "wlanBuffCalc".
                                                            // The result object can be created anywhere in the program after the Nr5gCalc object has been created and StartCalcs has been called.
    wlanRes.SetDataTimeOut(1s);                             // Extend the time to wait for the results if needed. 

    // Individual EVM results
    FloatM  evmIndB             = wlanRes.DemodGetRmsEvmDb();
    IntM    syncSampleLocation  = wlanRes.DemodGetSyncSampleLocation();

    if (enableDebug)
    {  
        wlCalcObj.Print();                                   // Prints on the Dataviewer all the settings of the WlanCalc object 
        wlanRes.Print();                                    // Prints the EVM results on the Dataviewer 
        wlanRes.Plot();                                     // Plots the received waveform and the EVM results in the DataAnalysis tab
        std::cout<< "\n WLAN Bckgrnd Demod EVM    : "<< evmIndB <<std::endl;
        std::cout<<   " WLAN Sync Sample Location : "<< syncSampleLocation <<std::endl;
    }

    firstRun = false;
    
    // ========================================================================================
    // ========================================================================================
    // ==============  Setup second calc object ===============================================
    WlanCalc wlCalcObj2 ("wlanBuffCalc2", MeasurePin );        // Create a calculation object for the WLAN measurement
    // =============== Set Signal Options =====================================================
    firstRun = true;
    wlCalcObj2.DemodLoadReferenceData(waveform, firstRun);    // Load the reference data only when on the first run.
    wlCalcObj2.SignalDescribeFromWaveform(waveform);          // Load the information about the waveform from the .urf object directly
    wlCalcObj2.SignalSetSampleRate(measSampleRate);           // Set the sample rate of the measure    
     
    // =============== Demod Options =========================================================
    wlCalcObj2.DemodEnable(true);                             // This is enabled by default
    wlCalcObj2.DemodEnableEvmVsSymbolResult(true);
    wlCalcObj2.DemodEnableConstellationResult(true);
    wlCalcObj2.DemodEnableChannelMagResponseResult(true);
    wlCalcObj2.DemodEnableMeasuredTimeDomainResult(true);
    wlCalcObj2.DemodEnablePilotMagVsSymbolResult(true);
    wlCalcObj2.DemodEnablePilotPhaseVsSymbolResult(true);
    wlCalcObj2.DemodSetSynchronizationMode(DOT11_FREE_RUN);
    // ============== Start the calculations =================================================
    VSA.DOT11.AX.StartCalcs(wlCalcObj2, digitizerCaptureM, measSampleRate); // Use different calc obj here //wlanRes.DemodGetMeasuredTimeDomain()

    // ============== Retrieve the results ===================================================
    WlanResults wlanRes2("wlanBuffCalc2", MeasurePin);       // Create an object to retrieve and store the EVM results for the calculation object called "wlanBuffCalc".
                                                             // The result object can be created anywhere in the program after the Nr5gCalc object has been created and StartCalcs has been called.
    wlanRes2.SetDataTimeOut(1s);                             // Extend the time to wait for the results if needed. 

    // Individual EVM results
    FloatM  evmIndB2             = wlanRes2.DemodGetRmsEvmDb();
    IntM    syncSampleLocation2  = wlanRes2.DemodGetSyncSampleLocation();
    
    if (enableDebug)
    {  
        wlCalcObj2.Print();                                  // Prints on the Dataviewer all the settings of the WlanCalc object 
        wlanRes2.Print();                                    // Prints the EVM results on the Dataviewer 
        wlanRes2.Plot();                                     // Plots the received waveform and the EVM results in the DataAnalysis tab
        std::cout<< "\n WLAN Bckgrnd Demod EVM (second)   : "<< evmIndB2 <<std::endl;
        std::cout<<   " WLAN Sync Sample Location 2 (second) : "<< syncSampleLocation2 <<std::endl;
    }

    VSA.DOT11.AX.ClearCalcs();

    if ( (evmIndB - evmIndB2) > FloatM(0.001) )
        localTMResult = TM_FAIL;

    return(localTMResult);

}

TMResultM testStartCalcsFromArrayCalcOffsets(){
    
    TMResultM result1, result2;
    std::cout << "..subTest : calc samples > user samples " << std::endl;
    StringS waveformNameIn("dot11ax_hesu_mcs4_bw20MHz_ltf4x_gi0p8us_fs80MHz_ref25MHz_seed1_90.4us_200us_cp40");
    calcSamplesType csTypeIn(calcSamplesType::high);
    result1 = StartCalcsFromArraySetup(waveformNameIn, csTypeIn);

    std::cout << "..subTest : calc samples > user samples " << std::endl;
    csTypeIn = calcSamplesType::low;
    result2 = StartCalcsFromArraySetup(waveformNameIn, csTypeIn);

    result = result1 & result2;


}

TMResultM StartCalcsFromArraySetup(StringS waveformNameIn, calcSamplesType csType)
{
    TMResultM  localTMResult(TM_PASS);
    BoolS enableDebug(false);
    BoolS firstRun(true);

    StringS     pathWave;
    StringS     waveformName(waveformNameIn);    
    StringS     waveformPath("./waveforms/" + waveformName + ".urf");      // ADD YOUR OWN! Path to the waveform and the name of the waveform.
    if ( firstRun )                                         // load the waveform only on the first run 
    {
        waveform.LoadFromFile("myWvf",waveformPath);
    }
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";                     // Make sure to add your own source PIN name and that it exists in your adapter board
    FloatS frequency        = 5.8GHz;
    FloatS level            = 0.0;
    VSA.DOT11.AX.SetSourcePowerMode(RF_POWER_AVERAGE);
    VSA.DOT11.AX.SetSourceSplitMode(true);
    VSA.DOT11.AX.EnableSourceIqCorrection();                // Enable the IQ correction of the waveform. It can be disabled in the program using VSA.DOT11.AX.DisableSourceIqCorrection().
                                                         
    VSA.DOT11.AX.SourceWaveform(SourcePin, "myWvform" , waveform,  frequency, level, true);   // Load the waveform into the memory only once on the first run.
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";                     // Make sure to add your own measure PIN name and that it exists in your adapter board
    FloatS  measSampleRate  = waveform.refSampleRate; 
    FloatS  period          = waveform.bbSamples/waveform.bbSampleRate;
    FloatS  samples         = MATH.Round(period*measSampleRate); 
    FloatS  LOOffset        = -250MHz;
    FloatS  utpAverages     = 1;
    FloatS  digFilter       = 900MHz;
    FloatS  ifFilter        = 1000MHz;
    FloatS  digLO           = MATH.Abs(LOOffset);
    VSA.DOT11.AX.MeasureSetup(MeasurePin, level+waveform.bbPeakToAverage, frequency, LOOffset, measSampleRate, samples,  utpAverages, digFilter, ifFilter, -LOOffset); // level+waveform.bbPeakToAverage+3
    
    RF.OpenAutoCalLoadBoard();
    RF.ConnectAutoCalLoadBoard(SourcePin, MeasurePin, RF_AUTOCAL_THRU);
    
    VSA.DOT11.AX.StartMeasure();
    // =============== Buffered Demodulator ===================================================
    WlanCalc wlCalcObj ("wlanBuffCalc", MeasurePin );        // Create a calculation object for the WLAN measurement
    // =============== Set Signal Options =====================================================
    wlCalcObj.DemodLoadReferenceData(waveform, firstRun);    // Load the reference data only when on the first run.
    wlCalcObj.SignalDescribeFromWaveform(waveform);          // Load the information about the waveform from the .urf object directly
    wlCalcObj.SignalSetSampleRate(measSampleRate);           // Set the sample rate of the measure    
     
    // =============== Demod Options =========================================================
    wlCalcObj.DemodEnable(true);                             // This is enabled by default
    wlCalcObj.DemodEnableEvmVsSymbolResult(true);
    wlCalcObj.DemodEnableConstellationResult(true);
    wlCalcObj.DemodEnableChannelMagResponseResult(true);
    wlCalcObj.DemodEnableMeasuredTimeDomainResult(true);
    wlCalcObj.DemodEnablePilotMagVsSymbolResult(true);
    wlCalcObj.DemodEnablePilotPhaseVsSymbolResult(true);
    wlCalcObj.DemodSetSynchronizationMode(DOT11_FREE_RUN);   // Other options: DOT11_TRIGGERED, DOT11_TRIGGERED_BURST
    wlCalcObj.DemodSetDebug(0);
    //wlCalcObj.DemodSetCalcSamples(); // 
    //wlCalcObj.DemodSetOffsetSamples(); //

    // ============== Start the calculations =================================================
    
    FloatM1D digitizerCaptureM;
    RF.ReadTimeDomain(MeasurePin, RF_DATA_RAW, digitizerCaptureM, UTL_VOID);
    
    // Non Banckground calcs to check again background calcs; OFDM demod
    /*
    Dot11axDemodOptions opts;
    opts.enablePilotPhaseTracking = true;
    OfdmEvmData results;
    results.enableConstellation = true;
    
    VSA.DOT11.AX.OfdmDemod(digitizerCaptureM, waveform, measSampleRate, opts, results, true);
    results.evm.Print();
    FloatM1D ofdmDemodSymbols = results.constellation;
    */
 
    //StartCalcs    
    VSA.DOT11.AX.StartCalcs(wlCalcObj, RF_DATA_CALIBRATED, UTL_VOID);
    StringS BuffName = wlCalcObj.GetCalcNames()[0] + "_MODDEMOD_CAPTURE";
                                                                
    // =======================================================================================
    // 
    // User code for other measurements and tasks.
    // Calculations are running in the background.
    //

    // =======================================================================================
    // ============== Retrieve the results ===================================================
    WlanResults wlanRes("wlanBuffCalc", MeasurePin);        // Create an object to retrieve and store the EVM results for the calculation object called "wlanBuffCalc".
                                                            // The result object can be created anywhere in the program after the Nr5gCalc object has been created and StartCalcs has been called.
    wlanRes.SetDataTimeOut(1s);                             // Extend the time to wait for the results if needed. 

    // Individual EVM results
    FloatM  evmIndB             = wlanRes.DemodGetRmsEvmDb();
    IntM    syncSampleLocation  = wlanRes.DemodGetSyncSampleLocation();

    if (enableDebug)
    {  
        wlCalcObj.Print();                                   // Prints on the Dataviewer all the settings of the WlanCalc object 
        wlanRes.Print();                                    // Prints the EVM results on the Dataviewer 
        wlanRes.Plot();                                     // Plots the received waveform and the EVM results in the DataAnalysis tab
        std::cout<< "\n WLAN Bckgrnd Demod EVM    : "<< evmIndB <<std::endl;
        std::cout<<   " WLAN Sync Sample Location : "<< syncSampleLocation <<std::endl;
    }

    firstRun = false;
    
    // ========================================================================================
    // ========================================================================================
    // ==============  Setup second calc object ===============================================
    WlanCalc wlCalcObj2 ("wlanBuffCalc2", MeasurePin );        // Create a calculation object for the WLAN measurement
    // =============== Set Signal Options =====================================================
    firstRun = true;
    wlCalcObj2.DemodLoadReferenceData(waveform, firstRun);    // Load the reference data only when on the first run.
    wlCalcObj2.SignalDescribeFromWaveform(waveform);          // Load the information about the waveform from the .urf object directly
    wlCalcObj2.SignalSetSampleRate(measSampleRate);           // Set the sample rate of the measure    
     
    // =============== Demod Options =========================================================
    wlCalcObj2.DemodEnable(true);                             // This is enabled by default
    wlCalcObj2.DemodEnableEvmVsSymbolResult(true);
    wlCalcObj2.DemodEnableConstellationResult(true);
    wlCalcObj2.DemodEnableChannelMagResponseResult(true);
    wlCalcObj2.DemodEnableMeasuredTimeDomainResult(true);
    wlCalcObj2.DemodEnablePilotMagVsSymbolResult(true);
    wlCalcObj2.DemodEnablePilotPhaseVsSymbolResult(true);
    wlCalcObj2.DemodSetSynchronizationMode(DOT11_FREE_RUN);
    UnsignedS calcSamples = digitizerCaptureM.GetSize()/2;
    if (csType == calcSamplesType::low) {
        wlCalcObj.DemodSetCalcSamples(calcSamples - 10); 
    }
    else if (csType == calcSamplesType::high) {
        wlCalcObj.DemodSetCalcSamples(calcSamples + 10);
    }
    else {
        (void)calcSamples;
    }
 
    wlCalcObj.DemodSetOffsetSamples();
    // ============== Start the calculations =================================================
    VSA.DOT11.AX.StartCalcs(wlCalcObj2, digitizerCaptureM, measSampleRate); // Use different calc obj here //wlanRes.DemodGetMeasuredTimeDomain()

    // ============== Retrieve the results ===================================================
    WlanResults wlanRes2("wlanBuffCalc2", MeasurePin);       // Create an object to retrieve and store the EVM results for the calculation object called "wlanBuffCalc".
                                                             // The result object can be created anywhere in the program after the Nr5gCalc object has been created and StartCalcs has been called.
    wlanRes2.SetDataTimeOut(1s);                             // Extend the time to wait for the results if needed. 

    // Individual EVM results
    FloatM  evmIndB2             = wlanRes2.DemodGetRmsEvmDb();
    IntM    syncSampleLocation2  = wlanRes2.DemodGetSyncSampleLocation();
    
    if (enableDebug)
    {  
        wlCalcObj2.Print();                                  // Prints on the Dataviewer all the settings of the WlanCalc object 
        wlanRes2.Print();                                    // Prints the EVM results on the Dataviewer 
        wlanRes2.Plot();                                     // Plots the received waveform and the EVM results in the DataAnalysis tab
        std::cout<< "\n WLAN Bckgrnd Demod EVM (second)   : "<< evmIndB2 <<std::endl;
        std::cout<<   " WLAN Sync Sample Location 2 (second) : "<< syncSampleLocation2 <<std::endl;
    }

    VSA.DOT11.AX.ClearCalcs();

    if ( (evmIndB - evmIndB2) > FloatM(0.001) )
        localTMResult = TM_FAIL;

    return(localTMResult);
}