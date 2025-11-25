#include <UTL_ModDemod.h>

#include <UTL_ModDemodSpectrumCalc.h>
#include <UTL_ModDemodSpectrumResults.h>
//#include <UTL_ModDemodPowerVsTimeCalc.h>
//#include <UTL_ModDemodPowerVsTimeResults.h>
#include <iostream>

#include "Routines.h"

#include "support_lib/rf/rfUnitTestDebug.h"

const double timeoutSpectrum = (IsLongRunEnvBuild() ? 10000 : 10); //seconds

const StringS SPEC_TEST_1_CAP_NAME = "nr5g_cpofdm_256qam_fr1_100MHz_30kHz_S1_rb273_rboff0_filt-wide_fs245.76MHz_ref122.88MHzACPR_3.6864e+08.vsacap";
const FloatS SPEC_TEST_1_OCCUPIED_BW = 96632832;
const FloatS SPEC_TEST_1_SAMPLE_RATE = 368.64e6;
const FloatS SPEC_TEST_1_RBW = 100e3;
const StringS SPEC_TEST_1_TEST_NAME = "nr5g_100MHz_acpr";

//buffered spectrum modulated complex waveform results  //old results before fixing percent overlap bug
const FloatS SPEC_TEST_1_RESULT_POWER = -15.4156;
const FloatS SPEC_TEST_1_RESULT_ACLR_CENTER_POW = -7.36215;
const FloatS SPEC_TEST_1_RESULT_LOWER_ACLR1 = -42.6572;
const FloatS SPEC_TEST_1_RESULT_UPPER_ACLR1 = -45.5352;
const FloatS SPEC_TEST_1_RESULT_LOWER_ACLR2 = -44.2017;
const FloatS SPEC_TEST_1_RESULT_UPPER_ACLR2 = -48.3449;
const BoolS SPEC_TEST_1_RESULT_MASK_PASS = 0;
const FloatS SPEC_TEST_1_RESULT_RBW = 98304;
const FloatS SPEC_TEST_1_RESULT_START_FREQ = 4.81568e+09;
const FloatS SPEC_TEST_1_RESULT_NUM_BINS = 3750;

//legacy rfPowerSpectrum modulated complex waveform results
const FloatS SPEC_TEST_LEG_1_RESULT_POWER = -15.4156;
const FloatS SPEC_TEST_LEG_1_RESULT_ACLR_CENTER_POW = -7.36215;
const FloatS SPEC_TEST_LEG_1_RESULT_LOWER_ACLR1 = 42.6572;
const FloatS SPEC_TEST_LEG_1_RESULT_UPPER_ACLR1 = 45.5352;
const FloatS SPEC_TEST_LEG_1_RESULT_LOWER_ACLR2 = 44.2017;
const FloatS SPEC_TEST_LEG_1_RESULT_UPPER_ACLR2 = 48.3449;
const BoolS SPEC_TEST_LEG_1_RESULT_MASK_PASS = 0;
const FloatS SPEC_TEST_LEG_1_RESULT_RBW = 98304;
const FloatS SPEC_TEST_LEG_1_RESULT_START_FREQ = 4.81568e+09;
const FloatS SPEC_TEST_LEG_1_RESULT_NUM_BINS = 3750;


const StringS SPEC_TEST_2_CAP_NAME = "nr5g_cpofdm_256qam_fr1_100MHz_30kHz_S1_rb273_rboff0_filt-wide_fs245.76MHz_ref122.88MHzACPR_REAL_7.3728e+08.vsacap";
const FloatS SPEC_TEST_2_OCCUPIED_BW = 96829440;
const FloatS SPEC_TEST_2_SAMPLE_RATE = 737.28e6;
const FloatS SPEC_TEST_2_RBW = 100e3;
const StringS SPEC_TEST_2_TEST_NAME = "nr5g_100MHz_acpr";

//buffered spectrum modulated real waveform results
const FloatS SPEC_TEST_2_RESULT_POWER = -14.3587;
const FloatS SPEC_TEST_2_RESULT_ACLR_CENTER_POW = -6.43031;
const FloatS SPEC_TEST_2_RESULT_LOWER_ACLR1 = -52.5174;
const FloatS SPEC_TEST_2_RESULT_UPPER_ACLR1 = -55.7221;
const FloatS SPEC_TEST_2_RESULT_LOWER_ACLR2 = -54.3408;
const FloatS SPEC_TEST_2_RESULT_UPPER_ACLR2 = -59.585;//-59.57170728;
const BoolS SPEC_TEST_2_RESULT_MASK_PASS = 0;
const FloatS SPEC_TEST_2_RESULT_RBW = 101136;
const FloatS SPEC_TEST_2_RESULT_START_FREQ = 4.81568e+09;
const FloatS SPEC_TEST_2_RESULT_NUM_BINS = 3646;

//legacy rfPowerSpectrum modulated real waveform results
const FloatS SPEC_TEST_LEG_2_RESULT_POWER = -14.3803; // -14.3587; //
const FloatS SPEC_TEST_LEG_2_RESULT_ACLR_CENTER_POW = -6.44688; //-6.43031; //
const FloatS SPEC_TEST_LEG_2_RESULT_LOWER_ACLR1 = 52.4936; //52.5174; //
const FloatS SPEC_TEST_LEG_2_RESULT_UPPER_ACLR1 = 55.6963; // 55.7221; //
const FloatS SPEC_TEST_LEG_2_RESULT_LOWER_ACLR2 = 54.33062362; // 54.3408; //
const FloatS SPEC_TEST_LEG_2_RESULT_UPPER_ACLR2 = 59.57170728;
const BoolS SPEC_TEST_LEG_2_RESULT_MASK_PASS = 0;
const FloatS SPEC_TEST_LEG_2_RESULT_RBW = 98304; // 101136; //
const FloatS SPEC_TEST_LEG_2_RESULT_START_FREQ = 4.81568e+09;
const FloatS SPEC_TEST_LEG_2_RESULT_NUM_BINS = 3751; // 3646;//

TMResultM ModulatedBufferedSpecTest(StringS TestName, StringS fileName, FloatS sampleRate, FloatS rbw, BoolS ComplexMeasure)
{
    TMResultM  localTMResult(TM_PASS);
    FloatS1D simData;
    FloatM1D simDataM;
     StringS		capturePath		("./waveforms/");
     if(ComplexMeasure)
        VSA.Math.GetFloatArray(capturePath+SPEC_TEST_1_CAP_NAME, simData);
     else
        VSA.Math.GetFloatArray(capturePath+ SPEC_TEST_2_CAP_NAME, simData);
        
    simDataM = simData;

    ////////////////////////////////////////////////////
    //                   Dummy Measure Setup                //
    ///////////////////////////////////////////////////
    // std::cout << "Starting Measurement" << std::endl;
    PinM Measure("RfMeasure");  
    FloatS level(0.0);
    FloatS frequency(5e9);
    FloatS measSampleRate      = 200e6;

    FloatS samples             = simDataM.GetSize();
    if(ComplexMeasure)
        samples = samples/2;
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
    
    FloatS bandwidth = 0.0;
    
    if(ComplexMeasure)
        bandwidth = SPEC_TEST_1_OCCUPIED_BW;
    else
        bandwidth = SPEC_TEST_2_OCCUPIED_BW;
    
    ////////////////////////////////////////////////////
    //Buffered Calcs
    ///////////////////////////////////////////////////
    StringS setupName = TestName + "_buff";
    SpectrumCalc measure(setupName, "RfMeasure");

    measure.SetSpectralInversion(false);
    if(ComplexMeasure)
        measure.ComplexSetup(samples, sampleRate, rbw, frequency, 0.0, SPECTRUM_DET_AVG);
    else
        measure.RealSetup(samples, sampleRate, rbw, frequency-sampleRate/4);
    
    measure.SetupBandMeasure("BandPower", frequency+bandwidth/2, bandwidth/2);

    measure.SetupAclrMeasure("utra1", frequency, bandwidth*0.99, bandwidth*0.8, bandwidth*0.5);
    measure.AddAclrChannel("utra2", bandwidth*3/2, bandwidth*0.5);
    
    measure.SetAbsoluteLimit(frequency, bandwidth, -35.0);
    measure.SetAbsoluteLimit(frequency-3/2*bandwidth, -70.0, frequency-bandwidth/2, -35.0);
    measure.SetAbsoluteLimit(frequency+bandwidth/2, -35.0, frequency+3/2*bandwidth, -70.0);
    measure.SetupMaskMarginBand("full_bw", frequency, 3*bandwidth);

    VSA.HW.StartCalcs( measure, RF_DATA_RAW,simDataM);
   // measure.Execute(RF_DATA_RAW, simDataM);

    SpectrumResults result(setupName, "RfMeasure");
    result.SetDataTimeOut(timeoutSpectrum);


    FloatM powerBuff = result.GetBandPower("BandPower" );
    FloatM centerChanBuff = result.GetAclrCenterChannelPower();

    
    FloatM lowerAclr1Buff = result.GetAclrResult("utra1", LOWER_CHANNEL);
    FloatM upperAclr1Buff = result.GetAclrResult("utra1", UPPER_CHANNEL);
    FloatM lowerAclr2Buff = result.GetAclrResult("utra2", LOWER_CHANNEL);
    FloatM upperAclr2Buff = result.GetAclrResult("utra2", UPPER_CHANNEL);
    
    BoolM maskPassBuff = result.GetMaskResult();
    
    FloatM specRbwBuff = measure.GetRbw();
    FloatM specStartFreqBuff = measure.GetStartFrequency();
    FloatS specNumBinsBuff = measure.GetNumFrequencyBins();
    
    result.Plot();
    
    if(ComplexMeasure){
        localTMResult |= DLOG.Value(UTL_VOID, powerBuff, SPEC_TEST_1_RESULT_POWER - 0.001, SPEC_TEST_1_RESULT_POWER + 0.001);
        localTMResult |= DLOG.Value(UTL_VOID, centerChanBuff, SPEC_TEST_1_RESULT_ACLR_CENTER_POW - 0.001, SPEC_TEST_1_RESULT_ACLR_CENTER_POW + 0.001);
        localTMResult |= DLOG.Value(UTL_VOID, lowerAclr1Buff, SPEC_TEST_1_RESULT_LOWER_ACLR1 - 0.01, SPEC_TEST_1_RESULT_LOWER_ACLR1 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, upperAclr1Buff, SPEC_TEST_1_RESULT_UPPER_ACLR1 - 0.01, SPEC_TEST_1_RESULT_UPPER_ACLR1 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, lowerAclr2Buff, SPEC_TEST_1_RESULT_LOWER_ACLR2 - 0.01, SPEC_TEST_1_RESULT_LOWER_ACLR2 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, upperAclr2Buff, SPEC_TEST_1_RESULT_UPPER_ACLR2 - 0.01, SPEC_TEST_1_RESULT_UPPER_ACLR2 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, IntM(maskPassBuff), IntM(0), IntM(0));
        localTMResult |= DLOG.Value(UTL_VOID, specRbwBuff, SPEC_TEST_1_RESULT_RBW, SPEC_TEST_1_RESULT_RBW);
        localTMResult |= DLOG.Value(UTL_VOID, specStartFreqBuff, SPEC_TEST_1_RESULT_START_FREQ, SPEC_TEST_1_RESULT_START_FREQ);
        localTMResult |= DLOG.Value(UTL_VOID, specNumBinsBuff, SPEC_TEST_1_RESULT_NUM_BINS, SPEC_TEST_1_RESULT_NUM_BINS);
        
        if (localTMResult == TM_FAIL)
        {
            std::cout << "Expected1 = " << SPEC_TEST_1_RESULT_POWER << " Result = " <<  powerBuff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_ACLR_CENTER_POW << " Result = " <<  centerChanBuff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_LOWER_ACLR1 << " Result = " <<  lowerAclr1Buff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_UPPER_ACLR1 << " Result = " <<  upperAclr1Buff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_LOWER_ACLR2 << " Result = " << lowerAclr2Buff  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_UPPER_ACLR2 << " Result = " << upperAclr2Buff  << std::endl;
            std::cout << "Expected = " << false << " Result = " <<  maskPassBuff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_RBW << " Result = " <<  specRbwBuff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_START_FREQ << " Result = " << specStartFreqBuff  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_NUM_BINS << " Result = " <<  specNumBinsBuff << std::endl;
        }
    }
    else {
        localTMResult |= DLOG.Value(UTL_VOID, powerBuff, SPEC_TEST_2_RESULT_POWER - 0.001, SPEC_TEST_2_RESULT_POWER + 0.001);
        localTMResult |= DLOG.Value(UTL_VOID, centerChanBuff, SPEC_TEST_2_RESULT_ACLR_CENTER_POW - 0.001, SPEC_TEST_2_RESULT_ACLR_CENTER_POW + 0.001);
        localTMResult |= DLOG.Value(UTL_VOID, lowerAclr1Buff, SPEC_TEST_2_RESULT_LOWER_ACLR1 - 0.01, SPEC_TEST_2_RESULT_LOWER_ACLR1 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, upperAclr1Buff, SPEC_TEST_2_RESULT_UPPER_ACLR1 - 0.01, SPEC_TEST_2_RESULT_UPPER_ACLR1 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, lowerAclr2Buff, SPEC_TEST_2_RESULT_LOWER_ACLR2 - 0.01, SPEC_TEST_2_RESULT_LOWER_ACLR2 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, upperAclr2Buff, SPEC_TEST_2_RESULT_UPPER_ACLR2 - 0.01, SPEC_TEST_2_RESULT_UPPER_ACLR2 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, IntM(maskPassBuff), IntM(0), IntM(0));
        localTMResult |= DLOG.Value(UTL_VOID, specRbwBuff, SPEC_TEST_2_RESULT_RBW-1, SPEC_TEST_2_RESULT_RBW+1);
        localTMResult |= DLOG.Value(UTL_VOID, specStartFreqBuff, SPEC_TEST_2_RESULT_START_FREQ-1, SPEC_TEST_2_RESULT_START_FREQ+1);
        localTMResult |= DLOG.Value(UTL_VOID, specNumBinsBuff, SPEC_TEST_2_RESULT_NUM_BINS, SPEC_TEST_2_RESULT_NUM_BINS);
        
        if (localTMResult == TM_FAIL)
        {
            std::cout << "Expected2 = " << SPEC_TEST_2_RESULT_POWER << " Result = " <<  powerBuff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_ACLR_CENTER_POW << " Result = " <<  centerChanBuff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_LOWER_ACLR1 << " Result = " <<  lowerAclr1Buff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_UPPER_ACLR1 << " Result = " <<  upperAclr1Buff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_LOWER_ACLR2 << " Result = " << lowerAclr2Buff  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_UPPER_ACLR2 << " Result = " << upperAclr2Buff  << std::endl;
            std::cout << "Expected = " << false << " Result = " <<  maskPassBuff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_RBW << " Result = " <<  specRbwBuff << std::endl;
            double tempVar  = SPEC_TEST_2_RESULT_START_FREQ; printf("Expected = %f", tempVar);
            double tempVar1;
            printf("   Resulted =");
            for (SiteIter sIter = ActiveSites.Begin(); !sIter.End(); ++sIter)
            {
                tempVar1 = specStartFreqBuff[*sIter];
                printf(" %f ", tempVar1);
            }
            printf("\n");
            
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_NUM_BINS << " Result = " <<  specNumBinsBuff << std::endl;
        }
    }
    
    VSA.HW.ClearCalcs();

    //ObwResults specObwBuff = result.GetObw(); //this one is very slow
    return localTMResult;
}

