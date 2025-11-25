#include <Demod_Test_StartCalcs.h>

#include <UTL_ModDemodWlanCalc.h>
#include <UTL_ModDemodWlanResults.h>
#include <UTL_ModDemodLteCalc.h>
#include <UTL_ModDemodLteResults.h>
//#include <BufferedData.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>

const double valgrindTimeoutSpectrum = 10000; //seconds

TMResultM testStartCalcsFromArray()
{
    TMResultM result;
    
    StringS refWaveformName("dot11ax_hesu_mcs4_bw20MHz_ltf4x_gi0p8us_fs80MHz_ref25MHz_seed1_90.4us_200us_cp40");
    StringS captureWaveformName("dot11ax_userArrayCalcDigitizerCapture");
    result = StartCalcsFromArraySetup(refWaveformName, captureWaveformName); //, false, 0, 0, true, 0, 0
    if(result == TM_FAIL)
        std::cout << "..subTest1 : Basic test for StartCalcs from array with default calc/mask samples and offsets values" << std::endl;
    return result;
}

TMResultM testStartCalcsFromArrayWithCalcOffset()
{
    TMResultM result;

    StringS refWaveformName("dot11ax_hesu_mcs4_bw20MHz_ltf4x_gi0p8us_fs80MHz_ref25MHz_seed1_90.4us_200us_cp40");
    StringS captureWaveformName("dot11ax_userArrayCalcDigitizerCapture");
    result = StartCalcsFromArraySetup(refWaveformName, captureWaveformName, false, 7950, 50);
    if(result == TM_FAIL)
            std::cout << "..subTest2 : StartCalcs from array (calcSamples + calcOffset) = measureSamples  " << std::endl;
    return result;
}

TMResultM testStartCalcsFromArrayWithCalcOffsetNegative()
{
    TMResultM result;

    StringS refWaveformName("dot11ax_hesu_mcs4_bw20MHz_ltf4x_gi0p8us_fs80MHz_ref25MHz_seed1_90.4us_200us_cp40");
    StringS captureWaveformName("dot11ax_userArrayCalcDigitizerCapture");
    result = StartCalcsFromArraySetup(refWaveformName, captureWaveformName, true, 8000, 50);
    if(result == TM_FAIL)
        std::cout << "..subTest3 : Basic negative test for StartCalcs from array with (calcSamples + calcOffset) > measureSamples " << std::endl;
    return result;
}

TMResultM testStartCalcsFromArrayWithCalcAndMaskOffsets1()
{
    TMResultM result;
    StringS refWaveformName("dot11ax_hesu_mcs4_bw20MHz_ltf4x_gi0p8us_fs80MHz_ref25MHz_seed1_90.4us_200us_cp40");
    StringS captureWaveformName("dot11ax_userArrayCalcDigitizerCapture");
    result = StartCalcsFromArraySetup(refWaveformName, captureWaveformName, false, 7950, 50, true, 7950, 30);
    if(result == TM_FAIL) 
        std::cout << "..subTest4 : StartCalcs from array with (Samples + offset) <= measureSamples and calcOffset > maskOffset" << std::endl; 
    return result;
}

TMResultM testStartCalcsFromArrayWithCalcAndMaskOffsets2()
{
    TMResultM result;
    StringS refWaveformName("dot11ax_hesu_mcs4_bw20MHz_ltf4x_gi0p8us_fs80MHz_ref25MHz_seed1_90.4us_200us_cp40");
    StringS captureWaveformName("dot11ax_userArrayCalcDigitizerCapture");
    result = StartCalcsFromArraySetup(refWaveformName, captureWaveformName, false, 7950, 30, true, 7950, 50);
    if(result == TM_FAIL)
        std::cout << "..subTest5 : StartCalcs from array with (Samples + offset) <= measureSamples and calcOffset < maskOffset" << std::endl;
    return result;
}

TMResultM testStartCalcsFromArrayWithCalcAndMaskOffsetsNegative1()
{
    TMResultM result;
    StringS refWaveformName("dot11ax_hesu_mcs4_bw20MHz_ltf4x_gi0p8us_fs80MHz_ref25MHz_seed1_90.4us_200us_cp40");
    StringS captureWaveformName("dot11ax_userArrayCalcDigitizerCapture");
    result = StartCalcsFromArraySetup(refWaveformName, captureWaveformName, true, 7950, 50, true, 8000, 30);
    if(result == TM_FAIL)
        std::cout << "..subTest6 : Negative test StartCalcs from array with (calcSamples + calcOffset) < measureSamples and (maskSamples + maskOffset) > measureSamples and calcOffset > maskOffset" << std::endl; 
    return result;
}

TMResultM testStartCalcsFromArrayWithCalcAndMaskOffsetsNegative2()
{
    TMResultM result;
    StringS refWaveformName("dot11ax_hesu_mcs4_bw20MHz_ltf4x_gi0p8us_fs80MHz_ref25MHz_seed1_90.4us_200us_cp40");
    StringS captureWaveformName("dot11ax_userArrayCalcDigitizerCapture");
    result = StartCalcsFromArraySetup(refWaveformName, captureWaveformName, true, 8000, 50, true, 8000, 50);
    if(result == TM_FAIL)
        std::cout << "..subTest7 : Negative test for StartCalcs from array with (Samples + offset) > measureSamples and calcOffset = maskOffset" << std::endl;
    return result;
}

TMResultM testStartCalcsFromArrayWithCalcAndMaskOffsetsNegative3()
{
    TMResultM result;
    StringS refWaveformName("dot11ax_hesu_mcs4_bw20MHz_ltf4x_gi0p8us_fs80MHz_ref25MHz_seed1_90.4us_200us_cp40");
    StringS captureWaveformName("dot11ax_userArrayCalcDigitizerCapture");
    result = StartCalcsFromArraySetup(refWaveformName, captureWaveformName, true, 8000, 50, true, 8000, 30);
    if(result == TM_FAIL)
        std::cout << "..subTest8 : Negative test for StartCalcs from array with (Samples + offset) > measureSamples and calcOffset > maskOffset " << std::endl;
    return result;
}

TMResultM testStartCalcsFromArrayWithCalcSamplesOverflowNegative()
{
    TMResultM result;
    StringS refWaveformName("dot11ax_hesu_mcs4_bw20MHz_ltf4x_gi0p8us_fs80MHz_ref25MHz_seed1_90.4us_200us_cp40");
    StringS captureWaveformName("dot11ax_userArrayCalcDigitizerCapture");
    result = StartCalcsFromArraySetup(refWaveformName, captureWaveformName, true, 8050, 0);
    if(result == TM_FAIL)
        std::cout << "..subTest9 : Negative test for StartCalcs from array with calcSamples > measureSamples " << std::endl;
    return result;
}

TMResultM testStartCalcsFromArrayWithCalcOffsetOverflowNegative()
{
    TMResultM result;
    StringS refWaveformName("dot11ax_hesu_mcs4_bw20MHz_ltf4x_gi0p8us_fs80MHz_ref25MHz_seed1_90.4us_200us_cp40");
    StringS captureWaveformName("dot11ax_userArrayCalcDigitizerCapture");
    result = StartCalcsFromArraySetup(refWaveformName, captureWaveformName, true, 8000, 8050);
    if(result == TM_FAIL)
        std::cout << "..subTest10 : Negative test for StartCalcs from array with calcOffset > measureSamples " << std::endl;
    return result;
}

