#include "Demod_Test_Dect.h"
#include "Routines.h"

const double timeoutDect = (IsLongRunEnvBuild() ? (300) : 10); //seconds

const double EvmPercentDelta   (0.01);
const double EvmDbDelta        (1); 
const double freqErrDelta      (1);

const size_t numTests(14);

const std::array<double, numTests> expectedEvmPercent
{   1.4122e-6,
    1.1486e-6,
    1.1459e-6,
    1.1459e-6,
    1.2212e-6, 
    
    //Customer waveform with STF Cov sequence
    1.74045, //mcs 1
    1.84606, //mcs 2
    1.80607, //mcs 3
    1.84018, //mcs 4

    2.44527, //mcs 4 STF_AND_DRS
    2.61601,  //mcs 4 STF_ONLY

    999, //noise

    0.07, //multiburst

    1.82606 //mcs_1 stf cov seq disabled
};

const std::array<double, numTests> expectedEvmDb
{   -157.000,
    -158.796,
    -158.817,
    -158.817,
    -158.264, 
    
    //Customer waveform with STF Cov sequence
    -35.1868, 
    -34.6751, 
    -34.865,
    -34.7028,

    -32.2334, //mcs 4 STF_AND_DRS
    -31.5366,  //mcs 4 STF_ONLY

    999, //noise

    -63.26, //multiburst

    -34.6445 //mcs_1 stf cov seq disabled
};

const std::array<double, numTests> expectedFreqErr
{   0.0,
    0.0,
    0.0,
    0.0,
    0.0, 

    //Customer waveform with STF Cov sequence
    94.1318, 
    100.85, 
    96.7968,
    91.136,

    91.136, //mcs 4 STF_AND_DRS
    91.136, //mcs 4 STF_ONLY

    0, //noise

    -0.31, //multiburst

    90.4192 //mcs_1 stf cov seq disabled
};

const std::array<double, numTests> expectedPilotEvmPercent
{   1.4122e-6,
    1.1486e-6,
    1.1459e-6,
    1.1459e-6,
    1.2212e-6, 
    
    //Customer waveform with STF Cov sequence
    1.55121,
    2.2181,
    2.19103,
    2.29187,

    2.26009, //mcs 4 STF_AND_DRS
    3.18413,  //mcs 4 STF_ONLY

    999, //noise

    0.07, //multiburst

    2.27056 //mcs_1 stf cov seq disabled
};

const std::array<double, numTests> expectedPilotEvmDb
{   -157.000,
    -158.796,
    -158.817,
    -158.817,
    -158.264, 

    //Customer waveform with STF Cov sequence
    -36.1866,
    -33.0804,
    -33.187,
    -32.7962,

    -32.9175, //mcs 4 STF_AND_DRS
    -29.9402,  //mcs 4 STF_ONLY

    999, //noise

    -62.87, //multiburst

    -32.8773 //mcs_1 stf cov seq disabled
};

const std::array<double, numTests> expectedTotalEvmPercent
{   1.4122e-6,
    1.1486e-6,
    1.1459e-6,
    1.1459e-6,
    1.2212e-6, 
    
    //Customer waveform with STF Cov sequence
    1.73083,
    1.86787,
    1.82874,
    1.86715,

    2.43571, //mcs 4 STF_AND_DRS
    2.64954,  //mcs 4 STF_ONLY

    999, //noise

    0.07, //multiburst

    1.85258 //mcs_1 stf cov seq disabled
};

const std::array<double, numTests> expectedTotalEvmDb
{   -157.000,
    -158.796,
    -158.817,
    -158.817,
    -158.264, 
    
    //Customer waveform with STF Cov sequence
    -35.2349,
    -34.5731,
    -34.7569,
    -34.5764,

    -32.2675, //mcs 4 STF_AND_DRS
    -31.6472,  //mcs 4 STF_ONLY

    999, //noise

    -63.24, //multiburst

    -34.7697 //mcs_1 stf cov seq disabled
};

const std::array<int, numTests> dataConstellationSize
{   
    5096,
    5096,
    5096,
    5096,
    5096,
    
    //Customer waveform with STF Cov sequence
    
    2968,
    2968,
    2968,
    2968,
    2968,
    2968,
    0, //noise

    5096, //multiburst

    2968 //mcs_1 stf cov seq disabled
};

const std::array<int, numTests> pilotConstellationSize
{   
    280,
    280,
    280,
    280,
    280,
    
    //Customer waveform with STF Cov sequence

    168,
    168,
    168,
    168,
    168,
    168,
    0, //noise

    280, //multiburst

    168 //mcs_1 stf cov seq disabled
};

DectFourierScaleFactor GetFourierScale(WaveType type)
{
    return BETA_1; //todo add more types as they are supported
}

DectSubcarrierScaleFactor GetSubcarrierScale(WaveType type)
{
    return MU_1; //todo add more types as they are supported
}