TMResultM BufferedSpecDisabledTest(StringS TestName, StringS fileName, FloatS sampleRate, FloatS rbw, BoolS ComplexMeasure)
{
    TMResultM  localTMResult(TM_PASS);
    FloatS1D simData;
    FloatM1D simDataM;
     StringS		capturePath		("./waveforms/");
     if(ComplexMeasure)
        VSA.Math.GetFloatArray(capturePath+SPEC_TEST_1_CAP_NAME, simData);
     else
        VSA.Math.GetFloatArray(capturePath+ SPEC_TEST_2_CAP_NAME, simData);
        
    simDataM = simData;

    ////////////////////////////////////////////////////
    //                   Dummy Measure Setup                //
    ///////////////////////////////////////////////////
    PinM Measure("RfMeasure");  
    FloatS level(0.0);
    FloatS frequency(5e9);
    FloatS measSampleRate      = 200e6;

    FloatS samples             = simDataM.GetSize();
    if(ComplexMeasure)
        samples = samples/2;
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
    
    FloatS bandwidth = 0.0;
    
    if(ComplexMeasure)
        bandwidth = SPEC_TEST_1_OCCUPIED_BW;
    else
        bandwidth = SPEC_TEST_2_OCCUPIED_BW;
    
    ////////////////////////////////////////////////////
    //Buffered Calcs
    ///////////////////////////////////////////////////
    StringS setupName = TestName + "_buff";
    SpectrumCalc measure(setupName, "RfMeasure");

    measure.SetSpectralInversion(false);
    if(ComplexMeasure)
        measure.ComplexSetup(samples, sampleRate, rbw, frequency, 0.0, SPECTRUM_DET_AVG);
    else
        measure.RealSetup(samples, sampleRate, rbw, frequency-sampleRate/4);
    
    measure.SetupBandMeasure("BandPower", frequency+bandwidth/2, bandwidth/2);

    measure.SetupAclrMeasure("utra1", frequency, bandwidth*0.99, bandwidth*0.8, bandwidth*0.5);
    measure.AddAclrChannel("utra2", bandwidth*3/2, bandwidth*0.5);
    
    measure.SetAbsoluteLimit(frequency, bandwidth, -35.0);
    measure.SetAbsoluteLimit(frequency-3/2*bandwidth, -70.0, frequency-bandwidth/2, -35.0);
    measure.SetAbsoluteLimit(frequency+bandwidth/2, -35.0, frequency+3/2*bandwidth, -70.0);
    measure.SetupMaskMarginBand("full_bw", frequency, 3*bandwidth);

    // std::cout << measure << std::endl;
    
    measure.SpectrumEnable(false);

    VSA.HW.StartCalcs( measure, RF_DATA_RAW,simDataM);
   // measure.Execute(RF_DATA_RAW, simDataM);

    SpectrumResults result(setupName, "RfMeasure");
    result.SetDataTimeOut(timeoutSpectrum);

    FloatM powerBuff = result.GetBandPower("BandPower" );
    FloatM centerChanBuff = result.GetAclrCenterChannelPower();

    
    FloatM lowerAclr1Buff = result.GetAclrResult("utra1", LOWER_CHANNEL);
    FloatM upperAclr1Buff = result.GetAclrResult("utra1", UPPER_CHANNEL);
    FloatM lowerAclr2Buff = result.GetAclrResult("utra2", LOWER_CHANNEL);
    FloatM upperAclr2Buff = result.GetAclrResult("utra2", UPPER_CHANNEL);
    
    BoolM maskPassBuff = result.GetMaskResult();
    
    FloatM specRbwBuff = measure.GetRbw();
    FloatM specStartFreqBuff = measure.GetStartFrequency();
    FloatS specNumBinsBuff = measure.GetNumFrequencyBins();
    
    result.Plot();
    
    FloatM disabledDefault = -999;
    
    if(ComplexMeasure){
        localTMResult |= DLOG.Value(UTL_VOID, powerBuff, disabledDefault - 0.001, disabledDefault + 0.001);
        localTMResult |= DLOG.Value(UTL_VOID, centerChanBuff, disabledDefault - 0.001, disabledDefault + 0.001);
        localTMResult |= DLOG.Value(UTL_VOID, lowerAclr1Buff, 0 - 0.01, 0 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, upperAclr1Buff, 0 - 0.01, 0 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, lowerAclr2Buff, 0 - 0.01, 0 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, upperAclr2Buff, 0 - 0.01, 0 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, IntM(maskPassBuff), IntM(0), IntM(0));
        localTMResult |= DLOG.Value(UTL_VOID, specRbwBuff, SPEC_TEST_1_RESULT_RBW, SPEC_TEST_1_RESULT_RBW);
        localTMResult |= DLOG.Value(UTL_VOID, specStartFreqBuff, SPEC_TEST_1_RESULT_START_FREQ, SPEC_TEST_1_RESULT_START_FREQ);
        localTMResult |= DLOG.Value(UTL_VOID, specNumBinsBuff, SPEC_TEST_1_RESULT_NUM_BINS, SPEC_TEST_1_RESULT_NUM_BINS);
        
        if (localTMResult == TM_FAIL)
        {
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_POWER << " Result = " <<  powerBuff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_ACLR_CENTER_POW << " Result = " <<  centerChanBuff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_LOWER_ACLR1 << " Result = " <<  lowerAclr1Buff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_UPPER_ACLR1 << " Result = " <<  upperAclr1Buff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_LOWER_ACLR2 << " Result = " << lowerAclr2Buff  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_UPPER_ACLR2 << " Result = " << upperAclr2Buff  << std::endl;
            std::cout << "Expected = " << false << " Result = " <<  maskPassBuff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_RBW << " Result = " <<  specRbwBuff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_START_FREQ << " Result = " << specStartFreqBuff  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_NUM_BINS << " Result = " <<  specNumBinsBuff << std::endl;
        }
    }
    else {
        localTMResult |= DLOG.Value(UTL_VOID, powerBuff, disabledDefault - 0.001, disabledDefault + 0.001);
        localTMResult |= DLOG.Value(UTL_VOID, centerChanBuff, disabledDefault - 0.001, disabledDefault + 0.001);
        localTMResult |= DLOG.Value(UTL_VOID, lowerAclr1Buff, 0 - 0.01, 0 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, upperAclr1Buff, 0 - 0.01, 0 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, lowerAclr2Buff, 0 - 0.01, 0 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, upperAclr2Buff, 0 - 0.01, 0 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, IntM(maskPassBuff), IntM(0), IntM(0));
        localTMResult |= DLOG.Value(UTL_VOID, specRbwBuff, SPEC_TEST_2_RESULT_RBW, SPEC_TEST_2_RESULT_RBW);
        localTMResult |= DLOG.Value(UTL_VOID, specStartFreqBuff, SPEC_TEST_2_RESULT_START_FREQ, SPEC_TEST_2_RESULT_START_FREQ);
        localTMResult |= DLOG.Value(UTL_VOID, specNumBinsBuff, SPEC_TEST_2_RESULT_NUM_BINS, SPEC_TEST_2_RESULT_NUM_BINS);
        
        if (localTMResult == TM_FAIL)
        {
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_POWER << " Result = " <<  powerBuff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_ACLR_CENTER_POW << " Result = " <<  centerChanBuff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_LOWER_ACLR1 << " Result = " <<  lowerAclr1Buff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_UPPER_ACLR1 << " Result = " <<  upperAclr1Buff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_LOWER_ACLR2 << " Result = " << lowerAclr2Buff  << std::endl;
            std::cout << "Expected = " << false << " Result = " <<  maskPassBuff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_RBW << " Result = " <<  specRbwBuff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_START_FREQ << " Result = " << specStartFreqBuff  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_NUM_BINS << " Result = " <<  specNumBinsBuff << std::endl;
        }
    }
    
    VSA.HW.ClearCalcs();

    return localTMResult;
}

const FloatS SPEC_TEST_MASK_LOW_MARGIN = -0.039365;
const FloatS SPEC_TEST_MASK_HIGH_MARGIN = 6.50882;

const FloatS SPEC_TEST_REAL_MASK_LOW_MARGIN = 19.6594;
const FloatS SPEC_TEST_REAL_MASK_HIGH_MARGIN = 17.7491;

TMResultM MaskTest(StringS TestName, StringS fileName, FloatS sampleRate, FloatS rbw, BoolS ComplexMeasure)
{
    TMResultM  localTMResult(TM_PASS);
    FloatS1D simData;
    FloatM1D simDataM;
     StringS		capturePath		("./waveforms/");
     if(ComplexMeasure)
        VSA.Math.GetFloatArray(capturePath+SPEC_TEST_1_CAP_NAME, simData);
     else
        VSA.Math.GetFloatArray(capturePath+ SPEC_TEST_2_CAP_NAME, simData);
        
    simDataM = simData;

    ////////////////////////////////////////////////////
    //                   Dummy Measure Setup                //
    ///////////////////////////////////////////////////
    PinM Measure("RfMeasure");  
    FloatS level(0.0);
    FloatS frequency(5e9);
    FloatS measSampleRate      = 200e6;

    FloatS samples             = simDataM.GetSize();
    if(ComplexMeasure)
        samples = samples/2;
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
    
    FloatS bandwidth = 0.0;
    

        bandwidth = 100e6;

    
    ////////////////////////////////////////////////////
    //Buffered Calcs
    ///////////////////////////////////////////////////
    VSA.HW.ClearCalcs();
    
    StringS setupName = TestName + "_buff";
    SpectrumCalc measure(setupName, "RfMeasure");

    if(ComplexMeasure)
        measure.ComplexSetup(samples, sampleRate, rbw, frequency);
    else
        measure.RealSetup(samples, sampleRate, rbw, frequency-sampleRate/4, 0.5, SPECTRUM_DET_AVG);
    
    measure.SetReferenceBandwidth(frequency, bandwidth, PEAK_POWER);
    measure.SetRelativeLimit(frequency, bandwidth, 0);
    measure.SetRelativeLimit(frequency-3/2*bandwidth, -30.0, frequency-bandwidth/2, 0.0);
    measure.SetRelativeLimit(frequency+bandwidth/2, 0.0,frequency+3/2*bandwidth, -35.0);
    measure.SetupMaskMarginBand("left_side", frequency-bandwidth, bandwidth);
    measure.SetupMaskMarginBand("right_side", frequency+bandwidth, bandwidth);

    VSA.HW.StartCalcs(measure, RF_DATA_RAW,  simDataM);

    SpectrumResults result(setupName, Measure);
    result.SetDataTimeOut(timeoutSpectrum);
    
    FloatM lowerMargin = result.GetMinMaskMargin("left_side");
    FloatM upperMargin = result.GetMinMaskMargin("right_side");
    
    BoolM maskPass = result.GetMaskResult();

    if(ComplexMeasure){
        localTMResult |= DLOG.Value(UTL_VOID, lowerMargin, SPEC_TEST_MASK_LOW_MARGIN - 0.001, SPEC_TEST_MASK_LOW_MARGIN + 0.001);
        localTMResult |= DLOG.Value(UTL_VOID, upperMargin, SPEC_TEST_MASK_HIGH_MARGIN - 0.001, SPEC_TEST_MASK_HIGH_MARGIN + 0.001);
        localTMResult |= DLOG.Value(UTL_VOID, IntM(maskPass), IntM(0), IntM(0));
        
        if (localTMResult == TM_FAIL)
        {
            std::cout << "Expected = " << SPEC_TEST_MASK_LOW_MARGIN << " Result = " <<  lowerMargin << std::endl;
            std::cout << "Expected = " << SPEC_TEST_MASK_HIGH_MARGIN << " Result = " <<  upperMargin << std::endl;
            std::cout << "Expected = " << false << " Result = " <<  maskPass << std::endl;
        }
    }
    else {
        localTMResult |= DLOG.Value(UTL_VOID, lowerMargin, SPEC_TEST_REAL_MASK_LOW_MARGIN - 0.001, SPEC_TEST_REAL_MASK_LOW_MARGIN + 0.001);
        localTMResult |= DLOG.Value(UTL_VOID, upperMargin, SPEC_TEST_REAL_MASK_HIGH_MARGIN - 0.001, SPEC_TEST_REAL_MASK_HIGH_MARGIN + 0.001);
        localTMResult |= DLOG.Value(UTL_VOID, IntM(maskPass), IntM(1), IntM(1));
        
        if (localTMResult == TM_FAIL)
        {
            std::cout << "Expected = " << SPEC_TEST_REAL_MASK_LOW_MARGIN << " Result = " <<  lowerMargin << std::endl;
            std::cout << "Expected = " << SPEC_TEST_REAL_MASK_HIGH_MARGIN << " Result = " <<  upperMargin << std::endl;
            std::cout << "Expected = " << true << " Result = " <<  maskPass << std::endl;
        }
    }
    
    VSA.HW.ClearCalcs();

    return localTMResult;
}