TMResultM testStartCalcsFromArrayWithMultipleCaptures() // Based on UTSweepTestSpectrum in TestBufferSpectrum.cpp
{   
    TMResultM result;
    result = StartCalcsFromArrayMultipleCapturesSetup(false);
    if(result == TM_FAIL)
        std::cout << "..subTest11 : Test for StartCalcs from array with multiple captures " << std::endl;
    return result;
}

TMResultM testStartCalcsFromArrayWithMultipleCapturesNegative() // Based on UTSweepTestSpectrum in TestBufferSpectrum.cpp
{   
    TMResultM result;
    std::vector<FloatS> sourceFrequencyOffsets { 0e6, 10e6, 30e6, 50e6, 70e6, 90e6};
    result = StartCalcsFromArrayMultipleCapturesSetup(true, sourceFrequencyOffsets);
    if(result == TM_FAIL)
        std::cout << "..subTest12 : Negative test for StartCalcs from array with multiple captures " << std::endl;
    return result;
}

TMResultM testStartCalcsFromArrayNoMeasureSetup() // LTE, No Measure Setup
{
    TMResultM result;
    
    StringS refWaveformName("lte-ul_fdd_1.4MHz_cell0_rb6_rboff0_seed1_ncp_filt-wide_fs11.52MHz_ref11.52MHz.urf");
    StringS captureWaveformName("Lte_Capture_Bw1p4MHz_NCP_CaptureFs11p52MHz"); 
    result = StartCalcsFromArraySetup1(refWaveformName, captureWaveformName); //, false, 0, 0, true, 0, 0
    if(result == TM_FAIL)
        std::cout << "..subTest13 : Basic test for StartCalcs, for LTE, from array with default calc/mask samples and offsets values " << std::endl;
    return result;
}