DectMcs GetMcs(WaveType type)
{
    DectMcs mcs;
    switch (type)
    {
    case WaveType::beta1_mu1_mcs_0:
    case WaveType::beta1_mu1_mcs_0_StfCoverageSequenceEnabled:
        mcs = MCS_0;
        break;
    
    case WaveType::beta1_mu1_mcs_1:
    case WaveType::beta1_mu1_mcs_1_StfCoverageSequenceEnabled:
    case WaveType::beta1_mu1_mcs_1_fromCustomerStfCoverageSequenceEnabled:
    case WaveType::beta1_mu1_mcs_1_fromCustomerStfCoverageSequenceDisabled:
    case WaveType::multiBurst_beta1_mu1_mcs_1_FREERUN_StfCoverageSequenceEnabled:
        mcs = MCS_1;
        break;
    
    case WaveType::beta1_mu1_mcs_2_fromCustomerStfCoverageSequenceEnabled:
        mcs = MCS_2;
        break;
    
    case WaveType::beta1_mu1_mcs_3_fromCustomerStfCoverageSequenceEnabled:
        mcs = MCS_3;
        break;

    case WaveType::beta1_mu1_mcs_4:
    case WaveType::beta1_mu1_mcs_4_StfCoverageSequenceEnabled:
    case WaveType::beta1_mu1_mcs_4_fromCustomerStfCoverageSequenceEnabled:
        mcs = MCS_4;
        break;
    
    default:
        mcs = MCS_0;
        break;
    }

    return mcs;
}

BasicRfWaveform GetWaveform(WaveType wave)
{
    BasicRfWaveform data;
    StringS fileName;

    switch (wave)
    {
    case WaveType::beta1_mu1_mcs_0:
        fileName = "./waveforms/dect_scscale_1_dftscale_1_subslots_10_fs6.912MHz_mcs0.urf";
        break;
    case WaveType::beta1_mu1_mcs_1:
        fileName = "./waveforms/dect_scscale_1_dftscale_1_subslots_10_fs6.912MHz_mcs1.urf";
        break;
    case WaveType::beta1_mu1_mcs_4:
        fileName = "./waveforms/dect_scscale_1_dftscale_1_subslots_10_fs6.912MHz_mcs4.urf";
        break;
    case WaveType::beta1_mu1_mcs_0_StfCoverageSequenceEnabled:
        fileName = "./waveforms/dect_scscale_1_dftscale_1_subslots_10_fs6.912MHz_mcs0_StfCoverageSequenceEnabled.urf";
        break;
    case WaveType::beta1_mu1_mcs_1_StfCoverageSequenceEnabled:
        fileName = "./waveforms/dect_scscale_1_dftscale_1_subslots_10_fs6.912MHz_mcs1_StfCoverageSequenceEnabled.urf";
        break;
    case WaveType::beta1_mu1_mcs_4_StfCoverageSequenceEnabled:
        fileName = "./waveforms/dect_scscale_1_dftscale_1_subslots_10_fs6.912MHz_mcs4_StfCoverageSequenceEnabled.urf";
        break;

    case WaveType::beta1_mu1_mcs_1_fromCustomerStfCoverageSequenceEnabled:
        fileName = "./waveforms/DECT_fromCustomer_seed_214_MCS_1_COVER_SEQUENCE_ENABLED_n20dBm_IQ.urf";
        break;
    case WaveType::beta1_mu1_mcs_2_fromCustomerStfCoverageSequenceEnabled:
        fileName = "./waveforms/DECT_fromCustomer_seed_214_MCS_2_COVER_SEQUENCE_ENABLED_n20dBm_IQ.urf";
        break;
    case WaveType::beta1_mu1_mcs_3_fromCustomerStfCoverageSequenceEnabled:
        fileName = "./waveforms/DECT_fromCustomer_seed_214_MCS_3_COVER_SEQUENCE_ENABLED_n20dBm_IQ.urf";
        break;
    case WaveType::beta1_mu1_mcs_4_fromCustomerStfCoverageSequenceEnabled:
        fileName = "./waveforms/DECT_fromCustomer_seed_214_MCS_4_COVER_SEQUENCE_ENABLED_n20dBm_IQ.urf";
        break;
    
    case WaveType::multiBurst_beta1_mu1_mcs_1_FREERUN_StfCoverageSequenceEnabled:
        fileName = "./waveforms/DECT_measuredAtTester_FREERUN_fs6p912M_mcs1_multiburst_withCoverageSeq.urf";
        break;

    case WaveType::DECTnoiseOnly:
        fileName = "./waveforms/DECTnoiseOnly.urf";
        break;
    
    case WaveType::beta1_mu1_mcs_1_fromCustomerStfCoverageSequenceDisabled:
        fileName = "./waveforms/DECT_fromCustomer_seed_214_MCS_1_COVER_SEQUENCE_DISABLED_n20dBm_IQ.urf";
        break;

    default:
        fileName = "";
        break;
    }
    data.LoadFromFile("dectWave", fileName);

    return data;
}

