#include <Demod_Test_Dot11.h>

#include <UTL_ModDemodWlanCalc.h>
#include <UTL_ModDemodWlanResults.h>

#include "support_lib/rf/rfUnitTestDebug.h"
#include "Routines.h"

extern unsigned valueSeed;

const double timeoutDot11 = (IsLongRunEnvBuild() ? (1000) : 10); //seconds

void Dot11EhtBeta2Test::ehtBeta2SetupWaveform(StringS waveformName)
{
    StringS waveformPath ("./waveforms/" + waveformName + ".urf");
    waveform.LoadFromFile("mfile", waveformPath);

    config.ConfigureFromWaveform(waveform);

    opts.synchronizationMode = DOT11_TRIGGERED_BURST;

    results.enableConstellation = false;
}



TMResultM EhtBeta2TestWaveforms()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  localTMResultEvmRms(TM_PASS);


    std::vector<StringS> waveformNameList = 
    {
        "dot11be_ehtbeta_mcs13_bw20MHz_ltf4x_gi0p8us_fs80MHz_ref25MHz_seed1_298.4us_600us_cp40",
        "dot11be_ehtbeta_mcs13_bw40MHz_ltf2x_gi0p8us_fs80MHz_ref50MHz_seed1_305.6us_600us_cp40",
        "dot11be_ehtbeta_mcs13_bw80MHz_ltf4x_gi3p2us_fs160MHz_ref100MHz_seed1_296us_600us_cp40",
        "dot11be_ehtbeta_mcs13_bw160MHz_ltf2x_gi1p6us_fs250MHz_ref200MHz_seed1_292.8us_600us_cp40",
        "dot11be_ehtbeta_mcs13_bw320MHz_ltf4x_gi0p8us_fs390MHz_ref400MHz_seed1_298.4us_600us_cp40",
        "dot11be_ehtbeta_mcs13_bw20MHz_ltf4x_gi0p8us_fs80MHz_ref200MHz_seed1_94.4us_200us_cp40", //BW20MHz Fs 80MHz RefFs 200MHz
    };

    
    for(int i=0; i<(int)waveformNameList.size(); i++)
    {
        StringS waveformName = waveformNameList[i];

        Dot11EhtBeta2Test dot11EhtBeta2TestNew;
        dot11EhtBeta2TestNew.ehtBeta2SetupWaveform(waveformName);

        FloatM1D cplxRefWave = dot11EhtBeta2TestNew.waveform.refArray;
        FloatM1D capWave = cplxRefWave;

        VSA.Library.SetExecutionMode(MODE_PARALLEL);
     
        // printf("Elapsed time = ");
        // TIME.StartTimer();
        VSA.DOT11.AX.OfdmDemod ( capWave, cplxRefWave, dot11EhtBeta2TestNew.waveform.refSampleRate, dot11EhtBeta2TestNew.config, dot11EhtBeta2TestNew.opts, dot11EhtBeta2TestNew.results, false);
        // TIME.StopTimer().Print();

        FloatM evmRmsResult = dot11EhtBeta2TestNew.results.evm;

        // RMS EVM decision
        if(evmRmsResult > 0.01 || evmRmsResult < 0)
        {
            localTMResultEvmRms = TM_FAIL;
            std::cout<<"RMS Evm Result = "<< evmRmsResult << " Result =  " << localTMResultEvmRms << std::endl;
        }
        else
            localTMResultEvmRms = TM_PASS;

        // output test result
        if(localTMResultEvmRms == TM_FAIL)
            localTMResult = TM_FAIL;
    }

    // std::cout<<"EhtBeta2TestWaveformSetup Result " << localTMResult << std::endl;

    return(localTMResult);
}



TMResultM EhtBeta2Test()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  localTMResultEvmRms(TM_PASS);
    TMResultM  localTMResultEvmdB(TM_PASS);

    StringS waveformName = "dot11be_ehtbeta_mcs13_bw320MHz_ltf4x_gi0p8us_fs390MHz_ref400MHz_seed1_298.4us_600us_cp40";  

    Dot11EhtBeta2Test dot11EhtBeta2TestNew;
    dot11EhtBeta2TestNew.ehtBeta2SetupWaveform(waveformName);

    FloatM1D cplxWave = dot11EhtBeta2TestNew.waveform.refArray;    
    FloatM1D capWave = cplxWave;
    
    FloatM1D ia, qa;
    VSA.Math.DeInterleaveComplex(cplxWave,  ia, qa);
    qa*=0.995;
    VSA.Math.InterleaveComplex(ia, qa, cplxWave);
 
    VSA.Library.SetExecutionMode(MODE_PARALLEL);
 
    VSA.DOT11.AX.OfdmDemod ( cplxWave, capWave, dot11EhtBeta2TestNew.waveform.refSampleRate, dot11EhtBeta2TestNew.config, dot11EhtBeta2TestNew.opts, dot11EhtBeta2TestNew.results, false);

    FloatM resultsEvm = dot11EhtBeta2TestNew.results.evm;
    FloatM resultsEvmDb = dot11EhtBeta2TestNew.results.evmdB;

    // RMS EVM decision
    if(resultsEvm > 0.31 || resultsEvm < 0.28)
    {
        localTMResultEvmRms = TM_FAIL;
        std::cout<<"RMS Evm Result = "<< resultsEvm << " Result =  " << localTMResultEvmRms << std::endl;
    }
    else 
        localTMResultEvmRms = TM_PASS;

    // dB RMS decision
    if (localTMResultEvmdB == TM_FAIL)
    {
        localTMResultEvmdB |= DLOG.Value(UTL_VOID, resultsEvmDb, -50.66, -50.65);
        std::cout<<"dB Evm Result = "<< resultsEvmDb << " Result =  " << localTMResultEvmdB << std::endl;
    }

    // output test result
    if(localTMResultEvmRms == TM_FAIL || localTMResultEvmdB == TM_FAIL)
        localTMResult = TM_FAIL;

    return(localTMResult);
}


TMResultM EhtBeta2IncorrectParametersPpduFormat()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  localTMResultEvmRms(TM_PASS);
    TMResultM  localTMResultEvmdB(TM_PASS);

    StringS waveformName = "dot11be_ehtbeta_mcs13_bw320MHz_ltf4x_gi0p8us_fs390MHz_ref400MHz_seed1_298.4us_600us_cp40";  

    Dot11EhtBeta2Test dot11EhtBeta2TestNew;
    dot11EhtBeta2TestNew.ehtBeta2SetupWaveform(waveformName);
   
    FloatM1D cplxWave = dot11EhtBeta2TestNew.waveform.refArray;
 
    dot11EhtBeta2TestNew.config.ppduFormat = VHT; // Incorrect parameter set by user
 
    VSA.Library.SetExecutionMode(MODE_PARALLEL);
 
    VSA.DOT11.AX.OfdmDemod ( cplxWave, cplxWave, dot11EhtBeta2TestNew.waveform.refSampleRate, dot11EhtBeta2TestNew.config, dot11EhtBeta2TestNew.opts, dot11EhtBeta2TestNew.results, false);

    // RMS EVM decision
    if(dot11EhtBeta2TestNew.results.evm > 999)
        localTMResultEvmRms = TM_PASS; 
    else 
    {
        localTMResultEvmRms = TM_FAIL;;
        std::cout<<"RMS Evm Result = "<<dot11EhtBeta2TestNew.results.evm << " Result =  " << localTMResultEvmRms << std::endl;
    }

    // dB RMS decision
    localTMResultEvmdB |= DLOG.Value(UTL_VOID, dot11EhtBeta2TestNew.results.evmdB, 999, 1000);
    if (localTMResultEvmdB == TM_FAIL)
        std::cout<<"dB Evm Result = "<<dot11EhtBeta2TestNew.results.evmdB << " Result =  " << localTMResultEvmdB << std::endl;

    // output test result
    if(localTMResultEvmRms == TM_FAIL || localTMResultEvmdB == TM_FAIL)
    {
        localTMResult = TM_FAIL;
        std::cout<<"EhtBeta2IncorrectParametersPpduFormat Result " << localTMResult << std::endl;
    }

    return(localTMResult);
}


TMResultM EhtBeta2IncorrectParametersBw()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  localTMResultEvmRms(TM_PASS);
    TMResultM  localTMResultEvmdB(TM_PASS);

    StringS waveformName = "dot11be_ehtbeta_mcs13_bw320MHz_ltf4x_gi0p8us_fs390MHz_ref400MHz_seed1_298.4us_600us_cp40";  

    Dot11EhtBeta2Test dot11EhtBeta2TestNew;
    dot11EhtBeta2TestNew.ehtBeta2SetupWaveform(waveformName);
   
    FloatM1D cplxWave = dot11EhtBeta2TestNew.waveform.refArray;
 
    dot11EhtBeta2TestNew.config.signalBandwidth = BW_40; // Incorrect parameter set by user
 
    VSA.Library.SetExecutionMode(MODE_PARALLEL);
 
    VSA.DOT11.AX.OfdmDemod ( cplxWave, cplxWave, dot11EhtBeta2TestNew.waveform.refSampleRate, dot11EhtBeta2TestNew.config, dot11EhtBeta2TestNew.opts, dot11EhtBeta2TestNew.results, false);

    // RMS EVM decision
    if(dot11EhtBeta2TestNew.results.evm > 2.15e-07)
        localTMResultEvmRms = TM_PASS; 
    else 
    {
        localTMResultEvmRms = TM_FAIL;;
        std::cout<<"RMS Evm Result = "<<dot11EhtBeta2TestNew.results.evm << " Result =  " << localTMResultEvmRms << std::endl;
    }

    // dB RMS decision
    localTMResultEvmdB |= DLOG.Value(UTL_VOID, dot11EhtBeta2TestNew.results.evmdB, -174, -172);
    if (localTMResultEvmdB == TM_FAIL)
        std::cout<<"dB Evm Result = "<<dot11EhtBeta2TestNew.results.evmdB << " Result =  " << localTMResultEvmdB << std::endl;

    // output test result
    if(localTMResultEvmRms == TM_FAIL || localTMResultEvmdB == TM_FAIL)
    {
        localTMResult = TM_FAIL;
        std::cout<<"EhtBeta2IncorrectParametersBw Result " << localTMResult << std::endl;
    }

    return(localTMResult);
}

TMResultM EhtBeta2IncorrectParametersBwUp()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  localTMResultEvmRms(TM_PASS);
    TMResultM  localTMResultEvmdB(TM_PASS);

    StringS waveformName = "dot11be_ehtbeta_mcs13_bw40MHz_ltf2x_gi0p8us_fs80MHz_ref50MHz_seed1_305.6us_600us_cp40";  

    Dot11EhtBeta2Test dot11EhtBeta2TestNew;
    dot11EhtBeta2TestNew.ehtBeta2SetupWaveform(waveformName);
   
    FloatM1D cplxWave = dot11EhtBeta2TestNew.waveform.refArray;
 
    dot11EhtBeta2TestNew.config.signalBandwidth = BW_320; // Incorrect parameter set by user
 
    VSA.Library.SetExecutionMode(MODE_PARALLEL);
 
    VSA.DOT11.AX.OfdmDemod ( cplxWave, cplxWave, dot11EhtBeta2TestNew.waveform.refSampleRate, dot11EhtBeta2TestNew.config, dot11EhtBeta2TestNew.opts, dot11EhtBeta2TestNew.results, false);

    // RMS EVM decision
    if(dot11EhtBeta2TestNew.results.evm > 999)
        localTMResultEvmRms = TM_PASS; 
    else 
    {
        localTMResultEvmRms = TM_FAIL;;
        std::cout<<"RMS Evm Result = "<<dot11EhtBeta2TestNew.results.evm << " Result =  " << localTMResultEvmRms << std::endl;
    }

    // dB RMS decision
    localTMResultEvmdB |= DLOG.Value(UTL_VOID, dot11EhtBeta2TestNew.results.evmdB, 999, 1000);
    if (localTMResultEvmdB == TM_FAIL)
        std::cout<<"dB Evm Result = "<<dot11EhtBeta2TestNew.results.evmdB << " Result =  " << localTMResultEvmdB << std::endl;

    // output test result
    if(localTMResultEvmRms == TM_FAIL || localTMResultEvmdB == TM_FAIL)
    {
        localTMResult = TM_FAIL;
        std::cout<<"EhtBeta2IncorrectParametersBwUp Result " << localTMResult << std::endl;
    }

    return(localTMResult);
}





TMResultM bufferedCalcWlan()
{
    TMResultM  localTMResult(TM_PASS);

    StringS fileName = "./waveforms/dot11be_ehtbeta_mcs13_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref250MHz_seed1_339.2us_339.2us_cp40.urf"; //160MHz
    
    StringS TestName = "test";
    FloatS rbw = 100e3;

    // FloatS1D simData;
    FloatM1D simDataM;
    Dot11AxWaveformData wave;
    wave.LoadFromFile("wave", fileName);
    
    //Simulated unit tests only//
    VSA.Math.InterleaveComplex(wave.iArray, wave.qArray, simDataM);
    Channelizer chan(wave.bbSampleRate, true);
    IntS chanNum = chan.AddChannel(0, wave.refSampleRate, wave.refSampleRate);
    chan.Channelize(simDataM);
    chan.RetrieveTimeDomain(chanNum, simDataM);
    
    //// -- Adding noise -- ////
    UnsignedS seed = 42;
    FloatS sigma = 0.001;
    FloatS1D whiteNoise (simDataM.GetSize());
    UnsignedS noiseSize = whiteNoise.GetSize(); 
    FloatS uniform1, uniform2, gauss, powr;
    srand((UnsignedS)seed);
    double *start, *end;
    whiteNoise.GetPointers(start,end);
    for(unsigned index=0; index< noiseSize; index++)
    {
        do 
        {
            uniform1 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform2 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform1 -= 1.0;
            uniform2 -= 1.0;
            powr = uniform1*uniform1 + uniform2*uniform2;
        } while (powr>=1.0);
       powr = MATH.Sqrt((-2.0*MATH.Ln(FloatS(powr)))/FloatS(powr));
       gauss = uniform1*powr;
       start[index] = gauss*sigma;
    }
    VSA.Math.NormalizeToPeak(simDataM);
    simDataM = simDataM + whiteNoise;
    //// --- -- ////

    // //-- Source Setup --//     
    FloatS frequency(5e9);
    FloatS level(0.0);
    
    //-- Measure Setup --//
    PinM Measure("RfMeasure"); //defined in the AdapterBoard 
    FloatS measSampleRate      = wave.bbSampleRate; 
    FloatS period              = wave.bbSamples/wave.bbSampleRate;
    FloatS samples;
    if(true) { samples = simDataM.GetSize()/2; }
    else { samples = MATH.Round(period*measSampleRate); }

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));
    
    StringS setup("rfSetup");
    RF.DefineSetup(setup, Measure, RF_MEASURE);
    RF.ResolveSetup(setup);
    RF.SelectSetup(setup);
    
    RF.SetDigitizer(Measure, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                                RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);
                                
    RF.SetMeasureUser(Measure, RF_SCALAR, level, frequency, LOOffset, RF_FILTER_LOW_PASS,
                          1e9, 400e6, RF_PERFORMANCE_HIGH_SNR);
    RF.Prepare();
    

    //-- Buffered Calc --- Demodulator --//
    VSA.HW.ClearCalcs();

    //Create demodulator Calc object
    WlanCalc wlanMeas("wlanBuff", Measure);

    //Setup waveform parameters
    wlanMeas.SignalSetSampleRate(measSampleRate);
    wlanMeas.SignalDescribeFromWaveform(wave);
    wlanMeas.DemodLoadReferenceData(wave, true);

    //Set Demodulator options
    wlanMeas.DemodSetSynchronizationMode(DOT11_FREE_RUN);
    wlanMeas.DemodSetPhaseTracking(true);
    wlanMeas.DemodSetMagTracking(false);

    //Enable Demodulator (enables the demodulator for EVM measurement )
    wlanMeas.DemodEnable(true);

    //Select which Results to compute/plot
    wlanMeas.DemodEnableConstellationResult(true);      //Constellation
    wlanMeas.DemodEnableEvmVsSymbolResult(true);        //EVM Vs. Symbol //average for unit test
    wlanMeas.DemodEnablePilotMagVsSymbolResult(true);   //PilotMag Vs. Symbol
    wlanMeas.DemodEnablePilotPhaseVsSymbolResult(true); //PilotPhase Vs. Symbol
    wlanMeas.DemodEnableChannelMagResponseResult(true); //ChannelMag response
    
    //Start Calculation
    VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW,  simDataM);


    //-- Buffered Calc --- Results --//
    
    //Create Results object
    WlanResults wlanEvm("wlanBuff", Measure);
    wlanEvm.SetDataTimeOut(timeoutDot11);

    FloatM rmsEvmPercent = wlanEvm.DemodGetRmsEvmPercent();
    FloatM rmsEvmDb = wlanEvm.DemodGetRmsEvmDb();
    FloatM peakSymbolEvm = wlanEvm.DemodGetPeakSymbolEvm();
    FloatM peakSymbolEvmDb = wlanEvm.DemodGetPeakSymbolEvmDb();


    FloatM1D evmVsSymbol = wlanEvm.DemodGetEvmVsSymbol(); //EVM Vs. Symbol
    FloatM1D constellation = wlanEvm.DemodGetConstellation(); //Constellation
    FloatM1D pilotMagVsSymbol = wlanEvm.DemodGetPilotMagVsSymbol(); //PilotMag Vs. Symbol
    FloatM1D pilotPhaseVsSymbolResult = wlanEvm.DemodGetPilotPhaseVsSymbol(); //PilotPhase Vs. Symbol
    FloatM1D channelMagResponseResultResult = wlanEvm.DemodGetChannelMagResponse(); //ChannelMag Response
    
    FloatM evmVsSymbolSize = evmVsSymbol.GetSize();
    FloatM constellationSize = constellation.GetSize();
    FloatM pilotMagVsSymbolSize = pilotMagVsSymbol.GetSize();
    FloatM pilotPhaseVsSymbolResultSize = pilotPhaseVsSymbolResult.GetSize();
    FloatM channelMagResponseResultSize = channelMagResponseResultResult.GetSize();

    FloatM evmVsSymbolDotProduct;
    evmVsSymbolDotProduct = VSA.Math.DotProduct(evmVsSymbol, evmVsSymbol);

    FloatM constellationDotProduct;
    constellationDotProduct = VSA.Math.DotProduct(constellation, constellation);

    FloatM pilotMagVsSymbolDotProduct;
    pilotMagVsSymbolDotProduct = VSA.Math.DotProduct(pilotMagVsSymbol, pilotMagVsSymbol);

    FloatM pilotPhaseVsSymbolResultDotProduct;
    pilotPhaseVsSymbolResultDotProduct = VSA.Math.DotProduct(pilotPhaseVsSymbolResult, pilotPhaseVsSymbolResult);

    FloatM channelMagResponseResultSizeDotProduct;
    channelMagResponseResultSizeDotProduct = VSA.Math.DotProduct(channelMagResponseResultResult, channelMagResponseResultResult);

    // //// Without Gaussian Noise ////
    // const FloatS expectedrmsEvmPercent = 3.42632e-06; const FloatS expectedrmsEvmPercentDelta = 0.1e-06;
    // const FloatS expectedrmsEvmDb = -149.303; const FloatS expectedrmsEvmDbDelta = 0.5;
    // const FloatS expectedpeakSymbolEvm = 3.51333e-06; const FloatS expectedpeakSymbolEvmDelta = 0.1e-06;
    // const FloatS expectedpeakSymbolEvmDb = -149.086; const FloatS expectedpeakSymbolEvmDbDelta = 0.5;
    // const FloatS expectedpeakSymbolEvmLoc = 7; const FloatS expectedpeakSymbolEvmLocDelta = 0;

    // const FloatS expectedevmVsSymbolSize = 21; 
    // const FloatS expectedconstellationSize = 83664;
    // const FloatS expectedpilotMagVsSymbolSize = 21;
    // const FloatS expectedpilotPhaseVsSymbolResultSize = 21;
    // const FloatS expectedchannelMagResponseResultSize = 3984;
    

    //// Wih Gaussian Noise (0, 100) ////
    const FloatS expectedrmsEvmPercent = 0.45; const FloatS expectedrmsEvmPercentDelta = 0.01;
    const FloatS expectedrmsEvmDb = -46.8; const FloatS expectedrmsEvmDbDelta = 0.5;
    const FloatS expectedpeakSymbolEvm = 0.465; const FloatS expectedpeakSymbolEvmDelta = 0.01;
    const FloatS expectedpeakSymbolEvmDb = -46.6; const FloatS expectedpeakSymbolEvmDbDelta = 0.5;
    //const FloatS expectedpeakSymbolEvmLoc = 0; const FloatS expectedpeakSymbolEvmLocDelta = 21;

    const FloatS expectedevmVsSymbolSize = 21; const FloatS expectedevmVsSymbolSizeDelta = 0.01; 
    const FloatS expectedconstellationSize = 83664; const FloatS expectedconstellationSizeDelta = 0.01;
    const FloatS expectedpilotMagVsSymbolSize = 21; const FloatS expectedpilotMagVsSymbolSizeDelta = 0.01;
    const FloatS expectedpilotPhaseVsSymbolResultSize = 21; const FloatS expectedpilotPhaseVsSymbolResultSizeDelta = 0.01;
    const FloatS expectedchannelMagResponseResultSize = 3984; const FloatS expectedchannelMagResponseResultSizeDelta = 0.01;

    const FloatS expectedEvmVsSymbolDotProduct = 4.35; const FloatS evmVsSymbolDotProductDelta = 0.1;
    const FloatS expectedConstellationDotProduct = 20.9885; const FloatS constellationDotProductDelta = 0.1;
    const FloatS expectedPilotMagVsSymbolDotProduct = 21; const FloatS pilotMagVsSymbolDotProductDelta = 0.1;
    const FloatS expectedPilotPhaseVsSymbolResultDotProduct = 0.014; const FloatS pilotPhaseVsSymbolResultDotProductDelta = 0.01;
    const FloatS expectedChannelMagResponseResultSizeDotProduct = 25963.2; const FloatS channelMagResponseResultSizeDotProductDelta = 0.1;


    localTMResult |= DLOG.Value(UTL_VOID, rmsEvmPercent, expectedrmsEvmPercent - expectedrmsEvmPercentDelta, expectedrmsEvmPercent + expectedrmsEvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, rmsEvmDb, expectedrmsEvmDb - expectedrmsEvmDbDelta, expectedrmsEvmDb + expectedrmsEvmDbDelta);
    localTMResult |= DLOG.Value(UTL_VOID, peakSymbolEvm, expectedpeakSymbolEvm - expectedpeakSymbolEvmDelta, expectedpeakSymbolEvm + expectedpeakSymbolEvmDelta);
    localTMResult |= DLOG.Value(UTL_VOID, peakSymbolEvmDb, expectedpeakSymbolEvmDb - expectedpeakSymbolEvmDbDelta, expectedpeakSymbolEvmDb + expectedpeakSymbolEvmDbDelta);

    localTMResult |= DLOG.Value(UTL_VOID, evmVsSymbolSize, expectedevmVsSymbolSize - expectedevmVsSymbolSizeDelta, expectedevmVsSymbolSize + expectedevmVsSymbolSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, constellationSize, expectedconstellationSize - expectedconstellationSizeDelta, expectedconstellationSize + expectedconstellationSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotMagVsSymbolSize, expectedpilotMagVsSymbolSize - expectedpilotMagVsSymbolSizeDelta, expectedpilotMagVsSymbolSize + expectedpilotMagVsSymbolSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotPhaseVsSymbolResultSize, expectedpilotPhaseVsSymbolResultSize - expectedpilotPhaseVsSymbolResultSizeDelta, expectedpilotPhaseVsSymbolResultSize + expectedpilotPhaseVsSymbolResultSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, channelMagResponseResultSize, expectedchannelMagResponseResultSize - expectedchannelMagResponseResultSizeDelta, expectedchannelMagResponseResultSize + expectedchannelMagResponseResultSizeDelta);

    localTMResult |= DLOG.Value(UTL_VOID, evmVsSymbolDotProduct, expectedEvmVsSymbolDotProduct - evmVsSymbolDotProductDelta, expectedEvmVsSymbolDotProduct + evmVsSymbolDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, constellationDotProduct, expectedConstellationDotProduct - constellationDotProductDelta, expectedConstellationDotProduct + constellationDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotMagVsSymbolDotProduct, expectedPilotMagVsSymbolDotProduct - pilotMagVsSymbolDotProductDelta, expectedPilotMagVsSymbolDotProduct + pilotMagVsSymbolDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotPhaseVsSymbolResultDotProduct, expectedPilotPhaseVsSymbolResultDotProduct - pilotPhaseVsSymbolResultDotProductDelta, expectedPilotPhaseVsSymbolResultDotProduct + pilotPhaseVsSymbolResultDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, channelMagResponseResultSizeDotProduct, expectedChannelMagResponseResultSizeDotProduct - channelMagResponseResultSizeDotProductDelta, expectedChannelMagResponseResultSizeDotProduct + channelMagResponseResultSizeDotProductDelta);

    if (localTMResult == TM_FAIL)
    {
        std::cout << "Expected rmsEvmPercent: "     << expectedrmsEvmPercent    << " Result "<<  rmsEvmPercent       << std::endl;
        std::cout << "Expected rmsEvmDb: "          << expectedrmsEvmDb         << " Result "<<  rmsEvmDb            << std::endl;
        std::cout << "Expected peakSymbolEvm: "     << expectedpeakSymbolEvm    << " Result "<<  peakSymbolEvm       << std::endl;
        std::cout << "Expected peakSymbolEvmDb: "   << expectedpeakSymbolEvmDb  << " Result "<<  peakSymbolEvmDb     << std::endl;

        std::cout << "Expected evmVsSymbol size: "                << expectedevmVsSymbolSize                 << " Result " << evmVsSymbolSize                  << std::endl;
        std::cout << "Expected constellation size: "              << expectedconstellationSize               << " Result " << constellationSize                << std::endl;
        std::cout << "Expected pilotMagVsSymbol size: "           << expectedpilotMagVsSymbolSize            << " Result " << pilotMagVsSymbolSize             << std::endl;
        std::cout << "Expected pilotPhaseVsSymbolResult size: "   << expectedpilotPhaseVsSymbolResultSize    << " Result " << pilotPhaseVsSymbolResultSize     << std::endl;
        std::cout << "Expected channelMagResponseResult size: "   << expectedchannelMagResponseResultSize    << " Result " << channelMagResponseResultSize     << std::endl;

        std::cout << "Expected evmVsSymbolDotProduct: "                  << expectedEvmVsSymbolDotProduct                    << " Result " << evmVsSymbolDotProduct                   << std::endl;
        std::cout << "Expected constellationDotProduct: "                << expectedConstellationDotProduct                  << " Result " << constellationDotProduct                 << std::endl;
        std::cout << "Expected pilotMagVsSymbolDotProduct: "             << expectedPilotMagVsSymbolDotProduct               << " Result " << pilotMagVsSymbolDotProduct              << std::endl;
        std::cout << "Expected pilotPhaseVsSymbolResultDotProduct: "     << expectedPilotPhaseVsSymbolResultDotProduct       << " Result " << pilotPhaseVsSymbolResultDotProduct      << std::endl;
        std::cout << "Expected channelMagResponseResultSizeDotProduct: " << expectedChannelMagResponseResultSizeDotProduct   << " Result " << channelMagResponseResultSizeDotProduct  << std::endl;

        std::cout<<"bufferedCalcWlan Result " << localTMResult << std::endl;
    }

    VSA.HW.ClearCalcs();

    return(localTMResult);
}