TMResultM ModulatedSpecTest(StringS TestName, StringS fileName, FloatS sampleRate, FloatS rbw, BoolS ComplexMeasure)
{
    TMResultM  localTMResult(TM_PASS);
    FloatS1D simData;
    FloatM1D simDataM;
     StringS		capturePath		("./waveforms/");
     if(ComplexMeasure)
        VSA.Math.GetFloatArray(capturePath+SPEC_TEST_1_CAP_NAME, simData);
     else
        VSA.Math.GetFloatArray(capturePath+ SPEC_TEST_2_CAP_NAME, simData);
        
    simDataM = simData;

    ////////////////////////////////////////////////////
    //                   Dummy Measure Setup                //
    ///////////////////////////////////////////////////
    PinM Measure("RfMeasure");  
    FloatS level(0.0);
    FloatS frequency(5e9);
    FloatS measSampleRate      = 200e6;

    FloatS samples             = simDataM.GetSize();
    if(ComplexMeasure)
        samples = samples/2;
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
    
    FloatS bandwidth = 0.0;
    
    if(ComplexMeasure)
        bandwidth = SPEC_TEST_1_OCCUPIED_BW;
    else
        bandwidth = SPEC_TEST_2_OCCUPIED_BW;
    
    ////////////////////////////////////////////////////
    //RfPowerSpectrum Calcs
    ///////////////////////////////////////////////////
    RfPowerSpectrum spec;
    spec.SetSpectralInversion(false);
    if(ComplexMeasure)
        spec.CreateFromCplxTime(simDataM, sampleRate, rbw, frequency);
    else
        spec.CreateFromRealTime(simDataM, sampleRate, rbw, frequency - sampleRate/4);
    
    spec.SetBandMarker(frequency, bandwidth, -35.0);
    spec.SetLinearMarker(frequency-3/2*bandwidth, -70.0, frequency-bandwidth/2, -35.0);
    spec.SetLinearMarker(frequency+bandwidth/2, -35.0, frequency+3/2*bandwidth, -70.0);
    BoolM maskPass = spec.MarkerMask(frequency, 3*bandwidth);

    
    FloatM power = spec.GetBandPower(frequency+bandwidth/2, bandwidth/2);

    FloatM centerChan = spec.GetBandPower(frequency, bandwidth*0.99);
    FloatM lowerChan1 = spec.GetBandPower(frequency-bandwidth*0.8, bandwidth*0.5);
    FloatM upperChan1 = spec.GetBandPower(frequency+bandwidth*0.8, bandwidth*0.5);
    FloatM lowerAclr1 = centerChan - lowerChan1;
    FloatM upperAclr1 = centerChan - upperChan1;
    
    FloatM lowerChan2 = spec.GetBandPower(frequency-bandwidth*3/2, bandwidth*0.5);
    FloatM upperChan2 = spec.GetBandPower(frequency+bandwidth*3/2, bandwidth*0.5);
    FloatM lowerAclr2 = centerChan - lowerChan2;
    FloatM upperAclr2 = centerChan - upperChan2;
    
    
    FloatM specRbw = spec.GetRbw();
    FloatM specStartFreq = spec.GetStartFrequency();
    FloatS specNumBins = spec.GetNumFrequencyBins();
    
    if(ComplexMeasure){
        localTMResult |= DLOG.Value(UTL_VOID, power, SPEC_TEST_LEG_1_RESULT_POWER - 0.001, SPEC_TEST_LEG_1_RESULT_POWER + 0.001);
        localTMResult |= DLOG.Value(UTL_VOID, centerChan, SPEC_TEST_LEG_1_RESULT_ACLR_CENTER_POW - 0.001, SPEC_TEST_LEG_1_RESULT_ACLR_CENTER_POW + 0.001);
        localTMResult |= DLOG.Value(UTL_VOID, lowerAclr1, SPEC_TEST_LEG_1_RESULT_LOWER_ACLR1 - 0.01, SPEC_TEST_LEG_1_RESULT_LOWER_ACLR1 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, upperAclr1, SPEC_TEST_LEG_1_RESULT_UPPER_ACLR1 - 0.01, SPEC_TEST_LEG_1_RESULT_UPPER_ACLR1 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, lowerAclr2, SPEC_TEST_LEG_1_RESULT_LOWER_ACLR2 - 0.01, SPEC_TEST_LEG_1_RESULT_LOWER_ACLR2 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, upperAclr2, SPEC_TEST_LEG_1_RESULT_UPPER_ACLR2 - 0.01, SPEC_TEST_LEG_1_RESULT_UPPER_ACLR2 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, IntM(maskPass), IntM(0), IntM(0));
        localTMResult |= DLOG.Value(UTL_VOID, specRbw, SPEC_TEST_LEG_1_RESULT_RBW, SPEC_TEST_LEG_1_RESULT_RBW);
        localTMResult |= DLOG.Value(UTL_VOID, specStartFreq, SPEC_TEST_LEG_1_RESULT_START_FREQ, SPEC_TEST_LEG_1_RESULT_START_FREQ);
        localTMResult |= DLOG.Value(UTL_VOID, specNumBins, SPEC_TEST_LEG_1_RESULT_NUM_BINS, SPEC_TEST_LEG_1_RESULT_NUM_BINS);
        
        if (localTMResult == TM_FAIL)
        {
            std::cout << "Expected3 = " << SPEC_TEST_LEG_1_RESULT_POWER << " Result = " <<  power << std::endl;
            std::cout << "Expected = " << SPEC_TEST_LEG_1_RESULT_ACLR_CENTER_POW << " Result = " <<  centerChan << std::endl;
            std::cout << "Expected = " << SPEC_TEST_LEG_1_RESULT_LOWER_ACLR1 << " Result = " <<  lowerAclr1 << std::endl;
            std::cout << "Expected = " << SPEC_TEST_LEG_1_RESULT_UPPER_ACLR1 << " Result = " <<  upperAclr1 << std::endl;
            std::cout << "Expected = " << SPEC_TEST_LEG_1_RESULT_LOWER_ACLR2 << " Result = " << lowerAclr2  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_LEG_1_RESULT_UPPER_ACLR2 << " Result = " << upperAclr2  << std::endl;
            std::cout << "Expected = " << false << " Result = " <<  maskPass << std::endl;
            std::cout << "Expected = " << SPEC_TEST_LEG_1_RESULT_RBW << " Result = " <<  specRbw << std::endl;
            std::cout << "Expected = " << SPEC_TEST_LEG_1_RESULT_START_FREQ << " Result = " << specStartFreq  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_LEG_1_RESULT_NUM_BINS << " Result = " <<  specNumBins << std::endl;
        }
    }
    else {
        localTMResult |= DLOG.Value(UTL_VOID, power, SPEC_TEST_LEG_2_RESULT_POWER - 0.001, SPEC_TEST_LEG_2_RESULT_POWER + 0.001);
//        localTMResult.Print();
        localTMResult |= DLOG.Value(UTL_VOID, centerChan, SPEC_TEST_LEG_2_RESULT_ACLR_CENTER_POW - 0.001, SPEC_TEST_LEG_2_RESULT_ACLR_CENTER_POW + 0.001);
//        localTMResult.Print();
        localTMResult |= DLOG.Value(UTL_VOID, lowerAclr1, SPEC_TEST_LEG_2_RESULT_LOWER_ACLR1 - 0.01, SPEC_TEST_LEG_2_RESULT_LOWER_ACLR1 + 0.01);
//        localTMResult.Print();
        localTMResult |= DLOG.Value(UTL_VOID, upperAclr1, SPEC_TEST_LEG_2_RESULT_UPPER_ACLR1 - 0.01, SPEC_TEST_LEG_2_RESULT_UPPER_ACLR1 + 0.01);
//        localTMResult.Print();
        localTMResult |= DLOG.Value(UTL_VOID, lowerAclr2, SPEC_TEST_LEG_2_RESULT_LOWER_ACLR2 - 0.01, SPEC_TEST_LEG_2_RESULT_LOWER_ACLR2 + 0.01);
//        localTMResult.Print();
        localTMResult |= DLOG.Value(UTL_VOID, upperAclr2, SPEC_TEST_LEG_2_RESULT_UPPER_ACLR2 - 0.01, SPEC_TEST_LEG_2_RESULT_UPPER_ACLR2 + 0.01);
//        localTMResult.Print();
        localTMResult |= DLOG.Value(UTL_VOID, IntM(maskPass), IntM(0), IntM(0));
//        localTMResult.Print();
        localTMResult |= DLOG.Value(UTL_VOID, specRbw, SPEC_TEST_LEG_2_RESULT_RBW-1, SPEC_TEST_LEG_2_RESULT_RBW+1);
//        localTMResult.Print();
        localTMResult |= DLOG.Value(UTL_VOID, specStartFreq, SPEC_TEST_LEG_2_RESULT_START_FREQ-1, SPEC_TEST_LEG_2_RESULT_START_FREQ+1);
//        localTMResult.Print();
        localTMResult |= DLOG.Value(UTL_VOID, specNumBins, SPEC_TEST_LEG_2_RESULT_NUM_BINS, SPEC_TEST_LEG_2_RESULT_NUM_BINS);
//        localTMResult.Print();
        
        if (localTMResult == TM_FAIL)
        {
            std::cout << "Expected4 = " << SPEC_TEST_LEG_2_RESULT_POWER << " Result = " <<  power << std::endl;
            std::cout << "Expected = " << SPEC_TEST_LEG_2_RESULT_ACLR_CENTER_POW << " Result = " <<  centerChan << std::endl;
            std::cout << "Expected = " << SPEC_TEST_LEG_2_RESULT_LOWER_ACLR1 << " Result = " <<  lowerAclr1 << std::endl;
            std::cout << "Expected = " << SPEC_TEST_LEG_2_RESULT_UPPER_ACLR1 << " Result = " <<  upperAclr1 << std::endl;
            std::cout << "Expected = " << SPEC_TEST_LEG_2_RESULT_LOWER_ACLR2 << " Result = " << lowerAclr2  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_LEG_2_RESULT_UPPER_ACLR2 << " Result = " << upperAclr2  << std::endl;
            std::cout << "Expected = " << false << " Result = " <<  maskPass << std::endl;
            std::cout << "Expected = " << SPEC_TEST_LEG_2_RESULT_RBW << " Result = " <<  specRbw << std::endl;
            std::cout << "Expected = " << SPEC_TEST_LEG_2_RESULT_START_FREQ << " Result = " << specStartFreq  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_LEG_2_RESULT_NUM_BINS << " Result = " <<  specNumBins << std::endl;
        }
    }
    
    return localTMResult;
}

const StringS SPEC_TEST_3_CAP_NAME = "cw_burst50us_ramp10us_period100us_fs100MHz.vsacap";
const FloatS SPEC_TEST_3_SAMPLE_RATE = 100e6;
const FloatS SPEC_TEST_3_RBW = 100;
const StringS SPEC_TEST_3_TEST_NAME = "cw_complex_tone_1";

const FloatS SPEC_TEST_3_RESULT_INT_PHASE_NOISE = 0.03260084328;
const FloatS SPEC_TEST_3_RESULT_PHASE_NOISE_V1 = -116.474;
const FloatS SPEC_TEST_3_RESULT_PHASE_NOISE_V2 = -119.981;
const FloatS SPEC_TEST_3_RESULT_PEAK_FREQUENCY_V1 = 5.01e+09;
const FloatS SPEC_TEST_3_RESULT_PEAK_FREQUENCY_V2 = 5e+09;
const FloatS SPEC_TEST_3_RESULT_TONE_FREQUENCY_V1 = 5009999999.879741669;
const FloatS SPEC_TEST_3_RESULT_TONE_POWER_V1 = -10.3417;
const FloatS SPEC_TEST_3_RESULT_TONE_PROBABILITY_V1 = 0.486504;
const FloatS SPEC_TEST_3_RESULT_TONE_FREQUENCY_V2 = 5009999999.879741669;
const FloatS SPEC_TEST_3_RESULT_TONE_POWER_V2 = -10.3417;
const FloatS SPEC_TEST_3_RESULT_TONE_PROBABILITY_V2 = 0.486504;
const FloatS SPEC_TEST_3_RESULT_TONE_FREQUENCY_V3 = 4999999938.190264702;
const FloatS SPEC_TEST_3_RESULT_TONE_POWER_V3 = -41.1529;
const FloatS SPEC_TEST_3_RESULT_TONE_PROBABILITY_V3 = 0.981826;
const FloatS SPEC_TEST_3_RESULT_PEAK_POWER_V1 = -14.230;
const FloatS SPEC_TEST_3_RESULT_PEAK_POWER_V2 = -42.953;

const StringS SPEC_TEST_4_CAP_NAME = "ToneCaptureReal_5MHz_offset.vsacap";
const FloatS SPEC_TEST_4_SAMPLE_RATE = 100e6;
const FloatS SPEC_TEST_4_RBW = 1000;
const StringS SPEC_TEST_4_TEST_NAME = "cw_tone_1";

const FloatS SPEC_TEST_4_RESULT_INT_PHASE_NOISE = 0.001306273771;
const FloatS SPEC_TEST_4_RESULT_PHASE_NOISE_V1 = -146.7040259;
const FloatS SPEC_TEST_4_RESULT_PHASE_NOISE_V2 = -145.726863;
const FloatS SPEC_TEST_4_RESULT_PEAK_FREQUENCY_V1 = 5005208333;
const FloatS SPEC_TEST_4_RESULT_PEAK_FREQUENCY_V2 = 5e+09;
const FloatS SPEC_TEST_4_RESULT_TONE_FREQUENCY_V1 = 5005208332.207600594;
const FloatS SPEC_TEST_4_RESULT_TONE_POWER_V1 = 8.561158535;
const FloatS SPEC_TEST_4_RESULT_TONE_PROBABILITY_V1 = 0.999797;
const FloatS SPEC_TEST_4_RESULT_TONE_FREQUENCY_V2 = 5005208332.207600594;
const FloatS SPEC_TEST_4_RESULT_TONE_POWER_V2 = 8.561158535;
const FloatS SPEC_TEST_4_RESULT_TONE_PROBABILITY_V2 = 0.999797;
const FloatS SPEC_TEST_4_RESULT_TONE_FREQUENCY_V3 = 5000000001.508239746;
const FloatS SPEC_TEST_4_RESULT_TONE_POWER_V3 = -90.8087;
const FloatS SPEC_TEST_4_RESULT_TONE_PROBABILITY_V3 = 0.981774;
const FloatS SPEC_TEST_4_RESULT_PEAK_POWER_V1 = 6.800;
const FloatS SPEC_TEST_4_RESULT_PEAK_POWER_V2 = -92.6109;