TMResultM TestEvm(  Impairment option,
                    WaveType type,
                    DectEqualizationType training,
                    bool frequencyCorrection,
                    bool phaseTracking,
                    bool magTracking,
                    DectTrigger trigger,
                    BasicRfWaveform wave,
                    int testNum,
                    bool stfCoverSequence
                )
{
    TMResultM  localTMResult(TM_PASS);

    DectEvmData results;
        
    DectConfig config;

    config.SignalSetFourierScaleFactor(GetFourierScale(type));
    config.SignalSetSubcarrierScaleFactor(GetSubcarrierScale(type));
    config.SignalSetMcs(GetMcs(type));
    
    config.DemodEnableFrequencyCorrection(frequencyCorrection);
    config.DemodSetEqualizer(training);

    config.DemodEnableMagTracking(magTracking);
    config.DemodEnablePhaseTracking(phaseTracking);
    
    config.SignalGetFourierScaleFactor();
    config.SignalGetMcs();
    config.SignalGetSubcarrierScaleFactor();
    config.DemodGetEqualizer();

    config.DemodIsFrequencyCorrectionEnabled();
    config.DemodIsMagTrackingEnabled();
    config.DemodIsPhaseTrackingEnabled();
    config.GetDebugValue();
    config.SignalSetStfCoverSequence(stfCoverSequence);
    
    FloatM1D testData;
    VSA.Math.InterleaveComplex(wave.iArray, wave.qArray, testData);
        
    DECT.Evm(testData, trigger, wave.bbSampleRate, config, results, false);

    FloatM1D dataConstellation = results.DemodGetConstellation();
    FloatM1D pilotConstellation = results.DemodGetPilotConstellation();

    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetRmsEvm() , expectedEvmPercent[testNum] - EvmPercentDelta, expectedEvmPercent[testNum] + EvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetRmsEvmDb() , expectedEvmDb[testNum] - EvmDbDelta, expectedEvmDb[testNum] + EvmDbDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetFrequencyError() , expectedFreqErr[testNum] - freqErrDelta, expectedFreqErr[testNum] + freqErrDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetPilotEvm() , expectedPilotEvmPercent[testNum] - EvmPercentDelta, expectedPilotEvmPercent[testNum] + EvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetPilotEvmDb() , expectedPilotEvmDb[testNum] - EvmDbDelta, expectedPilotEvmDb[testNum] + EvmDbDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetTotalEvm() , expectedTotalEvmPercent[testNum] - EvmPercentDelta, expectedTotalEvmPercent[testNum] + EvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetTotalEvmDb() , expectedTotalEvmDb[testNum] - EvmDbDelta, expectedTotalEvmDb[testNum] + EvmDbDelta);
    localTMResult |= DLOG.Value(UTL_VOID, dataConstellation.GetSize() , (IntS)dataConstellationSize[testNum] , (IntS)dataConstellationSize[testNum] );
    localTMResult |= DLOG.Value(UTL_VOID, pilotConstellation.GetSize() , (IntS)pilotConstellationSize[testNum] , (IntS)pilotConstellationSize[testNum] );

    if(localTMResult == TM_FAIL){

        std::cout << "Evm %:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedEvmPercent[testNum]; 
        std::cout << " Low = " << expectedEvmPercent[testNum] - EvmPercentDelta;
        std::cout << " Result = " << results.DemodGetRmsEvm(); 
        std::cout << " High = " << expectedEvmPercent[testNum] + EvmPercentDelta; 
        std::cout << std::endl;

        std::cout << "Evm dB:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedEvmDb[testNum]; 
        std::cout << " Low = " << expectedEvmDb[testNum] - EvmDbDelta;
        std::cout << " Result = " << results.DemodGetRmsEvmDb(); 
        std::cout << " High = " << expectedEvmDb[testNum] + EvmDbDelta; 
        std::cout << std::endl;

        std::cout << "Frequency Error:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedFreqErr[testNum]; 
        std::cout << " Low = " << expectedFreqErr[testNum] - freqErrDelta;
        std::cout << " Result = " << results.DemodGetFrequencyError(); 
        std::cout << " High = " << expectedFreqErr[testNum] + freqErrDelta; 
        std::cout << std::endl;

        std::cout << "Pilot Evm %:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedPilotEvmPercent[testNum]; 
        std::cout << " Low = " << expectedPilotEvmPercent[testNum] - EvmPercentDelta;
        std::cout << " Result = " << results.DemodGetPilotEvm(); 
        std::cout << " High = " << expectedPilotEvmPercent[testNum] + EvmPercentDelta; 
        std::cout << std::endl;

        std::cout << "Pilot Evm dB:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedPilotEvmDb[testNum]; 
        std::cout << " Low = " << expectedPilotEvmDb[testNum] - EvmDbDelta;
        std::cout << " Result = " << results.DemodGetPilotEvmDb(); 
        std::cout << " High = " << expectedPilotEvmDb[testNum] + EvmDbDelta; 
        std::cout << std::endl;

        std::cout << "Total Evm %:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedTotalEvmPercent[testNum]; 
        std::cout << " Low = " << expectedTotalEvmPercent[testNum] - EvmPercentDelta;
        std::cout << " Result = " << results.DemodGetTotalEvm(); 
        std::cout << " High = " << expectedTotalEvmPercent[testNum] + EvmPercentDelta; 
        std::cout << std::endl;

        std::cout << "Total Evm dB:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedTotalEvmDb[testNum]; 
        std::cout << " Low = " << expectedTotalEvmDb[testNum] - EvmDbDelta;
        std::cout << " Result = " << results.DemodGetTotalEvmDb(); 
        std::cout << " High = " << expectedTotalEvmDb[testNum] + EvmDbDelta; 
        std::cout << std::endl;

        std::cout << "Data Constellation Size:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << (IntS)dataConstellationSize[testNum]; 
        std::cout << " Low = " << (IntS)dataConstellationSize[testNum];
        std::cout << " Result = " << dataConstellation.GetSize(); 
        std::cout << " High = " << (IntS)dataConstellationSize[testNum]; 
        std::cout << std::endl;
        
        std::cout << "Pilot Constellation Size:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << (IntS)pilotConstellationSize[testNum]; 
        std::cout << " Low = " << (IntS)pilotConstellationSize[testNum];
        std::cout << " Result = " << pilotConstellation.GetSize(); 
        std::cout << " High = " << (IntS)pilotConstellationSize[testNum]; 
        std::cout << std::endl;
    }

    return localTMResult;
}