TMResultM bufferedCalcWlanPreCompute()
{
    TMResultM  localTMResult(TM_PASS);

    StringS fileName = "./waveforms/dot11be_ehtbeta_mcs13_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref250MHz_seed1_339.2us_339.2us_cp40.urf"; //160MHz
    
    StringS TestName = "test";
    FloatS rbw = 100e3;

    FloatM1D simDataM;
    Dot11AxWaveformData wave;
    wave.LoadFromFile("wave", fileName);
    
    //Simulated unit tests only//
    VSA.Math.InterleaveComplex(wave.iArray, wave.qArray, simDataM);
    Channelizer chan(wave.bbSampleRate, true);
    IntS chanNum = chan.AddChannel(0, wave.refSampleRate, wave.refSampleRate);
    chan.Channelize(simDataM);
    chan.RetrieveTimeDomain(chanNum, simDataM);
    
    //// -- Adding noise -- ////
    UnsignedS seed = 42;
    FloatS sigma = 0.001;
    FloatS1D whiteNoise (simDataM.GetSize());
    UnsignedS noiseSize = whiteNoise.GetSize(); 
    FloatS uniform1, uniform2, gauss, powr;
    srand((UnsignedS)seed);
    double *start, *end;
    whiteNoise.GetPointers(start,end);
    for(unsigned index=0; index< noiseSize; index++)
    {
        do 
        {
            uniform1 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform2 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform1 -= 1.0;
            uniform2 -= 1.0;
            powr = uniform1*uniform1 + uniform2*uniform2;
        } while (powr>=1.0);
       powr = MATH.Sqrt((-2.0*MATH.Ln(FloatS(powr)))/FloatS(powr));
       gauss = uniform1*powr;
       start[index] = gauss*sigma;
    }
    VSA.Math.NormalizeToPeak(simDataM);
    simDataM = simDataM + whiteNoise;
    //// --- -- ////

    // //-- Source Setup --//     
    FloatS frequency(5e9);
    FloatS level(0.0);
    
    //-- Measure Setup --//
    PinM Measure("RfMeasure"); //defined in the AdapterBoard 
    FloatS measSampleRate      = wave.bbSampleRate; 
    FloatS period              = wave.bbSamples/wave.bbSampleRate;
    FloatS samples;
    if(true) { samples = simDataM.GetSize()/2; }
    else { samples = MATH.Round(period*measSampleRate); }

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));
    
    StringS setup("rfSetup");
    RF.DefineSetup(setup, Measure, RF_MEASURE);
    RF.ResolveSetup(setup);
    RF.SelectSetup(setup);
    
    RF.SetDigitizer(Measure, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                                RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);
                                
    RF.SetMeasureUser(Measure, RF_SCALAR, level, frequency, LOOffset, RF_FILTER_LOW_PASS,
                          1e9, 400e6, RF_PERFORMANCE_HIGH_SNR);
    RF.Prepare();
    

    //-- Buffered Calc --- Demodulator --//
    VSA.HW.ClearCalcs();

    //Create demodulator Calc object
    WlanCalc wlanMeas("wlanBuff", Measure);

    //Setup waveform parameters
    wlanMeas.SignalSetSampleRate(measSampleRate);
    wlanMeas.SignalDescribeFromWaveform(wave);
    wlanMeas.DemodLoadReferenceData(wave, true);  //, true); //using precomputed ref

    //Set Demodulator options
    wlanMeas.DemodSetSynchronizationMode(DOT11_FREE_RUN);
    wlanMeas.DemodSetPhaseTracking(true);
    wlanMeas.DemodSetMagTracking(false);

    //Enable Demodulator (enables the demodulator for EVM measurement )
    wlanMeas.DemodEnable(true);

    //Select which Results to compute/plot
    wlanMeas.DemodEnableConstellationResult(true);      //Constellation
    wlanMeas.DemodEnableEvmVsSymbolResult(true);        //EVM Vs. Symbol //average for unit test
    wlanMeas.DemodEnablePilotMagVsSymbolResult(true);   //PilotMag Vs. Symbol
    wlanMeas.DemodEnablePilotPhaseVsSymbolResult(true); //PilotPhase Vs. Symbol
    wlanMeas.DemodEnableChannelMagResponseResult(true); //ChannelMag response
    
    //Start Calculation
    VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW,  simDataM);


    //-- Buffered Calc --- Results --//
    
    //Create Results object
    WlanResults wlanEvm("wlanBuff", Measure);
    wlanEvm.SetDataTimeOut(timeoutDot11);

    FloatM rmsEvmPercent = wlanEvm.DemodGetRmsEvmPercent();
    FloatM rmsEvmDb = wlanEvm.DemodGetRmsEvmDb();
    FloatM peakSymbolEvm = wlanEvm.DemodGetPeakSymbolEvm();
    FloatM peakSymbolEvmDb = wlanEvm.DemodGetPeakSymbolEvmDb();

    FloatM1D evmVsSymbol = wlanEvm.DemodGetEvmVsSymbol(); //EVM Vs. Symbol
    FloatM1D constellation = wlanEvm.DemodGetConstellation(); //Constellation
    FloatM1D pilotMagVsSymbol = wlanEvm.DemodGetPilotMagVsSymbol(); //PilotMag Vs. Symbol
    FloatM1D pilotPhaseVsSymbolResult = wlanEvm.DemodGetPilotPhaseVsSymbol(); //PilotPhase Vs. Symbol
    FloatM1D channelMagResponseResultResult = wlanEvm.DemodGetChannelMagResponse(); //ChannelMag Response
    
    FloatM evmVsSymbolSize = evmVsSymbol.GetSize();
    FloatM constellationSize = constellation.GetSize();
    FloatM pilotMagVsSymbolSize = pilotMagVsSymbol.GetSize();
    FloatM pilotPhaseVsSymbolResultSize = pilotPhaseVsSymbolResult.GetSize();
    FloatM channelMagResponseResultSize = channelMagResponseResultResult.GetSize();

    FloatM evmVsSymbolDotProduct;
    evmVsSymbolDotProduct = VSA.Math.DotProduct(evmVsSymbol, evmVsSymbol);

    FloatM constellationDotProduct;
    constellationDotProduct = VSA.Math.DotProduct(constellation, constellation);

    FloatM pilotMagVsSymbolDotProduct;
    pilotMagVsSymbolDotProduct = VSA.Math.DotProduct(pilotMagVsSymbol, pilotMagVsSymbol);

    FloatM pilotPhaseVsSymbolResultDotProduct;
    pilotPhaseVsSymbolResultDotProduct = VSA.Math.DotProduct(pilotPhaseVsSymbolResult, pilotPhaseVsSymbolResult);

    FloatM channelMagResponseResultSizeDotProduct;
    channelMagResponseResultSizeDotProduct = VSA.Math.DotProduct(channelMagResponseResultResult, channelMagResponseResultResult);
    

    //// Wih Gaussian Noise (0, 100) ////
    const FloatS expectedrmsEvmPercent = 0.45; const FloatS expectedrmsEvmPercentDelta = 0.01;
    const FloatS expectedrmsEvmDb = -46.8; const FloatS expectedrmsEvmDbDelta = 0.5;
    const FloatS expectedpeakSymbolEvm = 0.465; const FloatS expectedpeakSymbolEvmDelta = 0.01;
    const FloatS expectedpeakSymbolEvmDb = -46.6; const FloatS expectedpeakSymbolEvmDbDelta = 0.5;
    //const FloatS expectedpeakSymbolEvmLoc = 0; const FloatS expectedpeakSymbolEvmLocDelta = 21;

    const FloatS expectedevmVsSymbolSize = 21; const FloatS expectedevmVsSymbolSizeDelta = 0.01; 
    const FloatS expectedconstellationSize = 83664; const FloatS expectedconstellationSizeDelta = 0.01;
    const FloatS expectedpilotMagVsSymbolSize = 21; const FloatS expectedpilotMagVsSymbolSizeDelta = 0.01;
    const FloatS expectedpilotPhaseVsSymbolResultSize = 21; const FloatS expectedpilotPhaseVsSymbolResultSizeDelta = 0.01;
    const FloatS expectedchannelMagResponseResultSize = 3984; const FloatS expectedchannelMagResponseResultSizeDelta = 0.01;

    const FloatS expectedEvmVsSymbolDotProduct = 4.35; const FloatS evmVsSymbolDotProductDelta = 0.1;
    const FloatS expectedConstellationDotProduct = 20.9885; const FloatS constellationDotProductDelta = 0.1;
    const FloatS expectedPilotMagVsSymbolDotProduct = 21; const FloatS pilotMagVsSymbolDotProductDelta = 0.1;
    const FloatS expectedPilotPhaseVsSymbolResultDotProduct = 0.014; const FloatS pilotPhaseVsSymbolResultDotProductDelta = 0.01;
    const FloatS expectedChannelMagResponseResultSizeDotProduct = 25963.2; const FloatS channelMagResponseResultSizeDotProductDelta = 0.1;


    localTMResult |= DLOG.Value(UTL_VOID, rmsEvmPercent, expectedrmsEvmPercent - expectedrmsEvmPercentDelta, expectedrmsEvmPercent + expectedrmsEvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, rmsEvmDb, expectedrmsEvmDb - expectedrmsEvmDbDelta, expectedrmsEvmDb + expectedrmsEvmDbDelta);
    localTMResult |= DLOG.Value(UTL_VOID, peakSymbolEvm, expectedpeakSymbolEvm - expectedpeakSymbolEvmDelta, expectedpeakSymbolEvm + expectedpeakSymbolEvmDelta);
    localTMResult |= DLOG.Value(UTL_VOID, peakSymbolEvmDb, expectedpeakSymbolEvmDb - expectedpeakSymbolEvmDbDelta, expectedpeakSymbolEvmDb + expectedpeakSymbolEvmDbDelta);

    localTMResult |= DLOG.Value(UTL_VOID, evmVsSymbolSize, expectedevmVsSymbolSize - expectedevmVsSymbolSizeDelta, expectedevmVsSymbolSize + expectedevmVsSymbolSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, constellationSize, expectedconstellationSize - expectedconstellationSizeDelta, expectedconstellationSize + expectedconstellationSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotMagVsSymbolSize, expectedpilotMagVsSymbolSize - expectedpilotMagVsSymbolSizeDelta, expectedpilotMagVsSymbolSize + expectedpilotMagVsSymbolSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotPhaseVsSymbolResultSize, expectedpilotPhaseVsSymbolResultSize - expectedpilotPhaseVsSymbolResultSizeDelta, expectedpilotPhaseVsSymbolResultSize + expectedpilotPhaseVsSymbolResultSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, channelMagResponseResultSize, expectedchannelMagResponseResultSize - expectedchannelMagResponseResultSizeDelta, expectedchannelMagResponseResultSize + expectedchannelMagResponseResultSizeDelta);

    localTMResult |= DLOG.Value(UTL_VOID, evmVsSymbolDotProduct, expectedEvmVsSymbolDotProduct - evmVsSymbolDotProductDelta, expectedEvmVsSymbolDotProduct + evmVsSymbolDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, constellationDotProduct, expectedConstellationDotProduct - constellationDotProductDelta, expectedConstellationDotProduct + constellationDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotMagVsSymbolDotProduct, expectedPilotMagVsSymbolDotProduct - pilotMagVsSymbolDotProductDelta, expectedPilotMagVsSymbolDotProduct + pilotMagVsSymbolDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotPhaseVsSymbolResultDotProduct, expectedPilotPhaseVsSymbolResultDotProduct - pilotPhaseVsSymbolResultDotProductDelta, expectedPilotPhaseVsSymbolResultDotProduct + pilotPhaseVsSymbolResultDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, channelMagResponseResultSizeDotProduct, expectedChannelMagResponseResultSizeDotProduct - channelMagResponseResultSizeDotProductDelta, expectedChannelMagResponseResultSizeDotProduct + channelMagResponseResultSizeDotProductDelta);

    if (localTMResult == TM_FAIL)
    {
        std::cout << "Expected rmsEvmPercent: "     << expectedrmsEvmPercent    << " Result "<<  rmsEvmPercent       << std::endl;
        std::cout << "Expected rmsEvmDb: "          << expectedrmsEvmDb         << " Result "<<  rmsEvmDb            << std::endl;
        std::cout << "Expected peakSymbolEvm: "     << expectedpeakSymbolEvm    << " Result "<<  peakSymbolEvm       << std::endl;
        std::cout << "Expected peakSymbolEvmDb: "   << expectedpeakSymbolEvmDb  << " Result "<<  peakSymbolEvmDb     << std::endl;

        std::cout << "Expected evmVsSymbol size: "                << expectedevmVsSymbolSize                 << " Result " << evmVsSymbolSize                  << std::endl;
        std::cout << "Expected constellation size: "              << expectedconstellationSize               << " Result " << constellationSize                << std::endl;
        std::cout << "Expected pilotMagVsSymbol size: "           << expectedpilotMagVsSymbolSize            << " Result " << pilotMagVsSymbolSize             << std::endl;
        std::cout << "Expected pilotPhaseVsSymbolResult size: "   << expectedpilotPhaseVsSymbolResultSize    << " Result " << pilotPhaseVsSymbolResultSize     << std::endl;
        std::cout << "Expected channelMagResponseResult size: "   << expectedchannelMagResponseResultSize    << " Result " << channelMagResponseResultSize     << std::endl;

        std::cout << "Expected evmVsSymbolDotProduct: "                  << expectedEvmVsSymbolDotProduct                    << " Result " << evmVsSymbolDotProduct                   << std::endl;
        std::cout << "Expected constellationDotProduct: "                << expectedConstellationDotProduct                  << " Result " << constellationDotProduct                 << std::endl;
        std::cout << "Expected pilotMagVsSymbolDotProduct: "             << expectedPilotMagVsSymbolDotProduct               << " Result " << pilotMagVsSymbolDotProduct              << std::endl;
        std::cout << "Expected pilotPhaseVsSymbolResultDotProduct: "     << expectedPilotPhaseVsSymbolResultDotProduct       << " Result " << pilotPhaseVsSymbolResultDotProduct      << std::endl;
        std::cout << "Expected channelMagResponseResultSizeDotProduct: " << expectedChannelMagResponseResultSizeDotProduct   << " Result " << channelMagResponseResultSizeDotProduct  << std::endl;

        std::cout<<"bufferedCalcWlan using Precomputed Ref Result " << localTMResult << std::endl;
    }

    return(localTMResult);
}


TMResultM bufferedCalcWlanEqualizerTrainingModePPDU()
{
    TMResultM  localTMResult(TM_PASS);

    StringS fileName = "./waveforms/dot11be_ehtbeta_mcs13_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref250MHz_seed1_339.2us_339.2us_cp40.urf"; //160MHz
    
    StringS TestName = "test";
    FloatS rbw = 100e3;

    FloatM1D simDataM;
    Dot11AxWaveformData wave;
    wave.LoadFromFile("wave", fileName);
    
    //Simulated unit tests only//
    VSA.Math.InterleaveComplex(wave.iArray, wave.qArray, simDataM);
    Channelizer chan(wave.bbSampleRate, true);
    IntS chanNum = chan.AddChannel(0, wave.refSampleRate, wave.refSampleRate);
    chan.Channelize(simDataM);
    chan.RetrieveTimeDomain(chanNum, simDataM);
    
    //// -- Adding noise -- ////
    UnsignedS seed = 42;
    FloatS sigma = 0.001;
    FloatS1D whiteNoise (simDataM.GetSize());
    UnsignedS noiseSize = whiteNoise.GetSize(); 
    FloatS uniform1, uniform2, gauss, powr;
    srand((UnsignedS)seed);
    double *start, *end;
    whiteNoise.GetPointers(start,end);
    for(unsigned index=0; index< noiseSize; index++)
    {
        do 
        {
            uniform1 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform2 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform1 -= 1.0;
            uniform2 -= 1.0;
            powr = uniform1*uniform1 + uniform2*uniform2;
        } while (powr>=1.0);
       powr = MATH.Sqrt((-2.0*MATH.Ln(FloatS(powr)))/FloatS(powr));
       gauss = uniform1*powr;
       start[index] = gauss*sigma;
    }
    VSA.Math.NormalizeToPeak(simDataM);
    simDataM = simDataM + whiteNoise;
    //// --- -- ////

    // //-- Source Setup --//     
    FloatS frequency(5e9);
    FloatS level(0.0);
    
    //-- Measure Setup --//
    PinM Measure("RfMeasure"); //defined in the AdapterBoard 
    FloatS measSampleRate      = wave.bbSampleRate; 
    FloatS period              = wave.bbSamples/wave.bbSampleRate;
    FloatS samples;
    if(true) { samples = simDataM.GetSize()/2; }
    else { samples = MATH.Round(period*measSampleRate); }

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));
    
    StringS setup("rfSetup");
    RF.DefineSetup(setup, Measure, RF_MEASURE);
    RF.ResolveSetup(setup);
    RF.SelectSetup(setup);
    
    RF.SetDigitizer(Measure, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                                RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);
                                
    RF.SetMeasureUser(Measure, RF_SCALAR, level, frequency, LOOffset, RF_FILTER_LOW_PASS,
                          1e9, 400e6, RF_PERFORMANCE_HIGH_SNR);
    RF.Prepare();
    

    //-- Buffered Calc --- Demodulator --//
    VSA.HW.ClearCalcs();

    //Create demodulator Calc object
    WlanCalc wlanMeas("wlanBuff", Measure);

    //Setup waveform parameters
    wlanMeas.SignalSetSampleRate(measSampleRate);
    wlanMeas.SignalDescribeFromWaveform(wave);
    wlanMeas.DemodLoadReferenceData(wave, true);  //, true); //using precomputed ref
    wlanMeas.DemodSetEqualizerTraining(LONG_TRAINING_PPDU); //Using new Equalizer Training Mode

    //Set Demodulator options
    wlanMeas.DemodSetSynchronizationMode(DOT11_FREE_RUN);
    wlanMeas.DemodSetPhaseTracking(true);
    wlanMeas.DemodSetMagTracking(false);

    //Enable Demodulator (enables the demodulator for EVM measurement )
    wlanMeas.DemodEnable(true);

    //Select which Results to compute/plot
    wlanMeas.DemodEnableConstellationResult(true);      //Constellation
    wlanMeas.DemodEnableEvmVsSymbolResult(true);        //EVM Vs. Symbol //average for unit test
    wlanMeas.DemodEnablePilotMagVsSymbolResult(true);   //PilotMag Vs. Symbol
    wlanMeas.DemodEnablePilotPhaseVsSymbolResult(true); //PilotPhase Vs. Symbol
    wlanMeas.DemodEnableChannelMagResponseResult(true); //ChannelMag response
    
    //Start Calculation
    VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW,  simDataM);


    //-- Buffered Calc --- Results --//
    
    //Create Results object
    WlanResults wlanEvm("wlanBuff", Measure);
    wlanEvm.SetDataTimeOut(timeoutDot11);

    FloatM rmsEvmPercent = wlanEvm.DemodGetRmsEvmPercent();
    FloatM rmsEvmDb = wlanEvm.DemodGetRmsEvmDb();
    FloatM peakSymbolEvm = wlanEvm.DemodGetPeakSymbolEvm();
    FloatM peakSymbolEvmDb = wlanEvm.DemodGetPeakSymbolEvmDb();

    FloatM1D evmVsSymbol = wlanEvm.DemodGetEvmVsSymbol(); //EVM Vs. Symbol
    FloatM1D constellation = wlanEvm.DemodGetConstellation(); //Constellation
    FloatM1D pilotMagVsSymbol = wlanEvm.DemodGetPilotMagVsSymbol(); //PilotMag Vs. Symbol
    FloatM1D pilotPhaseVsSymbolResult = wlanEvm.DemodGetPilotPhaseVsSymbol(); //PilotPhase Vs. Symbol
    FloatM1D channelMagResponseResultResult = wlanEvm.DemodGetChannelMagResponse(); //ChannelMag Response
    
    FloatM evmVsSymbolSize = evmVsSymbol.GetSize();
    FloatM constellationSize = constellation.GetSize();
    FloatM pilotMagVsSymbolSize = pilotMagVsSymbol.GetSize();
    FloatM pilotPhaseVsSymbolResultSize = pilotPhaseVsSymbolResult.GetSize();
    FloatM channelMagResponseResultSize = channelMagResponseResultResult.GetSize();

    FloatM evmVsSymbolDotProduct;
    evmVsSymbolDotProduct = VSA.Math.DotProduct(evmVsSymbol, evmVsSymbol);

    FloatM constellationDotProduct;
    constellationDotProduct = VSA.Math.DotProduct(constellation, constellation);

    FloatM pilotMagVsSymbolDotProduct;
    pilotMagVsSymbolDotProduct = VSA.Math.DotProduct(pilotMagVsSymbol, pilotMagVsSymbol);

    FloatM pilotPhaseVsSymbolResultDotProduct;
    pilotPhaseVsSymbolResultDotProduct = VSA.Math.DotProduct(pilotPhaseVsSymbolResult, pilotPhaseVsSymbolResult);

    FloatM channelMagResponseResultSizeDotProduct;
    channelMagResponseResultSizeDotProduct = VSA.Math.DotProduct(channelMagResponseResultResult, channelMagResponseResultResult);
    

    //// Wih Gaussian Noise (0, 100) ////
    const FloatS expectedrmsEvmPercent = 0.56; const FloatS expectedrmsEvmPercentDelta = 0.01;
    const FloatS expectedrmsEvmDb = -44.9564; const FloatS expectedrmsEvmDbDelta = 0.5;
    const FloatS expectedpeakSymbolEvm = 0.57; const FloatS expectedpeakSymbolEvmDelta = 0.01;
    const FloatS expectedpeakSymbolEvmDb = -44.7622; const FloatS expectedpeakSymbolEvmDbDelta = 0.5;

    const FloatS expectedevmVsSymbolSize = 21; const FloatS expectedevmVsSymbolSizeDelta = 0.01; 
    const FloatS expectedconstellationSize = 83664; const FloatS expectedconstellationSizeDelta = 0.01;
    const FloatS expectedpilotMagVsSymbolSize = 21; const FloatS expectedpilotMagVsSymbolSizeDelta = 0.01;
    const FloatS expectedpilotPhaseVsSymbolResultSize = 21; const FloatS expectedpilotPhaseVsSymbolResultSizeDelta = 0.01;
    const FloatS expectedchannelMagResponseResultSize = 3984; const FloatS expectedchannelMagResponseResultSizeDelta = 0.01;

    const FloatS expectedEvmVsSymbolDotProduct = 6.70779; const FloatS evmVsSymbolDotProductDelta = 0.1;
    const FloatS expectedConstellationDotProduct = 20.9885; const FloatS constellationDotProductDelta = 0.1;
    const FloatS expectedPilotMagVsSymbolDotProduct = 21; const FloatS pilotMagVsSymbolDotProductDelta = 0.1;
    const FloatS expectedPilotPhaseVsSymbolResultDotProduct = 0.0242456; const FloatS pilotPhaseVsSymbolResultDotProductDelta = 0.01;
    const FloatS expectedChannelMagResponseResultSizeDotProduct = 25962.3; const FloatS channelMagResponseResultSizeDotProductDelta = 0.1;


    localTMResult |= DLOG.Value(UTL_VOID, rmsEvmPercent, expectedrmsEvmPercent - expectedrmsEvmPercentDelta, expectedrmsEvmPercent + expectedrmsEvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, rmsEvmDb, expectedrmsEvmDb - expectedrmsEvmDbDelta, expectedrmsEvmDb + expectedrmsEvmDbDelta);
    localTMResult |= DLOG.Value(UTL_VOID, peakSymbolEvm, expectedpeakSymbolEvm - expectedpeakSymbolEvmDelta, expectedpeakSymbolEvm + expectedpeakSymbolEvmDelta);
    localTMResult |= DLOG.Value(UTL_VOID, peakSymbolEvmDb, expectedpeakSymbolEvmDb - expectedpeakSymbolEvmDbDelta, expectedpeakSymbolEvmDb + expectedpeakSymbolEvmDbDelta);

    localTMResult |= DLOG.Value(UTL_VOID, evmVsSymbolSize, expectedevmVsSymbolSize - expectedevmVsSymbolSizeDelta, expectedevmVsSymbolSize + expectedevmVsSymbolSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, constellationSize, expectedconstellationSize - expectedconstellationSizeDelta, expectedconstellationSize + expectedconstellationSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotMagVsSymbolSize, expectedpilotMagVsSymbolSize - expectedpilotMagVsSymbolSizeDelta, expectedpilotMagVsSymbolSize + expectedpilotMagVsSymbolSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotPhaseVsSymbolResultSize, expectedpilotPhaseVsSymbolResultSize - expectedpilotPhaseVsSymbolResultSizeDelta, expectedpilotPhaseVsSymbolResultSize + expectedpilotPhaseVsSymbolResultSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, channelMagResponseResultSize, expectedchannelMagResponseResultSize - expectedchannelMagResponseResultSizeDelta, expectedchannelMagResponseResultSize + expectedchannelMagResponseResultSizeDelta);

    localTMResult |= DLOG.Value(UTL_VOID, evmVsSymbolDotProduct, expectedEvmVsSymbolDotProduct - evmVsSymbolDotProductDelta, expectedEvmVsSymbolDotProduct + evmVsSymbolDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, constellationDotProduct, expectedConstellationDotProduct - constellationDotProductDelta, expectedConstellationDotProduct + constellationDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotMagVsSymbolDotProduct, expectedPilotMagVsSymbolDotProduct - pilotMagVsSymbolDotProductDelta, expectedPilotMagVsSymbolDotProduct + pilotMagVsSymbolDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotPhaseVsSymbolResultDotProduct, expectedPilotPhaseVsSymbolResultDotProduct - pilotPhaseVsSymbolResultDotProductDelta, expectedPilotPhaseVsSymbolResultDotProduct + pilotPhaseVsSymbolResultDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, channelMagResponseResultSizeDotProduct, expectedChannelMagResponseResultSizeDotProduct - channelMagResponseResultSizeDotProductDelta, expectedChannelMagResponseResultSizeDotProduct + channelMagResponseResultSizeDotProductDelta);

    if (localTMResult == TM_FAIL)
    {
        std::cout << "Expected rmsEvmPercent: "     << expectedrmsEvmPercent    << " Result "<<  rmsEvmPercent       << std::endl;
        std::cout << "Expected rmsEvmDb: "          << expectedrmsEvmDb         << " Result "<<  rmsEvmDb            << std::endl;
        std::cout << "Expected peakSymbolEvm: "     << expectedpeakSymbolEvm    << " Result "<<  peakSymbolEvm       << std::endl;
        std::cout << "Expected peakSymbolEvmDb: "   << expectedpeakSymbolEvmDb  << " Result "<<  peakSymbolEvmDb     << std::endl;

        std::cout << "Expected evmVsSymbol size: "                << expectedevmVsSymbolSize                 << " Result " << evmVsSymbolSize                  << std::endl;
        std::cout << "Expected constellation size: "              << expectedconstellationSize               << " Result " << constellationSize                << std::endl;
        std::cout << "Expected pilotMagVsSymbol size: "           << expectedpilotMagVsSymbolSize            << " Result " << pilotMagVsSymbolSize             << std::endl;
        std::cout << "Expected pilotPhaseVsSymbolResult size: "   << expectedpilotPhaseVsSymbolResultSize    << " Result " << pilotPhaseVsSymbolResultSize     << std::endl;
        std::cout << "Expected channelMagResponseResult size: "   << expectedchannelMagResponseResultSize    << " Result " << channelMagResponseResultSize     << std::endl;

        std::cout << "Expected evmVsSymbolDotProduct: "                  << expectedEvmVsSymbolDotProduct                    << " Result " << evmVsSymbolDotProduct                   << std::endl;
        std::cout << "Expected constellationDotProduct: "                << expectedConstellationDotProduct                  << " Result " << constellationDotProduct                 << std::endl;
        std::cout << "Expected pilotMagVsSymbolDotProduct: "             << expectedPilotMagVsSymbolDotProduct               << " Result " << pilotMagVsSymbolDotProduct              << std::endl;
        std::cout << "Expected pilotPhaseVsSymbolResultDotProduct: "     << expectedPilotPhaseVsSymbolResultDotProduct       << " Result " << pilotPhaseVsSymbolResultDotProduct      << std::endl;
        std::cout << "Expected channelMagResponseResultSizeDotProduct: " << expectedChannelMagResponseResultSizeDotProduct   << " Result " << channelMagResponseResultSizeDotProduct  << std::endl;

        std::cout<<"bufferedCalcWlan using Precomputed Ref Result " << localTMResult << std::endl;
    }

    return(localTMResult);
}