TMResultM CwSpectrumBufferedTest(StringS TestName, StringS fileName, FloatS sampleRate, FloatS rbw, BoolS ComplexMeasure)
{
    TMResultM localTMResult(TM_PASS);
    FloatS1D simData;
    FloatM1D simDataM;
     StringS		capturePath		("./waveforms/");
     if(ComplexMeasure)
        VSA.Math.GetFloatArray(capturePath+SPEC_TEST_3_CAP_NAME, simData);
     else
        VSA.Math.GetFloatArray(capturePath+SPEC_TEST_4_CAP_NAME , simData);
        
    simDataM = simData;


    ////////////////////////////////////////////////////
    //                   Measure Setup                //
    ///////////////////////////////////////////////////
    PinM Measure("RfMeasure"); 
    FloatS level(0.0);
    FloatS frequency(5e9);

    FloatS measSampleRate      = sampleRate; 
    FloatS samples             = simDataM.GetSize();//MATH.Round(measSampleRate*period);
    if(ComplexMeasure)
        samples = samples/2;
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
    

    ////////////////////////////////////////////////////
    //Buffered Calcs
    ///////////////////////////////////////////////////
    StringS setupName = TestName + "_buff";
    SpectrumCalc measure(setupName, "RfMeasure");
    if(ComplexMeasure)
        measure.ComplexSetup(samples, sampleRate, rbw, frequency, 0.0, SPECTRUM_DET_AVG);
    else
        measure.RealSetup(samples, sampleRate, rbw, frequency-sampleRate/4);
    
    measure.SetupIntegratedPhaseNoise("IntPhaseNoiseBuff", 1e6, 1.1e6);
    
    measure.SetupPhaseNoise("PhaseNoiseV1Buff", 1e6);
    measure.SetupPhaseNoise("PhaseNoiseV2Buff", 1e6, 100e3);
    
    measure.SetupPeakFrequency("PeakFreqV1Buff");
    measure.SetupPeakFrequency("PeakFreqV2Buff", frequency, 2e6);
    
    measure.SetupToneFrequency("ToneFrequencyBuff");
    measure.SetupTonePower("TonePowerV1Buff");
    measure.SetupTonePower("TonePowerV2Buff", frequency);
    
    measure.SetupPeakPower("PeakPowerBuff");
    measure.SetupPeakPower("PeakPowerBuffV2", frequency, 2e6);
    

    RF.StartMeasure(Measure);
    VSA.HW.StartCalcs(measure, RF_DATA_RAW,  simDataM);

    SpectrumResults result(setupName, "RfMeasure");
    result.SetDataTimeOut(timeoutSpectrum);
    
    FloatM intPhaseNoiseBuff = result.GetPhaseNoiseResults("IntPhaseNoiseBuff" );
    
    FloatM phaseNoiseV1Buff = result.GetPhaseNoiseResults("PhaseNoiseV1Buff" );
    FloatM phaseNoiseV2Buff = result.GetPhaseNoiseResults("PhaseNoiseV2Buff" );
    
    FloatM peakFreqV1Buff = result.GetPeakFrequency("PeakFreqV1Buff");
    FloatM peakFreqV2Buff = result.GetPeakFrequency("PeakFreqV2Buff");
    
    TonePowerResults toneV1Buff = result.GetToneResults("ToneFrequencyBuff");
    TonePowerResults toneV2Buff = result.GetToneResults("TonePowerV1Buff");
    TonePowerResults toneV3Buff = result.GetToneResults("TonePowerV2Buff");
    
    FloatM peakPowerV1 = result.GetPeakPower("PeakPowerBuff");
    FloatM peakPowerV2 = result.GetPeakPower("PeakPowerBuffV2");
    
    if(ComplexMeasure)
    {
        localTMResult |= DLOG.Value(UTL_VOID, intPhaseNoiseBuff,  SPEC_TEST_3_RESULT_INT_PHASE_NOISE-1e-9, SPEC_TEST_3_RESULT_INT_PHASE_NOISE+1e-9);
        localTMResult |= DLOG.Value(UTL_VOID, phaseNoiseV1Buff,  SPEC_TEST_3_RESULT_PHASE_NOISE_V1-0.001,  SPEC_TEST_3_RESULT_PHASE_NOISE_V1+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, phaseNoiseV2Buff,  SPEC_TEST_3_RESULT_PHASE_NOISE_V2-0.001,  SPEC_TEST_3_RESULT_PHASE_NOISE_V2+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, peakFreqV1Buff,  SPEC_TEST_3_RESULT_PEAK_FREQUENCY_V1,  SPEC_TEST_3_RESULT_PEAK_FREQUENCY_V1);
        localTMResult |= DLOG.Value(UTL_VOID, peakFreqV2Buff,  SPEC_TEST_3_RESULT_PEAK_FREQUENCY_V2,  SPEC_TEST_3_RESULT_PEAK_FREQUENCY_V2);
        localTMResult |= DLOG.Value(UTL_VOID, toneV1Buff.ToneFrequencyHz,  SPEC_TEST_3_RESULT_TONE_FREQUENCY_V1,  SPEC_TEST_3_RESULT_TONE_FREQUENCY_V1);
        localTMResult |= DLOG.Value(UTL_VOID, toneV1Buff.TonePowerdBm,  SPEC_TEST_3_RESULT_TONE_POWER_V1-0.001,  SPEC_TEST_3_RESULT_TONE_POWER_V1+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, toneV1Buff.ToneProbability,  SPEC_TEST_3_RESULT_TONE_PROBABILITY_V1-0.001,  SPEC_TEST_3_RESULT_TONE_PROBABILITY_V1+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, toneV2Buff.ToneFrequencyHz,  SPEC_TEST_3_RESULT_TONE_FREQUENCY_V2,  SPEC_TEST_3_RESULT_TONE_FREQUENCY_V2);
        localTMResult |= DLOG.Value(UTL_VOID, toneV2Buff.TonePowerdBm,  SPEC_TEST_3_RESULT_TONE_POWER_V2-0.001,  SPEC_TEST_3_RESULT_TONE_POWER_V2+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, toneV2Buff.ToneProbability,  SPEC_TEST_3_RESULT_TONE_PROBABILITY_V2-0.001,  SPEC_TEST_3_RESULT_TONE_PROBABILITY_V2+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, toneV3Buff.ToneFrequencyHz,  SPEC_TEST_3_RESULT_TONE_FREQUENCY_V3,  SPEC_TEST_3_RESULT_TONE_FREQUENCY_V3);
        localTMResult |= DLOG.Value(UTL_VOID, toneV3Buff.TonePowerdBm,  SPEC_TEST_3_RESULT_TONE_POWER_V3-0.001,  SPEC_TEST_3_RESULT_TONE_POWER_V3+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, toneV3Buff.ToneProbability,  SPEC_TEST_3_RESULT_TONE_PROBABILITY_V3-0.001,  SPEC_TEST_3_RESULT_TONE_PROBABILITY_V3+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, peakPowerV1,  SPEC_TEST_3_RESULT_PEAK_POWER_V1-0.001,  SPEC_TEST_3_RESULT_PEAK_POWER_V1+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, peakPowerV2,  SPEC_TEST_3_RESULT_PEAK_POWER_V2-0.001,  SPEC_TEST_3_RESULT_PEAK_POWER_V2+0.001);

        if (localTMResult == TM_FAIL)
        {
            std::cout << "Spectrum Buffer Complex Tone Measure Results " << std::endl;
            std::cout << "Expected5 = " << SPEC_TEST_3_RESULT_INT_PHASE_NOISE << " Result = " << intPhaseNoiseBuff  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_PHASE_NOISE_V1 << " Result = " <<  phaseNoiseV1Buff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_PHASE_NOISE_V2 << " Result = " << phaseNoiseV2Buff  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_PEAK_FREQUENCY_V1 << " Result = " <<  peakFreqV1Buff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_PEAK_FREQUENCY_V2 << " Result = " <<  peakFreqV2Buff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_TONE_FREQUENCY_V1 << " Result = " <<  toneV1Buff.ToneFrequencyHz << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_TONE_POWER_V1 << " Result = " << toneV1Buff.TonePowerdBm  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_TONE_PROBABILITY_V1 << " Result = " <<  toneV1Buff.ToneProbability << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_TONE_FREQUENCY_V2 << " Result = " << toneV2Buff.ToneFrequencyHz  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_TONE_POWER_V2 << " Result = " <<  toneV2Buff.TonePowerdBm << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_TONE_PROBABILITY_V2 << " Result = " <<  toneV2Buff.ToneProbability << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_TONE_FREQUENCY_V3 << " Result = " << toneV3Buff.ToneFrequencyHz  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_TONE_POWER_V3 << " Result = " << toneV3Buff.TonePowerdBm  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_TONE_PROBABILITY_V3 << " Result = " <<  toneV3Buff.ToneProbability << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_PEAK_POWER_V1 <<  " Result = " <<  peakPowerV1 << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_PEAK_POWER_V2 << " Result = " <<  peakPowerV2 << std::endl;
        }
    }
    else 
    {
        localTMResult |= DLOG.Value(UTL_VOID, intPhaseNoiseBuff,  SPEC_TEST_4_RESULT_INT_PHASE_NOISE-1e-9, SPEC_TEST_4_RESULT_INT_PHASE_NOISE+1e-9);
        localTMResult |= DLOG.Value(UTL_VOID, phaseNoiseV1Buff,  SPEC_TEST_4_RESULT_PHASE_NOISE_V1-0.001,  SPEC_TEST_4_RESULT_PHASE_NOISE_V1+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, phaseNoiseV2Buff,  SPEC_TEST_4_RESULT_PHASE_NOISE_V2-0.001,  SPEC_TEST_4_RESULT_PHASE_NOISE_V2+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, peakFreqV1Buff,  SPEC_TEST_4_RESULT_PEAK_FREQUENCY_V1-1,  SPEC_TEST_4_RESULT_PEAK_FREQUENCY_V1+1);
        localTMResult |= DLOG.Value(UTL_VOID, peakFreqV2Buff,  SPEC_TEST_4_RESULT_PEAK_FREQUENCY_V2-1,  SPEC_TEST_4_RESULT_PEAK_FREQUENCY_V2+1);
        localTMResult |= DLOG.Value(UTL_VOID, toneV1Buff.ToneFrequencyHz,  SPEC_TEST_4_RESULT_TONE_FREQUENCY_V1-1,  SPEC_TEST_4_RESULT_TONE_FREQUENCY_V1+1);
        localTMResult |= DLOG.Value(UTL_VOID, toneV1Buff.TonePowerdBm,  SPEC_TEST_4_RESULT_TONE_POWER_V1-0.001,  SPEC_TEST_4_RESULT_TONE_POWER_V1+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, toneV1Buff.ToneProbability,  SPEC_TEST_4_RESULT_TONE_PROBABILITY_V1-0.001,  SPEC_TEST_4_RESULT_TONE_PROBABILITY_V1+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, toneV2Buff.ToneFrequencyHz,  SPEC_TEST_4_RESULT_TONE_FREQUENCY_V2-1,  SPEC_TEST_4_RESULT_TONE_FREQUENCY_V2+1);
        localTMResult |= DLOG.Value(UTL_VOID, toneV2Buff.TonePowerdBm,  SPEC_TEST_4_RESULT_TONE_POWER_V2-0.001,  SPEC_TEST_4_RESULT_TONE_POWER_V2+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, toneV2Buff.ToneProbability,  SPEC_TEST_4_RESULT_TONE_PROBABILITY_V2-0.001,  SPEC_TEST_4_RESULT_TONE_PROBABILITY_V2+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, toneV3Buff.ToneFrequencyHz,  SPEC_TEST_4_RESULT_TONE_FREQUENCY_V3-1,  SPEC_TEST_4_RESULT_TONE_FREQUENCY_V3+1);
        localTMResult |= DLOG.Value(UTL_VOID, toneV3Buff.TonePowerdBm,  SPEC_TEST_4_RESULT_TONE_POWER_V3-0.001,  SPEC_TEST_4_RESULT_TONE_POWER_V3+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, toneV3Buff.ToneProbability,  SPEC_TEST_4_RESULT_TONE_PROBABILITY_V3-0.001,  SPEC_TEST_4_RESULT_TONE_PROBABILITY_V3+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, peakPowerV1,  SPEC_TEST_4_RESULT_PEAK_POWER_V1-0.001,  SPEC_TEST_4_RESULT_PEAK_POWER_V1+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, peakPowerV2,  SPEC_TEST_4_RESULT_PEAK_POWER_V2-0.001,  SPEC_TEST_4_RESULT_PEAK_POWER_V2+0.001);

        if (localTMResult == TM_FAIL)
        {
            std::cout << "Spectrum Buffer Real Tone Measure Results " << std::endl;
            std::cout << "Expected6 = " << SPEC_TEST_4_RESULT_INT_PHASE_NOISE << " Result = " << intPhaseNoiseBuff  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_PHASE_NOISE_V1 << " Result = " <<  phaseNoiseV1Buff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_PHASE_NOISE_V2 << " Result = " << phaseNoiseV2Buff  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_PEAK_FREQUENCY_V1 << " Result = " <<  peakFreqV1Buff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_PEAK_FREQUENCY_V2 << " Result = " <<  peakFreqV2Buff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_TONE_FREQUENCY_V1 << " Result = " <<  toneV1Buff.ToneFrequencyHz << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_TONE_POWER_V1 << " Result = " << toneV1Buff.TonePowerdBm  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_TONE_PROBABILITY_V1 << " Result = " <<  toneV1Buff.ToneProbability << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_TONE_FREQUENCY_V2 << " Result = " << toneV2Buff.ToneFrequencyHz  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_TONE_POWER_V2 << " Result = " <<  toneV2Buff.TonePowerdBm << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_TONE_PROBABILITY_V2 << " Result = " <<  toneV2Buff.ToneProbability << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_TONE_FREQUENCY_V3 << " Result = " << toneV3Buff.ToneFrequencyHz  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_TONE_POWER_V3 << " Result = " << toneV3Buff.TonePowerdBm  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_TONE_PROBABILITY_V3 << " Result = " <<  toneV3Buff.ToneProbability << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_PEAK_POWER_V1 <<  " Result = " <<  peakPowerV1 << std::endl;
            std::cout << "Expected = "<< SPEC_TEST_4_RESULT_PEAK_POWER_V2 << " Result = " <<  peakPowerV2 << std::endl;
        }
    }
    
    VSA.HW.ClearCalcs();

    return localTMResult;
}