TMResultM StartCalcsFromArraySetup(StringS refWaveformFileName, StringS captureWaveformFileName, BoolS isNegTest,
                                    UnsignedS calcSamples, UnsignedS calcOffsetSamples,
                                    BoolS doSpecCalc, UnsignedS specCalcSamples, UnsignedS specCalcOffsetSamples)
{
    std::stringstream printObj;

    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);
    BoolS enableDebug(false);

    Dot11AxWaveformData waveform;
    FloatS1D Dot11AxBandwidths(5);
    Dot11AxBandwidths[0] = 20e6;
    Dot11AxBandwidths[1] = 40e6;
    Dot11AxBandwidths[2] = 80e6;
    Dot11AxBandwidths[3] = 160e6;
    Dot11AxBandwidths[4] = 320e6;

    BoolS firstRun(true);

    StringS     pathWave("./waveforms/");
    StringS     waveformName(refWaveformFileName);
    StringS     fileExt(".urf");    
    StringS     waveformPath = pathWave + waveformName + fileExt; //("./waveforms/" + refWaveformFileName. + ".urf"); 

    if ( firstRun )                                         // load the waveform only on the first run 
    {
        waveform.LoadFromFile("myWvf",waveformPath);
    }

    // Retrieve the capture waveform from file
    FloatM1D digitizerCaptureM;
    FloatS1D digitizerCaptureS;
    StringS     captureWaveformPath("./waveforms/rawData/" + captureWaveformFileName + ".bin"); //dot11ax_userArrayCalcDigitizerCapture.bin
      
    VSA.Math.GetFloatArray(captureWaveformPath, digitizerCaptureS);
    digitizerCaptureM.Resize(digitizerCaptureS.GetSize());
    digitizerCaptureM[*ActiveSites.Begin()] = digitizerCaptureS;
    if (digitizerCaptureM.AnyGreater(FloatM(1.0)) || digitizerCaptureM.AnyLess(FloatM(-1.0)))
    {
        tmpTMResult = TM_FAIL;
        localTMResult |= tmpTMResult;
        std::cout << "WlanCalc digitizer capture sample(s) out of range [-1.0,1.0] : " << tmpTMResult << std::endl;
        return  (localTMResult);
    }

    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";                     // Make sure to add your own source PIN name and that it exists in your adapter board
    FloatS frequency        = 5.8e9;
    FloatS level            = 0.0;
    VSA.DOT11.AX.SetSourcePowerMode(RF_POWER_AVERAGE);
    VSA.DOT11.AX.SetSourceSplitMode(true);
    VSA.DOT11.AX.EnableSourceIqCorrection();                // Enable the IQ correction of the waveform. It can be disabled in the program using VSA.DOT11.AX.DisableSourceIqCorrection().
                                                         
    //VSA.DOT11.AX.SourceWaveform(SourcePin, "myWvform" , waveform,  frequency, level, true);   // Load the waveform into the memory only once on the first run.
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";                     // Make sure to add your own measure PIN name and that it exists in your adapter board
    FloatS  measSampleRate  = waveform.refSampleRate;
    FloatS  period          = waveform.bbSamples/waveform.bbSampleRate;
    UnsignedS  samples      = waveform.bbSamples/2; //MATH.Round(period*measSampleRate);
    //std::cout << "# samples default: " << samples << std::endl;
    //if (calcSamples !=0)
    //    samples = calcSamples;
    //std::cout << "# samples set    : " << samples << std::endl;

    FloatS  LOOffset        = -250e6;
    FloatS  utpAverages     = 1;
    FloatS  digFilter       = 900e6;
    FloatS  ifFilter        = 1000e6;
    FloatS  digLO           = MATH.Abs(LOOffset);

    printObj << "testConfig : captureSamples = " << samples <<" | calcSamples = " << calcSamples << ", calcOffset = " << calcOffsetSamples 
              << " | maskSamples = " << specCalcSamples << ", maskOffset = " << specCalcOffsetSamples << std::endl;

    VSA.DOT11.AX.MeasureSetup(MeasurePin, level+waveform.bbPeakToAverage, frequency, LOOffset, measSampleRate, samples,  utpAverages, digFilter, ifFilter, -LOOffset); // level+waveform.bbPeakToAverage+3
    /* //For HUT only
        RF.OpenAutoCalLoadBoard();
        RF.ConnectAutoCalLoadBoard(SourcePin, MeasurePin, RF_AUTOCAL_THRU);
    */
    
    VSA.DOT11.AX.StartMeasure();

    /// ============== Setup Reference Calc Object ============================================
    // =============== Buffered Demodulator ===================================================
    WlanCalc wlCalcRefObj ("wlanRefBuffCalc", MeasurePin );        // Create a calculation object for the WLAN measurement
    // =============== Set Signal Options =====================================================
    wlCalcRefObj.DemodLoadReferenceData(waveform, firstRun);    // Load the reference data only when on the first run.
    wlCalcRefObj.SignalDescribeFromWaveform(waveform);          // Load the information about the waveform from the .urf object directly
    wlCalcRefObj.SignalSetSampleRate(measSampleRate);           // Set the sample rate of the measure    
     
    // =============== Demod Options =========================================================
    wlCalcRefObj.DemodEnable(true);                             // This is enabled by default
    wlCalcRefObj.DemodEnableEvmVsSymbolResult(true);
    wlCalcRefObj.DemodEnableConstellationResult(true);
    wlCalcRefObj.DemodEnableChannelMagResponseResult(true);
    wlCalcRefObj.DemodEnableMeasuredTimeDomainResult(true);
    wlCalcRefObj.DemodEnablePilotMagVsSymbolResult(true);
    wlCalcRefObj.DemodEnablePilotPhaseVsSymbolResult(true);
    wlCalcRefObj.DemodSetSynchronizationMode(DOT11_FREE_RUN);   // Other options: DOT11_TRIGGERED, DOT11_TRIGGERED_BURST
    //wlCalcObj.DemodSetDebug(7);

    if (calcSamples != UnsignedS(0))
        wlCalcRefObj.DemodSetCalcSamples(calcSamples);
    else
        wlCalcRefObj.DemodSetCalcSamples(samples);
         
    if (calcOffsetSamples  != UnsignedS(0)) 
        wlCalcRefObj.DemodSetOffsetSamples((UnsignedS)calcOffsetSamples);
    
    if (doSpecCalc){
        wlCalcRefObj.SpectrumEnableMask(true);
        wlCalcRefObj.SpectrumSetMaskBandwidth(waveform.refSampleRate); //250MHz //signalbandwidth | //signal bw narrower than std mask bw, but requested mask bw narrower than signal bw?
        
        if (specCalcSamples != UnsignedS(0)) 
            wlCalcRefObj.SpectrumMaskSetCalcSamples(specCalcSamples); // TODO: Check if default value will be set if this setter is not called
        else
            wlCalcRefObj.SpectrumMaskSetCalcSamples((calcSamples==0)?samples:calcSamples);

        if (specCalcOffsetSamples != UnsignedM(0))
            wlCalcRefObj.SpectrumMaskSetOffsetSamples(specCalcOffsetSamples); // TODO: Check if default value will be set if this setter is not called
        
    }

    /// ============== Setup Test Calc Object =================================================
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
    
    //wlCalcObj.DemodSetDebug(7);
    if (calcSamples != UnsignedS(0))
        wlCalcObj.DemodSetCalcSamples(calcSamples);
    else
        wlCalcObj.DemodSetCalcSamples(samples);
         
    if (calcOffsetSamples  != UnsignedS(0)) 
        wlCalcObj.DemodSetOffsetSamples((UnsignedS)calcOffsetSamples);
    
    if (doSpecCalc){
        wlCalcObj.SpectrumEnableMask(true);
        wlCalcObj.SpectrumSetMaskBandwidth(waveform.refSampleRate); //250MHz //signalbandwidth | //signal bw narrower than std mask bw, but requested mask bw narrower than signal bw?
        
        if (specCalcSamples != UnsignedS(0)) 
            wlCalcObj.SpectrumMaskSetCalcSamples(specCalcSamples); // TODO: Check if default value will be set if this setter is not called
        else
            wlCalcObj.SpectrumMaskSetCalcSamples((calcSamples==0)?samples:calcSamples);

        if (specCalcOffsetSamples != UnsignedM(0))
            wlCalcObj.SpectrumMaskSetOffsetSamples(specCalcOffsetSamples); // TODO: Check if default value will be set if this setter is not called
        
    }
    
    /// ============== Start the calculations =================================================	

    // Non Background calcs to check against background calcs; OFDM demod
    /*
    Dot11axDemodOptions opts;
    opts.enablePilotPhaseTracking = true;
    OfdmEvmData results;
    results.enableConstellation = true;
    
    VSA.DOT11.AX.OfdmDemod(digitizerCaptureM, waveform, measSampleRate, opts, results, true);
    FloatM  evmIndBrefNbg     = results.evm;
    //results.evm.Print();
    FloatM1D ofdmDemodSymbols = results.constellation;
    */
    
    // Start Reference Background Calcs
    if (isNegTest)
        NEGATIVE(VSA.DOT11.AX.StartCalcs(wlCalcRefObj, RF_DATA_RAW, digitizerCaptureM));
    else
        VSA.DOT11.AX.StartCalcs(wlCalcRefObj, RF_DATA_RAW, digitizerCaptureM);

    // Start Test Background Calcs (overloaded StartCalcs)
    if (isNegTest)
        NEGATIVE(VSA.DOT11.AX.StartCalcs(wlCalcObj, digitizerCaptureM, measSampleRate));
    else
        VSA.DOT11.AX.StartCalcs(wlCalcObj, digitizerCaptureM, measSampleRate);
    
    // =======================================================================================
    // ============== Retrieve the results ===================================================
    
    // Reference Calc Results
    WlanResults wlanRefRes("wlanRefBuffCalc", MeasurePin); // Create an object to retrieve and store the EVM results for the calculation object called "wlanBuffCalc".
                                                            // The result object can be created anywhere in the program after the Nr5gCalc object has been created and StartCalcs has been called.    
    if(isNegTest)
        wlanRefRes.SetDataTimeOut(0); 
    else if(IsLongRunEnvBuild())
        wlanRefRes.SetDataTimeOut(valgrindTimeoutSpectrum);
    else
        wlanRefRes.SetDataTimeOut(1.0);                     // Extend the time to wait for the results if needed.                     

    FloatM  evmIndBref             = wlanRefRes.DemodGetRmsEvmDb();
    IntM    syncSampleLocationRef  = wlanRefRes.DemodGetSyncSampleLocation();
    FloatM1D calcDemodSymbolsRef   = wlanRefRes.DemodGetConstellation();       

    WlanResults wlanRes("wlanBuffCalc", MeasurePin); 
              
    if(isNegTest)
        wlanRes.SetDataTimeOut(0); 
    else if(IsLongRunEnvBuild())
        wlanRes.SetDataTimeOut(valgrindTimeoutSpectrum);
    else
        wlanRes.SetDataTimeOut(1.0);                        // Extend the time to wait for the results if needed.

    // Individual EVM results
    FloatM  evmIndB             = wlanRes.DemodGetRmsEvmDb();
    IntM    syncSampleLocation  = wlanRes.DemodGetSyncSampleLocation();
    FloatM1D calcDemodSymbols   = wlanRes.DemodGetConstellation();
    
    if (enableDebug)
    {  
        wlCalcObj.Print();                                  // Prints on the Dataviewer all the settings of the WlanCalc object 
        wlanRes.Print();                                    // Prints the EVM results on the Dataviewer 
        wlanRes.Plot();                                     // Plots the received waveform and the EVM results in the DataAnalysis tab
        std::cout<< "\n WLAN Bckgrnd Demod EVM    : "<< evmIndB <<std::endl;
        std::cout<<   " WLAN Sync Sample Location : "<< syncSampleLocation <<std::endl;
    }

    firstRun = false;
    
    // Compare EVM from non-background calcs and StartCalcs(from array)
    /*
    if ( (evmIndB - evmIndBrefNbg) > FloatM(0.001) ){
        tmpTMResult = TM_FAIL;
        localTMResult |= tmpTMResult;
        std::cout << "WlanCalc EVM mismatches with that of reference Non-BG calc!!" << "  Test result: " << tmpTMResult <<  std::endl;
    }
        
    FloatM1D diffDemodSymbolsNbg = calcDemodSymbols - ofdmDemodSymbols;
    if ((calcDemodSymbols.GetSize() != ofdmDemodSymbols.GetSize()) || diffDemodSymbolsNbg.AnyGreater(FloatM(0.001))){
        tmpTMResult = TM_FAIL;
        localTMResult |= tmpTMResult;
        std::cout << "WlanCalc demod symbols mismatch with that of reference Non-BG calc" << "  Test result: " << tmpTMResult << std::endl;
    }
    */

    // Compare read back arrays from background calc and StartCalcs(from array)
    FloatM1D timeDomainArrayRef = wlanRefRes.DemodGetMeasuredTimeDomain();
    FloatM1D timeDomainArray    = wlanRes.DemodGetMeasuredTimeDomain();

    if (!isNegTest){
    if ((timeDomainArrayRef.GetSize() == timeDomainArray.GetSize()))
    {
        // For HUT debug only
        FloatM1D diffTimeDomainBg = timeDomainArrayRef - timeDomainArray;
        if (diffTimeDomainBg.AnyGreater(FloatM(0.001)))
        {
            tmpTMResult = TM_FAIL;
            localTMResult |= tmpTMResult;
            std::cout << "WlanResults time domain arrays mismatch with that of reference BG calc; Test result: " << tmpTMResult << std::endl;
            VSA.DOT11.AX.ClearCalcs();
            VSA.HW.ClearCalcs();
            
            if (0){
                std::string timeDomainArrayRefFileName("/u/nperiasamy/Projects/StartCalcsOverload/WaveformFiles/debug/timeDomainArrayRef"); // /u/nperiasamy/Projects/StartCalcsOverload/WaveformFiles/debug/
                std::string timeDomainArrayFileName("/u/nperiasamy/Projects/StartCalcsOverload/WaveformFiles/debug/timeDomainArray");
                std::string timeDomainArrayDiffFileName("/u/nperiasamy/Projects/StartCalcsOverload/WaveformFiles/debug/timeDomainArrayDiff");// "../datasets/timeDomainArrayDiff.txt"
                writeCxArrayFromTxtFile(timeDomainArrayRefFileName+".txt", timeDomainArrayRef); 
                writeCxArrayFromTxtFile(timeDomainArrayFileName+".txt" , timeDomainArray); 
                writeCxArrayFromTxtFile(timeDomainArrayDiffFileName+".txt" , diffTimeDomainBg);
                //VSA.Math.WriteFloatArray(StringS(timeDomainArrayRefFileName.c_str()), timeDomainArrayRef, Ascii);
                //VSA.Math.WriteFloatArray(StringS(timeDomainArrayFileName.c_str()) , timeDomainArray, Ascii);
                //VSA.Math.WriteFloatArray(StringS(timeDomainArrayDiffFileName.c_str()) , diffTimeDomainBg, Ascii);   
            }   
            
            return(localTMResult);
        }
        
    }
    else{
        tmpTMResult = TM_FAIL;
        localTMResult |= tmpTMResult;
        std::cout << "WlanResults time domain arrays sizes (sz= " << timeDomainArray.GetSize() 
                  << ") mismatch with that of reference BG calc (sz=" << timeDomainArrayRef.GetSize() 
                  << ")  Test result: " << tmpTMResult << std::endl;
        VSA.DOT11.AX.ClearCalcs();
        VSA.HW.ClearCalcs();
        return(localTMResult);
    }
    
    if (calcDemodSymbols.GetSize() == calcDemodSymbolsRef.GetSize()){
        FloatM1D diffDemodSymbolsBg = calcDemodSymbolsRef - calcDemodSymbols;
        if (diffDemodSymbolsBg.AnyGreater(FloatM(0.001))){
            tmpTMResult = TM_FAIL;
            localTMResult |= tmpTMResult;
            std::cout << "WlanCalc demod symbols mismatch with that of reference BG calc;  Test result: " << tmpTMResult << std::endl;
            VSA.DOT11.AX.ClearCalcs();
            VSA.HW.ClearCalcs();
            return(localTMResult);
        }
    }
    else{
        tmpTMResult = TM_FAIL;
        localTMResult |= tmpTMResult;
        std::cout << "WlanCalc demod symbols sizes (sz= " << calcDemodSymbols.GetSize() 
                  << ") mismatch with that of reference BG calc (sz=" << calcDemodSymbolsRef.GetSize() 
                  << ")  Test result: " << tmpTMResult << std::endl;
        VSA.DOT11.AX.ClearCalcs();
        VSA.HW.ClearCalcs();
        return(localTMResult);
    }

    // Compare EVM from background calcs and StartCalcs(from array)
    if ( (evmIndB - evmIndBref) > FloatM(0.001) ){
        tmpTMResult = TM_FAIL;
        localTMResult |= tmpTMResult;
        std::cout << "WlanCalc EVM mismatches with that of reference BG calc!!" << "  Test result: " << tmpTMResult << std::endl;
    }

    // TODO: Expected values of Spectrum Mask results from reference BG calcs
    const IntM expectedmaskTestResult = wlanRefRes.SpectrumGetMaskResult(); 
    const FloatM expectedMaskMargin = wlanRefRes.SpectrumGetMinMaskMargin(); 
    const FloatM expectedMaskMarginDelta = 0.01;
    const FloatM expectedMaskMarginFreqBin = wlanRefRes.SpectrumGetMaskMarginFrequency(); 
    const FloatM expectedMaskMarginFreqBinDelta = 0.01;

    // TODO: Expected values of Spectrum Mask results from Test BG calcs
    IntM maskTestResult = wlanRes.SpectrumGetMaskResult(); // TODO: return type should be BoolM | Check against Demod_Test_Dot11.cpp
    FloatM maskMargin = wlanRes.SpectrumGetMinMaskMargin();
    FloatM maskMarginFreqBin = wlanRes.SpectrumGetMaskMarginFrequency();
    
    // Compare Spectrum mask results from Ref Background calc and overloaded StartCalcs
    tmpTMResult = DLOG.Value(UTL_VOID, maskTestResult, expectedmaskTestResult, expectedmaskTestResult);
    localTMResult |= tmpTMResult; 
    printObj << "Expected MaskTestResult : "    << expectedmaskTestResult    << " Result "<<  maskTestResult << "  Test result: " << tmpTMResult << std::endl;
    
    tmpTMResult = DLOG.Value(UTL_VOID, maskMargin, expectedMaskMargin - expectedMaskMarginDelta, expectedMaskMargin + expectedMaskMarginDelta);
    localTMResult |= tmpTMResult;
    printObj << "Expected MaskMargin : "        << expectedMaskMargin        << " Result "<<  maskMargin  << "  Test result: " << tmpTMResult  << std::endl;
     
    tmpTMResult = DLOG.Value(UTL_VOID, maskMarginFreqBin, expectedMaskMarginFreqBin - expectedMaskMarginFreqBinDelta, expectedMaskMarginFreqBin + expectedMaskMarginFreqBinDelta);
    localTMResult |= tmpTMResult;
    printObj << "Expected MaskMarginFreqBin : " << expectedMaskMarginFreqBin << " Result "<<  maskMarginFreqBin << "  Test result: " << tmpTMResult << std::endl;
    }

    VSA.DOT11.AX.ClearCalcs();
    VSA.HW.ClearCalcs();

    if (localTMResult == TM_FAIL)
    {
        std::cout << printObj.str() << std::endl;
    }

    return(localTMResult);
}