TMResultM TestEvmBuffered(  Impairment option,
                    WaveType type,
                    DectEqualizationType training,
                    bool frequencyCorrection,
                    bool phaseTracking,
                    bool magTracking,
                    DectTrigger trigger,
                    BasicRfWaveform wave,
                    int testNum,
                    bool stfCoverSequence 
                )
{
    TMResultM  localTMResult(TM_PASS);

    PinM measure("RfMeasure");
    VSA.HW.MeasureSetup(measure, 0.0, 1.9e9, -250e6, wave.bbSampleRate, wave.bbSamples, 1, 900e6, 1e9, 250e6);
    VSA.HW.Measure(0);

    DectCalc demod("dect", measure);
    demod.DemodEnable(true);
    demod.SignalSetSampleRate(wave.bbSampleRate);
    demod.SignalSetFourierScaleFactor(GetFourierScale(type));
    demod.SignalSetSubcarrierScaleFactor(GetSubcarrierScale(type));
    demod.SignalSetMcs(GetMcs(type));
    
    demod.DemodSetOffsetSamples(FloatM(0));
    demod.DemodSetCalcSamples(wave.bbSamples);
    
    demod.DemodEnableFrequencyCorrection(frequencyCorrection);
    demod.DemodSetEqualizer(training);

    demod.DemodEnableMagTracking(magTracking);
    demod.DemodEnablePhaseTracking(phaseTracking);

    demod.DemodSetTriggerMode(trigger);

    demod.SignalSetStfCoverSequence(stfCoverSequence);
    
    demod.DemodEnableConstellation(true);
    demod.DemodEnableDbg(0);
    
    demod.DemodGetCalcSamples();
    demod.SignalGetFourierScaleFactor();
    demod.SignalGetMcs();
    demod.SignalGetSampleRate();
    demod.SignalGetSubcarrierScaleFactor();
    demod.DemodGetEqualizer();
    demod.DemodGetOffsetSamples();
    demod.DemodGetTriggerMode();
    demod.DemodIsConstellationEnabled();
    demod.DemodIsFrequencyCorrectionEnabled();
    demod.DemodIsMagTrackingEnabled();
    demod.DemodIsPhaseTrackingEnabled();
    demod.DemodGetDebugValue();
    
    FloatM1D testData;
    VSA.Math.InterleaveComplex(wave.iArray, wave.qArray, testData);
    VSA.HW.StartCalcs(demod, RF_DATA_RAW, testData);

    DectResults results("dect", measure);
    results.SetDataTimeOut(timeoutDect);

    results.DemodGetMeasuredTimeDomain();
    FloatM1D dataConstellation = results.DemodGetConstellation();
    FloatM1D pilotConstellation = results.DemodGetPilotConstellation();
    
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetRmsEvm() , expectedEvmPercent[testNum] - EvmPercentDelta, expectedEvmPercent[testNum] + EvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetRmsEvmDb() , expectedEvmDb[testNum] - EvmDbDelta, expectedEvmDb[testNum] + EvmDbDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetFrequencyError() , expectedFreqErr[testNum] - freqErrDelta, expectedFreqErr[testNum] + freqErrDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetPilotEvm() , expectedPilotEvmPercent[testNum] - EvmPercentDelta, expectedPilotEvmPercent[testNum] + EvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetPilotEvmDb() , expectedPilotEvmDb[testNum] - EvmDbDelta, expectedPilotEvmDb[testNum] + EvmDbDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetTotalEvm() , expectedTotalEvmPercent[testNum] - EvmPercentDelta, expectedTotalEvmPercent[testNum] + EvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetTotalEvmDb() , expectedTotalEvmDb[testNum] - EvmDbDelta, expectedTotalEvmDb[testNum] + EvmDbDelta);
    localTMResult |= DLOG.Value(UTL_VOID, dataConstellation.GetSize() , (IntS)dataConstellationSize[testNum] , (IntS)dataConstellationSize[testNum] );
    localTMResult |= DLOG.Value(UTL_VOID, pilotConstellation.GetSize() , (IntS)pilotConstellationSize[testNum] , (IntS)pilotConstellationSize[testNum] );

    if(localTMResult == TM_FAIL){

        std::cout << "Evm %:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedEvmPercent[testNum]; 
        std::cout << " Low = " << expectedEvmPercent[testNum] - EvmPercentDelta;
        std::cout << " Result = " << results.DemodGetRmsEvm(); 
        std::cout << " High = " << expectedEvmPercent[testNum] + EvmPercentDelta; 
        std::cout << std::endl;

        std::cout << "Evm dB:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedEvmDb[testNum]; 
        std::cout << " Low = " << expectedEvmDb[testNum] - EvmDbDelta;
        std::cout << " Result = " << results.DemodGetRmsEvmDb(); 
        std::cout << " High = " << expectedEvmDb[testNum] + EvmDbDelta; 
        std::cout << std::endl;

        std::cout << "Frequency Error:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedFreqErr[testNum]; 
        std::cout << " Low = " << expectedFreqErr[testNum] - freqErrDelta;
        std::cout << " Result = " << results.DemodGetFrequencyError(); 
        std::cout << " High = " << expectedFreqErr[testNum] + freqErrDelta; 
        std::cout << std::endl;

        std::cout << "Pilot Evm %:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedPilotEvmPercent[testNum]; 
        std::cout << " Low = " << expectedPilotEvmPercent[testNum] - EvmPercentDelta;
        std::cout << " Result = " << results.DemodGetPilotEvm(); 
        std::cout << " High = " << expectedPilotEvmPercent[testNum] + EvmPercentDelta; 
        std::cout << std::endl;

        std::cout << "Pilot Evm dB:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedPilotEvmDb[testNum]; 
        std::cout << " Low = " << expectedPilotEvmDb[testNum] - EvmDbDelta;
        std::cout << " Result = " << results.DemodGetPilotEvmDb(); 
        std::cout << " High = " << expectedPilotEvmDb[testNum] + EvmDbDelta; 
        std::cout << std::endl;

        std::cout << "Total Evm %:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedTotalEvmPercent[testNum]; 
        std::cout << " Low = " << expectedTotalEvmPercent[testNum] - EvmPercentDelta;
        std::cout << " Result = " << results.DemodGetTotalEvm(); 
        std::cout << " High = " << expectedTotalEvmPercent[testNum] + EvmPercentDelta; 
        std::cout << std::endl;

        std::cout << "Total Evm dB:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedTotalEvmDb[testNum]; 
        std::cout << " Low = " << expectedTotalEvmDb[testNum] - EvmDbDelta;
        std::cout << " Result = " << results.DemodGetTotalEvmDb(); 
        std::cout << " High = " << expectedTotalEvmDb[testNum] + EvmDbDelta; 
        std::cout << std::endl;
    }

    return localTMResult;
}