TMResultM CwSpectrumTest(StringS TestName, StringS fileName, FloatS sampleRate, FloatS rbw, BoolS ComplexMeasure)
{
    TMResultM localTMResult(TM_PASS);
    FloatS1D simData;
    FloatM1D simDataM;
     StringS		capturePath		("./waveforms/");
     if(ComplexMeasure)
        VSA.Math.GetFloatArray(capturePath+SPEC_TEST_3_CAP_NAME, simData);
     else
        VSA.Math.GetFloatArray(capturePath+SPEC_TEST_4_CAP_NAME , simData);
        
    simDataM = simData;


    ////////////////////////////////////////////////////
    //                   Measure Setup                //
    ///////////////////////////////////////////////////
    PinM Measure("RfMeasure"); 
    FloatS level(0.0);
    FloatS frequency(5e9);

    FloatS measSampleRate      = sampleRate; 
    FloatS samples             = simDataM.GetSize();//MATH.Round(measSampleRate*period);
    if(ComplexMeasure)
        samples = samples/2;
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
    

    ////////////////////////////////////////////////////
    //RfPowerSpectrum Calcs
    ///////////////////////////////////////////////////
    RfPowerSpectrum spec;
    if(ComplexMeasure)
        spec.CreateFromCplxTime(simDataM, sampleRate, rbw, frequency);
    else
        spec.CreateFromRealTime(simDataM, sampleRate, rbw, frequency- sampleRate/4);
    
    FloatM intPhaseNoise = spec.GetIntegratedPhaseNoise(1e6, 1.1e6);
    
    FloatM phaseNoiseV1 = spec.GetPhaseNoise(1e6);
    FloatM phaseNoiseV2 = spec.GetPhaseNoise(1e6, 100e3);
    
    FloatM peakFreqV1  = spec.GetPeakFrequency();
    FloatM peakFreqV2  = spec.GetPeakFrequency(frequency, 2e6);
    
    TonePowerResults toneV1 = spec.GetToneFrequency();

    FloatM toneV2 = spec.GetTonePower();
    FloatM toneV3 = spec.GetTonePower(frequency);
    
    if(ComplexMeasure){
        localTMResult |= DLOG.Value(UTL_VOID, intPhaseNoise,  SPEC_TEST_3_RESULT_INT_PHASE_NOISE-1e-9, SPEC_TEST_3_RESULT_INT_PHASE_NOISE+1e-9);
        localTMResult |= DLOG.Value(UTL_VOID, phaseNoiseV1,  SPEC_TEST_3_RESULT_PHASE_NOISE_V1-0.001,  SPEC_TEST_3_RESULT_PHASE_NOISE_V1+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, phaseNoiseV2,  SPEC_TEST_3_RESULT_PHASE_NOISE_V2-0.001,  SPEC_TEST_3_RESULT_PHASE_NOISE_V2+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, peakFreqV1,  SPEC_TEST_3_RESULT_PEAK_FREQUENCY_V1,  SPEC_TEST_3_RESULT_PEAK_FREQUENCY_V1);
        localTMResult |= DLOG.Value(UTL_VOID, peakFreqV2,  SPEC_TEST_3_RESULT_PEAK_FREQUENCY_V2,  SPEC_TEST_3_RESULT_PEAK_FREQUENCY_V2);
        localTMResult |= DLOG.Value(UTL_VOID, toneV1.ToneFrequencyHz,  SPEC_TEST_3_RESULT_TONE_FREQUENCY_V1,  SPEC_TEST_3_RESULT_TONE_FREQUENCY_V1);
        localTMResult |= DLOG.Value(UTL_VOID, toneV1.TonePowerdBm,  SPEC_TEST_3_RESULT_TONE_POWER_V1-0.001,  SPEC_TEST_3_RESULT_TONE_POWER_V1+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, toneV1.ToneProbability,  SPEC_TEST_3_RESULT_TONE_PROBABILITY_V1-0.001,  SPEC_TEST_3_RESULT_TONE_PROBABILITY_V1+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, toneV2,  SPEC_TEST_3_RESULT_TONE_POWER_V2-0.001,  SPEC_TEST_3_RESULT_TONE_POWER_V2+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, toneV3,  SPEC_TEST_3_RESULT_TONE_POWER_V3-0.001,  SPEC_TEST_3_RESULT_TONE_POWER_V3+0.001);

        if (localTMResult == TM_FAIL)
        {
            std::cout << "Spectrum Buffer Complex Tone Measure Results " << std::endl;
            std::cout << "Expected7 = " << SPEC_TEST_3_RESULT_INT_PHASE_NOISE << " Result = " << intPhaseNoise  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_PHASE_NOISE_V1 << " Result = " <<  phaseNoiseV1 << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_PHASE_NOISE_V2 << " Result = " << phaseNoiseV2  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_PEAK_FREQUENCY_V1 << " Result = " <<  peakFreqV1 << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_PEAK_FREQUENCY_V2 << " Result = " <<  peakFreqV2 << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_TONE_FREQUENCY_V1 << " Result = " <<  toneV1.ToneFrequencyHz << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_TONE_POWER_V1 << " Result = " << toneV1.TonePowerdBm  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_TONE_PROBABILITY_V1 << " Result = " <<  toneV1.ToneProbability << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_TONE_POWER_V2 << " Result = " <<  toneV2 << std::endl;
            std::cout << "Expected = " << SPEC_TEST_3_RESULT_TONE_POWER_V3 << " Result = " << toneV3  << std::endl;
        }
    }
    else {
        localTMResult |= DLOG.Value(UTL_VOID, intPhaseNoise,  SPEC_TEST_4_RESULT_INT_PHASE_NOISE-1e-9, SPEC_TEST_4_RESULT_INT_PHASE_NOISE+1e-9);
        localTMResult |= DLOG.Value(UTL_VOID, phaseNoiseV1,  SPEC_TEST_4_RESULT_PHASE_NOISE_V1-0.001,  SPEC_TEST_4_RESULT_PHASE_NOISE_V1+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, phaseNoiseV2,  SPEC_TEST_4_RESULT_PHASE_NOISE_V2-0.001,  SPEC_TEST_4_RESULT_PHASE_NOISE_V2+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, peakFreqV1,  SPEC_TEST_4_RESULT_PEAK_FREQUENCY_V1-1,  SPEC_TEST_4_RESULT_PEAK_FREQUENCY_V1+1);
        localTMResult |= DLOG.Value(UTL_VOID, peakFreqV2,  SPEC_TEST_4_RESULT_PEAK_FREQUENCY_V2-1,  SPEC_TEST_4_RESULT_PEAK_FREQUENCY_V2+1);
        localTMResult |= DLOG.Value(UTL_VOID, toneV1.ToneFrequencyHz,  SPEC_TEST_4_RESULT_TONE_FREQUENCY_V1-1,  SPEC_TEST_4_RESULT_TONE_FREQUENCY_V1+1);
        localTMResult |= DLOG.Value(UTL_VOID, toneV1.TonePowerdBm,  SPEC_TEST_4_RESULT_TONE_POWER_V1-0.001,  SPEC_TEST_4_RESULT_TONE_POWER_V1+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, toneV1.ToneProbability,  SPEC_TEST_4_RESULT_TONE_PROBABILITY_V1-0.001,  SPEC_TEST_4_RESULT_TONE_PROBABILITY_V1+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, toneV2,  SPEC_TEST_4_RESULT_TONE_POWER_V2-0.001,  SPEC_TEST_4_RESULT_TONE_POWER_V2+0.001);
        localTMResult |= DLOG.Value(UTL_VOID, toneV3,  SPEC_TEST_4_RESULT_TONE_POWER_V3-0.001,  SPEC_TEST_4_RESULT_TONE_POWER_V3+0.001);
        
        if (localTMResult == TM_FAIL)
        {
            std::cout << "Spectrum Buffer Real Tone Measure Results " << std::endl;
            std::cout << "Expected8 = " << SPEC_TEST_4_RESULT_INT_PHASE_NOISE << " Result = " << intPhaseNoise  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_PHASE_NOISE_V1 << " Result = " <<  phaseNoiseV1 << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_PHASE_NOISE_V2 << " Result = " << phaseNoiseV2  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_PEAK_FREQUENCY_V1 << " Result = " <<  peakFreqV1 << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_PEAK_FREQUENCY_V2 << " Result = " <<  peakFreqV2 << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_TONE_FREQUENCY_V1 << " Result = " <<  toneV1.ToneFrequencyHz << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_TONE_POWER_V1 << " Result = " << toneV1.TonePowerdBm  << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_TONE_PROBABILITY_V1 << " Result = " <<  toneV1.ToneProbability << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_TONE_POWER_V2 << " Result = " <<  toneV2 << std::endl;
            std::cout << "Expected = " << SPEC_TEST_4_RESULT_TONE_POWER_V3 << " Result = " << toneV3  << std::endl;
        }
    }
    
    return localTMResult;
   
    
}

const StringS SPEC_TEST_TT_CAP_NAME = "spectrum_test_two_tone.vsacap";
const FloatS SPEC_TEST_TT_SAMPLE_RATE = 102e6;
const FloatS SPEC_TEST_TT_RBW = 4918.88; //1; // This RBW was set to achieve compatibility with the 
const StringS SPEC_TEST_TT_TEST_NAME = "two_tone_test";


// These values are used for two tests: TwoToneSpectrumTest and TwoToneSpectrumTestBuffered. 
// Both tests should have the same results to test compatibility between Calc Buffer code and Legacy code.
const FloatS SPEC_TEST_TT_RESULT_TONE1_FREQ = 4998332638.161608; 
const FloatS SPEC_TEST_TT_RESULT_TONE1_POWER = -1.03229;
const FloatS SPEC_TEST_TT_RESULT_TONE2_FREQ = 5002942138.000939; 
const FloatS SPEC_TEST_TT_RESULT_TONE2_POWER = -1.44576;
const FloatS SPEC_TEST_TT_RESULT_TONE_SPACING = 4609499.839332;
const FloatS SPEC_TEST_TT_RESULT_IMD3_TONE1_FREQ = 4993723138.322276;
const FloatS SPEC_TEST_TT_RESULT_IMD3_TONE1_POWER = -43.9298;
const FloatS SPEC_TEST_TT_RESULT_IMD3_TONE2_FREQ = 5007551637.840271;
const FloatS SPEC_TEST_TT_RESULT_IMD3_TONE2_POWER = -44.872;
const FloatS SPEC_TEST_TT_RESULT_IP3_TONE1 = 19.7962;
const FloatS SPEC_TEST_TT_RESULT_IP3_TONE2 = 20.8876;