TMResultM bufferedCalcWlanClearCals()
{
    TMResultM  localTMResult(TM_PASS);

    StringS fileName = "./waveforms/dot11be_ehtbeta_mcs13_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref250MHz_seed1_339.2us_339.2us_cp40.urf"; //160MHz
    
    StringS TestName = "test";
    FloatS rbw = 100e3;

    FloatM1D simDataM;
    Dot11AxWaveformData wave;
    wave.LoadFromFile("wave", fileName);
    
    //Simulated unit tests only//
    VSA.Math.InterleaveComplex(wave.iArray, wave.qArray, simDataM);
    Channelizer chan(wave.bbSampleRate, true);
    IntS chanNum = chan.AddChannel(0, wave.refSampleRate, wave.refSampleRate);
    chan.Channelize(simDataM);
    chan.RetrieveTimeDomain(chanNum, simDataM);
    
    //// -- Adding noise -- ////
    UnsignedS seed = 42;
    FloatS sigma = 0.001;
    FloatS1D whiteNoise (simDataM.GetSize());
    UnsignedS noiseSize = whiteNoise.GetSize(); 
    FloatS uniform1, uniform2, gauss, powr;
    srand((UnsignedS)seed);
    double *start, *end;
    whiteNoise.GetPointers(start,end);
    for(unsigned index=0; index< noiseSize; index++)
    {
        do 
        {
            uniform1 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform2 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform1 -= 1.0;
            uniform2 -= 1.0;
            powr = uniform1*uniform1 + uniform2*uniform2;
        } while (powr>=1.0);
       powr = MATH.Sqrt((-2.0*MATH.Ln(FloatS(powr)))/FloatS(powr));
       gauss = uniform1*powr;
       start[index] = gauss*sigma;
    }
    VSA.Math.NormalizeToPeak(simDataM);
    simDataM = simDataM + whiteNoise;
    //// --- -- ////

    // //-- Source Setup --//     
    FloatS frequency(5e9);
    FloatS level(0.0);
    
    //-- Measure Setup --//
    PinM Measure("RfMeasure"); //defined in the AdapterBoard 
    FloatS measSampleRate      = wave.bbSampleRate; 
    FloatS period              = wave.bbSamples/wave.bbSampleRate;
    FloatS samples;
    if(true) { samples = simDataM.GetSize()/2; }
    else { samples = MATH.Round(period*measSampleRate); }

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));
    
    StringS setup("rfSetup");
    RF.DefineSetup(setup, Measure, RF_MEASURE);
    RF.ResolveSetup(setup);
    RF.SelectSetup(setup);
    
    RF.SetDigitizer(Measure, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                                RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);
                                
    RF.SetMeasureUser(Measure, RF_SCALAR, level, frequency, LOOffset, RF_FILTER_LOW_PASS,
                          1e9, 400e6, RF_PERFORMANCE_HIGH_SNR);
    RF.Prepare();
    

    //-- Buffered Calc --- Demodulator --//
    VSA.HW.ClearCalcs();

    //Create demodulator Calc object
    WlanCalc wlanMeas("wlanBuff", Measure);

    //Setup waveform parameters
    wlanMeas.SignalSetSampleRate(measSampleRate);
    wlanMeas.SignalDescribeFromWaveform(wave);
    wlanMeas.DemodLoadReferenceData(wave, true); //using precomputed ref

    //Set Demodulator options
    wlanMeas.DemodSetSynchronizationMode(DOT11_FREE_RUN);
    wlanMeas.DemodSetPhaseTracking(true);
    wlanMeas.DemodSetMagTracking(false);

    //Enable Demodulator (enables the demodulator for EVM measurement )
    wlanMeas.DemodEnable(true);

    //Select which Results to compute/plot
    wlanMeas.DemodEnableConstellationResult(true);      //Constellation
    wlanMeas.DemodEnableEvmVsSymbolResult(true);        //EVM Vs. Symbol //average for unit test
    wlanMeas.DemodEnablePilotMagVsSymbolResult(true);   //PilotMag Vs. Symbol
    wlanMeas.DemodEnablePilotPhaseVsSymbolResult(true); //PilotPhase Vs. Symbol
    wlanMeas.DemodEnableChannelMagResponseResult(true); //ChannelMag response
    
    //Start Calculation
    VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW,  simDataM);

    /* After setting up a measurement with each calc, running the measurement, we try to call the new api(ClearCalcsResults) before reading the results. 
       Although, this wouldn't be the expected sequence of execution, we need to make sure that doing it won't cause any crashes. 
       Trying to read the result after clearing all results may give a timeout error, which needs to be verified. 
    */
    VSA.HW.ClearCalcsResults();

    //-- Buffered Calc --- Results --//
    
    //Create Results object
    WlanResults wlanEvm("wlanBuff", Measure);
    wlanEvm.SetDataTimeOut(1);

    NEGATIVE(wlanEvm.DemodGetRmsEvmPercent());

    return(localTMResult);
}

TMResultM bufferedCalcWlanWaveformWithMeasurementOffsetAndFiltering()
{
    TMResultM  localTMResult(TM_PASS);
    
    StringS TestName = "test";

    StringS fileNameMeasured = "./waveforms/dot11be_mcs13_bw320MHz_ltf4x_gi0p8_260us_14sym_ref960MHz_1ehtsig_fromCustomer.bin";
    StringS fileNameRef      = "./waveforms/dot11be_mcs13_bw320MHz_ltf4x_gi0p8_260us_14sym_ref960MHz_1ehtsig_REF_fromCustomer.bin";

    FloatS measSampleRate = 960e6;

    FloatS1D simDataMeasured;
    FloatS1D simDataRef;
    simDataMeasured.Resize(234240*2);
    simDataRef.Resize(234240*2);
    VSA.Math.GetFloatArray(fileNameMeasured, simDataMeasured);
    VSA.Math.GetFloatArray(fileNameRef, simDataRef);
    FloatM1D simDataM(simDataMeasured);
    FloatM1D simDataRefM(simDataRef);
    
    //// -- Adding noise -- ////
    UnsignedS seed = 42;
    FloatS sigma = 0.001;
    FloatS1D whiteNoise (simDataM.GetSize());
    UnsignedS noiseSize = whiteNoise.GetSize(); 
    FloatS uniform1, uniform2, gauss, powr;
    srand((UnsignedS)seed);
    double *start, *end;
    whiteNoise.GetPointers(start,end);
    for(unsigned index=0; index< noiseSize; index++)
    {
        do 
        {
            uniform1 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform2 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform1 -= 1.0;
            uniform2 -= 1.0;
            powr = uniform1*uniform1 + uniform2*uniform2;
        } while (powr>=1.0);
       powr = MATH.Sqrt((-2.0*MATH.Ln(FloatS(powr)))/FloatS(powr));
       gauss = uniform1*powr;
       start[index] = gauss*sigma;
    }
    VSA.Math.NormalizeToPeak(simDataM);
    simDataM = simDataM + whiteNoise;
    //// --- -- ////

    IntS samples = simDataM.GetSize()/2;
    

    //Source Setup  
    FloatS frequency(5e9);
    FloatS level(0.0);

    //Measure Setup
    PinM Measure("RfMeasure");

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));
    
    StringS setup("rfSetup");
    RF.DefineSetup(setup, Measure, RF_MEASURE);
    RF.ResolveSetup(setup);
    RF.SelectSetup(setup);
    
    RF.SetDigitizer(Measure, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                                RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);
                                
    RF.SetMeasureUser(Measure, RF_SCALAR, level, frequency, LOOffset, RF_FILTER_LOW_PASS,
                          1e9, 400e6, RF_PERFORMANCE_HIGH_SNR);
    RF.Prepare();
    RF.StartMeasure(Measure);
    RF.Wait(Measure);

    //        Buffered Calc --- Demodulator      //
    VSA.HW.ClearCalcs();

    //Create demodulator Calc object
    WlanCalc wlanMeas("wlanBuff", Measure);

    //Setup waveform parameters
    wlanMeas.SignalSetSampleRate(measSampleRate);
    wlanMeas.SignalSetDataCyclicPrefix(CP_1_16TH);
    wlanMeas.SignalSetPpduFormat(EHT_BETA2);
    wlanMeas.SignalSetLtfLegnth(HE_LTF_4X);
    wlanMeas.SignalSetBandwidth(BW_320);
    wlanMeas.DemodLoadReferenceData(simDataRefM, measSampleRate, true);

    //Set Demodulator options
    wlanMeas.DemodSetSynchronizationMode(DOT11_FREE_RUN);
    wlanMeas.DemodSetPhaseTracking(true);
    wlanMeas.DemodSetMagTracking(false);

    //Enable Demodulator (enables the demodulator for EVM measurement )
    wlanMeas.DemodEnable(true);

    //Select which Results to compute/plot
    wlanMeas.DemodEnableConstellationResult(true);      //Constellation
    wlanMeas.DemodEnableEvmVsSymbolResult(true);        //EVM Vs. Symbol //average for unit test
    wlanMeas.DemodEnablePilotMagVsSymbolResult(true);   //PilotMag Vs. Symbol
    wlanMeas.DemodEnablePilotPhaseVsSymbolResult(true); //PilotPhase Vs. Symbol
    wlanMeas.DemodEnableChannelMagResponseResult(true); //ChannelMag response
    
    //Start Calculation
    VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW,  simDataM);


    //-- Buffered Calc --- Results --//
    
    //Create Results object
    WlanResults wlanEvm("wlanBuff", Measure);
    wlanEvm.SetDataTimeOut(timeoutDot11);

    FloatM rmsEvmPercent = wlanEvm.DemodGetRmsEvmPercent();
    FloatM rmsEvmDb = wlanEvm.DemodGetRmsEvmDb();
    FloatM peakSymbolEvm = wlanEvm.DemodGetPeakSymbolEvm();
    FloatM peakSymbolEvmDb = wlanEvm.DemodGetPeakSymbolEvmDb();

    FloatM1D evmVsSymbol = wlanEvm.DemodGetEvmVsSymbol(); //EVM Vs. Symbol
    FloatM1D constellation = wlanEvm.DemodGetConstellation(); //Constellation
    FloatM1D pilotMagVsSymbol = wlanEvm.DemodGetPilotMagVsSymbol(); //PilotMag Vs. Symbol
    FloatM1D pilotPhaseVsSymbolResult = wlanEvm.DemodGetPilotPhaseVsSymbol(); //PilotPhase Vs. Symbol
    FloatM1D channelMagResponseResultResult = wlanEvm.DemodGetChannelMagResponse(); //ChannelMag Response
    
    FloatM evmVsSymbolSize = evmVsSymbol.GetSize();
    FloatM constellationSize = constellation.GetSize();
    FloatM pilotMagVsSymbolSize = pilotMagVsSymbol.GetSize();
    FloatM pilotPhaseVsSymbolResultSize = pilotPhaseVsSymbolResult.GetSize();
    FloatM channelMagResponseResultSize = channelMagResponseResultResult.GetSize();

    FloatM evmVsSymbolDotProduct;
    evmVsSymbolDotProduct = VSA.Math.DotProduct(evmVsSymbol, evmVsSymbol);

    FloatM constellationDotProduct;
    constellationDotProduct = VSA.Math.DotProduct(constellation, constellation);

    FloatM pilotMagVsSymbolDotProduct;
    pilotMagVsSymbolDotProduct = VSA.Math.DotProduct(pilotMagVsSymbol, pilotMagVsSymbol);

    FloatM pilotPhaseVsSymbolResultDotProduct;
    pilotPhaseVsSymbolResultDotProduct = VSA.Math.DotProduct(pilotPhaseVsSymbolResult, pilotPhaseVsSymbolResult);

    FloatM channelMagResponseResultSizeDotProduct;
    channelMagResponseResultSizeDotProduct = VSA.Math.DotProduct(channelMagResponseResultResult, channelMagResponseResultResult);
    

    //// Wih Gaussian Noise (0, 100) ////
    const FloatS expectedrmsEvmPercent = 0.34; const FloatS expectedrmsEvmPercentDelta = 0.01;
    const FloatS expectedrmsEvmDb = -49.3488; const FloatS expectedrmsEvmDbDelta = 0.5;
    const FloatS expectedpeakSymbolEvm = 0.345314; const FloatS expectedpeakSymbolEvmDelta = 0.01;
    const FloatS expectedpeakSymbolEvmDb = -49.2357; const FloatS expectedpeakSymbolEvmDbDelta = 0.5;
    //const FloatS expectedpeakSymbolEvmLoc = 0; const FloatS expectedpeakSymbolEvmLocDelta = 21;

    const FloatS expectedevmVsSymbolSize = 14; const FloatS expectedevmVsSymbolSizeDelta = 0.01; 
    const FloatS expectedconstellationSize = 111552; const FloatS expectedconstellationSizeDelta = 0.01;
    const FloatS expectedpilotMagVsSymbolSize = 14; const FloatS expectedpilotMagVsSymbolSizeDelta = 0.01;
    const FloatS expectedpilotPhaseVsSymbolResultSize = 14; const FloatS expectedpilotPhaseVsSymbolResultSizeDelta = 0.01;
    const FloatS expectedchannelMagResponseResultSize = 7968; const FloatS expectedchannelMagResponseResultSizeDelta = 0.01;

    const FloatS expectedEvmVsSymbolDotProduct = 1.62648; const FloatS evmVsSymbolDotProductDelta = 0.1;
    const FloatS expectedConstellationDotProduct = 0.784279; const FloatS constellationDotProductDelta = 0.1;
    const FloatS expectedPilotMagVsSymbolDotProduct = 14; const FloatS pilotMagVsSymbolDotProductDelta = 0.1;
    const FloatS expectedPilotPhaseVsSymbolResultDotProduct = 0.00401708; const FloatS pilotPhaseVsSymbolResultDotProductDelta = 0.01;
    const FloatS expectedChannelMagResponseResultSizeDotProduct = 3085.48; const FloatS channelMagResponseResultSizeDotProductDelta = 0.1;


    localTMResult |= DLOG.Value(UTL_VOID, rmsEvmPercent, expectedrmsEvmPercent - expectedrmsEvmPercentDelta, expectedrmsEvmPercent + expectedrmsEvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, rmsEvmDb, expectedrmsEvmDb - expectedrmsEvmDbDelta, expectedrmsEvmDb + expectedrmsEvmDbDelta);
    localTMResult |= DLOG.Value(UTL_VOID, peakSymbolEvm, expectedpeakSymbolEvm - expectedpeakSymbolEvmDelta, expectedpeakSymbolEvm + expectedpeakSymbolEvmDelta);
    localTMResult |= DLOG.Value(UTL_VOID, peakSymbolEvmDb, expectedpeakSymbolEvmDb - expectedpeakSymbolEvmDbDelta, expectedpeakSymbolEvmDb + expectedpeakSymbolEvmDbDelta);

    localTMResult |= DLOG.Value(UTL_VOID, evmVsSymbolSize, expectedevmVsSymbolSize - expectedevmVsSymbolSizeDelta, expectedevmVsSymbolSize + expectedevmVsSymbolSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, constellationSize, expectedconstellationSize - expectedconstellationSizeDelta, expectedconstellationSize + expectedconstellationSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotMagVsSymbolSize, expectedpilotMagVsSymbolSize - expectedpilotMagVsSymbolSizeDelta, expectedpilotMagVsSymbolSize + expectedpilotMagVsSymbolSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotPhaseVsSymbolResultSize, expectedpilotPhaseVsSymbolResultSize - expectedpilotPhaseVsSymbolResultSizeDelta, expectedpilotPhaseVsSymbolResultSize + expectedpilotPhaseVsSymbolResultSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, channelMagResponseResultSize, expectedchannelMagResponseResultSize - expectedchannelMagResponseResultSizeDelta, expectedchannelMagResponseResultSize + expectedchannelMagResponseResultSizeDelta);

    localTMResult |= DLOG.Value(UTL_VOID, evmVsSymbolDotProduct, expectedEvmVsSymbolDotProduct - evmVsSymbolDotProductDelta, expectedEvmVsSymbolDotProduct + evmVsSymbolDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, constellationDotProduct, expectedConstellationDotProduct - constellationDotProductDelta, expectedConstellationDotProduct + constellationDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotMagVsSymbolDotProduct, expectedPilotMagVsSymbolDotProduct - pilotMagVsSymbolDotProductDelta, expectedPilotMagVsSymbolDotProduct + pilotMagVsSymbolDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotPhaseVsSymbolResultDotProduct, expectedPilotPhaseVsSymbolResultDotProduct - pilotPhaseVsSymbolResultDotProductDelta, expectedPilotPhaseVsSymbolResultDotProduct + pilotPhaseVsSymbolResultDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, channelMagResponseResultSizeDotProduct, expectedChannelMagResponseResultSizeDotProduct - channelMagResponseResultSizeDotProductDelta, expectedChannelMagResponseResultSizeDotProduct + channelMagResponseResultSizeDotProductDelta);

    if (localTMResult == TM_FAIL)
    {
        std::cout << "Expected rmsEvmPercent: "     << expectedrmsEvmPercent    << " Result "<<  rmsEvmPercent       << std::endl;
        std::cout << "Expected rmsEvmDb: "          << expectedrmsEvmDb         << " Result "<<  rmsEvmDb            << std::endl;
        std::cout << "Expected peakSymbolEvm: "     << expectedpeakSymbolEvm    << " Result "<<  peakSymbolEvm       << std::endl;
        std::cout << "Expected peakSymbolEvmDb: "   << expectedpeakSymbolEvmDb  << " Result "<<  peakSymbolEvmDb     << std::endl;

        std::cout << "Expected evmVsSymbol size: "                << expectedevmVsSymbolSize                 << " Result " << evmVsSymbolSize                  << std::endl;
        std::cout << "Expected constellation size: "              << expectedconstellationSize               << " Result " << constellationSize                << std::endl;
        std::cout << "Expected pilotMagVsSymbol size: "           << expectedpilotMagVsSymbolSize            << " Result " << pilotMagVsSymbolSize             << std::endl;
        std::cout << "Expected pilotPhaseVsSymbolResult size: "   << expectedpilotPhaseVsSymbolResultSize    << " Result " << pilotPhaseVsSymbolResultSize     << std::endl;
        std::cout << "Expected channelMagResponseResult size: "   << expectedchannelMagResponseResultSize    << " Result " << channelMagResponseResultSize     << std::endl;

        std::cout << "Expected evmVsSymbolDotProduct: "                  << expectedEvmVsSymbolDotProduct                    << " Result " << evmVsSymbolDotProduct                   << std::endl;
        std::cout << "Expected constellationDotProduct: "                << expectedConstellationDotProduct                  << " Result " << constellationDotProduct                 << std::endl;
        std::cout << "Expected pilotMagVsSymbolDotProduct: "             << expectedPilotMagVsSymbolDotProduct               << " Result " << pilotMagVsSymbolDotProduct              << std::endl;
        std::cout << "Expected pilotPhaseVsSymbolResultDotProduct: "     << expectedPilotPhaseVsSymbolResultDotProduct       << " Result " << pilotPhaseVsSymbolResultDotProduct      << std::endl;
        std::cout << "Expected channelMagResponseResultSizeDotProduct: " << expectedChannelMagResponseResultSizeDotProduct   << " Result " << channelMagResponseResultSizeDotProduct  << std::endl;

        std::cout<<"bufferedCalcWlan using Precomputed Ref Result " << localTMResult << std::endl;
    }

    return(localTMResult);
}