TMResultM TestEvmBufferedReusingCalcs(Impairment option,
                    WaveType type,
                    WaveType anotherWavetype,
                    DectEqualizationType training,
                    bool frequencyCorrection,
                    bool phaseTracking,
                    bool magTracking,
                    DectTrigger trigger,
                    BasicRfWaveform wave,
                    BasicRfWaveform anotherWave,
                    int testNum,
                    int anotherTestNum,
                    bool stfCoverSequence 
                )
{
    TMResultM  localTMResult(TM_PASS);

    PinM measure("RfMeasure");
    VSA.HW.MeasureSetup(measure, 0.0, 1.9e9, -250e6, wave.bbSampleRate, wave.bbSamples, 1, 900e6, 1e9, 250e6);
    VSA.HW.Measure(0);

    DectCalc demod("dect", measure);
    demod.DemodEnable(true);
    demod.SignalSetSampleRate(wave.bbSampleRate);
    demod.SignalSetFourierScaleFactor(GetFourierScale(type));
    demod.SignalSetSubcarrierScaleFactor(GetSubcarrierScale(type));
    demod.SignalSetMcs(GetMcs(type));

    demod.DemodSetOffsetSamples(FloatM(0));
    demod.DemodSetCalcSamples(wave.bbSamples);
    demod.DemodEnableFrequencyCorrection(frequencyCorrection);
    demod.DemodSetEqualizer(training);
    demod.DemodEnableMagTracking(magTracking);
    demod.DemodEnablePhaseTracking(phaseTracking);
    demod.DemodSetTriggerMode(trigger);
    demod.SignalSetStfCoverSequence(stfCoverSequence);
    demod.DemodEnableConstellation(true);
    demod.DemodEnableDbg(0);
    
    demod.DemodGetCalcSamples();
    demod.SignalGetFourierScaleFactor();
    demod.SignalGetMcs();
    demod.SignalGetSampleRate();
    demod.SignalGetSubcarrierScaleFactor();
    demod.DemodGetEqualizer();
    demod.DemodGetOffsetSamples();
    demod.DemodGetTriggerMode();
    demod.DemodIsConstellationEnabled();
    demod.DemodIsFrequencyCorrectionEnabled();
    demod.DemodIsMagTrackingEnabled();
    demod.DemodIsPhaseTrackingEnabled();
    demod.DemodGetDebugValue();
    
    FloatM1D testData;
    VSA.Math.InterleaveComplex(wave.iArray, wave.qArray, testData);
    VSA.HW.StartCalcs(demod, RF_DATA_RAW, testData);

    //Starting another calc object
    VSA.HW.MeasureSetup(measure, 0.0, 1.9e9, -250e6, anotherWave.bbSampleRate, anotherWave.bbSamples, 1, 900e6, 1e9, 250e6);
    VSA.HW.Measure(0);

    DectCalc anotherDemod("dectTwo", measure);
    anotherDemod.DemodEnable(true);
    anotherDemod.SignalSetSampleRate(anotherWave.bbSampleRate);
    anotherDemod.SignalSetFourierScaleFactor(GetFourierScale(anotherWavetype));
    anotherDemod.SignalSetSubcarrierScaleFactor(GetSubcarrierScale(anotherWavetype));
    anotherDemod.SignalSetMcs(GetMcs(anotherWavetype));
    anotherDemod.DemodSetOffsetSamples(FloatM(0));
    anotherDemod.DemodSetCalcSamples(anotherWave.bbSamples);
    anotherDemod.DemodEnableFrequencyCorrection(frequencyCorrection);
    anotherDemod.DemodSetEqualizer(training);
    anotherDemod.DemodEnableMagTracking(magTracking);
    anotherDemod.DemodEnablePhaseTracking(phaseTracking);
    anotherDemod.DemodSetTriggerMode(trigger);
    anotherDemod.SignalSetStfCoverSequence(stfCoverSequence);
    anotherDemod.DemodEnableConstellation(true);
    anotherDemod.DemodEnableDbg(0);

    FloatM1D anotherData;
    VSA.Math.InterleaveComplex(anotherWave.iArray, anotherWave.qArray, anotherData);
    VSA.HW.StartCalcs(anotherDemod, RF_DATA_RAW, anotherData);
    DectResults anotherResults("dectTwo", measure);
    anotherResults.SetDataTimeOut(timeoutDect);

    localTMResult |= DLOG.Value(UTL_VOID, anotherResults.DemodGetRmsEvm() , expectedEvmPercent[anotherTestNum] - EvmPercentDelta, expectedEvmPercent[anotherTestNum] + EvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, anotherResults.DemodGetRmsEvmDb() , expectedEvmDb[anotherTestNum] - EvmDbDelta, expectedEvmDb[anotherTestNum] + EvmDbDelta);
    localTMResult |= DLOG.Value(UTL_VOID, anotherResults.DemodGetFrequencyError() , expectedFreqErr[anotherTestNum] - freqErrDelta, expectedFreqErr[anotherTestNum] + freqErrDelta);
    localTMResult |= DLOG.Value(UTL_VOID, anotherResults.DemodGetPilotEvm() , expectedPilotEvmPercent[anotherTestNum] - EvmPercentDelta, expectedPilotEvmPercent[anotherTestNum] + EvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, anotherResults.DemodGetPilotEvmDb() , expectedPilotEvmDb[anotherTestNum] - EvmDbDelta, expectedPilotEvmDb[anotherTestNum] + EvmDbDelta);
    localTMResult |= DLOG.Value(UTL_VOID, anotherResults.DemodGetTotalEvm() , expectedTotalEvmPercent[anotherTestNum] - EvmPercentDelta, expectedTotalEvmPercent[anotherTestNum] + EvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, anotherResults.DemodGetTotalEvmDb() , expectedTotalEvmDb[anotherTestNum] - EvmDbDelta, expectedTotalEvmDb[anotherTestNum] + EvmDbDelta);

    if(localTMResult == TM_FAIL){

        std::cout << "Evm %:" << std::endl;
        std::cout << "anotherTestNum " << anotherTestNum; 
        std::cout << "  Expected = " << expectedEvmPercent[anotherTestNum]; 
        std::cout << " Low = " << expectedEvmPercent[anotherTestNum] - EvmPercentDelta;
        std::cout << " Result = " << anotherResults.DemodGetRmsEvm(); 
        std::cout << " High = " << expectedEvmPercent[anotherTestNum] + EvmPercentDelta; 
        std::cout << std::endl;

        std::cout << "Evm dB:" << std::endl;
        std::cout << "anotherTestNum " << anotherTestNum; 
        std::cout << "  Expected = " << expectedEvmDb[anotherTestNum]; 
        std::cout << " Low = " << expectedEvmDb[anotherTestNum] - EvmDbDelta;
        std::cout << " Result = " << anotherResults.DemodGetRmsEvmDb(); 
        std::cout << " High = " << expectedEvmDb[anotherTestNum] + EvmDbDelta; 
        std::cout << std::endl;

        std::cout << "Frequency Error:" << std::endl;
        std::cout << "anotherTestNum " << anotherTestNum; 
        std::cout << "  Expected = " << expectedFreqErr[anotherTestNum]; 
        std::cout << " Low = " << expectedFreqErr[anotherTestNum] - freqErrDelta;
        std::cout << " Result = " << anotherResults.DemodGetFrequencyError(); 
        std::cout << " High = " << expectedFreqErr[anotherTestNum] + freqErrDelta; 
        std::cout << std::endl;

        std::cout << "Pilot Evm %:" << std::endl;
        std::cout << "anotherTestNum " << anotherTestNum; 
        std::cout << "  Expected = " << expectedPilotEvmPercent[anotherTestNum]; 
        std::cout << " Low = " << expectedPilotEvmPercent[anotherTestNum] - EvmPercentDelta;
        std::cout << " Result = " << anotherResults.DemodGetPilotEvm(); 
        std::cout << " High = " << expectedPilotEvmPercent[anotherTestNum] + EvmPercentDelta; 
        std::cout << std::endl;

        std::cout << "Pilot Evm dB:" << std::endl;
        std::cout << "anotherTestNum " << anotherTestNum; 
        std::cout << "  Expected = " << expectedPilotEvmDb[anotherTestNum]; 
        std::cout << " Low = " << expectedPilotEvmDb[anotherTestNum] - EvmDbDelta;
        std::cout << " Result = " << anotherResults.DemodGetPilotEvmDb(); 
        std::cout << " High = " << expectedPilotEvmDb[anotherTestNum] + EvmDbDelta; 
        std::cout << std::endl;

        std::cout << "Total Evm %:" << std::endl;
        std::cout << "anotherTestNum " << anotherTestNum; 
        std::cout << "  Expected = " << expectedTotalEvmPercent[anotherTestNum]; 
        std::cout << " Low = " << expectedTotalEvmPercent[anotherTestNum] - EvmPercentDelta;
        std::cout << " Result = " << anotherResults.DemodGetTotalEvm(); 
        std::cout << " High = " << expectedTotalEvmPercent[anotherTestNum] + EvmPercentDelta; 
        std::cout << std::endl;

        std::cout << "Total Evm dB:" << std::endl;
        std::cout << "anotherTestNum " << anotherTestNum; 
        std::cout << "  Expected = " << expectedTotalEvmDb[anotherTestNum]; 
        std::cout << " Low = " << expectedTotalEvmDb[anotherTestNum] - EvmDbDelta;
        std::cout << " Result = " << anotherResults.DemodGetTotalEvmDb(); 
        std::cout << " High = " << expectedTotalEvmDb[anotherTestNum] + EvmDbDelta; 
        std::cout << std::endl;
    }

    //Retrieving results for the first calc...
    DectResults results("dect", measure);
    results.SetDataTimeOut(timeoutDect);

    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetRmsEvm() , expectedEvmPercent[testNum] - EvmPercentDelta, expectedEvmPercent[testNum] + EvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetRmsEvmDb() , expectedEvmDb[testNum] - EvmDbDelta, expectedEvmDb[testNum] + EvmDbDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetFrequencyError() , expectedFreqErr[testNum] - freqErrDelta, expectedFreqErr[testNum] + freqErrDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetPilotEvm() , expectedPilotEvmPercent[testNum] - EvmPercentDelta, expectedPilotEvmPercent[testNum] + EvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetPilotEvmDb() , expectedPilotEvmDb[testNum] - EvmDbDelta, expectedPilotEvmDb[testNum] + EvmDbDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetTotalEvm() , expectedTotalEvmPercent[testNum] - EvmPercentDelta, expectedTotalEvmPercent[testNum] + EvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetTotalEvmDb() , expectedTotalEvmDb[testNum] - EvmDbDelta, expectedTotalEvmDb[testNum] + EvmDbDelta);

    if(localTMResult == TM_FAIL){

        std::cout << "Evm %:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedEvmPercent[testNum]; 
        std::cout << " Low = " << expectedEvmPercent[testNum] - EvmPercentDelta;
        std::cout << " Result = " << results.DemodGetRmsEvm(); 
        std::cout << " High = " << expectedEvmPercent[testNum] + EvmPercentDelta; 
        std::cout << std::endl;

        std::cout << "Evm dB:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedEvmDb[testNum]; 
        std::cout << " Low = " << expectedEvmDb[testNum] - EvmDbDelta;
        std::cout << " Result = " << results.DemodGetRmsEvmDb(); 
        std::cout << " High = " << expectedEvmDb[testNum] + EvmDbDelta; 
        std::cout << std::endl;

        std::cout << "Frequency Error:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedFreqErr[testNum]; 
        std::cout << " Low = " << expectedFreqErr[testNum] - freqErrDelta;
        std::cout << " Result = " << results.DemodGetFrequencyError(); 
        std::cout << " High = " << expectedFreqErr[testNum] + freqErrDelta; 
        std::cout << std::endl;

        std::cout << "Pilot Evm %:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedPilotEvmPercent[testNum]; 
        std::cout << " Low = " << expectedPilotEvmPercent[testNum] - EvmPercentDelta;
        std::cout << " Result = " << results.DemodGetPilotEvm(); 
        std::cout << " High = " << expectedPilotEvmPercent[testNum] + EvmPercentDelta; 
        std::cout << std::endl;

        std::cout << "Pilot Evm dB:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedPilotEvmDb[testNum]; 
        std::cout << " Low = " << expectedPilotEvmDb[testNum] - EvmDbDelta;
        std::cout << " Result = " << results.DemodGetPilotEvmDb(); 
        std::cout << " High = " << expectedPilotEvmDb[testNum] + EvmDbDelta; 
        std::cout << std::endl;

        std::cout << "Total Evm %:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedTotalEvmPercent[testNum]; 
        std::cout << " Low = " << expectedTotalEvmPercent[testNum] - EvmPercentDelta;
        std::cout << " Result = " << results.DemodGetTotalEvm(); 
        std::cout << " High = " << expectedTotalEvmPercent[testNum] + EvmPercentDelta; 
        std::cout << std::endl;

        std::cout << "Total Evm dB:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedTotalEvmDb[testNum]; 
        std::cout << " Low = " << expectedTotalEvmDb[testNum] - EvmDbDelta;
        std::cout << " Result = " << results.DemodGetTotalEvmDb(); 
        std::cout << " High = " << expectedTotalEvmDb[testNum] + EvmDbDelta; 
        std::cout << std::endl;
    }
    
    results.DemodGetMeasuredTimeDomain();
    results.DemodGetConstellation();
    results.DemodGetPilotConstellation();

    //Reusing first calc object and loading a different waveform
    type = WaveType::beta1_mu1_mcs_3_fromCustomerStfCoverageSequenceEnabled;
    wave = GetWaveform(type);
    testNum = 7;

    demod.DemodEnable(true);
    demod.SignalSetSampleRate(wave.bbSampleRate);
    demod.SignalSetFourierScaleFactor(GetFourierScale(type));
    demod.SignalSetSubcarrierScaleFactor(GetSubcarrierScale(type));
    demod.SignalSetMcs(GetMcs(type));

    demod.DemodSetOffsetSamples(FloatM(0));
    demod.DemodSetCalcSamples(wave.bbSamples);
    demod.DemodEnableFrequencyCorrection(frequencyCorrection);
    demod.DemodSetEqualizer(training);
    demod.DemodEnableMagTracking(magTracking);
    demod.DemodEnablePhaseTracking(phaseTracking);
    demod.DemodSetTriggerMode(trigger);
    demod.SignalSetStfCoverSequence(stfCoverSequence);
    demod.DemodEnableConstellation(true);
    demod.DemodEnableDbg(0);
    
    demod.DemodGetCalcSamples();
    demod.SignalGetFourierScaleFactor();
    demod.SignalGetMcs();
    demod.SignalGetSampleRate();
    demod.SignalGetSubcarrierScaleFactor();
    demod.DemodGetEqualizer();
    demod.DemodGetOffsetSamples();
    demod.DemodGetTriggerMode();
    demod.DemodIsConstellationEnabled();
    demod.DemodIsFrequencyCorrectionEnabled();
    demod.DemodIsMagTrackingEnabled();
    demod.DemodIsPhaseTrackingEnabled();
    demod.DemodGetDebugValue();
    
    FloatM1D testDataNew;
    VSA.Math.InterleaveComplex(wave.iArray, wave.qArray, testDataNew);
    VSA.HW.StartCalcs(demod, RF_DATA_RAW, testDataNew);

    //Starting another calc object
    VSA.HW.MeasureSetup(measure, 0.0, 1.9e9, -250e6, anotherWave.bbSampleRate, anotherWave.bbSamples, 1, 900e6, 1e9, 250e6);
    VSA.HW.Measure(0);

    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetRmsEvm() , expectedEvmPercent[testNum] - EvmPercentDelta, expectedEvmPercent[testNum] + EvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetRmsEvmDb() , expectedEvmDb[testNum] - EvmDbDelta, expectedEvmDb[testNum] + EvmDbDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetFrequencyError() , expectedFreqErr[testNum] - freqErrDelta, expectedFreqErr[testNum] + freqErrDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetPilotEvm() , expectedPilotEvmPercent[testNum] - EvmPercentDelta, expectedPilotEvmPercent[testNum] + EvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetPilotEvmDb() , expectedPilotEvmDb[testNum] - EvmDbDelta, expectedPilotEvmDb[testNum] + EvmDbDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetTotalEvm() , expectedTotalEvmPercent[testNum] - EvmPercentDelta, expectedTotalEvmPercent[testNum] + EvmPercentDelta);
    localTMResult |= DLOG.Value(UTL_VOID, results.DemodGetTotalEvmDb() , expectedTotalEvmDb[testNum] - EvmDbDelta, expectedTotalEvmDb[testNum] + EvmDbDelta);

    if(localTMResult == TM_FAIL){

        std::cout << "Evm %:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedEvmPercent[testNum]; 
        std::cout << " Low = " << expectedEvmPercent[testNum] - EvmPercentDelta;
        std::cout << " Result = " << results.DemodGetRmsEvm(); 
        std::cout << " High = " << expectedEvmPercent[testNum] + EvmPercentDelta; 
        std::cout << std::endl;

        std::cout << "Evm dB:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedEvmDb[testNum]; 
        std::cout << " Low = " << expectedEvmDb[testNum] - EvmDbDelta;
        std::cout << " Result = " << results.DemodGetRmsEvmDb(); 
        std::cout << " High = " << expectedEvmDb[testNum] + EvmDbDelta; 
        std::cout << std::endl;

        std::cout << "Frequency Error:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedFreqErr[testNum]; 
        std::cout << " Low = " << expectedFreqErr[testNum] - freqErrDelta;
        std::cout << " Result = " << results.DemodGetFrequencyError(); 
        std::cout << " High = " << expectedFreqErr[testNum] + freqErrDelta; 
        std::cout << std::endl;

        std::cout << "Pilot Evm %:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedPilotEvmPercent[testNum]; 
        std::cout << " Low = " << expectedPilotEvmPercent[testNum] - EvmPercentDelta;
        std::cout << " Result = " << results.DemodGetPilotEvm(); 
        std::cout << " High = " << expectedPilotEvmPercent[testNum] + EvmPercentDelta; 
        std::cout << std::endl;

        std::cout << "Pilot Evm dB:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedPilotEvmDb[testNum]; 
        std::cout << " Low = " << expectedPilotEvmDb[testNum] - EvmDbDelta;
        std::cout << " Result = " << results.DemodGetPilotEvmDb(); 
        std::cout << " High = " << expectedPilotEvmDb[testNum] + EvmDbDelta; 
        std::cout << std::endl;

        std::cout << "Total Evm %:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedTotalEvmPercent[testNum]; 
        std::cout << " Low = " << expectedTotalEvmPercent[testNum] - EvmPercentDelta;
        std::cout << " Result = " << results.DemodGetTotalEvm(); 
        std::cout << " High = " << expectedTotalEvmPercent[testNum] + EvmPercentDelta; 
        std::cout << std::endl;

        std::cout << "Total Evm dB:" << std::endl;
        std::cout << "TestNum " << testNum; 
        std::cout << "  Expected = " << expectedTotalEvmDb[testNum]; 
        std::cout << " Low = " << expectedTotalEvmDb[testNum] - EvmDbDelta;
        std::cout << " Result = " << results.DemodGetTotalEvmDb(); 
        std::cout << " High = " << expectedTotalEvmDb[testNum] + EvmDbDelta; 
        std::cout << std::endl;
    }

    return localTMResult;
}