// This is a test of the TwoTone Legacy code. The new code using the buffered calculator can be found
// in test 12: TwoToneSpectrumTestBuffered. 
// NOTE: If the RBW is not set to be the same, the results are different because the Legacy code uses MD_MATH.FindFft 
// which has a bug, and the RBW is different then the one in the calc buffered test (hence different results). 
TMResultM TwoToneSpectrumTest(StringS TestName, StringS fileName, FloatS sampleRate, FloatS rbw)
{
    TMResultM localTMResult(TM_PASS);
    FloatS1D simData;
    FloatM1D simDataM;
    StringS		capturePath		("./waveforms/");
    VSA.Math.GetFloatArray(capturePath+fileName, simData);

        
    simDataM = simData;


    ////////////////////////////////////////////////////
    //                   Measure Setup                //
    ///////////////////////////////////////////////////
    PinM Measure("RfMeasure"); 
    FloatS level(0.0);
    FloatS frequency(5e9);

    FloatS measSampleRate      = sampleRate; 
    FloatS samples             = simDataM.GetSize();//MATH.Round(measSampleRate*period);

        samples = samples/2;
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
    

    ////////////////////////////////////////////////////
    //RfPowerSpectrum Calcs
    ///////////////////////////////////////////////////
    RfPowerSpectrum spec;
    spec.CreateFromCplxTime(simDataM, sampleRate, rbw, frequency);

    
    ImdResults imd = spec.GetIMD();

    localTMResult |= DLOG.Value(UTL_VOID, imd.FundamentalTone1Frequency,  SPEC_TEST_TT_RESULT_TONE1_FREQ-1, SPEC_TEST_TT_RESULT_TONE1_FREQ+1);
    localTMResult |= DLOG.Value(UTL_VOID, imd.FundamentalTone1PowerdBm,  SPEC_TEST_TT_RESULT_TONE1_POWER-0.001,  SPEC_TEST_TT_RESULT_TONE1_POWER+0.001);
    localTMResult |= DLOG.Value(UTL_VOID, imd.FundamentalTone2Frequency,  SPEC_TEST_TT_RESULT_TONE2_FREQ-1,  SPEC_TEST_TT_RESULT_TONE2_FREQ+1);
    localTMResult |= DLOG.Value(UTL_VOID, imd.FundamentalTone2PowerdBm,  SPEC_TEST_TT_RESULT_TONE2_POWER-0.001,  SPEC_TEST_TT_RESULT_TONE2_POWER+0.001);
    localTMResult |= DLOG.Value(UTL_VOID, imd.FundamentalToneSpacing ,  SPEC_TEST_TT_RESULT_TONE_SPACING-1,  SPEC_TEST_TT_RESULT_TONE_SPACING+1);
    localTMResult |= DLOG.Value(UTL_VOID, imd.Imd3Tone1Frequency,  SPEC_TEST_TT_RESULT_IMD3_TONE1_FREQ-1,  SPEC_TEST_TT_RESULT_IMD3_TONE1_FREQ+1);
    localTMResult |= DLOG.Value(UTL_VOID, imd.Imd3Tone1PowerdBm,  SPEC_TEST_TT_RESULT_IMD3_TONE1_POWER-0.001,  SPEC_TEST_TT_RESULT_IMD3_TONE1_POWER+0.001);
    localTMResult |= DLOG.Value(UTL_VOID, imd.Imd3Tone2Frequency,  SPEC_TEST_TT_RESULT_IMD3_TONE2_FREQ-1,  SPEC_TEST_TT_RESULT_IMD3_TONE2_FREQ+1);
    localTMResult |= DLOG.Value(UTL_VOID, imd.Imd3Tone2PowerdBm,  SPEC_TEST_TT_RESULT_IMD3_TONE2_POWER-0.001,  SPEC_TEST_TT_RESULT_IMD3_TONE2_POWER+0.001);
    localTMResult |= DLOG.Value(UTL_VOID, imd.Ip3Tone1,  SPEC_TEST_TT_RESULT_IP3_TONE1-0.001,  SPEC_TEST_TT_RESULT_IP3_TONE1+0.001);
    localTMResult |= DLOG.Value(UTL_VOID, imd.Ip3Tone2,  SPEC_TEST_TT_RESULT_IP3_TONE2-0.001,  SPEC_TEST_TT_RESULT_IP3_TONE2+0.001);
    
    if (localTMResult == TM_FAIL)
    {
        SiteIter sIter = ActiveSites.Begin();
        std::cout << "Spectrum Buffer Complex Tone Measure Results (specResult9) " << std::endl;
        std::cout << "With RBW requested : "<< rbw << " actual: " << spec.GetRbw() << std::endl; 
        double tempVar  = SPEC_TEST_TT_RESULT_TONE1_FREQ; printf("Fund 1 Freq: Expected = %f", tempVar);
        double tempVar1;
        printf("   Resulted =");
        for (SiteIter sIter = ActiveSites.Begin(); !sIter.End(); ++sIter)
        {
            tempVar1 = imd.FundamentalTone1Frequency[*sIter];
            printf(" %f ", tempVar1);
        }
        printf("\n");
        std::cout << "Expected = " << SPEC_TEST_TT_RESULT_TONE1_POWER << " Result = " <<  imd.FundamentalTone1PowerdBm << std::endl;
        tempVar     = SPEC_TEST_TT_RESULT_TONE2_FREQ; printf("Fund 2 Freq: Expected = %f", tempVar);
        printf("   Resulted =");
        for (SiteIter sIter = ActiveSites.Begin(); !sIter.End(); ++sIter)
        {
            tempVar1    = imd.FundamentalTone2Frequency[*sIter];
            printf(" %f ", tempVar1);
        }
        printf("\n");
        std::cout << "Expected = " << SPEC_TEST_TT_RESULT_TONE2_POWER << " Result = " << imd.FundamentalTone2PowerdBm  << std::endl;
        tempVar     = SPEC_TEST_TT_RESULT_TONE_SPACING; printf("Tone Spacing Freq: Expected = %f", tempVar);
        printf("   Resulted =");
        for (SiteIter sIter = ActiveSites.Begin(); !sIter.End(); ++sIter)
        {
            tempVar1    = imd.FundamentalToneSpacing [*sIter];
            printf(" %f ", tempVar1);
        }
        printf("\n");
        
        tempVar     = SPEC_TEST_TT_RESULT_IMD3_TONE1_FREQ; printf("Imd3 1 Freq: Expected = %f", tempVar);
        printf("   Resulted =");
        for (SiteIter sIter = ActiveSites.Begin(); !sIter.End(); ++sIter)
        {
            tempVar1    = imd.Imd3Tone1Frequency [*sIter];
            printf(" %f ", tempVar1);
        }
        printf("\n");
        std::cout << "Expected = " << SPEC_TEST_TT_RESULT_IMD3_TONE1_POWER << " Result = " << imd.Imd3Tone1PowerdBm  << std::endl;
        tempVar     = SPEC_TEST_TT_RESULT_IMD3_TONE2_FREQ; printf("Imd3 2 Freq: Expected = %f", tempVar);
        printf("   Resulted =");
        for (SiteIter sIter = ActiveSites.Begin(); !sIter.End(); ++sIter)
        {
            tempVar1    = imd.Imd3Tone2Frequency[*sIter];
            printf(" %f ", tempVar1);
        }
        printf("\n");
        std::cout << "Expected = " << SPEC_TEST_TT_RESULT_IMD3_TONE2_POWER << " Result = " <<  imd.Imd3Tone2PowerdBm << std::endl;
        std::cout << "Expected = " << SPEC_TEST_TT_RESULT_IP3_TONE1 << " Result = " <<  imd.Ip3Tone1 << std::endl;
        std::cout << "Expected = " << SPEC_TEST_TT_RESULT_IP3_TONE2 << " Result = " <<  imd.Ip3Tone2 << std::endl;
    }
    
    return localTMResult;
}




const FloatS SPEC_TEST_BUFF_TT_RESULT_TONE1_POWER = -1.03229;
const FloatS SPEC_TEST_BUFF_TT_RESULT_TONE2_POWER = -1.44576;
const FloatS SPEC_TEST_BUFF_TT_RESULT_IMD3_TONE1_POWER = -43.9298;
const FloatS SPEC_TEST_BUFF_TT_RESULT_IMD3_TONE2_POWER = -44.872;
const FloatS SPEC_TEST_BUFF_TT_RESULT_IP3_TONE1 = 19.7962;
const FloatS SPEC_TEST_BUFF_TT_RESULT_IP3_TONE2 = 20.8876;

TMResultM TwoToneSpectrumTestBuffered(StringS TestName, StringS fileName, FloatS sampleRate, FloatS rbw)
{
    TMResultM localTMResult(TM_PASS);
    FloatS1D simData;
    FloatM1D simDataM;
    StringS		capturePath		("./waveforms/");
    VSA.Math.GetFloatArray(capturePath+fileName, simData);

        
    simDataM = simData;


    ////////////////////////////////////////////////////
    //                   Measure Setup                //
    ///////////////////////////////////////////////////
    PinM Measure("RfMeasure"); 
    FloatS level(0.0);
    FloatS frequency(5e9);

    FloatS measSampleRate      = sampleRate; 
    FloatS samples             = simDataM.GetSize();//MATH.Round(measSampleRate*period);

        samples = samples/2;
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
    
    StringS testName("twoToneTest");
    SpectrumCalc spec(testName, Measure);
    spec.ComplexSetup(samples, sampleRate, rbw, frequency, 0.0, SPECTRUM_DET_AVG);
    spec.SetupIMD();

    VSA.HW.StartCalcs(spec, RF_DATA_RAW,  simDataM);
    
    
    SpectrumResults result(testName, Measure);
    result.SetDataTimeOut(timeoutSpectrum);

    ImdResults imd = result.GetIMD();

    localTMResult |= DLOG.Value(UTL_VOID, imd.FundamentalTone1Frequency,  SPEC_TEST_TT_RESULT_TONE1_FREQ-1, SPEC_TEST_TT_RESULT_TONE1_FREQ+1);
    localTMResult |= DLOG.Value(UTL_VOID, imd.FundamentalTone1PowerdBm,  SPEC_TEST_BUFF_TT_RESULT_TONE1_POWER-0.001,  SPEC_TEST_BUFF_TT_RESULT_TONE1_POWER+0.001);
    localTMResult |= DLOG.Value(UTL_VOID, imd.FundamentalTone2Frequency,  SPEC_TEST_TT_RESULT_TONE2_FREQ-1,  SPEC_TEST_TT_RESULT_TONE2_FREQ+1);
    localTMResult |= DLOG.Value(UTL_VOID, imd.FundamentalTone2PowerdBm,  SPEC_TEST_BUFF_TT_RESULT_TONE2_POWER-0.001,  SPEC_TEST_BUFF_TT_RESULT_TONE2_POWER+0.001);
    localTMResult |= DLOG.Value(UTL_VOID, imd.FundamentalToneSpacing ,  SPEC_TEST_TT_RESULT_TONE_SPACING-1,  SPEC_TEST_TT_RESULT_TONE_SPACING+1);
    localTMResult |= DLOG.Value(UTL_VOID, imd.Imd3Tone1Frequency,  SPEC_TEST_TT_RESULT_IMD3_TONE1_FREQ-1,  SPEC_TEST_TT_RESULT_IMD3_TONE1_FREQ+1);
    localTMResult |= DLOG.Value(UTL_VOID, imd.Imd3Tone1PowerdBm,  SPEC_TEST_BUFF_TT_RESULT_IMD3_TONE1_POWER-0.001,  SPEC_TEST_BUFF_TT_RESULT_IMD3_TONE1_POWER+0.001);
    localTMResult |= DLOG.Value(UTL_VOID, imd.Imd3Tone2Frequency,  SPEC_TEST_TT_RESULT_IMD3_TONE2_FREQ-1,  SPEC_TEST_TT_RESULT_IMD3_TONE2_FREQ+1);
    localTMResult |= DLOG.Value(UTL_VOID, imd.Imd3Tone2PowerdBm,  SPEC_TEST_BUFF_TT_RESULT_IMD3_TONE2_POWER-0.001,  SPEC_TEST_BUFF_TT_RESULT_IMD3_TONE2_POWER+0.001);
    localTMResult |= DLOG.Value(UTL_VOID, imd.Ip3Tone1,  SPEC_TEST_BUFF_TT_RESULT_IP3_TONE1-0.001,  SPEC_TEST_BUFF_TT_RESULT_IP3_TONE1+0.001);
    localTMResult |= DLOG.Value(UTL_VOID, imd.Ip3Tone2,  SPEC_TEST_BUFF_TT_RESULT_IP3_TONE2-0.001,  SPEC_TEST_BUFF_TT_RESULT_IP3_TONE2+0.001);

    if (localTMResult == TM_FAIL)
    {
        std::cout << "Spectrum Buffer Complex Tone Measure Results (specResult12) " << std::endl;
        std::cout << "With RBW requested : "<< rbw << " actual: " << spec.GetRbw() << std::endl; 
        double tempVar = SPEC_TEST_TT_RESULT_TONE1_FREQ; printf("Fund 1 Freq: Expected = %f ", tempVar);
        double tempVar1;
        printf("   Resulted =");
        for (SiteIter sIter = ActiveSites.Begin(); !sIter.End(); ++sIter)
        {
            tempVar1 = imd.FundamentalTone1Frequency[*sIter];
            printf(" %f ", tempVar1);
        }
        printf("\n");
        std::cout << "Expected = " << SPEC_TEST_BUFF_TT_RESULT_TONE1_POWER << " Result = " <<  imd.FundamentalTone1PowerdBm << std::endl;
        
        tempVar     = SPEC_TEST_TT_RESULT_TONE2_FREQ; printf("Fund 2 Freq: Expected = %f ", tempVar);
        printf("   Resulted =");
        for (SiteIter sIter = ActiveSites.Begin(); !sIter.End(); ++sIter)
        {
            tempVar1 = imd.FundamentalTone2Frequency[*sIter];
            printf(" %f ", tempVar1);
        }
        printf("\n");
        std::cout << "Expected = " << SPEC_TEST_BUFF_TT_RESULT_TONE2_POWER << " Result = " << imd.FundamentalTone2PowerdBm  << std::endl;
        
        tempVar     = SPEC_TEST_TT_RESULT_TONE_SPACING; printf( "Expected = %f ", tempVar );
        printf("   Resulted =");
        for (SiteIter sIter = ActiveSites.Begin(); !sIter.End(); ++sIter)
        {
            tempVar1    = imd.FundamentalToneSpacing [*sIter];
            printf(" %f ", tempVar1);
        }
        printf("\n");
        
        tempVar     = SPEC_TEST_TT_RESULT_IMD3_TONE1_FREQ; printf("Imd3 1 Freq: Expected = %f ", tempVar);
        printf("   Resulted =");
        for (SiteIter sIter = ActiveSites.Begin(); !sIter.End(); ++sIter)
        {
            tempVar1    = imd.Imd3Tone1Frequency[*sIter];
            printf(" %f ", tempVar1);
        }
        printf("\n");

        std::cout << "Expected = " << SPEC_TEST_BUFF_TT_RESULT_IMD3_TONE1_POWER << " Result = " << imd.Imd3Tone1PowerdBm  << std::endl;

        tempVar = SPEC_TEST_TT_RESULT_IMD3_TONE2_FREQ;  printf("Imd3 2 Freq: Expected = %f ", tempVar);
        printf("   Resulted =");
        for (SiteIter sIter = ActiveSites.Begin(); !sIter.End(); ++sIter)
        {
            tempVar1 = imd.Imd3Tone2Frequency[*sIter];
            printf(" %f ", tempVar1);
        }
        printf("\n");
        
        std::cout << "Expected = " << SPEC_TEST_BUFF_TT_RESULT_IMD3_TONE2_POWER << " Result = " <<  imd.Imd3Tone2PowerdBm << std::endl;
        std::cout << "Expected = " << SPEC_TEST_BUFF_TT_RESULT_IP3_TONE1 << " Result = " <<  imd.Ip3Tone1 << std::endl;
        std::cout << "Expected = " << SPEC_TEST_BUFF_TT_RESULT_IP3_TONE2 << " Result = " <<  imd.Ip3Tone2 << std::endl;
    }

    VSA.HW.ClearCalcs();
    
    return localTMResult;
}