TMResultM StartCalcsFromArrayMultipleCapturesSetup(const BoolS isNegTest, const std::vector<FloatS>& sourceFrequencyOffsets)
{
    TMResultM localTMResult(TM_PASS);
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    FloatS level            = 0.0;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================
    PinM    MeasurePin      = "RfMeasure";
    FloatS  measSampleRate  = 3.2e6;
    FloatS  period          = 40e-6;
    FloatS  samples         = MATH.Round(period*measSampleRate); 
    FloatS  LOOffset        = -250e6;
    FloatS  utpAverages     = 1;
    
    //std::vector<FloatS> sourceFrequencies { frequency, frequency+10MHz, frequency+30MHz, frequency+50MHz };
    
    std::vector<FloatS> sourceFrequencies;
    for (int i=0; i < sourceFrequencyOffsets.size(); ++i){
        sourceFrequencies.push_back(frequency + sourceFrequencyOffsets[i]);
    }
    
    std::vector<FloatS> measureFrequencies = sourceFrequencies;
    //std::cout << "measureFrequencies :: " << measureFrequencies[0] <<", " << measureFrequencies[1] <<", "<< measureFrequencies[2] <<", "<<measureFrequencies[3] << std::endl;
    {
    
        //measure setup
        FloatS capturePeriod = samples/measSampleRate;
        MeasureFilterCombo filters(900e6, 1e9, 400e6);
        FloatS loOffset  ( 250e6 );
        
        auto measPin = MeasurePin;
        
        RF.DefineSetup("Spur_loop_measure", measPin, RF_MEASURE);
        RF.ResolveSetup("Spur_loop_measure");
        RF.SelectSetup("Spur_loop_measure");
        
        RF.SetDigitizer(measPin, measSampleRate, samples, DSPFilterTypeS(DSP_FILTER_LOW_PASS), 900e6, RF_HIGH_PRECISION, utpAverages, RF_AVERAGE_UTP, sourceFrequencies.size(), MATH.Abs(loOffset), RF_LO_FREQUENCY, loOffset, false, false);
        RF.SetMeasureUser(measPin, RF_SCALAR, level+3.0, frequency, -loOffset, RF_FILTER_LOW_PASS, 1e9, 400e6, RF_PERFORMANCE_HIGH_SNR);
    
        RF.Prepare();
        
        /// ============== Setup Reference Calc Object ============================================
        StringS refCalcName= "specMultiLoopRef";
        SpectrumCalc specSweepCalcRef(refCalcName, measPin);
      
        specSweepCalcRef.ComplexSetup(samples, measSampleRate, 1/capturePeriod, frequency);
        
        specSweepCalcRef.SetupBandMeasure("bandpow", frequency, 500e3);
        specSweepCalcRef.SetNumCaptures(sourceFrequencies.size());
        
        /// ============== Setup Test Calc Object ============================================
        StringS CalcName= "specMultiLoop";
        SpectrumCalc specSweepCalc(CalcName, measPin);
      
        specSweepCalc.ComplexSetup(samples, measSampleRate, 1/capturePeriod, frequency);
        
        specSweepCalc.SetupBandMeasure("bandpow", frequency, 500e3);
        specSweepCalc.SetNumCaptures(sourceFrequencies.size());
        
        FloatS1D data;
        VSA.Math.GetFloatArray("./waveforms/rawData/ut_spectrum_loop_calc_40us_period_3p2MHz_sampleRate.bin", data);
        FloatM1D simData = data;
        
        /*
            SetMeasureTimeDomain is called only to set the ModDemodHw m_IsComplexCache property. Since RF APIs are used here for
            measure setup, instead of the VSA.HW.MeasureSetup which would automatically set this property, it needs to be manually
            set here. 
        */
        BoolS isComplex = true;
        VSA.HW.SetMeasureTimeDomain(UTL_VOID, UTL_VOID, isComplex);          
        // Start Reference Background Calcs
        //std::cout << "$ Start Reference Background Calcs" << std::endl;
        if (isNegTest)
            NEGATIVE(VSA.HW.StartCalcs(specSweepCalcRef, RF_DATA_CALIBRATED, simData));
        else
            VSA.HW.StartCalcs(specSweepCalcRef, RF_DATA_CALIBRATED, simData);
            
    
        //std::cout << "$ Start Background Calcs from Array" << std::endl;
        // Start Test Background Calcs (overloaded StartCalcs)
        if (isNegTest)
            NEGATIVE(VSA.HW.StartCalcs(specSweepCalc, simData, measSampleRate));
        else
            VSA.HW.StartCalcs(specSweepCalc, simData, measSampleRate);
        
        
    }
    
    if (!isNegTest)
    {
        FloatS1D expectedPowers;
        VSA.Math.GetFloatArray("./waveforms/rawData/ut_spectrum_loop_calc_results.txt", expectedPowers, Ascii);
        
        
        SpectrumResults resultsRef("specMultiLoopRef", MeasurePin);
        SpectrumResults results("specMultiLoop", MeasurePin);
        FloatM1D loopPowersRef(sourceFrequencies.size()), loopPowers(sourceFrequencies.size());
        for(unsigned i = 0; i < sourceFrequencies.size(); ++i){
            auto powerRef = resultsRef.GetBandPower("bandpow", i);
            loopPowersRef.SetValue(i, powerRef);
            auto power = results.GetBandPower("bandpow", i);
            loopPowers.SetValue(i, power);
            
            localTMResult |= DLOG.Value(UTL_VOID, powerRef, expectedPowers[i] - 0.001, expectedPowers[i] + 0.001);
            if(localTMResult == TM_FAIL){
                std::cout << "Spec Capture [ " << i << " ] Expected = " << expectedPowers[i] << " Reference Result       = " << powerRef << std::endl;
            }
            
            localTMResult |= DLOG.Value(UTL_VOID, power, expectedPowers[i] - 0.001, expectedPowers[i] + 0.001);
            if(localTMResult == TM_FAIL){
                std::cout << "Spec Capture [ " << i << " ] Expected = " << expectedPowers[i] << " Result(UsrArray Calcs) = " << power << std::endl;
            }
            
            //std::cout << "Spec Capture [ " << i << " ] Expected = " << expectedPowers[i] << " Reference Result = " << powerRef << " Result = " << power << std::endl;
            
        }
    }
        
    return localTMResult;

}