TMResultM bufferedCalcWlanEhtBeta3()
{
    TMResultM  localTMResult(TM_PASS);

    StringS fileName = "./waveforms/be320m13g1w32_260us_14sym_config_MCS0_stripped_960MHz.bin";
    StringS TestName = "test";

    FloatS1D simDataMeasured;
    simDataMeasured.Resize(249600*2);
    VSA.Math.GetFloatArray(fileName, simDataMeasured);
    FloatS refSampleRate = 960e6;
    FloatM1D simDataM(simDataMeasured);
    IntS samples = simDataMeasured.GetSize()/2;
    FloatS measSampleRate = refSampleRate;
    
    //// -- Adding noise -- ////
    UnsignedS seed = 42;
    FloatS sigma = 0.001;
    FloatS1D whiteNoise (simDataM.GetSize());
    UnsignedS noiseSize = whiteNoise.GetSize(); 
    FloatS uniform1, uniform2, gauss, powr;
    srand((UnsignedS)seed);
    double *start, *end;
    whiteNoise.GetPointers(start,end);
    for(unsigned index=0; index< noiseSize; index++)
    {
        do 
        {
            uniform1 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform2 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform1 -= 1.0;
            uniform2 -= 1.0;
            powr = uniform1*uniform1 + uniform2*uniform2;
        } while (powr>=1.0);
       powr = MATH.Sqrt((-2.0*MATH.Ln(FloatS(powr)))/FloatS(powr));
       gauss = uniform1*powr;
       start[index] = gauss*sigma;
    }
    VSA.Math.NormalizeToPeak(simDataM);
    simDataM = simDataM + whiteNoise;
    //// --- -- ////

    // //-- Source Setup --//     
    FloatS frequency(5e9);
    FloatS level(0.0);
    
    //-- Measure Setup --//
    PinM Measure("RfMeasure"); //defined in the AdapterBoard 

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));
    
    StringS setup("rfSetup");
    RF.DefineSetup(setup, Measure, RF_MEASURE);
    RF.ResolveSetup(setup);
    RF.SelectSetup(setup);
    
    RF.SetDigitizer(Measure, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                                RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);
                                
    RF.SetMeasureUser(Measure, RF_SCALAR, level, frequency, LOOffset, RF_FILTER_LOW_PASS,
                          1e9, 400e6, RF_PERFORMANCE_HIGH_SNR);
    RF.Prepare();
    

    //-- Buffered Calc --- Demodulator --//
    VSA.HW.ClearCalcs();

    //Create demodulator Calc object
    WlanCalc wlanMeas("wlanBuff", Measure);

    //Setup waveform parameters
    wlanMeas.SignalSetSampleRate(measSampleRate);
    wlanMeas.SignalSetDataCyclicPrefix(CP_1_16TH);
    wlanMeas.SignalSetPpduFormat(EHT_BETA3);
    wlanMeas.SignalSetLtfLegnth(HE_LTF_4X);
    wlanMeas.SignalSetBandwidth(BW_320);
    wlanMeas.DemodLoadReferenceData(simDataM, refSampleRate, true); //using precomputed ref
    wlanMeas.DemodSetEqualizerTraining(LONG_TRAINING_PPDU); //Using new Equalizer Training Mode

    //Set Demodulator options
    wlanMeas.DemodSetSynchronizationMode(DOT11_FREE_RUN);
    wlanMeas.DemodSetPhaseTracking(true);
    wlanMeas.DemodSetMagTracking(false);

    //Enable Demodulator (enables the demodulator for EVM measurement )
    wlanMeas.DemodEnable(true);

    //Select which Results to compute/plot
    wlanMeas.DemodEnableConstellationResult(true);      //Constellation
    wlanMeas.DemodEnableEvmVsSymbolResult(true);        //EVM Vs. Symbol //average for unit test
    wlanMeas.DemodEnablePilotMagVsSymbolResult(true);   //PilotMag Vs. Symbol
    wlanMeas.DemodEnablePilotPhaseVsSymbolResult(true); //PilotPhase Vs. Symbol
    wlanMeas.DemodEnableChannelMagResponseResult(true); //ChannelMag response
    
    //Start Calculation
    VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW,  simDataM);


    //-- Buffered Calc --- Results --//
    
    //Create Results object
    WlanResults wlanEvm("wlanBuff", Measure);
    wlanEvm.SetDataTimeOut(timeoutDot11);

    FloatM rmsEvmPercent = wlanEvm.DemodGetRmsEvmPercent();
    FloatM rmsEvmDb = wlanEvm.DemodGetRmsEvmDb();
    FloatM peakSymbolEvm = wlanEvm.DemodGetPeakSymbolEvm();
    FloatM peakSymbolEvmDb = wlanEvm.DemodGetPeakSymbolEvmDb();

    FloatM1D evmVsSymbol = wlanEvm.DemodGetEvmVsSymbol(); //EVM Vs. Symbol
    FloatM1D constellation = wlanEvm.DemodGetConstellation(); //Constellation
    FloatM1D pilotMagVsSymbol = wlanEvm.DemodGetPilotMagVsSymbol(); //PilotMag Vs. Symbol
    FloatM1D pilotPhaseVsSymbolResult = wlanEvm.DemodGetPilotPhaseVsSymbol(); //PilotPhase Vs. Symbol
    FloatM1D channelMagResponseResultResult = wlanEvm.DemodGetChannelMagResponse(); //ChannelMag Response
    
    FloatM evmVsSymbolSize = evmVsSymbol.GetSize();
    FloatM constellationSize = constellation.GetSize();
    FloatM pilotMagVsSymbolSize = pilotMagVsSymbol.GetSize();
    FloatM pilotPhaseVsSymbolResultSize = pilotPhaseVsSymbolResult.GetSize();
    FloatM channelMagResponseResultSize = channelMagResponseResultResult.GetSize();

    FloatM evmVsSymbolDotProduct;
    evmVsSymbolDotProduct = VSA.Math.DotProduct(evmVsSymbol, evmVsSymbol);

    FloatM constellationDotProduct;
    constellationDotProduct = VSA.Math.DotProduct(constellation, constellation);

    FloatM pilotMagVsSymbolDotProduct;
    pilotMagVsSymbolDotProduct = VSA.Math.DotProduct(pilotMagVsSymbol, pilotMagVsSymbol);

    FloatM pilotPhaseVsSymbolResultDotProduct;
    pilotPhaseVsSymbolResultDotProduct = VSA.Math.DotProduct(pilotPhaseVsSymbolResult, pilotPhaseVsSymbolResult);

    FloatM channelMagResponseResultSizeDotProduct;
    channelMagResponseResultSizeDotProduct = VSA.Math.DotProduct(channelMagResponseResultResult, channelMagResponseResultResult);
    

    //// Wih Gaussian Noise (0, 100) ////
    const FloatS expectedrmsEvmPercent = 0.0956705; const FloatS expectedrmsEvmPercentDelta = 0.01;
    const FloatS expectedrmsEvmDb = -60.3844; const FloatS expectedrmsEvmDbDelta = 0.5;
    const FloatS expectedpeakSymbolEvm = 0.102254; const FloatS expectedpeakSymbolEvmDelta = 0.01;
    const FloatS expectedpeakSymbolEvmDb = -59.8064; const FloatS expectedpeakSymbolEvmDbDelta = 0.5;

    const FloatS expectedevmVsSymbolSize = 14; const FloatS expectedevmVsSymbolSizeDelta = 0.01; 
    const FloatS expectedconstellationSize = 111552; const FloatS expectedconstellationSizeDelta = 0.01;
    const FloatS expectedpilotMagVsSymbolSize = 14; const FloatS expectedpilotMagVsSymbolSizeDelta = 0.01;
    const FloatS expectedpilotPhaseVsSymbolResultSize = 14; const FloatS expectedpilotPhaseVsSymbolResultSizeDelta = 0.01;
    const FloatS expectedchannelMagResponseResultSize = 7968; const FloatS expectedchannelMagResponseResultSizeDelta = 0.01;

    const FloatS expectedEvmVsSymbolDotProduct = 0.12814; const FloatS evmVsSymbolDotProductDelta = 0.1;
    const FloatS expectedConstellationDotProduct = 0.674917; const FloatS constellationDotProductDelta = 0.1;
    const FloatS expectedPilotMagVsSymbolDotProduct = 14; const FloatS pilotMagVsSymbolDotProductDelta = 0.1;
    const FloatS expectedPilotPhaseVsSymbolResultDotProduct = 0.000376081; const FloatS pilotPhaseVsSymbolResultDotProductDelta = 0.01;
    const FloatS expectedChannelMagResponseResultSizeDotProduct = 3983.93; const FloatS channelMagResponseResultSizeDotProductDelta = 0.1;


    localTMResult |= DLOG.Value(UTL_VOID, rmsEvmPercent, expectedrmsEvmPercent - expectedrmsEvmPercentDelta, expectedrmsEvmPercent + expectedrmsEvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, rmsEvmDb, expectedrmsEvmDb - expectedrmsEvmDbDelta, expectedrmsEvmDb + expectedrmsEvmDbDelta);
    localTMResult |= DLOG.Value(UTL_VOID, peakSymbolEvm, expectedpeakSymbolEvm - expectedpeakSymbolEvmDelta, expectedpeakSymbolEvm + expectedpeakSymbolEvmDelta);
    localTMResult |= DLOG.Value(UTL_VOID, peakSymbolEvmDb, expectedpeakSymbolEvmDb - expectedpeakSymbolEvmDbDelta, expectedpeakSymbolEvmDb + expectedpeakSymbolEvmDbDelta);

    localTMResult |= DLOG.Value(UTL_VOID, evmVsSymbolSize, expectedevmVsSymbolSize - expectedevmVsSymbolSizeDelta, expectedevmVsSymbolSize + expectedevmVsSymbolSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, constellationSize, expectedconstellationSize - expectedconstellationSizeDelta, expectedconstellationSize + expectedconstellationSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotMagVsSymbolSize, expectedpilotMagVsSymbolSize - expectedpilotMagVsSymbolSizeDelta, expectedpilotMagVsSymbolSize + expectedpilotMagVsSymbolSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotPhaseVsSymbolResultSize, expectedpilotPhaseVsSymbolResultSize - expectedpilotPhaseVsSymbolResultSizeDelta, expectedpilotPhaseVsSymbolResultSize + expectedpilotPhaseVsSymbolResultSizeDelta);
    localTMResult |= DLOG.Value(UTL_VOID, channelMagResponseResultSize, expectedchannelMagResponseResultSize - expectedchannelMagResponseResultSizeDelta, expectedchannelMagResponseResultSize + expectedchannelMagResponseResultSizeDelta);

    localTMResult |= DLOG.Value(UTL_VOID, evmVsSymbolDotProduct, expectedEvmVsSymbolDotProduct - evmVsSymbolDotProductDelta, expectedEvmVsSymbolDotProduct + evmVsSymbolDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, constellationDotProduct, expectedConstellationDotProduct - constellationDotProductDelta, expectedConstellationDotProduct + constellationDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotMagVsSymbolDotProduct, expectedPilotMagVsSymbolDotProduct - pilotMagVsSymbolDotProductDelta, expectedPilotMagVsSymbolDotProduct + pilotMagVsSymbolDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, pilotPhaseVsSymbolResultDotProduct, expectedPilotPhaseVsSymbolResultDotProduct - pilotPhaseVsSymbolResultDotProductDelta, expectedPilotPhaseVsSymbolResultDotProduct + pilotPhaseVsSymbolResultDotProductDelta);
    localTMResult |= DLOG.Value(UTL_VOID, channelMagResponseResultSizeDotProduct, expectedChannelMagResponseResultSizeDotProduct - channelMagResponseResultSizeDotProductDelta, expectedChannelMagResponseResultSizeDotProduct + channelMagResponseResultSizeDotProductDelta);

    if (localTMResult == TM_FAIL)
    {
        std::cout << "Expected rmsEvmPercent: "     << expectedrmsEvmPercent    << " Result "<<  rmsEvmPercent       << std::endl;
        std::cout << "Expected rmsEvmDb: "          << expectedrmsEvmDb         << " Result "<<  rmsEvmDb            << std::endl;
        std::cout << "Expected peakSymbolEvm: "     << expectedpeakSymbolEvm    << " Result "<<  peakSymbolEvm       << std::endl;
        std::cout << "Expected peakSymbolEvmDb: "   << expectedpeakSymbolEvmDb  << " Result "<<  peakSymbolEvmDb     << std::endl;

        std::cout << "Expected evmVsSymbol size: "                << expectedevmVsSymbolSize                 << " Result " << evmVsSymbolSize                  << std::endl;
        std::cout << "Expected constellation size: "              << expectedconstellationSize               << " Result " << constellationSize                << std::endl;
        std::cout << "Expected pilotMagVsSymbol size: "           << expectedpilotMagVsSymbolSize            << " Result " << pilotMagVsSymbolSize             << std::endl;
        std::cout << "Expected pilotPhaseVsSymbolResult size: "   << expectedpilotPhaseVsSymbolResultSize    << " Result " << pilotPhaseVsSymbolResultSize     << std::endl;
        std::cout << "Expected channelMagResponseResult size: "   << expectedchannelMagResponseResultSize    << " Result " << channelMagResponseResultSize     << std::endl;

        std::cout << "Expected evmVsSymbolDotProduct: "                  << expectedEvmVsSymbolDotProduct                    << " Result " << evmVsSymbolDotProduct                   << std::endl;
        std::cout << "Expected constellationDotProduct: "                << expectedConstellationDotProduct                  << " Result " << constellationDotProduct                 << std::endl;
        std::cout << "Expected pilotMagVsSymbolDotProduct: "             << expectedPilotMagVsSymbolDotProduct               << " Result " << pilotMagVsSymbolDotProduct              << std::endl;
        std::cout << "Expected pilotPhaseVsSymbolResultDotProduct: "     << expectedPilotPhaseVsSymbolResultDotProduct       << " Result " << pilotPhaseVsSymbolResultDotProduct      << std::endl;
        std::cout << "Expected channelMagResponseResultSizeDotProduct: " << expectedChannelMagResponseResultSizeDotProduct   << " Result " << channelMagResponseResultSizeDotProduct  << std::endl;

        std::cout<<"bufferedCalcWlan using Precomputed Ref Result " << localTMResult << std::endl;
    }

    return(localTMResult);
}


TMResultM triggeredBurstTimeDelayed()
{
    // This test is meant to cover the wlan demod synchronization branch that checks if r_size < ref_sz under Triggered Burst mode using different measurement and reference waveform sizes. 
    // It loads a valid waveform as a measurement, and iterates over different values of time delays. 
 
    TMResultM  localTMResult(TM_PASS);

    Dot11AxWaveformData wavez;
    wavez.LoadFromFile("zwave", "./waveforms/dot11ax_hesu_mcs11_bw40MHz_ltf2x_gi0p8us_fs80MHz_ref90MHz_seed1_301.6us_600us_cp40.urf");

    FloatM1D capData = wavez.refArray;
    capData.Resize(capData.GetSize());

    Dot11axDemodOptions opts;
    opts.dbg=0;
    opts.synchronizationMode = DOT11_TRIGGERED_BURST;
    OfdmEvmData results;

    const FloatS expectedEvmPercentDelay0 = 0.0; const FloatS expectedEvmPercentDelay0Delta = 0.000001;
    const FloatS expectedEvmPercentAnyDelay = 999.9; const FloatS expectedEvmPercentAnyDelayDelta = 0.000001;
    FloatS expectedEvm = 0;
    FloatS expectedEvmDelta = 0;

    int step = 4096; //64;
    for(int i = 0;i<(capData.GetSize()/2)/step;i++)
    {
        FloatM1D ia, qa;
        VSA.Math.DeInterleaveComplex(capData, ia, qa);
        VSA.Math.TimeDelay(ia, wavez.refSampleRate, (1/wavez.refSampleRate)*i*step);
        VSA.Math.TimeDelay(qa, wavez.refSampleRate, (1/wavez.refSampleRate)*i*step);
        VSA.Math.InterleaveComplex(ia, qa, capData);

        VSA.DOT11.AX.OfdmDemod(capData, wavez, wavez.refSampleRate, opts, results, true);

        if(i == 0)
        {
            expectedEvm = expectedEvmPercentDelay0;
            expectedEvmDelta = expectedEvmPercentDelay0Delta;
        }
        else
        {
            expectedEvm = expectedEvmPercentAnyDelay;
            expectedEvmDelta = expectedEvmPercentAnyDelayDelta;
        }
        
        localTMResult |= DLOG.Value(UTL_VOID, results.evm, expectedEvm - expectedEvmDelta, expectedEvm + expectedEvmDelta);

        if (localTMResult == TM_FAIL)
            std::cout << "Expected rmsEvmPercent: "     << expectedEvm    << " Result "<<  results.evm       << std::endl;
    }

    if (localTMResult == TM_FAIL)
        std::cout<<"triggeredBurstTimeDelayed Result " << localTMResult << std::endl;

    return(localTMResult);

}

TMResultM freeRunTestNumTones()
{
    // This test is meant to cover the wlan demod synchronization branch that checks for num_tones == 0. 
    // It loads a valid waveform as a measurement, but the reference is all zeros. 
    
    TMResultM  localTMResult(TM_PASS);
    
    Dot11AxWaveformData wavez;
    wavez.LoadFromFile("zwave", "./waveforms/dot11ax_hesu_mcs11_bw40MHz_ltf2x_gi0p8us_fs80MHz_ref90MHz_seed1_301.6us_600us_cp40.urf");

    FloatM1D capData = wavez.refArray;
    capData.Resize(capData.GetSize());

    FloatS1D simDataRef (capData.GetSize(), 0);
    FloatM1D simDataRefM(simDataRef);

    Dot11axDemodOptions opts;
    opts.dbg=0;
    opts.synchronizationMode = DOT11_FREE_RUN;
    OfdmEvmData results;

    Dot11axDemodConfiguration  testConfig;

    VSA.DOT11.AX.OfdmDemod(capData, simDataRefM, 90e6, testConfig, opts, results, true);

    const FloatS expectedEvmPercent = 999.9; const FloatS expectedEvmPercentDelta = 0.000001;

    localTMResult |= DLOG.Value(UTL_VOID, results.evm, expectedEvmPercent - expectedEvmPercentDelta, expectedEvmPercent + expectedEvmPercentDelta);

    if (localTMResult == TM_FAIL)
    {
        std::cout << "Expected rmsEvmPercent: "     << expectedEvmPercent    << " Result "<<  results.evm       << std::endl;
        std::cout<<"freeRunTestNumTones Result " << localTMResult << std::endl;
    }

    return(localTMResult);
}

TMResultM freeRunTimeDelayedWithRefAndCapSameSize()
{
    //Ref and capture are the same size

    TMResultM  localTMResult(TM_PASS);

    StringS fileName = "./waveforms/dot11be_ehtbeta_mcs13_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref250MHz_seed1_339.2us_339.2us_cp40.urf"; //160MHz

    Dot11AxWaveformData wavez;
    wavez.LoadFromFile("zwave", fileName);

    FloatM1D capData = wavez.refArray;
    capData.Resize(capData.GetSize());

    Dot11axDemodOptions opts;
    opts.dbg=0;
    opts.synchronizationMode = DOT11_FREE_RUN;
    OfdmEvmData results;

    const FloatS expectedEvmPercent = 0; const FloatS expectedEvmPercentDelta = std::numeric_limits<double>::epsilon(); //0.000001;

    int step = 4096;
    for(int i = 0;i<(capData.GetSize()/2)/step;i++)
    {
        FloatM1D ia, qa;
        VSA.Math.DeInterleaveComplex(capData, ia, qa);
        VSA.Math.TimeDelay(ia, wavez.refSampleRate, (1/wavez.refSampleRate)*i*step);
        VSA.Math.TimeDelay(qa, wavez.refSampleRate, (1/wavez.refSampleRate)*i*step);
        VSA.Math.InterleaveComplex(ia, qa, capData);

        VSA.DOT11.AX.OfdmDemod(capData, wavez, wavez.refSampleRate, opts, results, true);

        localTMResult |= DLOG.Value(UTL_VOID, results.evm, expectedEvmPercent - expectedEvmPercentDelta, expectedEvmPercent + expectedEvmPercentDelta);
        if (localTMResult == TM_FAIL)
            std::cout << "Expected rmsEvmPercent: "     << expectedEvmPercent    << " Result "<<  results.evm       << std::endl;
    }

    if (localTMResult == TM_FAIL)
        std::cout<<"freeRunTimeDelayedWithRefAndCapSameSize Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM freeRunTimeDelayedWithRefSizeLessThanCapSize()
{
    // Ref size < capture size

    TMResultM  localTMResult(TM_PASS);

    StringS fileName = "./waveforms/dot11be_ehtbeta_mcs13_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref190MHz_seed1_339.2us_339.2us_cp40.urf";

    Dot11AxWaveformData wavez;
    wavez.LoadFromFile("zwave", fileName);

    FloatM1D capData;
    capData.Resize((wavez.iArray.GetSize())*2);
    VSA.Math.InterleaveComplex(wavez.iArray, wavez.qArray, capData);

    Channelizer chan(wavez.bbSampleRate, true);
    IntS chanNum = chan.AddChannel(0, wavez.refSampleRate, wavez.refSampleRate);
    chan.Channelize(capData);
    chan.RetrieveTimeDomain(chanNum, capData);

    Dot11axDemodOptions opts;
    opts.dbg=0;
    opts.synchronizationMode = DOT11_FREE_RUN;
    OfdmEvmData results;

    const FloatS expectedEvmPercent = 2.256e-5; const FloatS expectedEvmPercentDelta = 0.001;

    int step = 4096;
    for(int i = 0;i<(capData.GetSize()/2)/step;i++)
    {
        FloatM1D ia, qa;
        VSA.Math.DeInterleaveComplex(capData, ia, qa);
        VSA.Math.TimeDelay(ia, wavez.refSampleRate, (1/wavez.refSampleRate)*i*step);
        VSA.Math.TimeDelay(qa, wavez.refSampleRate, (1/wavez.refSampleRate)*i*step);
        VSA.Math.InterleaveComplex(ia, qa, capData);

        VSA.DOT11.AX.OfdmDemod(capData, wavez, wavez.refSampleRate, opts, results, true);

        localTMResult |= DLOG.Value(UTL_VOID, results.evm, expectedEvmPercent - expectedEvmPercentDelta, expectedEvmPercent + expectedEvmPercentDelta);

        if (localTMResult == TM_FAIL)
            std::cout << "Expected rmsEvmPercent: "     << expectedEvmPercent    << " Result "<<  results.evm       << std::endl;       
    }

    if (localTMResult == TM_FAIL)
        std::cout<<"freeRunTimeDelayedWithRefSizeLessThanCapSize Result " << localTMResult << std::endl;

    return(localTMResult);
}


TMResultM resampleReferenceUp()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    StringS fileName = "./waveforms/dot11be_ehtbeta_mcs13_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref190MHz_seed1_339.2us_339.2us_cp40.urf";

    FloatM1D simDataM;
    Dot11AxWaveformData wave;
    wave.LoadFromFile("wave", fileName);
    VSA.Math.InterleaveComplex(wave.iArray, wave.qArray, simDataM);

    //// -- Adding noise -- ////
    UnsignedS seed = 42;
    FloatS sigma = 0.001;
    FloatS1D whiteNoise (simDataM.GetSize());
    UnsignedS noiseSize = whiteNoise.GetSize(); 
    FloatS uniform1, uniform2, gauss, powr;
    srand((UnsignedS)seed);
    double *start, *end;
    whiteNoise.GetPointers(start,end);
    for(unsigned index=0; index< noiseSize; index++)
    {
        do 
        {
            uniform1 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform2 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform1 -= 1.0;
            uniform2 -= 1.0;
            powr = uniform1*uniform1 + uniform2*uniform2;
        } while (powr>=1.0);
       powr = MATH.Sqrt((-2.0*MATH.Ln(FloatS(powr)))/FloatS(powr));
       gauss = uniform1*powr;
       start[index] = gauss*sigma;
    }
    VSA.Math.NormalizeToPeak(simDataM);
    simDataM = simDataM + whiteNoise;
    //// --- -- ////

    PinM pinMeasure("RfMeasure");
    StringS testId = "resampleReferenceUp";

    FloatS measSampleRate = wave.bbSampleRate;
    IntS samples = (int)MATH.Round(wave.GetBaseBandPeriodMax() * measSampleRate);

    FloatS frequency(5e9);
    FloatS level(0.0);

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));
    
    StringS setup("rfSetup");
    RF.DefineSetup(setup, pinMeasure, RF_MEASURE);
    RF.ResolveSetup(setup);
    RF.SelectSetup(setup);
    RF.SetDigitizer(pinMeasure, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                            RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);             
    RF.SetMeasureUser(pinMeasure, RF_SCALAR, level, frequency, LOOffset, RF_FILTER_LOW_PASS,
                          1e9, 400e6, RF_PERFORMANCE_HIGH_SNR);
    RF.Prepare();
    RF.StartMeasure(pinMeasure);
    RF.Wait(pinMeasure);
    
    VSA.HW.ClearCalcs();

    WlanCalc wlanMeas(testId, pinMeasure);

    //Setup waveform parameters
    wlanMeas.SignalSetSampleRate(measSampleRate);
    wlanMeas.SignalDescribeFromWaveform(wave);
    wlanMeas.DemodLoadReferenceData(wave, true);

    //Set Demodulator options
    wlanMeas.DemodSetSynchronizationMode(DOT11_TRIGGERED_BURST);
    wlanMeas.DemodSetPhaseTracking(true);
    wlanMeas.DemodSetMagTracking(false);

    wlanMeas.DemodEnable(true);

    //Reference buffer 1 -- first run
    VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW, simDataM);
    WlanResults wlanEvm(testId, pinMeasure);
    wlanEvm.SetDataTimeOut(timeoutDot11);

    FloatM evmdBbuffer1 = wlanEvm.DemodGetRmsEvmDb();

    StringS1D numOfBuffersListA = DATABUFF.GetNames();
    IntS numOfBuffersA  = numOfBuffersListA.GetSize();
    // numOfBuffersA.Print();
    std::string s1;
    std::string s2 = std::string(testId);
    int numBufferCounter = 0;
    for(int i=0; i<numOfBuffersA; i++)
    {
        s1 = std::string(numOfBuffersListA[i]);
        if (s1.find(s2) != std::string::npos) 
            numBufferCounter++;
    }
    numOfBuffersA = numBufferCounter;

    //Creates new resampled capture wave 
    FloatS newCaptureRate = 300e6;
    FloatM1D simDataResamp;
    Channelizer myChan(wave.bbSampleRate, true);
    myChan.AddChannel(0.0,  newCaptureRate,  newCaptureRate);
    myChan.Channelize(simDataM);
    myChan.RetrieveTimeDomain(0, simDataResamp);

    //Reference buffer 2 -- first run
    samples = int(wave.GetBaseBandPeriodMax() * newCaptureRate);
    wlanMeas.SignalSetSampleRate(newCaptureRate);
    wlanMeas.DemodSetCalcSamples(samples);                                                          
    RF.SetDigitizer(pinMeasure, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                                RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);
    VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW, simDataResamp);
    FloatM evmdBbuffer2 = wlanEvm.DemodGetRmsEvmDb();

    StringS1D numOfBuffersListB = DATABUFF.GetNames();
    IntS numOfBuffersB = numOfBuffersListB.GetSize();
    // numOfBuffersB.Print();
    numBufferCounter = 0;
    for(int i=0; i<numOfBuffersB; i++)
    {
        s1 = std::string(numOfBuffersListB[i]);
        if (s1.find(s2) != std::string::npos) 
            numBufferCounter++;
    }
    numOfBuffersB = numBufferCounter;

    //Reference buffer 1 -- second run
    newCaptureRate = 250e6;
    samples = int(wave.GetBaseBandPeriodMax() * newCaptureRate);
    wlanMeas.SignalSetSampleRate(newCaptureRate);
    wlanMeas.DemodSetCalcSamples(samples); 
    RF.SetDigitizer(pinMeasure, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                                RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);
    VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW, simDataM); //running original input again
    FloatM evmdBbuffer1again = wlanEvm.DemodGetRmsEvmDb();

    StringS1D numOfBuffersListC = DATABUFF.GetNames();
    IntS numOfBuffersC = numOfBuffersListC.GetSize();
    // numOfBuffersC.Print();
    numBufferCounter = 0;
    for(int i=0; i<numOfBuffersC; i++)
    {
        s1 = std::string(numOfBuffersListC[i]);
        if (s1.find(s2) != std::string::npos) 
            numBufferCounter++;
    }
    numOfBuffersC = numBufferCounter;

    const FloatS expectedEvmDb = -46.82; const FloatS expectedEvmDbDelta = 0.01;

    const IntS expectedNumOfBuffersA = 8; const IntS expectedNumOfBuffersB = 10;
     
    tmpTMResult = DLOG.Value(UTL_VOID, evmdBbuffer1, expectedEvmDb - expectedEvmDbDelta, expectedEvmDb + expectedEvmDbDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Buffer 1       -- Expected EvmDb: "          << expectedEvmDb         << " Result "<<  evmdBbuffer1 << "  Test result: " << tmpTMResult<< std::endl;
    
    tmpTMResult = DLOG.Value(UTL_VOID, numOfBuffersA, expectedNumOfBuffersA, expectedNumOfBuffersA);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Buffer 1  numBuffers     -- Expected numOfBuffersA: "          << expectedNumOfBuffersA         << " Result "<<  numOfBuffersA << "  Test result: " << tmpTMResult<< std::endl;
 
    tmpTMResult = DLOG.Value(UTL_VOID, evmdBbuffer2, expectedEvmDb - expectedEvmDbDelta, expectedEvmDb + expectedEvmDbDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Buffer 2       -- Expected EvmDb: "          << expectedEvmDb         << " Result "<<  evmdBbuffer2 << "  Test result: " << tmpTMResult<< std::endl;

    tmpTMResult = DLOG.Value(UTL_VOID, numOfBuffersB, expectedNumOfBuffersB, expectedNumOfBuffersB);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Buffer 2  numBuffers     -- Expected numOfBuffersB: "          << expectedNumOfBuffersB         << " Result "<<  numOfBuffersB << "  Test result: " << tmpTMResult<< std::endl;

    tmpTMResult = DLOG.Value(UTL_VOID, evmdBbuffer1again, expectedEvmDb - expectedEvmDbDelta, expectedEvmDb + expectedEvmDbDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Buffer 1 rerun -- Expected EvmDb: "          << expectedEvmDb         << " Result "<<  evmdBbuffer1again << "  Test result: " << tmpTMResult<< std::endl;

    //  Number of buffers in this rerun (numOfBuffersC) must be equal to the number of buffers from the previous run (expectedNumOfBuffersB) 
    tmpTMResult = DLOG.Value(UTL_VOID, numOfBuffersC, expectedNumOfBuffersB, expectedNumOfBuffersB); 
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Buffer 1 rerun  numBuffers     -- Expected numOfBuffersC: "          << expectedNumOfBuffersB         << " Result "<<  numOfBuffersC << "  Test result: " << tmpTMResult<< std::endl;

    //Buffer 3 -- first run [CP 1/4th]
    fileName = "./waveforms/dot11be_ehtbeta_mcs13_bw80MHz_ltf4x_gi3p2us_fs160MHz_ref100MHz_seed1_296us_600us_cp40.urf";
    wave.LoadFromFile("wave", fileName);
    simDataM.Resize(1);
    VSA.Math.InterleaveComplex(wave.iArray, wave.qArray, simDataM);
    newCaptureRate = wave.bbSampleRate;
    samples = int(wave.GetBaseBandPeriodMax() * newCaptureRate);
    wlanMeas.SignalSetSampleRate(newCaptureRate);
    wlanMeas.DemodSetCalcSamples(samples); 
    RF.SetDigitizer(pinMeasure, newCaptureRate, samples, digFilter, RF_HIGH_PRECISION, 1,
                                RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);

    wlanMeas.SignalSetSampleRate(newCaptureRate);
    wlanMeas.SignalDescribeFromWaveform(wave);
    wlanMeas.DemodLoadReferenceData(wave, true);

    VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW, simDataM);
    FloatM evmdBbuffer3= wlanEvm.DemodGetRmsEvmDb();

    StringS1D numOfBuffersListD = DATABUFF.GetNames();
    IntS numOfBuffersD = numOfBuffersListD.GetSize();
    // numOfBuffersD.Print();
    numBufferCounter = 0;
    for(int i=0; i<numOfBuffersD; i++)
    {
        s1 = std::string(numOfBuffersListD[i]);
        if (s1.find(s2) != std::string::npos) 
            numBufferCounter++;
    }
    numOfBuffersD = numBufferCounter;
    
    const FloatS expectedEvmDbBuffer3 =  -149.52;
    tmpTMResult = DLOG.Value(UTL_VOID, evmdBbuffer3, expectedEvmDbBuffer3 - expectedEvmDbDelta, expectedEvmDbBuffer3 + expectedEvmDbDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Buffer 3       -- Expected EvmDb: "          << expectedEvmDbBuffer3         << " Result "<<  evmdBbuffer3 << "  Test result: " << tmpTMResult<< std::endl;

    const IntS expectedNumOfBuffersD = 8;
    tmpTMResult = DLOG.Value(UTL_VOID, numOfBuffersD, expectedNumOfBuffersD, expectedNumOfBuffersD);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Buffer 3  numBuffers     -- Expected numOfBuffersD: "          << expectedNumOfBuffersD         << " Result "<<  numOfBuffersD << "  Test result: " << tmpTMResult<< std::endl;

    //Buffer 4 -- first run [CP 1/8th LTF2x]
    // Reusing calc object to load a new waveform with same capture sample rate as another waveform previously used with this same calc object, 
    //  and without clearning the calc, reference buffers are reset internally.
    wlanMeas.DemodSetSynchronizationMode(DOT11_TRIGGERED_BURST);
    wlanMeas.DemodSetPhaseTracking(true);
    wlanMeas.DemodSetMagTracking(false);
    wlanMeas.DemodEnable(true);
    
    fileName = "./waveforms/dot11be_ehtbeta_mcs13_bw160MHz_ltf2x_gi1p6us_fs250MHz_ref200MHz_seed1_292.8us_600us_cp40.urf";
    wave.LoadFromFile("wave", fileName);
    simDataM.Resize(1);
    VSA.Math.InterleaveComplex(wave.iArray, wave.qArray, simDataM);
    newCaptureRate = wave.bbSampleRate;
    samples = int(wave.GetBaseBandPeriodMax() * newCaptureRate);
    wlanMeas.SignalSetSampleRate(newCaptureRate);
    wlanMeas.DemodSetCalcSamples(samples); 
    RF.SetDigitizer(pinMeasure, newCaptureRate, samples, digFilter, RF_HIGH_PRECISION, 1,
                                RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);

    wlanMeas.SignalSetSampleRate(newCaptureRate);
    wlanMeas.SignalDescribeFromWaveform(wave);
    wlanMeas.DemodLoadReferenceData(wave, true);

    VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW, simDataM);
    FloatM evmdBbuffer4= wlanEvm.DemodGetRmsEvmDb();

    StringS1D numOfBuffersListE = DATABUFF.GetNames();
    IntS numOfBuffersE = numOfBuffersListE.GetSize();
    // numOfBuffersE.Print();
    numBufferCounter = 0;
    for(int i=0; i<numOfBuffersE; i++)
    {
        s1 = std::string(numOfBuffersListE[i]);
        if (s1.find(s2) != std::string::npos) 
            numBufferCounter++;
    }
    numOfBuffersE = numBufferCounter;

    const FloatS expectedEvmDbBuffer4 =  -149.27; 
    tmpTMResult = DLOG.Value(UTL_VOID, evmdBbuffer4, expectedEvmDbBuffer4 - expectedEvmDbDelta, expectedEvmDbBuffer4 + expectedEvmDbDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Buffer 4       -- Expected EvmDb: "          << expectedEvmDbBuffer4         << " Result "<<  evmdBbuffer4 << "  Test result: " << tmpTMResult<< std::endl;

    const IntS expectedNumOfBuffersE = 8;
    tmpTMResult = DLOG.Value(UTL_VOID, numOfBuffersE, expectedNumOfBuffersE, expectedNumOfBuffersE);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Buffer 4  numBuffers     -- Expected numOfBuffersE: "          << expectedNumOfBuffersE         << " Result "<<  numOfBuffersE << "  Test result: " << tmpTMResult<< std::endl;

    if (localTMResult == TM_FAIL)
        std::cout<<"resampleReferenceUp Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM resampleReferenceLoop()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    StringS fileName = "./waveforms/dot11be_ehtbeta_mcs13_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref190MHz_seed1_339.2us_339.2us_cp40.urf";

    FloatM1D simDataM;
    Dot11AxWaveformData wave;
    wave.LoadFromFile("wave", fileName);
    VSA.Math.InterleaveComplex(wave.iArray, wave.qArray, simDataM);

    PinM pinMeasure("RfMeasure");
    StringS testId = "resampleReferenceLoop";

    FloatS measSampleRate = wave.bbSampleRate;
    IntS samples = (int)MATH.Round(wave.GetBaseBandPeriodMax() * measSampleRate);

    FloatS frequency(5e9);
    FloatS level(0.0);

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));
    
    StringS setup("rfSetup");
    RF.DefineSetup(setup, pinMeasure, RF_MEASURE);
    RF.ResolveSetup(setup);
    RF.SelectSetup(setup);
    RF.SetDigitizer(pinMeasure, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                            RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);             
    RF.SetMeasureUser(pinMeasure, RF_SCALAR, level, frequency, LOOffset, RF_FILTER_LOW_PASS,
                          1e9, 400e6, RF_PERFORMANCE_HIGH_SNR);
    RF.Prepare();
    RF.StartMeasure(pinMeasure);
    RF.Wait(pinMeasure);
    
    VSA.HW.ClearCalcs();

    WlanCalc wlanMeas(testId, pinMeasure);

    //Setup waveform parameters
    wlanMeas.SignalSetSampleRate(measSampleRate);
    wlanMeas.SignalDescribeFromWaveform(wave);
    wlanMeas.DemodLoadReferenceData(wave, true);

    //Set Demodulator options
    wlanMeas.DemodSetSynchronizationMode(DOT11_TRIGGERED_BURST);
    wlanMeas.DemodSetPhaseTracking(true);
    wlanMeas.DemodSetMagTracking(false);

    wlanMeas.DemodEnable(true);

    //Reference buffer 1
    WlanResults wlanEvm(testId, pinMeasure);
    wlanEvm.SetDataTimeOut(timeoutDot11);
    for(int i=0; i<5; i++)
    {
        VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW, simDataM);
        FloatM evmdBbuffer1 = wlanEvm.DemodGetRmsEvmDb();
    }
    
    StringS1D numOfBuffersList = DATABUFF.GetNames();
    IntS numOfBuffersA  = numOfBuffersList.GetSize();
    // numOfBuffersA.Print();
    std::string s1;
    std::string s2 = std::string(testId);
    int numBufferCounter = 0;
    for(int i=0; i<numOfBuffersA; i++)
    {
        s1 = std::string(numOfBuffersList[i]);
        if (s1.find(s2) != std::string::npos) 
            numBufferCounter++;
    }
    numOfBuffersA = numBufferCounter;

    const IntS expectedNumOfBuffers = 8;

    // This unit test checks if the number of buffers remains the same after running the same calc multiple times in sequence.
    tmpTMResult = DLOG.Value(UTL_VOID, numOfBuffersA, expectedNumOfBuffers, expectedNumOfBuffers);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Buffer numBuffers after Loop    -- Expected NumOfBuffers: "          << expectedNumOfBuffers         << " Result "<<  numOfBuffersA << "  Test result: " << tmpTMResult<< std::endl;

    if (localTMResult == TM_FAIL)
        std::cout<<"resampleReferenceLoop Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM wlanUnsupportedResampleRateNEGATIVE()
{
    TMResultM  localTMResult(TM_PASS);
    VSA.HW.ClearCalcs();
    
    PinM pinMeasure("RfMeasure");
    Dot11AxWaveformData data;
    StringS file1 = "./waveforms/dot11be_ehtbeta_mcs13_bw40MHz_ltf2x_gi0p8us_fs150MHz_ref50MHz_seed1_305.6us_600us_cp40.urf";
    data.LoadFromFile("ldata", file1);

    FloatS period = data.GetBaseBandPeriodMax();
    FloatM1D simDataM;
    VSA.Math.InterleaveComplex(data.iArray, data.qArray, simDataM);

    FloatS samplerate = 147.93e6; //data.bbSampleRate; //newCaptureRate; //483.79e6; //triggers warning to unsupported sample rate
    
    WlanCalc mcalc("myCalcName", pinMeasure); 
    mcalc.SignalDescribeFromWaveform(data); 
    mcalc.DemodLoadReferenceData(data, true);
    mcalc.SignalSetSampleRate(samplerate);
    IntS DigN = ceil(period*samplerate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodEnable(true); 
    
    FloatS ifFreq = 280e6;
    FloatS rfFrequency = 2.4e9;
    FloatS msrLevel = 0.0;
    IntS avgs = 1;
    VSA.HW.MeasureSetup(pinMeasure, msrLevel , rfFrequency, -ifFreq, samplerate, DigN, avgs, 900e6, 1e9, (ifFreq));
    VSA.HW.StartMeasure(); 
    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, simDataM); //NEGATIVE(VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, simDataM));

    WlanResults mresults("myCalcName", pinMeasure);
    mresults.SetDataTimeOut(timeoutDot11);

    FloatM rmsEvmDb = mresults.DemodGetRmsEvmDb();

    const FloatS expectedRmsEvmDb = 999.99; const FloatS expectedRmsEvmDbDelta = 0.000001;

    localTMResult |= DLOG.Value(UTL_VOID, rmsEvmDb, expectedRmsEvmDb - expectedRmsEvmDbDelta, expectedRmsEvmDb + expectedRmsEvmDbDelta);

    if (localTMResult == TM_FAIL)
    {
        std::cout << "Expected rmsEvmPercent: "     << expectedRmsEvmDb    << " Result "<<  rmsEvmDb       << std::endl;
        std::cout<<"wlanUnsupportedResampleRateNEGATIVE Result " << localTMResult << std::endl;
    }

    return(localTMResult);
}