TMResultM BufferedAclrTest(StringS TestName, StringS fileName, FloatS sampleRate, FloatS rbw, BoolS ComplexMeasure)
{
    TMResultM  localTMResult(TM_PASS);
    FloatS1D simData;
    FloatM1D simDataM;
     StringS		capturePath		("./waveforms/");
     if(ComplexMeasure)
        VSA.Math.GetFloatArray(capturePath+SPEC_TEST_1_CAP_NAME, simData);
     else
        VSA.Math.GetFloatArray(capturePath+ SPEC_TEST_2_CAP_NAME, simData);
        
    simDataM = simData;

    ////////////////////////////////////////////////////
    //                   Dummy Measure Setup                //
    ///////////////////////////////////////////////////
    PinM Measure("RfMeasure");  
    FloatS level(0.0);
    FloatS frequency(5e9);
    FloatS measSampleRate      = 200e6;

    FloatS samples             = simDataM.GetSize();
    if(ComplexMeasure)
        samples = samples/2;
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
    
    FloatS bandwidth = 0.0;
    
    VSA.HW.ClearCalcs();
    
    if(ComplexMeasure)
        bandwidth = SPEC_TEST_1_OCCUPIED_BW;
    else
        bandwidth = SPEC_TEST_2_OCCUPIED_BW;
    
    ////////////////////////////////////////////////////
    //Buffered Calcs
    ///////////////////////////////////////////////////
    StringS setupName = TestName + "_buff";
    SpectrumCalc measure(setupName, "RfMeasure");

    
    if(ComplexMeasure)
        measure.ComplexSetup(samples, sampleRate, rbw, frequency, 0.0, SPECTRUM_DET_AVG);
    else
        measure.RealSetup(samples, sampleRate, rbw, frequency-sampleRate/4);

    measure.SetupAclrMeasure("utra1", frequency, bandwidth*0.99, bandwidth*0.8, bandwidth*0.5, UPPER_CHANNEL);
    measure.AddAclrChannel("utra2", bandwidth*3/2, bandwidth*0.5);
    
    measure.SetSpectralInversion(true);

    VSA.HW.StartCalcs(  measure, RF_DATA_RAW, simDataM);

    SpectrumResults result(setupName, "RfMeasure");
    result.SetDataTimeOut(timeoutSpectrum);

    FloatM centerChanBuff = result.GetAclrCenterChannelPower();
    FloatM upperAclr1Buff = result.GetAclrResult("utra1", UPPER_CHANNEL);
    FloatM upperAclr2Buff = result.GetAclrResult("utra2", UPPER_CHANNEL);
    
    if(ComplexMeasure){
        localTMResult |= DLOG.Value(UTL_VOID, centerChanBuff, SPEC_TEST_1_RESULT_ACLR_CENTER_POW - 0.01, SPEC_TEST_1_RESULT_ACLR_CENTER_POW + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, upperAclr1Buff, SPEC_TEST_1_RESULT_LOWER_ACLR1 - 0.05, SPEC_TEST_1_RESULT_LOWER_ACLR1 + 0.05);
        localTMResult |= DLOG.Value(UTL_VOID, upperAclr2Buff, SPEC_TEST_1_RESULT_LOWER_ACLR2 - 0.05, SPEC_TEST_1_RESULT_LOWER_ACLR2 + 0.05);

        if (localTMResult == TM_FAIL)
        {
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_ACLR_CENTER_POW << " Result = " <<  centerChanBuff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_LOWER_ACLR1 << " Result = " <<  upperAclr1Buff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_1_RESULT_LOWER_ACLR2 << " Result = " << upperAclr2Buff  << std::endl;
        }
    }
    else {
        localTMResult |= DLOG.Value(UTL_VOID, centerChanBuff, SPEC_TEST_2_RESULT_ACLR_CENTER_POW - 0.001, SPEC_TEST_2_RESULT_ACLR_CENTER_POW + 0.001);
        localTMResult |= DLOG.Value(UTL_VOID, upperAclr1Buff, SPEC_TEST_2_RESULT_LOWER_ACLR1 - 0.01, SPEC_TEST_2_RESULT_LOWER_ACLR1 + 0.01);
        localTMResult |= DLOG.Value(UTL_VOID, upperAclr2Buff, SPEC_TEST_2_RESULT_LOWER_ACLR2 - 0.01, SPEC_TEST_2_RESULT_LOWER_ACLR2 + 0.01);

        if (localTMResult == TM_FAIL)
        {
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_ACLR_CENTER_POW << " Result = " <<  centerChanBuff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_LOWER_ACLR1 << " Result = " <<  upperAclr1Buff << std::endl;
            std::cout << "Expected = " << SPEC_TEST_2_RESULT_LOWER_ACLR2 << " Result = " << upperAclr2Buff  << std::endl;
        }
    }
    
    return localTMResult;
}


TMResultM BufferedDoubleSpectrumTest(StringS TestName)
{
    TMResultM  localTMResult(TM_PASS);
    FloatS1D simData;
    FloatM1D simDataM;
     StringS		capturePath		("./waveforms/");
     VSA.Math.GetFloatArray(capturePath+SPEC_TEST_1_CAP_NAME, simData);
        
    simDataM = simData;

    ////////////////////////////////////////////////////
    //                   Dummy Measure Setup                //
    ///////////////////////////////////////////////////
    PinM Measure("RfMeasure");  
    FloatS level(0.0);
    FloatS frequency(5e9);
    FloatS measSampleRate      = 200e6;

    FloatS samples             = simDataM.GetSize();
        samples = samples/2;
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
    
    FloatS bandwidth = 0.0;
    

    bandwidth = SPEC_TEST_1_OCCUPIED_BW;

     FloatS sampleRate = SPEC_TEST_1_SAMPLE_RATE;
     FloatS rbw = SPEC_TEST_1_RBW;
    ////////////////////////////////////////////////////
    //Buffered Calcs
    ///////////////////////////////////////////////////
    StringS setupName = TestName + "_calc1";
    
    SpectrumCalc measure(setupName, "RfMeasure");
    measure.ComplexSetup(samples, sampleRate, rbw, frequency, 0.0, SPECTRUM_DET_AVG);
    measure.SetupBandMeasure("BandPower", frequency+bandwidth/2, bandwidth/2);

    StringS setupName2 = TestName+ "_calc2";
    SpectrumCalc extraSpec(setupName2, "RfMeasure");
    extraSpec.ComplexSetup(samples, sampleRate, 1, frequency, 0.0, SPECTRUM_DET_AVG);
    extraSpec.SetupBandMeasure("BandPower", frequency+bandwidth/2, bandwidth/2);

    VSA.HW.StartCalcs( measure, extraSpec, RF_DATA_RAW, simDataM);

    SpectrumResults result(setupName, "RfMeasure");
    result.SetDataTimeOut(timeoutSpectrum);

    FloatM powerBuff = result.GetBandPower("BandPower" );
    
    SpectrumResults extraResults(setupName2, "RfMeasure");
    extraResults.SetDataTimeOut(timeoutSpectrum);

    FloatM extraPower = extraResults.GetBandPower("BandPower" );

    localTMResult |= DLOG.Value(UTL_VOID, powerBuff, SPEC_TEST_1_RESULT_POWER - 0.001, SPEC_TEST_1_RESULT_POWER + 0.001);
    localTMResult |= DLOG.Value(UTL_VOID, extraPower, -13.4229 - 0.001, -13.4229 + 0.001);

    if (localTMResult == TM_FAIL)
    {
        std::cout << "Expected = " << SPEC_TEST_1_RESULT_POWER << " Result = " <<  powerBuff << std::endl;
        std::cout << "Expected = " << SPEC_TEST_1_RESULT_POWER << " Result = " <<  extraPower << std::endl;
    }

    VSA.HW.ClearCalcs();

    return localTMResult;
}


TMResultM UTSweepTestSpectrum()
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
    
    std::vector<FloatS> sourceFrequencies { frequency, frequency+10e6, frequency+30e6, frequency+50e6 };
    
    
    std::vector<FloatS> measureFrequencies = sourceFrequencies;
    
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
        
        
        StringS calcName= "specMultiLoop";
        SpectrumCalc specSweepCalc(calcName, measPin);
      
        specSweepCalc.ComplexSetup(samples, measSampleRate, 1/capturePeriod, frequency);
        
        specSweepCalc.SetupBandMeasure("bandpow", frequency, 500e3);
        specSweepCalc.SetNumCaptures(sourceFrequencies.size());
        
    
        
        FloatS1D data;
        VSA.Math.GetFloatArray("./waveforms/rawData/ut_spectrum_loop_calc_40us_period_3p2MHz_sampleRate.bin", data);
        FloatM1D simData = data;
          
        VSA.HW.StartCalcs(specSweepCalc, RF_DATA_CALIBRATED, simData);
        
        
    }
    
    FloatS1D expectedPowers;
    VSA.Math.GetFloatArray("./waveforms/rawData/ut_spectrum_loop_calc_results.txt", expectedPowers, Ascii);
    
    
    SpectrumResults results("specMultiLoop", MeasurePin);
    results.SetDataTimeOut(timeoutSpectrum);
    FloatM1D loopPowers(sourceFrequencies.size());
    for(unsigned i = 0; i < sourceFrequencies.size(); ++i){
        auto power = results.GetBandPower("bandpow", i);
        loopPowers.SetValue(i, power);

        
        localTMResult |= DLOG.Value(UTL_VOID, power, expectedPowers[i] - 0.001, expectedPowers[i] + 0.001);
        if(localTMResult == TM_FAIL){
            std::cout << "Spec Capture [ " << i << " ] Expected = " << expectedPowers[i] << " Result = " << power << std::endl;
        }
    }
    
    return localTMResult;
}

TMResultM UTSweepPeakHoldTestSpectrum()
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
    
    std::vector<FloatS> sourceFrequencies { frequency, frequency+10e6, frequency+30e6, frequency+50e6 };
    
    
    std::vector<FloatS> measureFrequencies = sourceFrequencies;
    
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
        
        
        StringS calcName= "specPeakHoldLoop";
        SpectrumCalc specSweepCalc(calcName, measPin);
      
        specSweepCalc.ComplexSetup(samples*sourceFrequencies.size(), measSampleRate, 1/capturePeriod, frequency, 0.0, SPECTRUM_DET_PEAK_HOLD);
        
        specSweepCalc.SetupPeakPower("peak_pow");
        specSweepCalc.SetupPeakFrequency("peak_freq");
        specSweepCalc.SetNumCaptures(1);
        
    
        
        FloatS1D data;
        VSA.Math.GetFloatArray("./waveforms/rawData/ut_spectrum_peak_loop_calc_40us_period_3p2MHz_sampleRate.bin", data);
        FloatM1D simData = data;
          
        VSA.HW.StartCalcs(specSweepCalc, RF_DATA_CALIBRATED, simData);
        
        
    }
    
    FloatS1D loopResults(3);
    VSA.Math.GetFloatArray("./waveforms/rawData/ut_spectrum_peak_loop_calc_results.txt", loopResults, Ascii);
    
    
    SpectrumResults results("specPeakHoldLoop", MeasurePin);
    results.SetDataTimeOut(timeoutSpectrum);

    auto power = results.GetPeakPower("peak_pow");
    auto freq = results.GetPeakFrequency("peak_freq");
    auto captureNum = results.GetPeakSegment("peak_pow");

        
    localTMResult |= DLOG.Value(UTL_VOID, power, loopResults[0] - 0.001, loopResults[0] + 0.001);
    localTMResult |= DLOG.Value(UTL_VOID, freq, loopResults[1] - 1e3, loopResults[1] + 1e3);
    localTMResult |= DLOG.Value(UTL_VOID, captureNum, loopResults[2] - 1, loopResults[2] + 1);

    if(localTMResult ==TM_FAIL ){
        std::cout << "Spec Peak Power Expected = " << loopResults[0] << " Result = " << power << std::endl;
        std::cout << "Spec Peak Freq Expected = " << loopResults[1] << " Result = " << freq << std::endl;
        std::cout << "Spec Peak Capture Num = " << loopResults[2] << " Result = " << captureNum << std::endl;
    }
        

    
    return localTMResult;
}

TMResultM UTSweepTestPvt()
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
    
    std::vector<FloatS> sourceFrequencies { frequency, frequency+10e6, frequency+30e6, frequency+50e6 };
    
    
    std::vector<FloatS> measureFrequencies = sourceFrequencies;
    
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
        
        
        StringS calcName= "pvtMultiLoop";
        PowerVsTimeCalc pvtSweep(calcName, measPin);
      
        pvtSweep.SetCalcSamples(samples);
        pvtSweep.SetNumCaptures(sourceFrequencies.size());
        
    
        
        FloatS1D data;
        VSA.Math.GetFloatArray("./waveforms/rawData/ut_pvt_loop_calc_40us_period_3p2MHz_sampleRate.bin", data);
        FloatM1D simData = data;
          
        VSA.HW.StartCalcs(pvtSweep, RF_DATA_CALIBRATED, simData);
        
        
    }
    
    FloatS1D expectedPowers;
    VSA.Math.GetFloatArray("./waveforms/rawData/ut_pvt_loop_calc_results.txt", expectedPowers, Ascii);
    
    
    PowerVsTimeResults results("pvtMultiLoop", MeasurePin);
    results.SetDataTimeOut(timeoutSpectrum);

    FloatM1D loopPowers(sourceFrequencies.size());
    for(unsigned i = 0; i < sourceFrequencies.size(); ++i){
        auto power = results.GetAveragePower( i);
        loopPowers.SetValue(i, power);

        
        localTMResult |= DLOG.Value(UTL_VOID, power, expectedPowers[i] - 0.001, expectedPowers[i] + 0.001);
        if(localTMResult == TM_FAIL){
            std::cout << "Pvt Capture [ " << i << " ] Expected = " << expectedPowers[i] << " Result = " << power << std::endl;
        }
    }
    
    return localTMResult;
}