TMResultM StartCalcsFromArraySetup1(StringS refWaveformFileName, StringS captureWaveformFileName, BoolS isNegTest,
                                    UnsignedS calcSamples, UnsignedS calcOffsetSamples,
                                    BoolS doSpecCalc, UnsignedS specCalcSamples, UnsignedS specCalcOffsetSamples)
{
    BoolS printResult(false);
    BoolS refEnable(true);
    BoolS testEnable(true);
    
    LteWaveformData    waveform;
    
    std::stringstream printObj;
    //std::cout << ".. Entered StartCalcsFromArraySetup" << std::endl;
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);
    BoolS enableDebug(false);
    
    IntS timeVal(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::time_point_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now()).time_since_epoch()).count());
    StringS waveID = "LTEwave_" + CONV.IntToString(timeVal);

    StringS     pathWave;
    StringS     waveformName(refWaveformFileName);    
    StringS     waveformPath("./waveforms/" + refWaveformFileName);      // ADD YOUR OWN! Path to the waveform and the name of the waveform.                                                             
    waveform.LoadFromFile(waveID, waveformPath);
    
    // Retrieve the capture waveform from file
    FloatS1D digitizerCaptureSite;
    FloatM1D digitizerCaptureM;
    StringS  captureWaveformPath("./waveforms/rawData/" + captureWaveformFileName + ".bin"); //dot11ax_userArrayCalcDigitizerCapture.bin
    VSA.Math.GetFloatArray(captureWaveformPath, digitizerCaptureSite);
    digitizerCaptureM.Resize(digitizerCaptureSite.GetSize());
    digitizerCaptureM[*ActiveSites.Begin()] = digitizerCaptureSite;
    
    // Forward declated result variables
    FloatM  evmIndBref, evmIndBTest;
    FloatM1D calcDemodSymbolsRef, calcDemodSymbolsTest;
    FloatM1D timeDomainArrayRef, timeDomainArrayTest;
    BoolS  AclrEnabledRef(false), AclrEnabledTest(false);
    FloatS AclrEutraUpperRef(0.0), AclrEutraUpperTest(0.0);
    FloatS AclrEutraLowerRef(0.0), AclrEutraLowerTest(0.0);
    FloatS AclrUtra1UpperRef(0.0), AclrUtra1UpperTest(0.0);
    FloatS AclrUtra1LowerRef(0.0), AclrUtra1LowerTest(0.0);
    FloatS AclrUtra2UpperRef(0.0), AclrUtra2UpperTest(0.0);
    FloatS AclrUtra2LowerRef(0.0), AclrUtra2LowerTest(0.0); 
    

    if (refEnable)
    {
        FloatS frequency        = 3.6e9; // 1.784GHz, 914MHz, and 2.569GHz, 3.6GHz
        FloatS level            = 0.0;
        PinM    MeasurePinRef   = "RfMeasure";   // Make sure to add your own measure PIN name and that it exists in your adapter board 
        FloatS  measSampleRate  = waveform.refSampleRate;
        FloatS  period          = waveform.bbSamples/waveform.bbSampleRate;
        UnsignedS  samples      = waveform.bbSamples; //MATH.Round(period*measSampleRate);
        FloatS  LOOffset        = -250e6;
        FloatS  utpAverages     = 1;
        FloatS  digFilter       = 900e6;
        FloatS  ifFilter        = 1000e6;
        FloatS  digLO           = MATH.Abs(LOOffset);
    
        VSA.LTE.MeasureSetup(MeasurePinRef, level+waveform.bbPeakToAverage, frequency, LOOffset, measSampleRate, samples,  utpAverages, digFilter, ifFilter, -LOOffset); 
        
        VSA.LTE.StartMeasure();
    
        printObj << "testConfig : captureSamples = " << samples <<" | calcSamples = " << calcSamples << ", calcOffset = " << calcOffsetSamples 
                  << " | maskSamples = " << specCalcSamples << ", maskOffset = " << specCalcOffsetSamples << std::endl;
        
        // =============== Reference Buffered Demodulator ===================================================
        LteCalc LteCalcObjRef ("LteRefBuffCalc", MeasurePinRef );            // Create a calculation object named LteCalc1 for the Lte measurement
        
        // =============== Set Signal Options =====================================================
        LteCalcObjRef.DemodLoadReferenceData(waveform, true);
        LteCalcObjRef.SignalDescribeFromWaveform(waveform);           // Load the information about the waveform from the .urf object directly  
        LteCalcObjRef.SignalSetSampleRate(measSampleRate);            // Set the sample rate of the measure   //measSampleRate 
        LteCalcObjRef.DemodSetResamplingMode(LTE_RESAMPLE_REF);       // LTE_RESAMPLE_REF , LTE_DOWNSAMPLE_ONLY
        
        // =============== Demod Options =========================================================
        LteCalcObjRef.DemodEnableConstellationResult(true);
        LteCalcObjRef.DemodEnableEvmResult(true);
        LteCalcObjRef.DemodEnableTimeDomainResult(true);
        LteCalcObjRef.DemodSetSyncMode(LTE_FREE_RUN);                // Other options: LTE_TRIGGERED
        LteCalcObjRef.DemodEnable(true);
        
        if (calcSamples != UnsignedS(0))
            LteCalcObjRef.DemodSetCalcSamples(calcSamples);
        else
            LteCalcObjRef.DemodSetCalcSamples(samples);
             
        if (calcOffsetSamples  != UnsignedS(0)) 
            LteCalcObjRef.DemodSetOffsetSamples((UnsignedS)calcOffsetSamples);
                      
        // =============== ACLR Options =========================================================
        LteCalcObjRef.AclrEnable(true);
        
        /// ============== Start the calculations ================================================= 
        
        //std::cout << "$ Start Reference Background Calcs" << std::endl;
        if (isNegTest)
            NEGATIVE(VSA.LTE.StartCalcs(LteCalcObjRef, RF_DATA_RAW, digitizerCaptureM));
        else
            VSA.LTE.StartCalcs(LteCalcObjRef, RF_DATA_RAW, digitizerCaptureM);
        
        //std::cout << "$ debug, ref calc samples = " << LteCalcObjRef.DemodGetCalcSamples() << std::endl;
        
        // ============== Retrieve the results ===================================================
    
        // Reference Calc Results
        LteResults lteRefRes("LteRefBuffCalc", MeasurePinRef); // Create an object to retrieve and store the EVM results for the calculation object called "wlanBuffCalc".
                                                                // The result object can be created anywhere in the program after the Nr5gCalc object has been created and StartCalcs has been called.    
        if(isNegTest)
            lteRefRes.SetDataTimeOut(0); 
        else if(IsLongRunEnvBuild())
            lteRefRes.SetDataTimeOut(valgrindTimeoutSpectrum);
        else
            lteRefRes.SetDataTimeOut(1.0);                     // Extend the time to wait for the results if needed.                     
    
        evmIndBref             = lteRefRes.DemodGetRmsEvmDb();
        calcDemodSymbolsRef    = lteRefRes.DemodGetConstellation();
        timeDomainArrayRef     = lteRefRes.DemodGetMeasuredTimeDomain(); // Needs measure setup
        
        AclrEnabledRef = LteCalcObjRef.AclrIsEnabled();
        if (AclrEnabledRef)
        {
            auto it = ActiveSites.Begin();
            AclrEutraUpperRef = lteRefRes.GetAclrResult(LTE_ACLR_EUTRA, UPPER_CHANNEL)[*it];
            AclrEutraLowerRef = lteRefRes.GetAclrResult(LTE_ACLR_EUTRA, LOWER_CHANNEL)[*it];
            AclrUtra1UpperRef = lteRefRes.GetAclrResult(LTE_ACLR_UTRA_1, UPPER_CHANNEL)[*it];
            AclrUtra1LowerRef = lteRefRes.GetAclrResult(LTE_ACLR_UTRA_1, LOWER_CHANNEL)[*it];
            AclrUtra2UpperRef = 999.99;
            AclrUtra2LowerRef = 999.99;
            if (LteCalcObjRef.SignalGetChannelBandwidth() != LTE_BW_1p4MHZ && LteCalcObjRef.SignalGetChannelBandwidth() != LTE_BW_3MHZ)
            {
                AclrUtra2UpperRef = lteRefRes.GetAclrResult(LTE_ACLR_UTRA_2, UPPER_CHANNEL)[*it];
                AclrUtra2LowerRef = lteRefRes.GetAclrResult(LTE_ACLR_UTRA_2, LOWER_CHANNEL)[*it];
            }
        }
        
        if (printResult)
        {
            std::cout << "evmIndBRef = " << evmIndBref << std::endl;
            std::cout << "calcDemodSymbolsRef Size = " << calcDemodSymbolsRef.GetSize() <<" ( ArraySum =  " << MATH.Sum(calcDemodSymbolsRef) << ")" << std::endl;
            VSA.Math.WriteFloatArray( "/u/nperiasamy/Projects/StartCalcsOverload/debug/calcDemodSymbolsRef.txt", calcDemodSymbolsRef[*ActiveSites.Begin()], Ascii);
            std::cout << "AclrEutraUpperRef = " << AclrEutraUpperRef << std::endl;
            std::cout << "AclrEutraLowerRef = " << AclrEutraLowerRef << std::endl;
            std::cout << "AclrUtra1UpperRef = " << AclrUtra1UpperRef << std::endl;
            std::cout << "AclrUtra1LowerRef = " << AclrUtra1LowerRef << std::endl;
            std::cout << "AclrUtra2UpperRef = " << AclrUtra2UpperRef << std::endl;
            std::cout << "AclrUtra2LowerRef = " << AclrUtra2LowerRef << std::endl;
        }
        
        VSA.LTE.ClearCalcs();
        VSA.HW.ClearCalcs();    
    }
    else{
        std::cout << "Reference calcs is diabled! " << std::endl;
    }
    
    // =============== User Array Buffered Demodulator ===================================================

    if (testEnable)
    {
        PinM    MeasurePinTest  = "RfMeasure";
        FloatS  measSampleRate  = waveform.refSampleRate;
        UnsignedS  samples      = waveform.bbSamples; 
        
        LteCalc LteCalcObjUsrAry ("LteUsrAryBuffCalc", MeasurePinTest );            // Create a calculation object named LteCalc1 for the Lte measurement
        
        LteCalcObjUsrAry.DemodLoadReferenceData(waveform, true);
        LteCalcObjUsrAry.SignalDescribeFromWaveform(waveform);            
        LteCalcObjUsrAry.SignalSetSampleRate(measSampleRate);            
        LteCalcObjUsrAry.DemodSetResamplingMode(LTE_RESAMPLE_REF);
        
        LteCalcObjUsrAry.DemodEnableConstellationResult(true);
        LteCalcObjUsrAry.DemodEnableEvmResult(true);
        LteCalcObjUsrAry.DemodEnableTimeDomainResult(true);
        LteCalcObjUsrAry.DemodSetSyncMode(LTE_FREE_RUN);                // Other options: LTE_TRIGGERED
        LteCalcObjUsrAry.DemodEnable(true);
        
        if (calcSamples != UnsignedS(0))
            LteCalcObjUsrAry.DemodSetCalcSamples(calcSamples);
        else
            LteCalcObjUsrAry.DemodSetCalcSamples(samples);
             
        if (calcOffsetSamples  != UnsignedS(0)) 
            LteCalcObjUsrAry.DemodSetOffsetSamples((UnsignedS)calcOffsetSamples);
        
        LteCalcObjUsrAry.AclrEnable(true);
        
        //std::cout << "$ Start Background Calcs from User Array" << std::endl;
        if (isNegTest)
            NEGATIVE(VSA.LTE.StartCalcs(LteCalcObjUsrAry, digitizerCaptureM, measSampleRate));
        else
            VSA.LTE.StartCalcs(LteCalcObjUsrAry, digitizerCaptureM, measSampleRate);
        
        //std::cout << "$ debug, usr ary calc samples = " << LteCalcObjUsrAry.DemodGetCalcSamples() << std::endl;                  
        
        LteResults lteUsrAryRes("LteUsrAryBuffCalc", MeasurePinTest); 
                  
        if(isNegTest)
            lteUsrAryRes.SetDataTimeOut(0); 
        else if(IsLongRunEnvBuild())
            lteUsrAryRes.SetDataTimeOut(valgrindTimeoutSpectrum);
        else
            lteUsrAryRes.SetDataTimeOut(1.0);                        // Extend the time to wait for the results if needed.
    
        // Individual EVM results
        evmIndBTest             = lteUsrAryRes.DemodGetRmsEvmDb();
        calcDemodSymbolsTest    = lteUsrAryRes.DemodGetConstellation();
        timeDomainArrayTest     = lteUsrAryRes.DemodGetMeasuredTimeDomain();
        
        AclrEnabledTest = LteCalcObjUsrAry.AclrIsEnabled();
        if (AclrEnabledTest)
        {
            auto it = ActiveSites.Begin();
            AclrEutraUpperTest = lteUsrAryRes.GetAclrResult(LTE_ACLR_EUTRA, UPPER_CHANNEL)[*it];
            AclrEutraLowerTest = lteUsrAryRes.GetAclrResult(LTE_ACLR_EUTRA, LOWER_CHANNEL)[*it];
            AclrUtra1UpperTest = lteUsrAryRes.GetAclrResult(LTE_ACLR_UTRA_1, UPPER_CHANNEL)[*it];
            AclrUtra1LowerTest = lteUsrAryRes.GetAclrResult(LTE_ACLR_UTRA_1, LOWER_CHANNEL)[*it];
            AclrUtra2UpperTest = 999.99;
            AclrUtra2LowerTest = 999.99;
            if (LteCalcObjUsrAry.SignalGetChannelBandwidth() != LTE_BW_1p4MHZ && LteCalcObjUsrAry.SignalGetChannelBandwidth() != LTE_BW_3MHZ)
            {
                AclrUtra2UpperTest = lteUsrAryRes.GetAclrResult(LTE_ACLR_UTRA_2, UPPER_CHANNEL)[*it];
                AclrUtra2LowerTest = lteUsrAryRes.GetAclrResult(LTE_ACLR_UTRA_2, LOWER_CHANNEL)[*it];
            }
        }
        
        if (printResult)
        {
            std::cout << "evmIndBTest = " << evmIndBTest << std::endl;
            std::cout << "calcDemodSymbolsTest Size = " << calcDemodSymbolsTest.GetSize() <<" ( ArraySum =  " << MATH.Sum(calcDemodSymbolsTest) << ")" << std::endl;
            VSA.Math.WriteFloatArray( "/u/nperiasamy/Projects/StartCalcsOverload/debug/calcDemodSymbolsTest.txt", calcDemodSymbolsTest[*ActiveSites.Begin()], Ascii);
            std::cout << "AclrEutraUpperTest = " << AclrEutraUpperTest << std::endl;
            std::cout << "AclrEutraLowerTest = " << AclrEutraLowerTest << std::endl;
            std::cout << "AclrUtra1UpperTest = " << AclrUtra1UpperTest << std::endl;
            std::cout << "AclrUtra1LowerTest = " << AclrUtra1LowerTest << std::endl;
            std::cout << "AclrUtra2UpperTest = " << AclrUtra2UpperTest << std::endl;
            std::cout << "AclrUtra2LowerTest = " << AclrUtra2LowerTest << std::endl;
        }
        
        VSA.LTE.ClearCalcs();         
        
    }
    else{
        std::cout << "Test calcs(user array calcs) is diabled! " << std::endl;
    }

    /// ====================== COMPARE RESULTS ====================================//
    if (!isNegTest && refEnable && testEnable)
    {
        // Compare read back arrays from background calc and StartCalcs(from array)
        if (0) // Disable if there is no MeasureSetup
        {
            if ((timeDomainArrayRef.GetSize() == timeDomainArrayTest.GetSize()))
            {
                FloatM1D diffTimeDomainBg = timeDomainArrayRef - timeDomainArrayTest;
                if (diffTimeDomainBg.AnyGreater(FloatM(0.001)))
                {
                    tmpTMResult = TM_FAIL; localTMResult |= tmpTMResult; VSA.LTE.ClearCalcs();
                    std::cout << "LTE test time domain array mismatch with that of reference BG calc; Test result: " << tmpTMResult << std::endl;           
                    return(localTMResult);
                }
            }
            else{
                tmpTMResult = TM_FAIL; localTMResult |= tmpTMResult; VSA.LTE.ClearCalcs();
                std::cout << "LTE test calc time domain array size (sz= " << timeDomainArrayTest.GetSize() << ") does not match that of ref calc (sz=" << timeDomainArrayRef.GetSize() << ")  Test result: " << tmpTMResult << std::endl;
                return(localTMResult);
            }
        }
        
        if (calcDemodSymbolsTest.GetSize() == calcDemodSymbolsRef.GetSize()){
            FloatM1D diffDemodSymbolsBg = calcDemodSymbolsRef - calcDemodSymbolsTest;
            if (diffDemodSymbolsBg.AnyGreater(FloatM(0.001))){
                tmpTMResult = TM_FAIL; localTMResult |= tmpTMResult; VSA.LTE.ClearCalcs();
                std::cout << "LTE demod symbols mismatch with that of reference BG calc;  Test result: " << tmpTMResult << std::endl;
                return(localTMResult);
            }
        }
        else{
            tmpTMResult = TM_FAIL; localTMResult |= tmpTMResult; VSA.LTE.ClearCalcs();
            std::cout << "LTE demod symbols sizes (sz= " << calcDemodSymbolsTest.GetSize() << ") mismatch with that of reference BG calc (sz=" << calcDemodSymbolsRef.GetSize() << ")  Test result: " << tmpTMResult << std::endl;
            return(localTMResult);
        }
    
        // Compare EVM from background calcs and StartCalcs(from array)
        if ( (evmIndBTest - evmIndBref) > FloatM(0.001) ){
            tmpTMResult = TM_FAIL; localTMResult |= tmpTMResult;
            std::cout << "LTE EVM mismatches with that of reference BG calc!!" << "  Test result: " << tmpTMResult << std::endl;
            return(localTMResult);
        }
        
        // Compare ACLR results
        auto it = ActiveSites.Begin();
        if (AclrEnabledRef && AclrEnabledTest)
        {
            FloatS diff(0), tol(0.01);
            diff = AclrEutraUpperTest - AclrEutraUpperRef;
            if (diff > tol) {std::cout << "ACLR EUTRA UPPER CHANNEL mismatch! Ref = " << AclrEutraUpperRef << ", Test = " << AclrEutraUpperTest << std::endl;  }
            diff = AclrEutraLowerTest - AclrEutraLowerRef;
            if (diff > tol) {std::cout << "ACLR EUTRA LOWER CHANNEL mismatch! Ref = " << AclrEutraLowerRef << ", Test = " << AclrEutraLowerTest << std::endl;  }
            diff = AclrUtra1UpperTest - AclrUtra1UpperRef;
            if (diff > tol) {std::cout << "ACLR UTRA 1 UPPER CHANNEL mismatch! Ref = " << AclrUtra1UpperRef << ", Test = " << AclrUtra1UpperTest << std::endl;  }
            diff = AclrUtra1LowerTest - AclrUtra1LowerRef;
            if (diff > tol) {std::cout << "ACLR UTRA 1 LOWER CHANNEL mismatch! Ref = " << AclrUtra1LowerRef << ", Test = " << AclrUtra1LowerTest << std::endl;  }
   
            diff = AclrUtra2UpperTest - AclrUtra2UpperRef;
            if (diff > tol) {std::cout << "ACLR UTRA 2 UPPER CHANNEL mismatch! Ref = " << AclrUtra2UpperRef << ", Test = " << AclrUtra2UpperTest << std::endl;  }
            diff = AclrUtra2LowerTest - AclrUtra2LowerRef;
            if (diff > tol) {std::cout << "ACLR UTRA 2 LOWER CHANNEL mismatch! Ref = " << AclrUtra2LowerRef << ", Test = " << AclrUtra2LowerTest << std::endl;  }
    

        }
    } // if (!isNegTest && refEnable && testEnable)

    if (localTMResult == TM_FAIL)
    {
        std::cout << printObj.str() << std::endl;
    }

    return(localTMResult);      
}

IntS OpenForRead(StringS fileName)
{
    IntS fileHandle = IO.Open(fileName, "r");
    IntS errorNumber = IO.GetErrorNumber();
    if (fileHandle == 0) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Unable to open file;"+IO.GetErrorText(errorNumber),
        errorNumber, NO_SITES, UTL_VOID);
        }
    return fileHandle;
}

void writeCxArrayFromTxtFile(std::string fileName, const FloatM1D& cxArray)
{
    int nLines = cxArray.GetSize();
    int nCxSamples = nLines/2;
    std::string line;
    
    ofstream outputFile(fileName.c_str());
    
    if (outputFile.is_open())
    {
        IntS i = 0;
        float Re, Im;
        //char start, delim, term;
        while(i < nCxSamples) //!inputFile.eof()
        {
            Re = cxArray[*ActiveSites.Begin()][2*i];
            Im = cxArray[*ActiveSites.Begin()][2*i+1];
            outputFile << Re << endl << Im << endl;
            ++i;
        }
    }

    outputFile.close();
    
}