TMResultM resampleReferenceDown()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    StringS fileName = "./waveforms/dot11be_ehtbeta_mcs13_bw20MHz_ltf4x_gi0p8us_fs80MHz_ref200MHz_seed1_94.4us_200us_cp40.urf";

    FloatM1D simDataM;
    Dot11AxWaveformData wave;
    wave.LoadFromFile("wave", fileName);
    VSA.Math.InterleaveComplex(wave.iArray, wave.qArray, simDataM);

    //// -- Adding noise -- ////
    UnsignedS seed = 42;
    FloatS sigma = 0.001;
    FloatS1D whiteNoise (simDataM.GetSize());
    UnsignedS noiseSize = whiteNoise.GetSize(); 
    FloatS uniform1, uniform2, gauss, powr;
    srand((UnsignedS)seed);
    double *start, *end;
    whiteNoise.GetPointers(start,end);
    for(unsigned index=0; index< noiseSize; index++)
    {
        do 
        {
            uniform1 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform2 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform1 -= 1.0;
            uniform2 -= 1.0;
            powr = uniform1*uniform1 + uniform2*uniform2;
        } while (powr>=1.0);
       powr = MATH.Sqrt((-2.0*MATH.Ln(FloatS(powr)))/FloatS(powr));
       gauss = uniform1*powr;
       start[index] = gauss*sigma;
    }
    VSA.Math.NormalizeToPeak(simDataM);
    simDataM = simDataM + whiteNoise;
    //// --- -- ////

    PinM pinMeasure("RfMeasure");
    StringS testId = "testId_x";

    FloatS measSampleRate = wave.bbSampleRate;
    IntS samples = (int)MATH.Round(wave.GetBaseBandPeriodMax() * measSampleRate);

    FloatS frequency(5e9);
    FloatS level(0.0);

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));
    
    StringS setup("rfSetup");
    RF.DefineSetup(setup, pinMeasure, RF_MEASURE);
    RF.ResolveSetup(setup);
    RF.SelectSetup(setup);
    RF.SetDigitizer(pinMeasure, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                            RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);             
    RF.SetMeasureUser(pinMeasure, RF_SCALAR, level, frequency, LOOffset, RF_FILTER_LOW_PASS,
                          1e9, 400e6, RF_PERFORMANCE_HIGH_SNR);
    RF.Prepare();
    RF.StartMeasure(pinMeasure);
    RF.Wait(pinMeasure);
    
    VSA.HW.ClearCalcs();

    WlanCalc wlanMeas(testId, pinMeasure);

    //Setup waveform parameters
    wlanMeas.SignalSetSampleRate(measSampleRate);
    wlanMeas.SignalDescribeFromWaveform(wave);
    wlanMeas.DemodLoadReferenceData(wave, true);

    //Set Demodulator options
    wlanMeas.DemodSetSynchronizationMode(DOT11_TRIGGERED_BURST);
    wlanMeas.DemodSetPhaseTracking(true);
    wlanMeas.DemodSetMagTracking(false);

    wlanMeas.DemodEnable(true);

    //Reference buffer 1 -- first run
    VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW, simDataM);
    WlanResults wlanEvm(testId, pinMeasure);
    wlanEvm.SetDataTimeOut(timeoutDot11);

    FloatM evmdBbuffer1 = wlanEvm.DemodGetRmsEvmDb();

    StringS1D numOfBuffersListA = DATABUFF.GetNames();
    IntS numOfBuffersA = numOfBuffersListA.GetSize();
    // numOfBuffersA.Print();
    std::string s1;
    std::string s2 = std::string(testId);
    int numBufferCounter = 0;
    for(int i=0; i<numOfBuffersA; i++)
    {
        s1 = std::string(numOfBuffersListA[i]);
        if (s1.find(s2) != std::string::npos) 
            numBufferCounter++;
    }
    numOfBuffersA = numBufferCounter;

    //Creates new resampled capture wave 
    FloatS newCaptureRate = 100e6;
    FloatM1D simDataResamp;
    Channelizer myChan(wave.bbSampleRate, true);
    myChan.AddChannel(0.0,  newCaptureRate,  newCaptureRate);
    myChan.Channelize(simDataM);
    myChan.RetrieveTimeDomain(0, simDataResamp);

    //Reference buffer 2 -- first run
    samples = int(wave.GetBaseBandPeriodMax() * newCaptureRate);
    wlanMeas.SignalSetSampleRate(newCaptureRate);
    wlanMeas.DemodSetCalcSamples(samples);                                                          
    RF.SetDigitizer(pinMeasure, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                                RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);
    VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW, simDataResamp);
    FloatM evmdBbuffer2 = wlanEvm.DemodGetRmsEvmDb();

    StringS1D numOfBuffersListB = DATABUFF.GetNames();
    IntS numOfBuffersB = numOfBuffersListB.GetSize();
    // numOfBuffersB.Print();
    numBufferCounter = 0;
    for(int i=0; i<numOfBuffersB; i++)
    {
        s1 = std::string(numOfBuffersListB[i]);
        if (s1.find(s2) != std::string::npos) 
            numBufferCounter++;
    }
    numOfBuffersB = numBufferCounter;

    //Reference buffer 1 -- second run
    newCaptureRate = 80e6;
    samples = int(wave.GetBaseBandPeriodMax() * newCaptureRate);
    wlanMeas.SignalSetSampleRate(newCaptureRate);
    wlanMeas.DemodSetCalcSamples(samples); 
    RF.SetDigitizer(pinMeasure, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                                RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);
    VSA.HW.StartCalcs(wlanMeas, RF_DATA_RAW, simDataM); //running original input again
    FloatM evmdBbuffer1again = wlanEvm.DemodGetRmsEvmDb();

    StringS1D numOfBuffersListC = DATABUFF.GetNames();
    IntS numOfBuffersC = numOfBuffersListC.GetSize();
    // numOfBuffersC.Print();
    numBufferCounter = 0;
    for(int i=0; i<numOfBuffersC; i++)
    {
        s1 = std::string(numOfBuffersListC[i]);
        if (s1.find(s2) != std::string::npos) 
            numBufferCounter++;
    }
    numOfBuffersC = numBufferCounter;

    const FloatS expectedEvmDb = -53.70; const FloatS expectedEvmDbDelta = 0.01;
    const IntS expectedNumOfBuffersA = 8;
    const IntS expectedNumOfBuffersB = 10;
    
    tmpTMResult = DLOG.Value(UTL_VOID, evmdBbuffer1, expectedEvmDb - expectedEvmDbDelta, expectedEvmDb + expectedEvmDbDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Buffer 1       -- Expected EvmDb: "          << expectedEvmDb         << " Result "<<  evmdBbuffer1 << "  Test result: " << tmpTMResult<< std::endl;

    tmpTMResult = DLOG.Value(UTL_VOID, numOfBuffersA, expectedNumOfBuffersA, expectedNumOfBuffersA);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Buffer 1  numBuffers     -- Expected numOfBuffersA: "          << expectedNumOfBuffersA         << " Result "<<  numOfBuffersA << "  Test result: " << tmpTMResult<< std::endl;

    tmpTMResult = DLOG.Value(UTL_VOID, evmdBbuffer2, expectedEvmDb - expectedEvmDbDelta, expectedEvmDb + expectedEvmDbDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Buffer 2       -- Expected EvmDb: "          << expectedEvmDb         << " Result "<<  evmdBbuffer2 << "  Test result: " << tmpTMResult<< std::endl;

    tmpTMResult = DLOG.Value(UTL_VOID, numOfBuffersB, expectedNumOfBuffersB, expectedNumOfBuffersB);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Buffer 2  numBuffers     -- Expected numOfBuffersB: "          << expectedNumOfBuffersB         << " Result "<<  numOfBuffersB << "  Test result: " << tmpTMResult<< std::endl;

    tmpTMResult = DLOG.Value(UTL_VOID, evmdBbuffer1again, expectedEvmDb - expectedEvmDbDelta, expectedEvmDb + expectedEvmDbDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Buffer 1 rerun -- Expected EvmDb: "          << expectedEvmDb         << " Result "<<  evmdBbuffer1again << "  Test result: " << tmpTMResult<< std::endl;
    
    //  Number of buffers in this rerun (numOfBuffersC) must be equal to the number of buffers from the previous run (expectedNumOfBuffersB) 
    tmpTMResult = DLOG.Value(UTL_VOID, numOfBuffersC, expectedNumOfBuffersB, expectedNumOfBuffersB);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Buffer 1 rerun  numBuffers     -- Expected numOfBuffersC: "          << expectedNumOfBuffersB         << " Result "<<  numOfBuffersC << "  Test result: " << tmpTMResult<< std::endl;

    if (localTMResult == TM_FAIL)
        std::cout<<"resampleReferenceDown Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM wlanMaskAndEvmSignalLargerThanMask()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    VSA.HW.ClearCalcs();

    PinM pinMeasure("RfMeasure");
    StringS filename = "./waveforms/dot11be_ehtbeta_mcs13_bw40MHz_ltf2x_gi0p8us_fs150MHz_ref50MHz_seed1_305.6us_600us_cp40.urf";
    Dot11AxWaveformData data;
    data.LoadFromFile("ldata", filename);

    FloatS samplerate = data.bbSampleRate;
    FloatS period = data.GetBaseBandPeriodMax();
    FloatM1D simDataM;
    VSA.Math.InterleaveComplex(data.iArray, data.qArray, simDataM);

    FloatM1D inputsqrd;
    inputsqrd = MATH.ComplexMultiply(simDataM, simDataM);
    FloatM1D inputcube;
    inputcube = MATH.ComplexMultiply(simDataM, inputsqrd);

    //Add PA distortion
    FloatS constantSq = 0.5;
    FloatS constantCube = 0.5;
    FloatS1D dist;
    dist.Resize(simDataM.GetSize());
    for(int i=0; i<simDataM.GetSize(); i++)
    {
        dist[i] = simDataM[i][SITE_1] + (constantSq*inputsqrd[i][SITE_1]) + (constantCube*inputcube[i][SITE_1]);
    }
    
    WlanCalc mcalc("myCalcName", pinMeasure); 
    mcalc.DemodEnable(true); 
    mcalc.SpectrumEnableMask(true);
    mcalc.SignalDescribeFromWaveform(data); 
    mcalc.DemodLoadReferenceData(data, true);
    mcalc.SignalSetSampleRate(samplerate);
    UnsignedS DigN = (period*samplerate);
    mcalc.DemodSetCalcSamples(DigN);
    
    FloatS ifFreq = 280e6;
    FloatS rfFrequency = 2.4e9;
    FloatS msrLevel = 0.0;
    IntS avgs = 8;
    VSA.HW.MeasureSetup(pinMeasure, msrLevel , rfFrequency, -ifFreq, samplerate, DigN, avgs, 900e6, 1e9, (ifFreq));
    VSA.HW.StartMeasure(); 
    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, dist);

    WlanResults mresults("myCalcName", pinMeasure);
    mresults.SetDataTimeOut(timeoutDot11);

    FloatM evmRmsdB = mresults.DemodGetRmsEvmDb();
    IntM maskTestResult = mresults.SpectrumGetMaskResult();
    FloatM maskMargin = mresults.SpectrumGetMinMaskMargin();
    FloatM maskMarginFreqBin = mresults.SpectrumGetMaskMarginFrequency(); 

    const FloatS expectedEvmDb = -12.912; const FloatS expectedEvmDbDelta = 0.01;
    const IntS expectedmaskTestResult = 0;
    const FloatS expectedMaskMargin = -4.309; const FloatS expectedMaskMarginDelta = 0.01;
    const FloatS expectedMaskMarginFreqBin = -28800000; const FloatS expectedMaskMarginFreqBinDelta = 0.01;
    
    
    tmpTMResult = DLOG.Value(UTL_VOID, evmRmsdB, expectedEvmDb - expectedEvmDbDelta, expectedEvmDb + expectedEvmDbDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected EvmDb: "             << expectedEvmDb             << " Result "<<  evmRmsdB << "  Test result: " << tmpTMResult<< std::endl;
    
    tmpTMResult = DLOG.Value(UTL_VOID, maskTestResult, expectedmaskTestResult-0.0001, expectedmaskTestResult+0.0001);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskTestResult: "    << expectedmaskTestResult    << " Result "<<  maskTestResult<< "  Test result: " << tmpTMResult<< std::endl;
    
    tmpTMResult = DLOG.Value(UTL_VOID, maskMargin, expectedMaskMargin - expectedMaskMarginDelta, expectedMaskMargin + expectedMaskMarginDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskMargin: "        << expectedMaskMargin        << " Result "<<  maskMargin << "  Test result: " << tmpTMResult<< std::endl;

    tmpTMResult = DLOG.Value(UTL_VOID, maskMarginFreqBin, expectedMaskMarginFreqBin - expectedMaskMarginFreqBinDelta, expectedMaskMarginFreqBin + expectedMaskMarginFreqBinDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskMarginFreqBin: " << expectedMaskMarginFreqBin << " Result "<<  maskMarginFreqBin << "  Test result: " << tmpTMResult<< std::endl;

    if (localTMResult == TM_FAIL)
        std::cout<<"wlanMaskAndEvmSignalLargerThanMask Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM wlanMaskOnlySignalLargerThanMask()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);
    
    VSA.HW.ClearCalcs();

    PinM pinMeasure("RfMeasure");
    StringS filename = "./waveforms/dot11be_ehtbeta_mcs13_bw40MHz_ltf2x_gi0p8us_fs150MHz_ref50MHz_seed1_305.6us_600us_cp40.urf";
    Dot11AxWaveformData data;
    data.LoadFromFile("ldata", filename);

    FloatS samplerate = data.bbSampleRate;
    FloatS period = data.GetBaseBandPeriodMax();
    FloatM1D simDataM;
    VSA.Math.InterleaveComplex(data.iArray, data.qArray, simDataM);

    FloatM1D inputsqrd;
    inputsqrd = MATH.ComplexMultiply(simDataM, simDataM);
    FloatM1D inputcube;
    inputcube = MATH.ComplexMultiply(simDataM, inputsqrd);

    //Add PA distortion
    FloatS constantSq = 0.5;
    FloatS constantCube = 0.5;
    FloatS1D dist;
    dist.Resize(simDataM.GetSize());
    for(int i=0; i<simDataM.GetSize(); i++)
    {
        dist[i] = simDataM[i][SITE_1] + (constantSq*inputsqrd[i][SITE_1]) + (constantCube*inputcube[i][SITE_1]);
    }
    
    WlanCalc mcalc("myCalcName", pinMeasure); 
    mcalc.DemodEnable(false); 
    mcalc.SpectrumEnableMask(true);
    mcalc.SignalDescribeFromWaveform(data); 
    mcalc.DemodLoadReferenceData(data, true);
    mcalc.SignalSetSampleRate(samplerate);
    UnsignedS DigN = (period*samplerate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.SpectrumSetMaskBandwidth(40e6); //signal bw wider than std mask bw, but requested mask bw narrower than signal bw
    
    FloatS ifFreq = 280e6;
    FloatS rfFrequency = 2.4e9;
    FloatS msrLevel = 0.0;
    IntS avgs = 8;
    VSA.HW.MeasureSetup(pinMeasure, msrLevel , rfFrequency, -ifFreq, samplerate, DigN, avgs, 900e6, 1e9, (ifFreq));
    VSA.HW.StartMeasure(); 
    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, dist);

    WlanResults mresults("myCalcName", pinMeasure);
    mresults.SetDataTimeOut(timeoutDot11);

    IntM maskTestResult = mresults.SpectrumGetMaskResult();
    FloatM maskMargin = mresults.SpectrumGetMinMaskMargin();
    FloatM maskMarginFreqBin = mresults.SpectrumGetMaskMarginFrequency(); 

    const IntS expectedmaskTestResult = 1;
    const FloatS expectedMaskMargin = 8.181; const FloatS expectedMaskMarginDelta = 0.01;
    const FloatS expectedMaskMarginFreqBin = 20000000; const FloatS expectedMaskMarginFreqBinDelta = 0.01;
    

    tmpTMResult = DLOG.Value(UTL_VOID, maskTestResult, expectedmaskTestResult-0.0001, expectedmaskTestResult+0.0001);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskTestResult: "    << expectedmaskTestResult    << " Result "<<  maskTestResult << "  Test result: " << tmpTMResult<< std::endl;
    
    tmpTMResult = DLOG.Value(UTL_VOID, maskMargin, expectedMaskMargin - expectedMaskMarginDelta, expectedMaskMargin + expectedMaskMarginDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskMargin: "        << expectedMaskMargin        << " Result "<<  maskMargin << "  Test result: " << tmpTMResult<< std::endl;

    tmpTMResult = DLOG.Value(UTL_VOID, maskMarginFreqBin, expectedMaskMarginFreqBin - expectedMaskMarginFreqBinDelta, expectedMaskMarginFreqBin + expectedMaskMarginFreqBinDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskMarginFreqBin: " << expectedMaskMarginFreqBin << " Result "<<  maskMarginFreqBin << "  Test result: " << tmpTMResult<< std::endl;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"wlanMaskOnlySignalLargerThanMask Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM wlanMaskAndEvmSignalShorterThanMaskNEGATIVE()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    VSA.HW.ClearCalcs();

    PinM pinMeasure("RfMeasure");
    StringS filename = "./waveforms/dot11be_ehtbeta_mcs13_bw40MHz_ltf2x_gi0p8us_fs80MHz_ref50MHz_seed1_305.6us_600us_cp40.urf";
    Dot11AxWaveformData data;
    data.LoadFromFile("ldata", filename);

    FloatS samplerate = data.bbSampleRate;
    FloatS period = data.GetBaseBandPeriodMax();
    FloatM1D simDataM;
    VSA.Math.InterleaveComplex(data.iArray, data.qArray, simDataM);

    FloatM1D inputsqrd;
    inputsqrd = MATH.ComplexMultiply(simDataM, simDataM);
    FloatM1D inputcube;
    inputcube = MATH.ComplexMultiply(simDataM, inputsqrd);

    //Add PA distortion
    FloatS constantSq = 0.1;
    FloatS constantCube = 0.05;
    FloatS1D dist;
    dist.Resize(simDataM.GetSize());
    for(int i=0; i<simDataM.GetSize(); i++)
    {
        dist[i] = simDataM[i][SITE_1] + (constantSq*inputsqrd[i][SITE_1]) + (constantCube*inputcube[i][SITE_1]);
    }
    
    WlanCalc mcalc("myCalcName", pinMeasure); 
    mcalc.DemodEnable(true); 
    mcalc.SpectrumEnableMask(true);
    mcalc.SignalDescribeFromWaveform(data); 
    mcalc.DemodLoadReferenceData(data, true);
    mcalc.SignalSetSampleRate(samplerate);
    UnsignedS DigN = (period*samplerate);
    mcalc.DemodSetCalcSamples(DigN); 
    
    FloatS ifFreq = 280e6;
    FloatS rfFrequency = 2.4e9;
    FloatS msrLevel = 0.0;
    IntS avgs = 8;
    VSA.HW.MeasureSetup(pinMeasure, msrLevel , rfFrequency, -ifFreq, samplerate, DigN, avgs, 900e6, 1e9, (ifFreq));
    VSA.HW.StartMeasure(); 
    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, dist); //NEGATIVE(VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, dist));

    WlanResults mresults("myCalcName", pinMeasure);
    mresults.SetDataTimeOut(timeoutDot11);

    FloatM evmRmsdB = mresults.DemodGetRmsEvmDb();
    IntM maskTestResult = mresults.SpectrumGetMaskResult();
    FloatM maskMargin = mresults.SpectrumGetMinMaskMargin();
    FloatM maskMarginFreqBin = mresults.SpectrumGetMaskMarginFrequency(); 

    const FloatS expectedEvmDb = -30.387; const FloatS expectedEvmDbDelta = 0.01;
    const IntS expectedmaskTestResult = 1;
    const FloatS expectedMaskMargin = 9.844; const FloatS expectedMaskMarginDelta = 0.01;
    const FloatS expectedMaskMarginFreqBin = 20500000; const FloatS expectedMaskMarginFreqBinDelta = 0.01;
    
    tmpTMResult = DLOG.Value(UTL_VOID, evmRmsdB, expectedEvmDb - expectedEvmDbDelta, expectedEvmDb + expectedEvmDbDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected EvmDb: "             << expectedEvmDb             << " Result "<<  evmRmsdB  << "  Test result: " << tmpTMResult << std::endl;

    tmpTMResult = DLOG.Value(UTL_VOID, maskTestResult, expectedmaskTestResult-0.0001, expectedmaskTestResult+0.0001);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskTestResult: "    << expectedmaskTestResult    << " Result "<<  maskTestResult << "  Test result: " << tmpTMResult << std::endl;

    tmpTMResult = DLOG.Value(UTL_VOID, maskMargin, expectedMaskMargin - expectedMaskMarginDelta, expectedMaskMargin + expectedMaskMarginDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskMargin: "        << expectedMaskMargin        << " Result "<<  maskMargin << "  Test result: " << tmpTMResult << std::endl;

    tmpTMResult = DLOG.Value(UTL_VOID, maskMarginFreqBin, expectedMaskMarginFreqBin - expectedMaskMarginFreqBinDelta, expectedMaskMarginFreqBin + expectedMaskMarginFreqBinDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskMarginFreqBin: " << expectedMaskMarginFreqBin << " Result "<<  maskMarginFreqBin << "  Test result: " << tmpTMResult << std::endl;

    if (localTMResult == TM_FAIL)
        std::cout<<"wlanMaskAndEvmSignalShorterThanMaskNEGATIVE Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM wlanMaskOnlySignalShorterThanMask()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    VSA.HW.ClearCalcs();

    PinM pinMeasure("RfMeasure");
    StringS filename = "./waveforms/dot11be_ehtbeta_mcs13_bw40MHz_ltf2x_gi0p8us_fs80MHz_ref50MHz_seed1_305.6us_600us_cp40.urf";
    Dot11AxWaveformData data;
    data.LoadFromFile("ldata", filename);

    FloatS samplerate = data.bbSampleRate;
    FloatS period = data.GetBaseBandPeriodMax();
    FloatM1D simDataM;
    VSA.Math.InterleaveComplex(data.iArray, data.qArray, simDataM);

    FloatM1D inputsqrd;
    inputsqrd = MATH.ComplexMultiply(simDataM, simDataM);
    FloatM1D inputcube;
    inputcube = MATH.ComplexMultiply(simDataM, inputsqrd);

    //Add PA distortion
    FloatS constantSq = 0.5;
    FloatS constantCube = 0.5;
    FloatS1D dist;
    dist.Resize(simDataM.GetSize());
    for(int i=0; i<simDataM.GetSize(); i++)
    {
        dist[i] = simDataM[i][SITE_1] + (constantSq*inputsqrd[i][SITE_1]) + (constantCube*inputcube[i][SITE_1]);
    }
    
    WlanCalc mcalc("myCalcName", pinMeasure); 
    mcalc.DemodEnable(false); 
    mcalc.SpectrumEnableMask(true);
    mcalc.SignalDescribeFromWaveform(data); 
    mcalc.DemodLoadReferenceData(data, true);
    mcalc.SignalSetSampleRate(samplerate);
    UnsignedS DigN = (period*samplerate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.SpectrumSetMaskBandwidth(53.5e6);  //signal bw narrower than std mask bw, but requested mask bw narrower than signal bw
    
    FloatS ifFreq = 280e6;
    FloatS rfFrequency = 2.4e9;
    FloatS msrLevel = 0.0;
    IntS avgs = 8;
    VSA.HW.MeasureSetup(pinMeasure, msrLevel , rfFrequency, -ifFreq, samplerate, DigN, avgs, 900e6, 1e9, (ifFreq));
    VSA.HW.StartMeasure(); 
    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, dist);

    WlanResults mresults("myCalcName", pinMeasure);
    mresults.SetDataTimeOut(timeoutDot11);

    IntM maskTestResult = mresults.SpectrumGetMaskResult();
    FloatM maskMargin = mresults.SpectrumGetMinMaskMargin();
    FloatM maskMarginFreqBin = mresults.SpectrumGetMaskMarginFrequency(); 

    const IntS expectedmaskTestResult = 0;
    const FloatS expectedMaskMargin = -1.368; const FloatS expectedMaskMarginDelta = 0.01;
    const FloatS expectedMaskMarginFreqBin = 26200000; const FloatS expectedMaskMarginFreqBinDelta = 0.01;
    
    tmpTMResult = DLOG.Value(UTL_VOID, maskTestResult, expectedmaskTestResult-0.0001, expectedmaskTestResult+0.0001);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskTestResult: "    << expectedmaskTestResult    << " Result "<<  maskTestResult << "  Test result: " << tmpTMResult  << std::endl;

    tmpTMResult = DLOG.Value(UTL_VOID, maskMargin, expectedMaskMargin - expectedMaskMarginDelta, expectedMaskMargin + expectedMaskMarginDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskMargin: "        << expectedMaskMargin        << " Result "<<  maskMargin << "  Test result: " << tmpTMResult   << std::endl;

    tmpTMResult = DLOG.Value(UTL_VOID, maskMarginFreqBin, expectedMaskMarginFreqBin - expectedMaskMarginFreqBinDelta, expectedMaskMarginFreqBin + expectedMaskMarginFreqBinDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskMarginFreqBin: " << expectedMaskMarginFreqBin << " Result "<<  maskMarginFreqBin << "  Test result: " << tmpTMResult << std::endl;

    if (localTMResult == TM_FAIL)
        std::cout<<"wlanMaskOnlySignalShorterThanMask Result " << localTMResult << std::endl;

    return(localTMResult);
}


TMResultM wlanMaskAndEvmWithOffsetsAndSameRefSampRateNEGATIVE()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);
    VSA.HW.ClearCalcs();
    
    PinM pinMeasure("RfMeasure");
    Dot11AxWaveformData data;
    StringS file1 = "./waveforms/dot11be_ehtbeta_mcs13_bw80MHz_ltf4x_gi0p8us_fs250MHz_ref190MHz_seed1_339.2us_339.2us_cp40.urf";
    StringS file2 = "./waveforms/dot11be_ehtbeta_mcs13_bw80MHz_ltf4x_gi0p8us_fs250MHz_ref250MHz_seed1_339.2us_339.2us_cp40.urf";

    data.LoadFromFile("ldata", file1);

    FloatS period = data.GetBaseBandPeriodMax();
    FloatM1D simDataM;
    VSA.Math.InterleaveComplex(data.iArray, data.qArray, simDataM);

    FloatS samplerate = data.bbSampleRate;
    
    //PA distortion
    FloatM1D inputsqrd;
    inputsqrd = MATH.ComplexMultiply(simDataM, simDataM);
    FloatM1D inputcube;
    inputcube = MATH.ComplexMultiply(simDataM, inputsqrd);

    FloatS constantSq = 0.5;
    FloatS constantCube = 0.5;
    FloatS1D dist;
    dist.Resize(simDataM.GetSize());
    for(int i=0; i<simDataM.GetSize(); i++)
    {
        dist[i] = simDataM[i][SITE_1] + (constantSq*inputsqrd[i][SITE_1]) + (constantCube*inputcube[i][SITE_1]);
    }
    
    // Calc 1
    WlanCalc mcalc("myCalcName", pinMeasure); 
    mcalc.SignalDescribeFromWaveform(data); 
    mcalc.DemodLoadReferenceData(data, true);
    mcalc.SignalSetSampleRate(samplerate);
    IntS DigN = ceil(period*samplerate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodEnable(true); 
    mcalc.SpectrumEnableMask(true);

    mcalc.SpectrumMaskSetOffsetSamples((unsigned)DigN/3);
    mcalc.SpectrumMaskSetCalcSamples((unsigned)DigN/3);
    mcalc.SpectrumSetMaskBandwidth(250e6); 
    
    FloatS ifFreq = 280e6;
    FloatS rfFrequency = 2.4e9;
    FloatS msrLevel = 0.0;
    IntS avgs = 8;
    VSA.HW.MeasureSetup(pinMeasure, msrLevel , rfFrequency, -ifFreq, samplerate, DigN, avgs, 900e6, 1e9, (ifFreq));
    VSA.HW.StartMeasure(); 
    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, dist);

    WlanResults mresults("myCalcName", pinMeasure);
    mresults.SetDataTimeOut(timeoutDot11);

    IntM maskTestResult = mresults.SpectrumGetMaskResult();
    FloatM maskMargin = mresults.SpectrumGetMinMaskMargin();
    FloatM maskMarginFreqBin = mresults.SpectrumGetMaskMarginFrequency(); 

    const IntS expectedmaskTestResult = 0;
    const FloatS expectedMaskMargin = -5.643; const FloatS expectedMaskMarginDelta = 0.01;
    const FloatS expectedMaskMarginFreqBin = -60200000; const FloatS expectedMaskMarginFreqBinDelta = 0.01;
    
    tmpTMResult = DLOG.Value(UTL_VOID, maskTestResult, expectedmaskTestResult-0.0001, expectedmaskTestResult+0.0001);
    localTMResult |= tmpTMResult; 
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskTestResult Calc1: "    << expectedmaskTestResult    << " Result "<<  maskTestResult << "  Test result: " << tmpTMResult << std::endl;
    
    tmpTMResult = DLOG.Value(UTL_VOID, maskMargin, expectedMaskMargin - expectedMaskMarginDelta, expectedMaskMargin + expectedMaskMarginDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskMargin Calc1: "        << expectedMaskMargin        << " Result "<<  maskMargin  << "  Test result: " << tmpTMResult  << std::endl;
     
    tmpTMResult = DLOG.Value(UTL_VOID, maskMarginFreqBin, expectedMaskMarginFreqBin - expectedMaskMarginFreqBinDelta, expectedMaskMarginFreqBin + expectedMaskMarginFreqBinDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskMarginFreqBin Calc1: " << expectedMaskMarginFreqBin << " Result "<<  maskMarginFreqBin << "  Test result: " << tmpTMResult << std::endl;

    //Calc 2
    data.LoadFromFile("ldata", file2);
    VSA.Math.InterleaveComplex(data.iArray, data.qArray, simDataM);
    mcalc.SignalDescribeFromWaveform(data); 
    mcalc.DemodLoadReferenceData(data, true);
    mcalc.DemodEnable(true); 
    mcalc.SpectrumEnableMask(true);

    mcalc.SpectrumMaskSetOffsetSamples((unsigned)DigN/3);
    mcalc.SpectrumMaskSetCalcSamples((unsigned)DigN/3);

    //PA distortion
    inputsqrd = MATH.ComplexMultiply(simDataM, simDataM);
    inputcube = MATH.ComplexMultiply(simDataM, inputsqrd);
    dist.Resize(simDataM.GetSize());
    for(int i=0; i<simDataM.GetSize(); i++)
    {
        dist[i] = simDataM[i][SITE_1] + (constantSq*inputsqrd[i][SITE_1]) + (constantCube*inputcube[i][SITE_1]);
    }

    VSA.HW.MeasureSetup(pinMeasure, msrLevel , rfFrequency, -ifFreq, samplerate, DigN, avgs, 900e6, 1e9, (ifFreq));
    VSA.HW.StartMeasure(); 
    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, dist);

    maskTestResult = mresults.SpectrumGetMaskResult();
    maskMargin = mresults.SpectrumGetMinMaskMargin();
    maskMarginFreqBin = mresults.SpectrumGetMaskMarginFrequency(); 

    //Both waveform files should return the same results.
     
    tmpTMResult = DLOG.Value(UTL_VOID, maskTestResult, expectedmaskTestResult-0.0001, expectedmaskTestResult+0.0001);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskTestResult Calc2: "    << expectedmaskTestResult    << " Result "<<  maskTestResult << "  Test result: " << tmpTMResult << std::endl;

    tmpTMResult = DLOG.Value(UTL_VOID, maskMargin, expectedMaskMargin - expectedMaskMarginDelta, expectedMaskMargin + expectedMaskMarginDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskMargin Calc2: "        << expectedMaskMargin        << " Result "<<  maskMargin << "  Test result: " << tmpTMResult << std::endl;

    tmpTMResult = DLOG.Value(UTL_VOID, maskMarginFreqBin, expectedMaskMarginFreqBin - expectedMaskMarginFreqBinDelta, expectedMaskMarginFreqBin + expectedMaskMarginFreqBinDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaskMarginFreqBin Calc2: " << expectedMaskMarginFreqBin << " Result "<<  maskMarginFreqBin << "  Test result: " << tmpTMResult << std::endl;

    if (localTMResult == TM_FAIL)
        std::cout<<"wlanMaskAndEvmWithOffsetsAndSameRefSampRateNEGATIVE Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM wlanLoadReferenceArray()
{
    TMResultM  localTMResult(TM_PASS);
    VSA.HW.ClearCalcs();
    
    PinM pinMeasure("RfMeasure");
    Dot11AxWaveformData data;
    StringS file1 = "./waveforms/dot11be_ehtbeta_mcs13_bw80MHz_ltf4x_gi0p8us_fs250MHz_ref190MHz_seed1_339.2us_339.2us_cp40.urf";
    data.LoadFromFile("ldata", file1);
    FloatM1D simDataM;
    VSA.Math.InterleaveComplex(data.iArray, data.qArray, simDataM);

    FloatS period = data.GetBaseBandPeriodMax();
    FloatS samplerate = data.bbSampleRate;

    //WLAN calculation object setup (EVM and Spectrum Mask)
    WlanCalc mcalc("myCalcName", pinMeasure); 
 
    mcalc.SignalSetDataCyclicPrefix(CP_1_16TH);
    mcalc.SignalSetPpduFormat(EHT_BETA2);
    mcalc.SignalSetLtfLegnth(HE_LTF_4X);
    mcalc.SignalSetBandwidth(BW_80);
    mcalc.DemodLoadReferenceData(data.refArray, data.refSampleRate, true);

    mcalc.SignalSetSampleRate(samplerate);
    IntS DigN = ceil(period*samplerate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodEnable(true); 

    FloatS ifFreq = 280e6;
    FloatS rfFrequency = 2.4e9;
    FloatS msrLevel = 0.0;
    IntS avgs = 1;
    VSA.HW.MeasureSetup(pinMeasure, msrLevel , rfFrequency, -ifFreq, samplerate, DigN, avgs, 900e6, 1e9, (ifFreq));
    VSA.HW.StartMeasure(); 
    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, simDataM);

    WlanResults mresults("myCalcName", pinMeasure);
    mresults.SetDataTimeOut(timeoutDot11);

    FloatM evmRmsdB = mresults.DemodGetRmsEvmDb();

    const FloatS expectedEvmDb = -151.78; const FloatS expectedEvmDbDelta = 0.01;

    localTMResult = DLOG.Value(UTL_VOID, evmRmsdB, expectedEvmDb - expectedEvmDbDelta, expectedEvmDb + expectedEvmDbDelta);

    if (localTMResult == TM_FAIL)
    {
        std::cout << "Expected EvmDb: "             << expectedEvmDb             << " Result "<<  evmRmsdB << std::endl;
        std::cout<<"wlanLoadReferenceArray Result " << localTMResult << std::endl;
    }

    return(localTMResult);
}

TMResultM wlanCalcObjectBinarySizes()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    //check binary sizes of calc objects
    UnsignedS WlanCalcBinSize = 16;
    sizeof(WlanCalc) == WlanCalcBinSize ? tmpTMResult = TM_PASS : tmpTMResult = TM_FAIL;
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected binary size: "<< WlanCalcBinSize << " WlanCalc object size: " << sizeof(WlanCalc) << "... "<<tmpTMResult<< std::endl;

    UnsignedS WlanResultsBinSize = 16;
    sizeof(WlanResults) == WlanResultsBinSize ? tmpTMResult = TM_PASS : tmpTMResult = TM_FAIL;
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected binary size: "<< WlanResultsBinSize << " WlanResults object size: " << sizeof(WlanResults) << "... "<<tmpTMResult<< std::endl;
    
    UnsignedS SpectrumCalcBinSize = 16;
    sizeof(SpectrumCalc) == SpectrumCalcBinSize ? tmpTMResult = TM_PASS : tmpTMResult = TM_FAIL;
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected binary size: "<< SpectrumCalcBinSize << " SpectrumCalc object size: " << sizeof(SpectrumCalc) << "... "<<tmpTMResult<< std::endl;

    UnsignedS SpectrumResultsBinSize = 16;
    sizeof(SpectrumResults) == SpectrumResultsBinSize ? tmpTMResult = TM_PASS : tmpTMResult = TM_FAIL;
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected binary size: "<< SpectrumResultsBinSize << " SpectrumResults object size: " << sizeof(SpectrumResults) << "... "<<tmpTMResult<< std::endl;

    if (localTMResult == TM_FAIL)
        std::cout<<"wlanCalcObjectBinarySizes Result " << localTMResult << std::endl;

    return(localTMResult);
}


TMResultM wlanOldDemodHETB()
{
    TMResultM  localTMResult(TM_PASS);

    PinM pinMeasure("RfMeasure");
    BoolS preComputedDataBool = true;
    static Dot11AxWaveformDataPc waveform;
    StringS file1 = "./waveforms/dot11ax_hetb_mcs11_bw20MHz_ltf2x_gi1p6us_fs80MHz_ref120MHz_seed1_192us_192us_cp40_ruAlloc0_ruAct0.urf";
    waveform.LoadFromFile("mfile", file1, preComputedDataBool);

    FloatM1D cplxData;
    FloatM1D cplxDataResamp;
    VSA.Math.InterleaveComplex(waveform.iArray, waveform.qArray, cplxData);

    // Resmple waveform to Ref Fs
    Channelizer myChan(waveform.bbSampleRate, true);//setup chanellizer with input sample rate
    myChan.AddChannel(0.0,  waveform.refSampleRate,  waveform.refSampleRate);// setup chanellizer with output sample rate
    myChan.Channelize(cplxData);//resample waveform
    myChan.RetrieveTimeDomain(0, cplxDataResamp); //retrieve resampled waveform

    // setup Demod
    Dot11axDemodConfiguration config;
    Dot11axDemodOptions opts;

    // configure demod with waveform params
    config.ConfigureFromWaveform(waveform);

    // config.heLtfLength = HE_LTF_4X;
    // config.dataCyclicPrefixLength = CP_1_4TH;
    // config.ppduFormat = HE_TRIG;
    // config.signalBandwidth = BW_20;

    opts.synchronizationMode = DOT11_FREE_RUN;
    opts.enablePilotPhaseTracking = false;
    opts.enablePilotMagnitudeTracking = false;

    OfdmEvmData results;
    results.enableConstellation = false;
    VSA.Library.SetExecutionMode(MODE_SERIAL);
    opts.dbg =0;

    VSA.DOT11.AX.OfdmDemod ( cplxDataResamp, waveform.refArray, waveform.refSampleRate,  config, opts, results, false);
    
    FloatM evmdB = results.evmdB;

    const FloatS expectedEvmDb = -138.038; const FloatS expectedEvmDbDelta = 0.01;

    localTMResult = DLOG.Value(UTL_VOID, evmdB, expectedEvmDb - expectedEvmDbDelta, expectedEvmDb + expectedEvmDbDelta);

    if (localTMResult == TM_FAIL)
    {
        std::cout << "Expected EvmDb: "             << expectedEvmDb             << " Result "<<  evmdB << std::endl;
        std::cout<<"wlanOldDemodHETB Result " << localTMResult << std::endl;
    }

    return(localTMResult);
}

TMResultM wlanHETB()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  globalTMResult(TM_PASS);
    VSA.HW.ClearCalcs();

    //testing RU0
    PinM pinMeasure("RfMeasure");
    Dot11AxWaveformData data;
    StringS file1 = "./waveforms/dot11ax_hetb_mcs11_bw20MHz_ltf4x_gi3p2us_fs80MHz_ref20MHz_seed1_216us_216us_cp40_ruAlloc0_ruAct0.urf";
    data.LoadFromFile("ldata", file1);

    FloatM1D simDataM;
    VSA.Math.InterleaveComplex(data.iArray, data.qArray, simDataM);
    
    FloatS period = data.GetBaseBandPeriodMax();
    FloatS samplerate = data.bbSampleRate;

    //WLAN calculation object setup
    WlanCalc mcalc("myCalcName", pinMeasure); 
 
    mcalc.SignalDescribeFromWaveform(data); 
    // mcalc.SignalSetDataCyclicPrefix(CP_1_4TH);
    // mcalc.SignalSetPpduFormat(HE_TRIG);
    // mcalc.SignalSetLtfLegnth(HE_LTF_4X);
    // mcalc.SignalSetBandwidth(BW_20);
    mcalc.DemodLoadReferenceData(data, true);

    mcalc.SignalSetSampleRate(samplerate);
    IntS DigN = ceil(period*samplerate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodEnable(true); 

    FloatS ifFreq = 280e6;
    FloatS rfFrequency = 2.4e9;
    FloatS msrLevel = 0.0;
    IntS avgs = 1;
    VSA.HW.MeasureSetup(pinMeasure, msrLevel , rfFrequency, -ifFreq, samplerate, DigN, avgs, 900e6, 1e9, (ifFreq));
    VSA.HW.StartMeasure(); 
    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, simDataM);

    WlanResults mresults("myCalcName", pinMeasure);
    mresults.SetDataTimeOut(timeoutDot11);

    FloatM evmRmsdB = mresults.DemodGetRmsEvmDb();

    FloatS expectedEvmDb = -158.961; const FloatS expectedEvmDbDelta = 0.01;

    localTMResult = DLOG.Value(UTL_VOID, evmRmsdB, expectedEvmDb - expectedEvmDbDelta, expectedEvmDb + expectedEvmDbDelta);

    if (localTMResult == TM_FAIL)
    {
        std::cout << "Expected EvmDb: "             << expectedEvmDb             << " Result "<<  evmRmsdB << std::endl;
        std::cout<<"wlanHETB RU0 Result " << localTMResult << std::endl;

        if(globalTMResult == TM_PASS)
            globalTMResult = TM_FAIL;
    }

    //testing RU8 (reusing calc from up above)
    StringS file2 = "./waveforms/dot11ax_hetb_mcs2_bw20MHz_ltf4x_gi3p2us_fs80MHz_ref20MHz_seed1_248us_248us_cp40_ruAlloc0_ruAct8.urf";
    data.LoadFromFile("ldata", file2);

    VSA.Math.InterleaveComplex(data.iArray, data.qArray, simDataM);
    
    period = data.GetBaseBandPeriodMax();
    samplerate = data.bbSampleRate;

    mcalc.SignalSetSampleRate(samplerate);
    DigN = ceil(period*samplerate);
    mcalc.DemodSetCalcSamples(DigN);

    mcalc.SignalDescribeFromWaveform(data);
    mcalc.DemodLoadReferenceData(data, true);

    VSA.HW.MeasureSetup(pinMeasure, msrLevel , rfFrequency, -ifFreq, samplerate, DigN, avgs, 900e6, 1e9, (ifFreq));
    VSA.HW.StartMeasure(); 
    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, simDataM);

    mresults.SetDataTimeOut(timeoutDot11);

    evmRmsdB = mresults.DemodGetRmsEvmDb();

    expectedEvmDb = -158.601;

    localTMResult = DLOG.Value(UTL_VOID, evmRmsdB, expectedEvmDb - expectedEvmDbDelta, expectedEvmDb + expectedEvmDbDelta);

    if (localTMResult == TM_FAIL)
    {
        std::cout << "Expected EvmDb: "             << expectedEvmDb             << " Result "<<  evmRmsdB << std::endl;
        std::cout<<"wlanHETB RU8 Result " << localTMResult << std::endl;

        if(globalTMResult == TM_PASS)
            globalTMResult = TM_FAIL;
    }

    //testing RU20M--center RU (reusing calc from up above)
    StringS file3 = "./waveforms/dot11ax_hetb_mcs9_bw20MHz_ltf2x_gi1p6us_fs80MHz_ref120MHz_seed1_192us_216us_cp40_ruAlloc0_ruAct4.urf";
    data.LoadFromFile("ldata", file3);

    VSA.Math.InterleaveComplex(data.iArray, data.qArray, simDataM);
    
    period = data.GetBaseBandPeriodMax();
    samplerate = data.bbSampleRate;

    mcalc.SignalSetSampleRate(samplerate);
    DigN = ceil(period*samplerate);
    mcalc.DemodSetCalcSamples(DigN);

    mcalc.SignalDescribeFromWaveform(data);
    mcalc.DemodLoadReferenceData(data, true);

    VSA.HW.MeasureSetup(pinMeasure, msrLevel , rfFrequency, -ifFreq, samplerate, DigN, avgs, 900e6, 1e9, (ifFreq));
    VSA.HW.StartMeasure(); 
    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, simDataM);

    mresults.SetDataTimeOut(timeoutDot11);

    evmRmsdB = mresults.DemodGetRmsEvmDb();

    expectedEvmDb = -160.39;

    localTMResult = DLOG.Value(UTL_VOID, evmRmsdB, expectedEvmDb - expectedEvmDbDelta, expectedEvmDb + expectedEvmDbDelta);

    if (localTMResult == TM_FAIL)
    {
        std::cout << "Expected EvmDb: "             << expectedEvmDb             << " Result "<<  evmRmsdB << std::endl;
        std::cout<<"wlanHETB RU8 Result " << localTMResult << std::endl;

        if(globalTMResult == TM_PASS)
            globalTMResult = TM_FAIL;
    }

    //testing RU80M-center RU (reusing calc from up above)
    StringS file4 = "./waveforms/dot11ax_hetb_mcs4_bw80MHz_ltf4x_gi3p2us_fs120MHz_ref120MHz_seed1_216us_232us_cp40_ruAlloc0_ruActctr.urf";
    data.LoadFromFile("ldata", file4);

    VSA.Math.InterleaveComplex(data.iArray, data.qArray, simDataM);
    
    period = data.GetBaseBandPeriodMax();
    samplerate = data.bbSampleRate;

    mcalc.SignalSetSampleRate(samplerate);
    DigN = ceil(period*samplerate);
    mcalc.DemodSetCalcSamples(DigN);

    mcalc.SignalDescribeFromWaveform(data);
    mcalc.DemodLoadReferenceData(data, true);

    VSA.HW.MeasureSetup(pinMeasure, msrLevel , rfFrequency, -ifFreq, samplerate, DigN, avgs, 900e6, 1e9, (ifFreq));
    VSA.HW.StartMeasure(); 
    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, simDataM);

    mresults.SetDataTimeOut(timeoutDot11);

    evmRmsdB = mresults.DemodGetRmsEvmDb();

    expectedEvmDb = -164.55;

    localTMResult = DLOG.Value(UTL_VOID, evmRmsdB, expectedEvmDb - expectedEvmDbDelta, expectedEvmDb + expectedEvmDbDelta);

    if (localTMResult == TM_FAIL)
    {
        std::cout << "Expected EvmDb: "             << expectedEvmDb             << " Result "<<  evmRmsdB << std::endl;
        std::cout<<"wlanHETB RU8 Result " << localTMResult << std::endl;

        if(globalTMResult == TM_PASS)
            globalTMResult = TM_FAIL;
    }

    //testing RU160M-right-center RU (reusing calc from up above)
    StringS file5 = "./waveforms/dot11ax_hetb_mcs7_bw160MHz_ltf2x_gi1p6us_fs250MHz_ref160MHz_seed1_192us_232us_cp40_ruAlloc0_ruActctr_right.urf";
    data.LoadFromFile("ldata", file5);

    VSA.Math.InterleaveComplex(data.iArray, data.qArray, simDataM);
    
    period = data.GetBaseBandPeriodMax();
    samplerate = data.bbSampleRate;

    mcalc.SignalSetSampleRate(samplerate);
    DigN = ceil(period*samplerate);
    mcalc.DemodSetCalcSamples(DigN);

    mcalc.SignalDescribeFromWaveform(data);
    mcalc.DemodLoadReferenceData(data, true);

    VSA.HW.MeasureSetup(pinMeasure, msrLevel , rfFrequency, -ifFreq, samplerate, DigN, avgs, 900e6, 1e9, (ifFreq));
    VSA.HW.StartMeasure(); 
    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, simDataM);

    mresults.SetDataTimeOut(timeoutDot11);

    evmRmsdB = mresults.DemodGetRmsEvmDb();

    expectedEvmDb = -167.36;

    localTMResult = DLOG.Value(UTL_VOID, evmRmsdB, expectedEvmDb - expectedEvmDbDelta, expectedEvmDb + expectedEvmDbDelta);

    if (localTMResult == TM_FAIL)
    {
        std::cout << "Expected EvmDb: "             << expectedEvmDb             << " Result "<<  evmRmsdB << std::endl;
        std::cout<<"wlanHETB RU8 Result " << localTMResult << std::endl;

        if(globalTMResult == TM_PASS)
            globalTMResult = TM_FAIL;
    }

    return(globalTMResult);
}


TMResultM wlanEqualizerSmoother()
{
    TMResultM  localTMResult(TM_PASS);
    VSA.HW.ClearCalcs();

    PinM pinMeasure("RfMeasure");

    StringS wavePathFromList = "./waveforms/dot11be_ehtbeta_mcs13_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref250MHz_seed1_94.4us_200us_cp40_ToBeSmoothed.bin";
    StringS wavePathFromListRef = "./waveforms/dot11be_ehtbeta_mcs13_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref250MHz_seed1_94.4us_200us_cp40_WaveformData2.bin";

    FloatS1D iqInterleavedArray;
    VSA.Math.GetFloatArray(wavePathFromList, iqInterleavedArray);
    FloatM1D capWaveM = iqInterleavedArray;

    FloatS1D iqInterleavedRefArray;
    VSA.Math.GetFloatArray(wavePathFromListRef, iqInterleavedRefArray);
    FloatM1D refWaveM = iqInterleavedRefArray;

    FloatS period = 0.0002;
    FloatS samplerate = 250e6;
    IntS DigN = ceil(period*samplerate);

    WlanCalc mcalc("myCalcName", pinMeasure); 
    mcalc.SignalSetDataCyclicPrefix(CP_1_16TH);
    mcalc.SignalSetPpduFormat(EHT_BETA2);
    mcalc.SignalSetLtfLegnth(HE_LTF_4X);
    mcalc.SignalSetBandwidth(BW_160);
    mcalc.DemodLoadReferenceData(refWaveM, samplerate, true);
    mcalc.SignalSetSampleRate(samplerate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodEnable(true); 
    mcalc.DemodSetSynchronizationMode(DOT11_FREE_RUN);

    mcalc.DemodEnableEqualizerSmoothing(true); 
    mcalc.DemodSetEqualizerSmoothingWindowSize(33); 

    FloatS ifFreq = 280e6;
    FloatS rfFrequency = 2.4e9;
    FloatS msrLevel = 0.0;
    IntS avgs = 1;
    VSA.HW.MeasureSetup(pinMeasure, msrLevel , rfFrequency, -ifFreq, samplerate, DigN, avgs, 900e6, 1e9, (ifFreq));
    VSA.HW.StartMeasure(); 
    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, capWaveM);

    WlanResults mresults("myCalcName", pinMeasure);
    mresults.SetDataTimeOut(timeoutDot11);

    FloatM evmRmsdB = mresults.DemodGetRmsEvmDb();
    
    const FloatS expectedEvmDb = -43.3377; // V1 Optimized
    const FloatS expectedEvmDbDelta = 0.01;

    localTMResult = DLOG.Value(UTL_VOID, evmRmsdB, expectedEvmDb - expectedEvmDbDelta, expectedEvmDb + expectedEvmDbDelta);

    if (localTMResult == TM_FAIL)
    {
        std::cout << "Expected EvmDb: "             << expectedEvmDb             << " Result "<<  evmRmsdB << std::endl;
        std::cout<<"wlanEqualizerSmoother Result " << localTMResult << std::endl;
    }

    return(localTMResult);
}


TMResultM AxSampleClockCorrectionTest()
{
    TMResultM  localTMResult(TM_PASS);
    StringS      dataName;
   
    EVMPARAMS.limitTest.clear();
    StringS waveformName = "sig-11ax160";      
    StringS     waveformPath        ("./waveforms/" + waveformName+".urf");
    
    
    Dot11AxWaveformData waveform;
    waveform.LoadFromFile("mfile", waveformPath);


    StringS filestring("./waveforms/sigCapRedDrg_11ax160_MCS11_300us.bin");
    FloatS1D data(121664);

    VSA.Math.GetFloatArray(filestring, data, Ascii);
    
   
    Dot11axDemodConfiguration config;
    Dot11axDemodOptions opts;
    opts.synchronizationMode = DOT11_TRIGGERED_BURST;
    opts.enablePilotPhaseTracking = true;
    opts.enablePilotMagnitudeTracking = false;
    opts.dbg = 0;  


    FloatM1D capWaveM = data;

    OfdmEvmData results;
    OfdmEvmData results2;
    OfdmEvmData results3;
    OfdmEvmData results4;
    results.enableConstellation = false;
 
    //Run without clock correction. Evm should be poor
    VSA.DOT11.AX.OfdmDemod ( capWaveM, waveform, waveform.refSampleRate,  opts, results, false);
   
   
    //Run with sample clock correction. Should improve evm approx 3dB
    opts.dbg = DOT11AX_DB_SAMPLE_CLK_COMP;  
    VSA.DOT11.AX.OfdmDemod ( capWaveM, waveform, waveform.refSampleRate,  opts, results2, false);
   
   
     
    Dot11AxWaveformDataPc waveform2;

    waveform2.LoadFromFile("mfile2", waveformPath, false);  
    VSA.DOT11.AX.OfdmDemod ( capWaveM, waveform2, waveform2.refSampleRate,  opts, results3, false);
   
    waveform2.LoadFromFile("mfile2", waveformPath, true);
    VSA.DOT11.AX.OfdmDemod ( capWaveM, waveform2, waveform2.refSampleRate,  opts, results4, false);

    localTMResult |= DLOG.Value(UTL_VOID, results.evmdB, -47.15, -47.05);
    localTMResult |= DLOG.Value(UTL_VOID, results2.evmdB, -51.95, -51.93);
    localTMResult |= DLOG.Value(UTL_VOID, results3.evmdB, -51.95, -51.93);
    localTMResult |= DLOG.Value(UTL_VOID, results4.evmdB, -51.95, -51.93);

    if (localTMResult == TM_FAIL)
    {
        std::cout<<"Evm Before Sample Clock Correction: "<< results.evmdB  <<std::endl;
        std::cout<<"Evm After Sample Clock Correction:  "<< results2.evmdB <<std::endl;
        std::cout<<"Evm mfile2 false:  "<< results3.evmdB <<std::endl;
        std::cout<<"Evm mfile2 true:  " << results4.evmdB <<std::endl;
    }

    return(localTMResult);
}

TMResultM AxBaseBandSitelessTest()
{
    TMResultM  localTMResult(TM_NOTEST);
    StringS      dataName;
   
    EVMPARAMS.limitTest.clear();
    StringS waveformName = "dot11ac_9_VHT160M_antenna_1_active_276.400000_total_552.000000_fs_250MHzSrc_200MHzMsr";      
    StringS     waveformPath        ("./waveforms/" + waveformName+".urf");
    
    
    Dot11AxWaveformData waveform;
    waveform.LoadFromFile("mfile", waveformPath);
 
    FloatS1D cplxWave = waveform.refArray[*ActiveSites.Begin()];
    FloatS1D capWave = cplxWave;
    
    FloatS1D ia, qa;
    VSA.Math.DeInterleaveComplex(cplxWave,  ia, qa);
    qa*=0.995;
    VSA.Math.InterleaveComplex(ia, qa, cplxWave);

    Dot11axDemodConfiguration config;
    Dot11axDemodOptions opts;
    opts.synchronizationMode = DOT11_TRIGGERED_BURST;
   
    config.ConfigureFromWaveform(waveform);
    FloatS1D evmResults;
  
    VSA.DOT11.AX.OfdmDemod ( capWave, cplxWave, waveform.refSampleRate, config, opts, evmResults);
    
    if(evmResults[0]>0.32 || evmResults[0]<0.28)
    {
        localTMResult = TM_FAIL;
        std::cout<<"Evm Result = "<<evmResults[0]<<std::endl;
    }
    else localTMResult = TM_PASS;

    return(localTMResult);
}


TMResultM AxBaseBandTest(DOT11AXWAVE axWave, StringS TestID, IntS testNo, BoolS testBurst)
{       
    TMResultM  localTMResult(TM_NOTEST);
    FloatM       measureEvm;
    IntS         tnum(testNo);
    StringS      dataName;
    unsigned     localNoiseSeed = testNo;
    
    IntS testSize;
    
    EVMPARAMS.limitTest.clear();
    Dot11AxTest waveformUnderTest;   
    waveformUnderTest.prepareTimeDomainWaveData(axWave);
    
    
    measureEvm = waveformUnderTest.AxEvmTest();
    dataName = TestID + "_evm_no_noise";
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    
    dataName = TestID + "_evm_noise_008";
    waveformUnderTest.addNoise(0.008, 42);
    measureEvm = waveformUnderTest.AxEvmTest();
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    
    dataName = TestID + "_evm_noise_008_CarrierRotation";
    waveformUnderTest.addCarrierRotation(180.0);
    measureEvm = waveformUnderTest.AxEvmTest();
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    
    dataName = TestID + "_evm_phase_tracking_test_on";
    waveformUnderTest.addPhaseError(20.0);
    waveformUnderTest.setOptions(false, true, LONG_TRAINING_ONLY, DOT11_TRIGGERED);
    measureEvm = waveformUnderTest.AxEvmTest();
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    
    dataName = TestID + "_evm_phase_tracking_test_off";
    waveformUnderTest.setOptions(false, false, LONG_TRAINING_ONLY, DOT11_TRIGGERED);
    measureEvm = waveformUnderTest.AxEvmTest();
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    
    dataName = TestID + "_evm_mag_tracking_test_on";
    waveformUnderTest.addMagnitudeErr();
    waveformUnderTest.setOptions(true, false, LONG_TRAINING_ONLY, DOT11_TRIGGERED);
    measureEvm = waveformUnderTest.AxEvmTest();
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    
    dataName = TestID + "_evm_mag_tracking_test_off";
    waveformUnderTest.setOptions(false, false, LONG_TRAINING_ONLY, DOT11_TRIGGERED);
    measureEvm = waveformUnderTest.AxEvmTest();
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    
    dataName = TestID + "_evm_equalizerMode_longTrainingOnly";
    waveformUnderTest.setOptions(false, false, LONG_TRAINING_ONLY, DOT11_TRIGGERED);
    measureEvm = waveformUnderTest.AxEvmTest();
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    
    dataName = TestID + "_evm_equalizerMode_longTrainingAndData";
    waveformUnderTest.setOptions(false, false, LONG_TRAINING_AND_DATA, DOT11_TRIGGERED);
    measureEvm = waveformUnderTest.AxEvmTest();
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    
    if(testBurst)
    {
        dataName = TestID + "_evm_trigger_burst_test";
        waveformUnderTest.resetToIdeal();
        waveformUnderTest.setOptions(false, true, LONG_TRAINING_ONLY, DOT11_TRIGGERED_BURST);
        measureEvm = waveformUnderTest.AxEvmTest();
        ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    }

    for(std::map<IntS, FloatM>::iterator it = EVMPARAMS.limitTest.begin(); it != EVMPARAMS.limitTest.end(); it++)
    {       
        DLOGMOD.ValueLS(it->second, it->first, localTMResult);
        if (localTMResult == TM_FAIL)
            std::cout << "DLOG values = " << it->first << " EVM = " << it->second << "  Result = " << localTMResult << std::endl;
    }
        
    return localTMResult;
}

void AxCorruptionTest(DOT11AXWAVE axWave, StringS TestID, IntS testNo )
{
    TMResultM  localTMResult(TM_NOTEST);
    FloatM       measureEvm;
    IntS         tnum(testNo);
    
    std::map<IntS, FloatM>  functionalResult;
    
    Dot11AxTest waveformUnderTest;   
    waveformUnderTest.prepareTimeDomainWaveData(axWave);
    
    measureEvm = waveformUnderTest.corruptWaveform(ZEROS);
    ++tnum;  functionalResult[tnum] = measureEvm;
    
    waveformUnderTest.corruptWaveform(TRIGGER_FAILURE);
    ++tnum;  functionalResult[tnum] = measureEvm;
    
    measureEvm = waveformUnderTest.corruptWaveform(NO_BURST);
    ++tnum;  functionalResult[tnum] = measureEvm;
    
    
    measureEvm = waveformUnderTest.corruptWaveform(EVM_ARRAY_MATCH_ERR);
    ++tnum;  functionalResult[tnum] = measureEvm;
    
    //waveformUnderTest.corruptWaveform(SAMPLE_RATE);
    //++tnum;  functionalResult[tnum] = measureEvm;
    
    
    FloatM testCarrierRot = waveformUnderTest.corruptWaveform(CARRIER_ROTATION_CHECK);
    ++tnum; functionalResult[tnum] = testCarrierRot;
    
    FloatM testGaussianNoise = waveformUnderTest.corruptWaveform(GAUSS_NOISE_TEST);
    ++tnum; functionalResult[tnum] = testGaussianNoise;
    
    for(std::map<IntS, FloatM>::iterator it = functionalResult.begin(); it != functionalResult.end(); it++)
    {       
        DLOGMOD.ValueLS(it->second, it->first, localTMResult);
        (it->second).Print();
    }
}


StringS getWaveformAx(DOT11AXWAVE axWave, StringS &waveformName)
{
    waveformName    = "";
    switch(axWave)
    {
        case (dot11ax_11_HESU40M_298us_596us) :         { waveformName = "dot11ax_11_HESU40M_active_298.8_total_596.8_250MSource_50MMsr";               break; }
        case (dot11ax_11_HESU40M_3998us_7995us) :       { waveformName = "dot11ax_11_HESU40M_active_3998_total_7995.2_250MSource_50MMsr";               break; }
        case (dot11ax_11_HESU160M_271us_542us) :        { waveformName = "dot11ax_11_HESU160M_active_271.6_total_542.4_250MSource_200MMsr";             break; }
        case (dot11ax_11_HESU160M_4990us_9980us) :      { waveformName = "dot11ax_11_HESU160M_active_4990.8_total_9980.8_250MSource_200MMsr";           break; }
        
        case (dot11ax_0_HT20M_272us_276us) :            { waveformName = "dot11ac_0_HT20M_antenna_1_active_272.400000_total_276.000000_fs_250MHzSrc_25MHzMsr";          break; }
        case (dot11ax_0_VHT20M_276us_552us) :           { waveformName = "dot11ac_0_VHT20M_antenna_1_active_276.400000_total_552.000000_fs_250MHzSrc_25MHzMsr";         break; }
        case (dot11ax_6_LEG20M_272us_544us) :           { waveformName = "dot11ac_6_E_LEG20M_antenna_1_active_272.400000_total_544.000000_fs_250MHzSrc_25MHzMsr";       break; }
        case (dot11ax_7_HT40M_272us_544us) :            { waveformName = "dot11ac_7_HT40M_antenna_1_active_272.400000_total_544.000000_fs_250MHzSrc_50MHzMsr";          break; }
        case (dot11ax_9_VHT160M_276us_552us) :          { waveformName = "dot11ac_9_VHT160M_antenna_1_active_276.400000_total_552.000000_fs_250MHzSrc_200MHzMsr";       break; }
        case (dot11ax_9_VHT40M_276us_552us) :           { waveformName = "dot11ac_9_VHT40M_antenna_1_active_276.400000_total_552.000000_fs_250MHzSrc_50MHzMsr";         break; }
        case (dot11ax_9_VHT80M_276us_552us) :           { waveformName = "dot11ac_9_VHT80M_antenna_1_active_276.400000_total_552.000000_fs_250MHzSrc_100MHzMsr";        break; }
        case (dot11ax_7_GHT20M_300us_600us) :           { waveformName = "dot11ac_7_GHT20M_antenna_1_active_300.400000_total_600.080000_fs_250MHzSrc_25MHzMsr";         break; }
        case (dot11ax_7_GHT40M_300us_600us) :           { waveformName = "dot11ac_7_GHT40M_antenna_1_active_300.400000_total_600.080000_fs_250MHzSrc_50MHzMsr";         break; }
        
    }    
    StringS  waveformPath ("./waveforms/" + waveformName+".urf");

    waveformName    = axWave.GetEnumName()+CONV.FloatToString(axWave.GetScalarValue());

    return waveformPath;
}

void Dot11AxTest::prepareTimeDomainWaveData(DOT11AXWAVE axWave)
{
    FloatM1D     TimeDomainWaveform;
    StringS      waveForTest;
    StringS      fullPath;
    
    fullPath = getWaveformAx                   (axWave, waveForTest);
    myWaveform.LoadFromFile                     (waveForTest, fullPath);
    
    VSA.Math.InterleaveComplex                  (myWaveform.iArray, myWaveform.qArray, TimeDomainWaveform);
    Channelizer AxChannelizer                   (myWaveform.bbSampleRate, true);   
    IntS channelId = AxChannelizer.AddChannel   (0.0, myWaveform.refSampleRate , myWaveform.refSampleRate);
    AxChannelizer.Channelize                    (TimeDomainWaveform);
    AxChannelizer.RetrieveTimeDomain            (channelId, BBTimeDomainWaveform);
    MeasuredTimeDomainWaveform                  =  BBTimeDomainWaveform;
    
    
    config.ConfigureFromWaveform(myWaveform);
}


FloatM Dot11AxTest::corruptWaveform(Corruption errType)
{
    switch (errType)
    {
        case ZEROS:
            {
                MeasuredTimeDomainWaveform = 0*BBTimeDomainWaveform;
                IntS answer = VSA.DOT11.AX.OfdmDemod(MeasuredTimeDomainWaveform, myWaveform.refArray, myWaveform.refSampleRate, config, options, results, false);
                FloatS catchErr = results.evm[SITE_1];
                if (std::isnan((double)catchErr)) 
                    return -1;
                else
                    return 0;
            }
            break;
         case TRIGGER_FAILURE:
            {               
                MeasuredTimeDomainWaveform = BBTimeDomainWaveform;           
                FloatS waveLength = myWaveform.bbSamples/myWaveform.bbSampleRate;              
                VSA.Math.TimeDelay(MeasuredTimeDomainWaveform, myWaveform.refSampleRate, waveLength/2);
                options.synchronizationMode = DOT11_TRIGGERED;
                IntS answer = VSA.DOT11.AX.OfdmDemod(MeasuredTimeDomainWaveform, myWaveform.refArray, myWaveform.refSampleRate, config, options, results, false);
                FloatS catchErr = results.evm[SITE_1];
                if (std::isnan((double)catchErr)) 
                    return -1;
                else
                    return 0;
            }
            break;
         case NO_BURST:
            {
                FloatM1D singleBurstWaveform = BBTimeDomainWaveform;
                //VSAPlotter::PLOT.BasicLine("Time Domain","time_domain", "full", singleBurstWaveform);
                FloatS dutyCycle = VSA.Math.ComputeWaveformDutyCycle(singleBurstWaveform[SITE_1], myWaveform.refSampleRate);
                
                IntS burstLength = myWaveform.refArray.GetSize()*dutyCycle;
               
                singleBurstWaveform.Resize(burstLength);
                FloatM1D refBurst= myWaveform.refArray;
                refBurst.Resize(burstLength);
                IntS answer = VSA.DOT11.AX.OfdmDemod(singleBurstWaveform, refBurst, myWaveform.refSampleRate, config, options, results, false);
                return results.evm;
            }
            break;
         case EVM_ARRAY_MATCH_ERR:
            {
                MeasuredTimeDomainWaveform = BBTimeDomainWaveform;
                MeasuredTimeDomainWaveform.Resize(1);
                IntS answer = VSA.DOT11.AX.OfdmDemod(MeasuredTimeDomainWaveform, myWaveform.refArray, myWaveform.refSampleRate, config, options, results, false);
                if (answer == -1) 
                    results.evm = -1;
                return results.evm;
            }
            break;
        case SAMPLE_RATE:
            {
                MeasuredTimeDomainWaveform = BBTimeDomainWaveform;
                FloatS failSampleRate = 1e6;
                IntS answer = VSA.DOT11.AX.OfdmDemod(MeasuredTimeDomainWaveform, myWaveform.refArray, failSampleRate, config, options, results, false);
                return results.evm;
            }
            break;
        case GAUSS_NOISE_TEST:
            {
                FloatS1D whiteNoise(100000,0);
                VSA.Math.GaussianNoise(0.0, .01125, whiteNoise);
                
                FloatS binSize = 0.001;
                FloatS totalSize = .1;
                FloatS1D histogram(totalSize/binSize, 0);

                for (int i = 0; i < totalSize/binSize; ++i)
                {
                    for (int j = 0; j < whiteNoise.GetSize(); ++j)
                    {
                        if ((whiteNoise[j] > (binSize*i-0.05)) && (whiteNoise[j] < (binSize*(i+1)-0.05)))
                        {
                            histogram[i] = histogram[i] + 1;
                        }
                    }
                }
                histogram = histogram/whiteNoise.GetSize();
                VSAPlotter::PLOT.BasicLine("Time Domain", "Measure Noise Error", "tag1", histogram);
                
                //create real probability density curve to compare with noise distribution generated by Demod
                FloatS sigmaReal = 0.008;
                FloatS mean =  0.0;
                FloatS increment;

                FloatS1D pDensity(100,0);
                for (int i = 0; i < 100; ++i)
                {
                    increment = i;
                    pDensity[i] = 1/(sqrt(2*3.14*sigmaReal*sigmaReal))*exp(-((increment*binSize-0.05)*(increment*binSize-0.05))/(2.0*sigmaReal*sigmaReal));
                }
                pDensity = pDensity/1000;
                VSAPlotter::PLOT.BasicLine("Time Domain", "Measure Noise Error", "tag2", pDensity);
                
                FloatS dif(0.0);
                FloatS rootMeanSquared(0.0);
                FloatS1D errorPlot(100);
                FloatS yMean(0.0);
                
                for (int i = 0; i < 100; i++)
                {
                    dif = pDensity[i] - histogram[i];
                    errorPlot[i] = sqrt(dif*dif);
                    dif = dif*dif;                   
                    rootMeanSquared = rootMeanSquared + dif;
                    yMean = yMean + pDensity[i];
                }
                
                yMean = yMean/pDensity.GetSize();
                rootMeanSquared = sqrt(rootMeanSquared/pDensity.GetSize())/yMean;
                //VSAPlotter::PLOT.BasicLine("Time Domain", "Measure Noise Error", "tag3", errorPlot);
                return rootMeanSquared;
             }
             break;
             
             case CARRIER_ROTATION_CHECK:
             {
                MeasuredTimeDomainWaveform = BBTimeDomainWaveform;
                FloatS dif(0.0);
                FloatS rootMeanSquared(0.0);
                FloatS1D errorPlot(360);
                FloatS1D measureEvm(360);               
                
                for (IntS i = 0; i < 360; ++i)
                {
                
                    FloatM1D ITimeDomain;
                    FloatM1D QTimeDomain;
                    
                    VSA.Math.DeInterleaveComplex             (MeasuredTimeDomainWaveform, ITimeDomain, QTimeDomain);
                    VSA.Math.CarrierRotation                 (ITimeDomain, QTimeDomain, 1.0);
                    VSA.Math.InterleaveComplex               (ITimeDomain, QTimeDomain, MeasuredTimeDomainWaveform);
    
                    VSA.DOT11.AX.OfdmDemod(MeasuredTimeDomainWaveform, myWaveform.refArray, myWaveform.refSampleRate, config, options, results, false);
                    measureEvm[i] = results.evm[SITE_1];
                    dif = 0.0 - measureEvm[i];
                    dif = dif*dif;
                    errorPlot[i] = dif;
                    rootMeanSquared = rootMeanSquared + dif;
                }
                
                rootMeanSquared = sqrt(rootMeanSquared/360);
                //VSAPlotter::PLOT.BasicLine("Time Domain", "Measure Noise Error", "Mean Squared Error", errorPlot);
                //VSAPlotter::PLOT.BasicLine("Time Domain", "Measure Noise Error", "Evm", measureEvm);
                
                return rootMeanSquared;
             }
             break;
             
         default:
            break;
    }
    return -99.0;
  
}


void Dot11AxTest::addPhaseError(FloatS phaseShift)
{    
    MeasuredTimeDomainWaveform = BBTimeDomainWaveform;
    VSA.Math.FrequencyCorrect(MeasuredTimeDomainWaveform, myWaveform.refSampleRate, phaseShift);
}


void Dot11AxTest::setOptions(bool PilotMagnitudeTracking, bool PilotPhaseTracking, DOT11_EQUALIZER_TRAINING equalizerTraining, DOT11_TRIGGER syncMode )
{
    options.enablePilotMagnitudeTracking                      = PilotMagnitudeTracking; //default is false
    options.enablePilotPhaseTracking                          = PilotPhaseTracking;     //default is true
    options.equalizerTraining                                 = equalizerTraining;      //default is LONG_TRAINING_ONLY
    options.synchronizationMode                               = syncMode;               //default is DOT11_FREE_RUN
}

FloatM Dot11AxTest::AxBandPowerTest()
{
    //JPK For every waveform lets also calculate the spectrum and band power
    RfPowerSpectrum spec;
    spec.CreateFromCplxTime(MeasuredTimeDomainWaveform, myWaveform.refSampleRate, 100e3, 0.0, 0.9);    

    ObwResults obw = spec.GetObw();
    
    FloatM bandPower = spec.GetBandPower(0.0, obw.OccupiedBandwidth[*ActiveSites.Begin()]);

    spec.Plot();
    return(bandPower);
}

FloatM Dot11AxTest::AxEvmTest()
{  

VSA.Library.SetExecutionMode(MODE_PARALLEL);

    FloatM BandPower = AxBandPowerTest();

    IntS answer = VSA.DOT11.AX.OfdmDemod(MeasuredTimeDomainWaveform, myWaveform.refArray, myWaveform.refSampleRate, config, options, results, false);

    if (answer == -1) 
        return -1.0;
    else 
        return results.evm;
}

void evaluateFunction(DOT11AXWAVE axWave)
{
    FloatM measureEvm;
    Dot11AxTest waveformUnderTest;   
    waveformUnderTest.prepareTimeDomainWaveData(axWave);
    
    //ProfileTT::OnStartProfileTTime( 3, "Evaluation timing Start");
    //waveformUnderTest.addQuadErr(2.0);
    //waveformUnderTest.addMagnitudeErr();
    //waveformUnderTest.corruptWaveform(GAUSS_NOISE_TEST);
    waveformUnderTest.addNoise(.008);
    //waveformUnderTest.addPhaseError(20.0);
    //waveformUnderTest.addCarrierRotation(40.0);
    //waveformUnderTest.setOptions(true, true, LONG_TRAINING_AND_DATA, DOT11_TRIGGERED);
    //--waveformUnderTest.addNoise(.008);
    
    
   
    //waveformUnderTest.setOptions(false, false, LONG_TRAINING_ONLY, DOT11_FREE_RUN);
    //--measureEvm = waveformUnderTest.AxEvmTest();
    //measureEvm.Print();
    /*
    StringS Status;
    waveformUnderTest.addNoise(.001);
    for (IntS i = 0; i < 360; ++i)
    {
 
    waveformUnderTest.addCarrierRotation(1.0);
    measureEvm = waveformUnderTest.AxEvmTest();
    Status = i + "  : " + measureEvm;
    Status.Print();
    }*/
    //--std::cout << "Measured Evm is: " << measureEvm << " with seed " << valueSeed << std::endl;
    //double      totalTT               = ProfileTT::OnStopProfileTTime     ()/1000; // in seconds
    //FloatM      measuredTT        = totalTT;
    
    
 }

void evaluateFunctionAC(DOT11ACWAVE acWave)
{
    FloatM measureEvm;
    Dot11AcTest waveformUnderTest;   
    waveformUnderTest.prepareTimeDomainWaveData(acWave);
    
    //waveformUnderTest.addQuadErr(2.0);
    //waveformUnderTest.addMagnitudeErr();
    //waveformUnderTest.addNoise(.008);
    //waveformUnderTest.addPhaseError(20.0);
    //waveformUnderTest.addCarrierRotation(40.0);
    //FloatM ans = waveformUnderTest.corruptWaveform(NO_BURST);
    //ans.Print();
    measureEvm = waveformUnderTest.AcEvmTest();
    std::cout << "Measured Evm is: " << measureEvm << std::endl;
}




                                                                           //Dot11AC Code//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

TMResultM AcBaseBandTest(DOT11ACWAVE acWave, StringS TestID, IntS TestNo)
{       
    TMResultM  localTMResult(TM_NOTEST);
    FloatM       measureEvm;
    IntS         tnum(TestNo);
    StringS      dataName;
    unsigned     localNoiseSeed = TestNo;
    
    // TIME.StopTimer(); // RG:
    
    EVMPARAMS.limitTest.clear();
    Dot11AcTest waveformUnderTest;   
    waveformUnderTest.prepareTimeDomainWaveData(acWave);
    
    measureEvm = waveformUnderTest.AcEvmTest();
    dataName = TestID + "_evm_no_noise";
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    
    dataName = TestID + "_evm_noise_008";
    waveformUnderTest.addNoise(0.004, 42);
    measureEvm = waveformUnderTest.AcEvmTest();
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    
    dataName = TestID + "_evm_noise_008_CarrierRotation";
    waveformUnderTest.addCarrierRotation(20.0);
    measureEvm = waveformUnderTest.AcEvmTest();
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    
    dataName = TestID + "_evm_phase_tracking_test_on";
    waveformUnderTest.addPhaseError(20.0);
    waveformUnderTest.setOptions(AMP_OFF_PHASE_ON, LONG_TRAINING_ONLY, DOT11_TRIGGERED);
    measureEvm = waveformUnderTest.AcEvmTest();
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    
    dataName = TestID + "_evm_phase_tracking_test_off";
    waveformUnderTest.setOptions(AMP_OFF_PHASE_OFF, LONG_TRAINING_ONLY, DOT11_TRIGGERED);
    measureEvm = waveformUnderTest.AcEvmTest();
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    
    dataName = TestID + "_evm_mag_tracking_test_on";
    waveformUnderTest.addMagnitudeErr();
    waveformUnderTest.setOptions(AMP_ON_PHASE_OFF, LONG_TRAINING_ONLY, DOT11_FREE_RUN);
    measureEvm = waveformUnderTest.AcEvmTest();
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    
    dataName = TestID + "_evm_mag_tracking_test_off";
    waveformUnderTest.setOptions(AMP_OFF_PHASE_OFF, LONG_TRAINING_ONLY, DOT11_FREE_RUN);
    measureEvm = waveformUnderTest.AcEvmTest();
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    
    dataName = TestID + "_evm_equalizerMode_longTrainingOnly";
    waveformUnderTest.setOptions(AMP_OFF_PHASE_OFF, LONG_TRAINING_ONLY, DOT11_TRIGGERED);
    measureEvm = waveformUnderTest.AcEvmTest();
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
    
    dataName = TestID + "_evm_equalizerMode_longTrainingAndData";
    waveformUnderTest.setOptions(AMP_OFF_PHASE_OFF, LONG_TRAINING_AND_DATA, DOT11_TRIGGERED);
    measureEvm = waveformUnderTest.AcEvmTest();
    ++tnum;  EVMPARAMS.limitTest[tnum] = measureEvm;
     
    for(std::map<IntS, FloatM>::iterator it = EVMPARAMS.limitTest.begin(); it != EVMPARAMS.limitTest.end(); it++)
    {       
        DLOGMOD.ValueLS(it->second, it->first, localTMResult);
        if (localTMResult == TM_FAIL)
            std::cout << "DLOG values = " << it->first << "  Result = " << localTMResult << std::endl;
    }

    return localTMResult;   
}

StringS getWaveformAc(DOT11ACWAVE acWave, StringS &waveformName)
{
    waveformName    = "";
    switch(acWave)
    {     
        case (dot11ac_0_HT20M_272us_276us) :                           { waveformName = "dot11ac_0_HT20M_antenna_1_active_272.400000_total_276.000000_fs_250MHzSrc_25MHzMsr";              break; }
        case (dot11ac_0_VHT20M_276us_552us) :                        { waveformName = "dot11ac_0_VHT20M_antenna_1_active_276.400000_total_552.000000_fs_250MHzSrc_25MHzMsr";         break; }
        case (dot11ac_6_LEG20M_272us_544us) :                        { waveformName = "dot11ac_6_E_LEG20M_antenna_1_active_272.400000_total_544.000000_fs_250MHzSrc_25MHzMsr";     break; }
        case (dot11ac_7_HT40M_272us_544us) :                           { waveformName = "dot11ac_7_HT40M_antenna_1_active_272.400000_total_544.000000_fs_250MHzSrc_50MHzMsr";              break; }
        case (dot11ac_9_VHT160M_276us_552us) :                       { waveformName = "dot11ac_9_VHT160M_antenna_1_active_276.400000_total_552.000000_fs_250MHzSrc_200MHzMsr";       break; }
        case (dot11ac_9_VHT40M_276us_552us) :                        { waveformName = "dot11ac_9_VHT40M_antenna_1_active_276.400000_total_552.000000_fs_250MHzSrc_50MHzMsr";         break; }
        case (dot11ac_9_VHT80M_276us_552us) :                        { waveformName = "dot11ac_9_VHT80M_antenna_1_active_276.400000_total_552.000000_fs_250MHzSrc_100MHzMsr";            break; }
        case (dot11ac_7_GHT20M_300us_600us) :                        { waveformName = "dot11ac_7_GHT20M_antenna_1_active_300.400000_total_600.080000_fs_250MHzSrc_25MHzMsr";         break; }
        case (dot11ac_7_GHT40M_300us_600us) :                        { waveformName = "dot11ac_7_GHT40M_antenna_1_active_300.400000_total_600.080000_fs_250MHzSrc_50MHzMsr";         break; }
        
    }    
    StringS     waveformPath        ("./waveforms/" + waveformName+".urf");
    waveformName    = acWave.GetEnumName()+CONV.FloatToString(acWave.GetScalarValue());
    return waveformPath;
}


void Dot11AcTest::prepareTimeDomainWaveData(DOT11ACWAVE acWave)
{
    FloatM1D     TimeDomainWaveform;
    StringS      waveForTest;
    StringS      fullPath;
    
    fullPath = getWaveformAc                   (acWave, waveForTest);
    myWaveform.LoadFromFile                     (waveForTest, fullPath);
    
    VSA.Math.InterleaveComplex                  (myWaveform.iArray, myWaveform.qArray, TimeDomainWaveform);
    Channelizer AcChannelizer                   (myWaveform.bbSampleRate, true);   
    IntS channelId = AcChannelizer.AddChannel   (0.0, myWaveform.refSampleRate , myWaveform.refSampleRate);
    AcChannelizer.Channelize                    (TimeDomainWaveform);
    AcChannelizer.RetrieveTimeDomain            (channelId, BBTimeDomainWaveform);
    MeasuredTimeDomainWaveform                  =  BBTimeDomainWaveform;
    
    chanType                                    = (Dot11acChannelType)((int)myWaveform.channelType);
    pilotTracking                               = AMP_OFF_PHASE_ON;
    equalizerTraining                           = LONG_TRAINING_ONLY;
    synchronizationMode                         = DOT11_FREE_RUN;
}
FloatM Dot11AcTest::AcBandPowerTest()
{
 //JPK For every waveform lets also calculate the spectrum and band power
    TIME.StartTimer();
    RfPowerSpectrum spec;
    spec.CreateFromCplxTime(MeasuredTimeDomainWaveform, myWaveform.refSampleRate, 100e3, 0.0, 0.9);    
    FloatS specTime = TIME.StopTimer();
//    std::cout<< "Dot11AcTest::Spectrum Time  = " << specTime <<std::endl;

    ObwResults obw = spec.GetObw();
    
    TIME.StartTimer();
    FloatM bandPower = spec.GetBandPower(0.0, obw.OccupiedBandwidth[*ActiveSites.Begin()]);
    FloatS bpTime = TIME.StopTimer();
//    std::cout<< "Dot11AcTest::BandPower Time  = " << bpTime <<std::endl;
    spec.Plot();
    return(bandPower);


}

FloatM Dot11AcTest::AcEvmTest()
{  
    FloatM BP = AcBandPowerTest();

    IntS answer = VSA.DOT11.AC.Evm(MeasuredTimeDomainWaveform, myWaveform.refArray, chanType, pilotTracking, FloatS(0.0), myWaveform.refSampleRate, equalizerTraining, synchronizationMode, results, false);

    if (answer == -1) 
        return -1.0;
    else 
        return results.evm;
}

void Dot11AcTest::setOptions(Dot11PilotTracking PILOTTRACKING, Dot11EqualizerTraining EQUALIZERTRAINING, Dot11Trigger SYNCHMODE )
{
    pilotTracking                                     = PILOTTRACKING;     //default is true
    equalizerTraining                                 = EQUALIZERTRAINING;      //default is LONG_TRAINING_ONLY
    synchronizationMode                               = SYNCHMODE;               
}

void Dot11AcTest::addPhaseError(FloatS phaseShift)
{    
    MeasuredTimeDomainWaveform = BBTimeDomainWaveform;
    VSA.Math.FrequencyCorrect(MeasuredTimeDomainWaveform, myWaveform.refSampleRate, phaseShift);
}

FloatM Dot11AcTest::corruptWaveform(Corruption errType)
{
    switch (errType)
    {
        case ZEROS:
            {
                MeasuredTimeDomainWaveform = 0*BBTimeDomainWaveform;
                IntS answer = VSA.DOT11.AC.Evm(MeasuredTimeDomainWaveform, myWaveform.refArray, chanType, pilotTracking, FloatS(0.0), myWaveform.refSampleRate, equalizerTraining, synchronizationMode, results, false);
                if (answer == -1) return -1.0;
                else return results.evm;
            }
            break;
         case TRIGGER_FAILURE:
            {               
                MeasuredTimeDomainWaveform = BBTimeDomainWaveform;           
                FloatS waveLength = myWaveform.bbSamples/myWaveform.bbSampleRate;              
                VSA.Math.TimeDelay(MeasuredTimeDomainWaveform, myWaveform.refSampleRate, waveLength/2);
                synchronizationMode = DOT11_TRIGGERED;
                IntS answer = VSA.DOT11.AC.Evm(MeasuredTimeDomainWaveform, myWaveform.refArray, chanType, pilotTracking, FloatS(0.0), myWaveform.refSampleRate, equalizerTraining, synchronizationMode, results, false);
                if (answer == -1) return -1.0;
                else return results.evm;
            }
            break;
         case NO_BURST:
            {
                FloatM1D singleBurstWaveform = BBTimeDomainWaveform;
                //VSAPlotter::PLOT.BasicLine("Time Domain","time_domain", "full", singleBurstWaveform);
                FloatS dutyCycle = VSA.Math.ComputeWaveformDutyCycle(singleBurstWaveform[SITE_1], myWaveform.refSampleRate);
                
                IntS burstLength = myWaveform.refArray.GetSize()*dutyCycle;
                burstLength.Print();
                singleBurstWaveform.Resize(burstLength);
                FloatM1D refBurst= myWaveform.refArray;
                refBurst.Resize(burstLength);
                
                VSAPlotter::PLOT.BasicLine("Time Domain 2","time_domain", "truncated", singleBurstWaveform);
                IntS answer = VSA.DOT11.AC.Evm(singleBurstWaveform, refBurst, chanType, pilotTracking, FloatS(0.0), myWaveform.refSampleRate, equalizerTraining, synchronizationMode, results, true);
                answer.Print();
                if (answer == -1) return -1.0;
                else return results.evm;
            }
            break;
         case EVM_ARRAY_MATCH_ERR:
            {
                MeasuredTimeDomainWaveform = BBTimeDomainWaveform;
                MeasuredTimeDomainWaveform.Resize(1);
                IntS answer = VSA.DOT11.AC.Evm(MeasuredTimeDomainWaveform, myWaveform.refArray, chanType, pilotTracking, FloatS(0.0), myWaveform.refSampleRate, equalizerTraining, synchronizationMode, results, false);
                if (answer == -1) return -1.0;
                else return results.evm;
            }
            break;
        case SAMPLE_RATE:
            {
                MeasuredTimeDomainWaveform = BBTimeDomainWaveform;
                FloatS failSampleRate = 1e6;
                IntS answer = VSA.DOT11.AC.Evm(MeasuredTimeDomainWaveform, myWaveform.refArray, chanType, pilotTracking, FloatS(0.0), myWaveform.refSampleRate, equalizerTraining, synchronizationMode, results, false);
                if (answer == -1) return -1.0;
                else return results.evm;
            }
            break;
         default:
            break;
    }
    return -1.0;
  
}


void LoadFromBin(BINARYAXWAVE waveFromBin, StringS &IwaveformPath, StringS &QwaveformPath )
{
    
    StringS waveformName    = "";
    switch(waveFromBin)
    {
        case (dot11ax_0_HESU20M_LTF_1X_CP_1_16) :                               { waveformName = "dot11ax_CBW20_ExtRange0_MCS0_Up106TRU0_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIBase_HELTF1_UL1_BSS0_SR0_TOPD127_DOPP0_FS20MHZ_N41600_P0.002080_";                 break; }
        case (dot11ax_0_HESU20M_LTF_2X_CP_1_8) :                                { waveformName = "dot11ax_CBW20_ExtRange0_MCS0_Up106TRU0_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIDouble_HELTF2_UL1_BSS0_SR0_TOPD127_DOPP0_FS20MHZ_N44080_P0.002204_";                   break; }
        case (dot11ax_0_HESU20M_LTF_4X_CP_1_4) :                                { waveformName = "dot11ax_CBW20_ExtRange0_MCS0_Up106TRU0_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIQuadruple_HELTF4_UL1_BSS0_SR0_TOPD127_DOPP0_FS20MHZ_N49040_P0.002452_";                    break; }
        case (dot11ax_0_HESU20M_LTF_2X_CP_1_16) :                               { waveformName = "dot11ax_CBW20_ExtRange0_MCS0_Up106TRU0_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIBase_HELTF2_UL1_BSS0_SR0_TOPD127_DOPP0_FS20MHZ_N41664_P0.002083_";                 break; }
        case (dot11ax_0_HESU20M_LTF_4X_CP_1_16) :                               { waveformName = "dot11ax_CBW20_ExtRange0_MCS0_Up106TRU0_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIBase_HELTF4_UL1_BSS0_SR0_TOPD127_DOPP0_FS20MHZ_N41792_P0.002090_";                 break; }
        
        case (dot11ax_1_HESU40M_LTF_1X_CP_1_16) :                               { waveformName = "dot11ax_CBW40_ExtRange0_MCS1_Up106TRU1_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIBase_HELTF1_UL1_BSS0_SR0_TOPD127_DOPP0_FS40MHZ_N83200_P0.002080_";                 break; }
        case (dot11ax_1_HESU40M_LTF_2X_CP_1_8) :                                { waveformName = "dot11ax_CBW40_ExtRange0_MCS1_Up106TRU1_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIDouble_HELTF2_UL1_BSS0_SR0_TOPD127_DOPP0_FS40MHZ_N88160_P0.002204_";                   break; }
        case (dot11ax_1_HESU40M_LTF_4X_CP_1_4) :                                { waveformName = "dot11ax_CBW40_ExtRange0_MCS1_Up106TRU1_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIQuadruple_HELTF4_UL1_BSS0_SR0_TOPD127_DOPP0_FS40MHZ_N98080_P0.002452_";                    break; }
        case (dot11ax_1_HESU40M_LTF_2X_CP_1_16) :                               { waveformName = "dot11ax_CBW40_ExtRange0_MCS1_Up106TRU1_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIBase_HELTF2_UL1_BSS0_SR0_TOPD127_DOPP0_FS40MHZ_N83328_P0.002083_";                 break; }
        case (dot11ax_1_HESU40M_LTF_4X_CP_1_16) :                               { waveformName = "dot11ax_CBW40_ExtRange0_MCS1_Up106TRU1_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIBase_HELTF4_UL1_BSS0_SR0_TOPD127_DOPP0_FS40MHZ_N83584_P0.002090_";                 break; }
        
        case (dot11ax_2_HESU80M_LTF_1X_CP_1_16) :                               { waveformName = "dot11ax_CBW80_ExtRange0_MCS2_Up106TRU1_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIBase_HELTF1_UL1_BSS0_SR0_TOPD127_DOPP0_FS80MHZ_N166400_P0.002080_";                    break; }
        case (dot11ax_2_HESU80M_LTF_2X_CP_1_8) :                                { waveformName = "dot11ax_CBW80_ExtRange0_MCS2_Up106TRU1_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIDouble_HELTF2_UL1_BSS0_SR0_TOPD127_DOPP0_FS80MHZ_N176320_P0.002204_";                  break; }
        case (dot11ax_2_HESU80M_LTF_4X_CP_1_4) :                                { waveformName = "dot11ax_CBW80_ExtRange0_MCS2_Up106TRU1_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIQuadruple_HELTF4_UL1_BSS0_SR0_TOPD127_DOPP0_FS80MHZ_N196160_P0.002452_";                   break; }
        case (dot11ax_2_HESU80M_LTF_2X_CP_1_16) :                               { waveformName = "dot11ax_CBW80_ExtRange0_MCS2_Up106TRU1_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIBase_HELTF2_UL1_BSS0_SR0_TOPD127_DOPP0_FS80MHZ_N166656_P0.002083_";                    break; }
        case (dot11ax_2_HESU80M_LTF_4X_CP_1_16) :                               { waveformName = "dot11ax_CBW80_ExtRange0_MCS2_Up106TRU1_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIBase_HELTF4_UL1_BSS0_SR0_TOPD127_DOPP0_FS80MHZ_N167168_P0.002090_";                    break; }
        
        case (dot11ax_7_HESU160M_LTF_1X_CP_1_16) :                              { waveformName = "dot11ax_CBW160_ExtRange0_MCS7_Up106TRU1_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIBase_HELTF1_UL1_BSS0_SR0_TOPD127_DOPP0_FS160MHZ_N332800_P0.002080_";                  break; }
        case (dot11ax_7_HESU160M_LTF_2X_CP_1_8) :                               { waveformName = "dot11ax_CBW160_ExtRange0_MCS11_Up106TRU0_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIDouble_HELTF2_UL1_BSS0_SR0_TOPD127_DOPP0_FS160MHZ_N25472_P0.000159_";                    break; }
        case (dot11ax_7_HESU160M_LTF_4X_CP_1_4) :                               { waveformName = "dot11ax_CBW160_ExtRange0_MCS11_Up106TRU0_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIQuadruple_HELTF4_UL1_BSS0_SR0_TOPD127_DOPP0_FS160MHZ_N44160_P0.000276_";                 break; }
        case (dot11ax_7_HESU160M_LTF_2X_CP_1_16) :                              { waveformName = "dot11ax_CBW160_ExtRange0_MCS7_Up106TRU1_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIBase_HELTF2_UL1_BSS0_SR0_TOPD127_DOPP0_FS160MHZ_N333312_P0.002083_";                  break; }
        case (dot11ax_7_HESU160M_LTF_4X_CP_1_16) :                              { waveformName = "dot11ax_CBW160_ExtRange0_MCS7_Up106TRU1_Bform1_Bchange1_STBC0_DCM0_CodingLDPC_GIBase_HELTF4_UL1_BSS0_SR0_TOPD127_DOPP0_FS160MHZ_N334336_P0.002090_";                  break; }
    } 

    IwaveformPath       = "./waveforms/rawData/" + waveformName+"iarray.bin";
    QwaveformPath       = "./waveform/rawDatas/" + waveformName+"qarray.bin";
}

void TestFromBin(BINARYAXWAVE waveFromBin, StringS TestID, IntS testNo, Dot11Ax_bandwidth waveBW, Dot11Ax_ltf_length lengthLTF, Dot11Ax_guard_interval guardInterval)
{
     Dot11AxWaveformData  rawWaveform;
     OfdmEvmData                                   results;
     Dot11axDemodConfiguration                     testConfig;
     Dot11axDemodOptions                           testOptions;
     FloatS1D                                      iData;
     FloatS1D                                      qData;
     StringS                                       iArrayPath;
     StringS                                       qArrayPath;
     
     LoadFromBin                                   (waveFromBin, iArrayPath, qArrayPath);
     VSA.Math.GetFloatArray                        (iArrayPath, iData);
     VSA.Math.GetFloatArray                        (qArrayPath, qData);

     
     FloatM1D                                      iDataM = iData;
     FloatM1D                                      qDataM = qData;
     FloatM1D                                      binWaveform;
     VSA.Math.InterleaveComplex                    (iDataM, qDataM, binWaveform);
     FloatS                                        demodBW;
 
    switch(waveBW)
    {
        case ( BW_20 ) :   {demodBW = 20e6; break; }
        case ( BW_40 ) :   {demodBW = 40e6; break; }
        case ( BW_80 ) :   {demodBW = 80e6; break; }
        case ( BW_160 ) :   {demodBW = 160e6; break; }
    }

    testConfig.dataCyclicPrefixLength             = guardInterval;
    testConfig.heLtfLength                        = lengthLTF;
    testConfig.signalBandwidth                    = waveBW;
    //testOptions.dbg = 4;
    VSAPlotter::PLOT.BasicLine("Raw Array", "Time Domain", "Plot 1", binWaveform);
    testOptions.enablePilotPhaseTracking = false;
    testOptions.enablePilotPhaseTracking = false;

    IntS answer = VSA.DOT11.AX.OfdmDemod(binWaveform, binWaveform, demodBW, testConfig, testOptions, results, true);
    results.evm.Print();
}