TMResultM ModulatedBufferedPvTTest(StringS TestName, StringS fileName, FloatS sampleRate, BoolS ComplexMeasure)
{
    TMResultM  localTMResult(TM_PASS);
    FloatS1D simData;
    FloatM1D simDataM;
     StringS		capturePath		("./waveforms/");
     if(ComplexMeasure)
        VSA.Math.GetFloatArray(capturePath+SPEC_TEST_1_CAP_NAME, simData);
     else
        VSA.Math.GetFloatArray(capturePath+ SPEC_TEST_2_CAP_NAME, simData);
        
    simDataM = simData;

    ////////////////////////////////////////////////////
    //                   Dummy Measure Setup                //
    ///////////////////////////////////////////////////
    // std::cout << "Starting Measurement" << std::endl;
    PinM Measure("RfMeasure");  
    FloatS level(0.0);
    FloatS frequency(5e9);
    FloatS measSampleRate      = 200e6;

    FloatS samples             = simDataM.GetSize();
    if(ComplexMeasure)
        samples = samples/2;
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
    
    FloatS bandwidth = 0.0;
    
    if(ComplexMeasure)
        bandwidth = SPEC_TEST_1_OCCUPIED_BW;
    else
        bandwidth = SPEC_TEST_2_OCCUPIED_BW;
       
    ////////////////////////////////////////////////////
    //Buffered Calcs
    ///////////////////////////////////////////////////
    StringS setupName = TestName + "_buff";
    PowerVsTimeCalc measure(setupName, "RfMeasure");

    VSA.HW.StartCalcs(measure, RF_DATA_RAW,  simDataM);

    PowerVsTimeResults result(setupName, "RfMeasure");
    result.SetDataTimeOut(timeoutSpectrum);

    FloatM peakBuff = result.GetPeakPower();
    FloatM avgBuff = result.GetAveragePower();

    
    if(ComplexMeasure){
        localTMResult |= DLOG.Value(UTL_VOID, avgBuff, -7.273 - 0.001, -7.273 + 0.001);
        localTMResult |= DLOG.Value(UTL_VOID, peakBuff, 6.073 - 0.001, 6.073 + 0.001);
    }
    
    if(localTMResult == TM_FAIL){
        std::cout << "Peak Power: Expected = " << 6.073 << " Result = " << peakBuff << std::endl;
        std::cout << "Avg Power: Expected =  " << -7.273 << " Result = " << avgBuff << std::endl;
    }

    VSA.HW.ClearCalcs();
    
    return localTMResult;
}

TMResultM BufferedNegativeTest(StringS TestName, StringS fileName, FloatS sampleRate, FloatS rbw, BoolS ComplexMeasure)
{
    TMResultM  localTMResult(TM_PASS);
    FloatS1D simData;
    FloatM1D simDataM;
     StringS		capturePath		("./waveforms/");
     if(ComplexMeasure)
        VSA.Math.GetFloatArray(capturePath+SPEC_TEST_1_CAP_NAME, simData);
     else
        VSA.Math.GetFloatArray(capturePath+ SPEC_TEST_2_CAP_NAME, simData);
        
        
    VSA.Math.AppendCopy( simData, 10);    
        
        
    simDataM = simData;

    ////////////////////////////////////////////////////
    //                   Dummy Measure Setup                //
    ///////////////////////////////////////////////////
    // std::cout << "Starting Measurement" << std::endl;
    PinM Measure("RfMeasure");  
    FloatS level(0.0);
    FloatS frequency(5e9);
    FloatS measSampleRate      = 200e6;

    FloatS samples             = simDataM.GetSize() +10000000;
    simDataM.Resize(samples);
    if(ComplexMeasure)
        samples = samples/2;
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
    
    FloatS bandwidth = 0.0;
    
    VSA.HW.ClearCalcs();
    
    if(ComplexMeasure)
        bandwidth = SPEC_TEST_1_OCCUPIED_BW;
    else
        bandwidth = SPEC_TEST_2_OCCUPIED_BW;
    
    ////////////////////////////////////////////////////
    //Buffered Calcs
    ///////////////////////////////////////////////////
    StringS setupName = TestName + "_buff";
    SpectrumCalc measure(setupName, "RfMeasure");

    measure.SetSpectralInversion(true);
    if(ComplexMeasure)
        measure.ComplexSetup(samples, sampleRate, rbw, frequency,  0.9, SPECTRUM_DET_AVG);
    else
        measure.RealSetup(samples, sampleRate, rbw, frequency-sampleRate/4, 0.9, SPECTRUM_DET_AVG);

    //measure.SetupAclrMeasure("utra1", frequency, bandwidth*0.99, bandwidth*0.8, bandwidth*0.5, UPPER_CHANNEL);
    //measure.AddAclrChannel("utra2", bandwidth*3/2, bandwidth*0.5);
    measure.SetupBandMeasure("bandmeas", frequency, bandwidth/2);


    VSA.HW.StartCalcs(  measure, RF_DATA_RAW, simDataM);

    SpectrumResults result(setupName, "RfMeasure");
    result.SetDataTimeOut(0.0); // deliberately timeout to test slow build systems

    NEGATIVE(result.GetBandPower("bandmeas"));
    
    // Restore timeout to previous value
    result.SetDataTimeOut(timeoutSpectrum);
    result.GetBandPower("bandmeas");
    
    //try to retrieve results that were not setup
    NEGATIVE(result.GetAclrCenterChannelPower());
    NEGATIVE(result.GetAclrResult("missing_aclr_1", UPPER_CHANNEL));
    NEGATIVE(result.GetAclrResultAbs("missing_aclr_2", LOWER_CHANNEL));
    NEGATIVE(result.GetBandPower("missing_band_power"));
    NEGATIVE(result.GetIMD());
    NEGATIVE(result.GetMaskResult());
    NEGATIVE(result.GetMinMaskMargin("missing_margin"));
    NEGATIVE(result.GetPeakFrequency("missing_peak_freq"));
    NEGATIVE(result.GetPeakPower("missing_peak_pow"));
    NEGATIVE(result.GetPhaseNoiseResults("missing_phase_noise"));
    NEGATIVE(result.GetToneResults("missing_tone_results"));

    
    return TM_PASS;
}

TMResultM BufferedNegativeSetupTest(StringS TestName, StringS fileName, FloatS sampleRate, FloatS rbw, BoolS ComplexMeasure)
{
    TMResultM  localTMResult(TM_PASS);
    FloatS1D simData;
    FloatM1D simDataM;
     StringS		capturePath		("./waveforms/");
     if(ComplexMeasure)
        VSA.Math.GetFloatArray(capturePath+SPEC_TEST_1_CAP_NAME, simData);
     else
        VSA.Math.GetFloatArray(capturePath+ SPEC_TEST_2_CAP_NAME, simData);
        
        
    VSA.Math.AppendCopy( simData, 10);    
        
        
    simDataM = simData;

    ////////////////////////////////////////////////////
    //                   Dummy Measure Setup                //
    ///////////////////////////////////////////////////
    // std::cout << "Starting Measurement" << std::endl;
    PinM Measure("RfMeasure");  
    FloatS level(0.0);
    FloatS frequency(5e9);
    FloatS measSampleRate      = 200e6;

    FloatS samples             = simDataM.GetSize() +10000000;
    simDataM.Resize(samples);
    if(ComplexMeasure)
        samples = samples/2;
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
    
    FloatS bandwidth = 0.0;
    
    VSA.HW.ClearCalcs();
    
    if(ComplexMeasure)
        bandwidth = SPEC_TEST_1_OCCUPIED_BW;
    else
        bandwidth = SPEC_TEST_2_OCCUPIED_BW;
    
    ////////////////////////////////////////////////////
    //Buffered Calcs
    ///////////////////////////////////////////////////
    StringS setupName = TestName + "_buff";
    SpectrumCalc measure(setupName, "RfMeasure");

    //handling 3 errors: 0 number of samples, invalid rbw, and invalid overlap percentage
    if(ComplexMeasure)
        measure.ComplexSetup(0, sampleRate, 1, frequency,  1.2, SPECTRUM_DET_AVG);
    else
        measure.RealSetup(0, sampleRate, 1, frequency-sampleRate/4, 1.2, SPECTRUM_DET_AVG);
    
    //try to setup channel out of measure range
    measure.SetupAclrMeasure("utra1", frequency, bandwidth*0.99, frequency*3, bandwidth*0.5, UPPER_CHANNEL);
    
    //try to setup channel out of measure range
    measure.SetupBandMeasure("bandmeas", frequency*3, bandwidth/2);
    
    measure.SetupPeakFrequency("peak", frequency*3, 300e6);
    
    measure.SetupIntegratedPhaseNoise("phase", frequency*3, frequency*4);
    
    measure.SetAbsoluteLimit(frequency, 0, frequency*3, 0);


    VSA.HW.StartCalcs(  measure, RF_DATA_RAW, simDataM);

    SpectrumResults result(setupName, "RfMeasure");
    result.SetDataTimeOut(timeoutSpectrum);
    result.GetBandPower("bandmeas");
    
    return TM_PASS;
}

TMResultM BufferedNegativeCaptureSizeErrorTest(StringS TestName, StringS fileName, FloatS sampleRate, FloatS rbw, BoolS ComplexMeasure)
{
    TMResultM  localTMResult(TM_PASS);
    FloatS1D simData;
    FloatM1D simDataM;
     StringS		capturePath		("./waveforms/");
     if(ComplexMeasure)
        VSA.Math.GetFloatArray(capturePath+SPEC_TEST_1_CAP_NAME, simData);
     else
        VSA.Math.GetFloatArray(capturePath+ SPEC_TEST_2_CAP_NAME, simData);
        
        
    VSA.Math.AppendCopy( simData, 10);    
        
        
    simDataM = simData;

    ////////////////////////////////////////////////////
    //                   Dummy Measure Setup                //
    ///////////////////////////////////////////////////
    // std::cout << "Starting Measurement" << std::endl;
    PinM Measure("RfMeasure");  
    FloatS level(0.0);
    FloatS frequency(5e9);
    FloatS measSampleRate      = 200e6;

    FloatS samples             = simDataM.GetSize() +10000000;
    simDataM.Resize(samples);
    if(ComplexMeasure)
        samples = samples/2;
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
    
    FloatS bandwidth = 0.0;
     VSA.HW.ClearCalcs();
   
    if(ComplexMeasure)
        bandwidth = SPEC_TEST_1_OCCUPIED_BW; 
    else
        bandwidth = SPEC_TEST_2_OCCUPIED_BW;
    
    ////////////////////////////////////////////////////
    //Buffered Calcs
    ///////////////////////////////////////////////////
    StringS setupName = TestName + "_buff";
    SpectrumCalc measure(setupName, "RfMeasure");

    //handling 3 errors: 0 number of samples, invalid rbw, and invalid overlap percentage
    if(ComplexMeasure)
        measure.ComplexSetup(samples+1000, sampleRate, rbw, frequency);
    else
        measure.RealSetup(samples+1000, sampleRate, rbw, frequency-sampleRate/4);
    
 

    VSA.HW.StartCalcs(  measure, RF_DATA_RAW, simDataM);
    
    TIME.Wait(100e-3);
    
    
    SpectrumResults results(setupName, "RfMeasure");
    results.SetDataTimeOut(100e-3);
    FloatM1D Arrayz;
    results.ReadSpectrum(Arrayz);
    
    return TM_PASS;
}

TMResultM BufferedNegativeNoSetupTest(StringS TestName)
{
    TMResultM  localTMResult(TM_PASS);
    FloatM1D simDataM(10, 0);
    VSA.HW.ClearCalcs();

    //Testing for error if we don't call any setup
    StringS setupName = TestName + "_buff";
    SpectrumCalc measure(setupName, "RfMeasure");

    measure.Prepare();
    //VSA.HW.StartCalcs(  measure, RF_DATA_RAW, simDataM);
    
    TIME.Wait(100e-3);
    
    return TM_PASS;
}

TMResultM ClearCalsResultsNegativeTest(StringS TestName, StringS fileName, FloatS sampleRate, FloatS rbw, BoolS ComplexMeasure)
{
    TMResultM  localTMResult(TM_PASS);
    FloatS1D simData;
    FloatM1D simDataM;
     StringS		capturePath		("./waveforms/");
     if(ComplexMeasure)
        VSA.Math.GetFloatArray(capturePath+SPEC_TEST_1_CAP_NAME, simData);
     else
        VSA.Math.GetFloatArray(capturePath+ SPEC_TEST_2_CAP_NAME, simData);
        
    simDataM = simData;

    ////////////////////////////////////////////////////
    //                   Dummy Measure Setup                //
    ///////////////////////////////////////////////////
    // std::cout << "Starting Measurement" << std::endl;
    PinM Measure("RfMeasure");  
    FloatS level(0.0);
    FloatS frequency(5e9);
    FloatS measSampleRate      = 200e6;

    FloatS samples             = simDataM.GetSize();
    if(ComplexMeasure)
        samples = samples/2;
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
    
    FloatS bandwidth = 0.0;
    
    VSA.HW.ClearCalcs();
    
    if(ComplexMeasure)
        bandwidth = SPEC_TEST_1_OCCUPIED_BW;
    else
        bandwidth = SPEC_TEST_2_OCCUPIED_BW;
    
    ////////////////////////////////////////////////////
    //Buffered Calcs
    ///////////////////////////////////////////////////
    StringS setupName = TestName + "_timeout";
    SpectrumCalc measure(setupName, "RfMeasure");

    measure.SetSpectralInversion(true);
    if(ComplexMeasure)
        measure.ComplexSetup(samples, sampleRate, rbw, frequency, 0.0, SPECTRUM_DET_AVG);
    else
        measure.RealSetup(samples, sampleRate, rbw, frequency-sampleRate/4);

    measure.SetupAclrMeasure("utra1", frequency, bandwidth*0.99, bandwidth*0.8, bandwidth*0.5, UPPER_CHANNEL);
    measure.AddAclrChannel("utra2", bandwidth*3/2, bandwidth*0.5);

    VSA.HW.StartCalcs(  measure, RF_DATA_RAW, simDataM);

    VSA.HW.ClearCalcsResults();

    SpectrumResults result(setupName, "RfMeasure");
    result.SetDataTimeOut(10e-6); //to account for slow build systems

    //std::cout << "In "<< __FUNCTION__ << ", result.GetAclrCenterChannelPower() : " << result.GetAclrCenterChannelPower() << std::endl;
    NEGATIVE(result.GetAclrCenterChannelPower());
    
    return TM_PASS;
}
