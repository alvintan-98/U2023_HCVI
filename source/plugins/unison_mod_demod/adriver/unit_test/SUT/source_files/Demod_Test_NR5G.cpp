#include "Demod_Test_NR5G.h"
#include "Routines.h"
#include <limits>

const double timeoutNR5G = (IsLongRunEnvBuild() ? (60*32) : 10); //seconds

// Method to return the waveform name+path and the waveformId // Adapted from S55643_11_RedDragon_Fx2
StringS     GetWaveform_NR5G(const WaveformsNr5g    &waveformsEnum, StringS     &waveformName)
{
    waveformName    = "";
    switch(waveformsEnum)
    {       
    case (NR5GTDD_100_CP256) :       
        { waveformName = "nr5g_cpofdm_256qam_fr1_100MHz_30kHz_S1_rb273_rboff0_filt-wide_fs245.76MHz_ref122.88MHz";   
        break; }    
    case (NR5G_SRESS_TB) :       
        { waveformName = "nr5g_Test_TRIGGERED_BURST";   
        break; }  
    case (NR5G_SRESS_TBV3) :       
        { waveformName = "nr5g_Test_TRIGGERED_BURST_V3";   
        break; }
    case (NR5G_RIGHT) :    
        { waveformName = "nr5g_cpofdm_64qam_fr1_20MHz_15kHz_S1_rb25_rboff81_filt-off_fs76.8MHz_ref19.2MHz";   
        break; } 
    case (NR5G_LEFT) :       
        { waveformName = "nr5g_cpofdm_qpsk_fr1_100MHz_30kHz_S1_rb21_rboff0_filt-off_fs245.76MHz_ref99.84MHz";   
        break; }  
    case (NR5GTDD_50_CP256) :       
        { waveformName = "nr5g_cpofdm_256qam_fr1_50MHz_30kHz_S1-2_rb133_rboff0_filt-wide_fs122.88MHz_ref61.44MHz";   
        break; }
    case (NR5GTDD_80_CP256) :       
        { waveformName = "nr5g_cpofdm_256qam_fr1_80MHz_30kHz_S1_rb217_rboff0_filt-wide_fs245.76MHz_ref245.76MHz";   
        break; }   
    case (NR5GTDD_35_CP64) :       
        { waveformName = "nr5g_cpofdm_64qam_fr1_35MHz_30kHz_S1_rb92_rboff0_filt-off_fs76.8MHz_ref76.8MHz";   
        break; }   
    case (NR5GTDD_45_CP16) :       
        { waveformName = "nr5g_cpofdm_16qam_fr1_45MHz_30kHz_S1_rb119_rboff0_filt-off_fs138.24MHz_ref138.24MHz";   
        break; }
    case (NR5GTDD_70_QPSK) :       
        { waveformName = "nr5g_cpofdm_qpsk_fr1_70MHz_30kHz_S1_rb189_rboff0_filt-off_fs245.76MHz_ref245.76MHz";   
        break; }
    case (NR5GTDD_100_CP1024):
        { waveformName = "nr5g_cpofdm_1024qam_fr1_100MHz_30kHz_S1_rb273_rboff0_filt-off_fs491.52MHz_ref491.52MHz";
        break; }
    case (NR5GTDD_20_CP1024):
        { waveformName = "nr5g_cpofdm_1024qam_fr1_20MHz_30kHz_S1_rb51_rboff0_filt-off_fs122.88MHz_ref122.88MHz";
        break; }
         
  }    
//    StringS     waveformPath(SYS.GetProgramPath() + "Waves_5GNR/" + waveformName+".urf");
    StringS     waveformPath  ("./waveforms/" + waveformName+".urf");
    waveformName    = waveformsEnum.GetEnumName()+CONV.FloatToString(waveformsEnum.GetScalarValue());
    return (waveformPath);
}



NR5GEvmData DemodulateNR5G(WaveformsNr5g waveNameEnum, IntS triggerMode, IntS debugMode, IntS sampleDelay, BoolS dcOffset, BoolS configFromWave, BoolS enablePlot)
{

NR5GWaveformData waveform;
StringS     pathWave;
StringS     nameWave;
StringS     waveformPath;
 
StringS     waveformName;
IntS        waveformBaseEvm;
BoolS       useBandpassFilter;
FloatS      ifMeasFreq;
FloatS      waveformTimeShift;
 
waveformPath = GetWaveform_NR5G(waveNameEnum, waveformName);

    waveform.LoadFromFile("myWvf",waveformPath);
   
    FloatM1D cplxData;
    FloatM1D cplxDataResamp;
    VSA.Math.InterleaveComplex(waveform.iArray, waveform.qArray, cplxData);
    
    // Applying the channelizer to resample at reference sample rate
    Channelizer myChan(waveform.bbSampleRate, true);
    myChan.AddChannel(0.0,  waveform.refSampleRate,  waveform.refSampleRate);
    myChan.Channelize(cplxData);
    myChan.RetrieveTimeDomain(0, cplxDataResamp);

    FloatS1D cplxWave   = cplxDataResamp[*ActiveSites.Begin()];  // waveform.refArray[SITE_1];
    FloatS1D capWave    = cplxWave;
    FloatS1D noise(capWave.GetSize());
    VSA.Math.GaussianNoise(0.0,10000.0, noise);         // creating noise to alter the waveform

    NR5GDemodConfiguration  demodConfig;
    NR5GDemodOptions        demodOpts;
    
    // options for the Demodulator
    switch (triggerMode)
    {
        case 0:
        {
            demodOpts.demodSyncMode = NR5G_FREE_RUN;
            break;
        }
        case 1:
        {
            demodOpts.demodSyncMode = NR5G_TRIGGERED;
            break;
        }
        case 2:
        {
            demodOpts.demodSyncMode = NR5G_TRIGGERED_BURST;
            break;
        }
        default: // if anything else is entered we default to FREE_RUN
        {
            std::cout<< "NR5GEvmTest::DemodulateNR5G::Error:: This sync Mode does not exist!Defaulting to FREE_RUN " << std::endl;
            demodOpts.demodSyncMode = NR5G_FREE_RUN;
            break;
        }
    }
    demodOpts.enableDcOffsetCorrection = false; // true; // false;
    demodOpts.debug = debugMode; //2; //0;    // 2;
    
    
    // configuration of the waveform
    if (configFromWave)
    {
        demodConfig.channelBandwidth    = waveform.channelBandwidth;        // demodConfig.channelBandwidth =  NR5G_BW_100MHZ;
        demodConfig.dmrsAddPos          = waveform.dmrsAddPos;            // demodConfig.dmrsAddPos = 0;
        demodConfig.dmrsConfiguration   = waveform.dmrsConfiguration;        // demodConfig.dmrsConfiguration = NR5G_DMRS_CONFIG_TYPE1;
        demodConfig.dmrsDuration        = waveform.dmrsDuration;           // demodConfig.dmrsDuration =  NR5G_DMRS_SINGLE_SYMBOL
        demodConfig.dmrsPosition        = waveform.dmrsPosition;            // demodConfig.dmrsPosition =  NR5G_DMRS_POS2;
        demodConfig.frequencyRange      = waveform.frequencyRange;          // demodConfig.frequencyRange = NR5G_FR1;
        demodConfig.numerology          = waveform.numerology;            // demodConfig.numerology =  NR5G_30KHZ_SCS;
        demodConfig.puschMappingType    = waveform.puschMappingType;        // demodConfig.puschMappingType = NR5G_PUSCH_TYPEA;
        demodConfig.transformPrecodingEnabled = waveform.transformPrecodingEnabled;  // demodConfig.transformPrecodingEnabled = false;
    } 
    else
        {
        demodConfig.ConfigureFromWaveform(waveform);
        }
    FloatS1D ic, qc;
    VSA.Math.DeInterleaveComplex(capWave, ic, qc);
    VSA.Math.InterleaveComplex(ic, qc, capWave);
            
    FloatM1D capWaveM = capWave;
    FloatM1D refWaveM = waveform.refArray;
          
    VSA.Math.FrequencyCorrect(capWaveM, waveform.refSampleRate, 3.0); //to test the pilot tracking
    FloatM1D rampy = MATH.GenerateRamp(UnsignedS(capWaveM.GetSize()), FloatS(1.0),FloatS( 1.1));
          
    capWaveM*=rampy;
          
    FloatM1D ia, qa;
    VSA.Math.DeInterleaveComplex(capWaveM, ia, qa);
    VSA.Math.QuadraturePhaseCorrection(ia, qa, 0.5);
    VSA.Math.InterleaveComplex(ia, qa, capWaveM);
    
    // add time delay: 
    FloatM1D capWaveMTemp(capWaveM.GetSize(), 0.0);
    IntS    szCapWaveM = capWaveM.GetSize();
    sampleDelay = szCapWaveM - sampleDelay;
    FloatM1D it, qt;
    
    if (sampleDelay != 0)
    {
        VSA.Math.DeInterleaveComplex(capWaveM, it, qt);
        VSA.Math.TimeDelay(it,  waveform.refSampleRate, (-1/ waveform.refSampleRate)*sampleDelay);
        VSA.Math.TimeDelay(qt,  waveform.refSampleRate, (-1/ waveform.refSampleRate)*sampleDelay);
        VSA.Math.InterleaveComplex(it, qt, capWaveM);
    }
 
    NR5GEvmData results;
    VSA.Library.SetExecutionMode(MODE_PARALLEL);
//   VSA.Library.SetExecutionMode(MODE_SERIAL);
 
    // run the demodulator
    // TIME.StartTimer();
    VSA.NR5G.PUSCHDemod(capWaveM, waveform, waveform.refSampleRate, demodConfig, demodOpts, results, enablePlot);
    // FloatS demodTime = TIME.StopTimer(); 

    // std::cout<< "NR5GEvmTest::DemodulateNR5G::"<< waveNameEnum <<"::ModDemod time for mode "<< demodOpts.demodSyncMode << " is :" << demodTime <<std::endl;
    
    return(results);
}



NR5GEvmData DemodulateNR5GPC(WaveformsNr5g waveNameEnum, IntS triggerMode, IntS debugMode, IntS sampleDelay, BoolS dcOffset)
{

NR5GWaveformDataPc waveform;
StringS     pathWave;
StringS     nameWave;
StringS     waveformPath;
 
StringS     waveformName;
IntS        waveformBaseEvm;
BoolS       useBandpassFilter;
FloatS      ifMeasFreq;
FloatS      waveformTimeShift;
 
waveformPath = GetWaveform_NR5G(waveNameEnum, waveformName);

    waveform.LoadFromFile("myWvf",waveformPath,true);
   
    FloatM1D cplxData;
    FloatM1D cplxDataResamp;
    VSA.Math.InterleaveComplex(waveform.iArray, waveform.qArray, cplxData);
    
    // Applying the channelizer to resample at reference sample rate
    Channelizer myChan(waveform.bbSampleRate, true);
    myChan.AddChannel(0.0,  waveform.refSampleRate,  waveform.refSampleRate);
    myChan.Channelize(cplxData);
    myChan.RetrieveTimeDomain(0, cplxDataResamp);

    FloatS1D cplxWave   = cplxDataResamp[*ActiveSites.Begin()];  // waveform.refArray[SITE_1];
    FloatS1D capWave    = cplxWave;
    FloatS1D noise(capWave.GetSize());
    VSA.Math.GaussianNoise(0.0,10000.0, noise);         // creating noise to alter the waveform

    NR5GDemodConfiguration  demodConfig;
    NR5GDemodOptions        demodOpts;
    
    // options for the Demodulator
    switch (triggerMode)
    {
        case 0:
        {
            demodOpts.demodSyncMode = NR5G_FREE_RUN;
            break;
        }
        case 1:
        {
            demodOpts.demodSyncMode = NR5G_TRIGGERED;
            break;
        }
        case 2:
        {
            demodOpts.demodSyncMode = NR5G_TRIGGERED_BURST;
            break;
        }
        default: // if anything else is entered we default to FREE_RUN
        {
            std::cout<< "NR5GEvmTest::DemodulateNR5GPC::Error:: This sync Mode does not exist!Defaulting to FREE_RUN " << std::endl;
            demodOpts.demodSyncMode = NR5G_FREE_RUN;
            break;
        }
    }
    demodOpts.enableDcOffsetCorrection = false; // true; // false;
    demodOpts.debug = debugMode; //2; //0;    // 2;
    
    // configuration of the waveform
    demodConfig.channelBandwidth    = waveform.channelBandwidth;								//	demodConfig.channelBandwidth =  NR5G_BW_100MHZ;
    demodConfig.dmrsAddPos          = waveform.dmrsAddPos;            // demodConfig.dmrsAddPos = 0;
    demodConfig.dmrsConfiguration   = waveform.dmrsConfiguration;        // demodConfig.dmrsConfiguration = NR5G_DMRS_CONFIG_TYPE1;
    demodConfig.dmrsDuration        = waveform.dmrsDuration;           // demodConfig.dmrsDuration =  NR5G_DMRS_SINGLE_SYMBOL
    demodConfig.dmrsPosition        = waveform.dmrsPosition;            // demodConfig.dmrsPosition =  NR5G_DMRS_POS2;
    demodConfig.frequencyRange      = waveform.frequencyRange;          // demodConfig.frequencyRange = NR5G_FR1;
    demodConfig.numerology          = waveform.numerology;            // demodConfig.numerology =  NR5G_30KHZ_SCS;
    demodConfig.puschMappingType    = waveform.puschMappingType;        // demodConfig.puschMappingType = NR5G_PUSCH_TYPEA;
    demodConfig.transformPrecodingEnabled = waveform.transformPrecodingEnabled;  // demodConfig.transformPrecodingEnabled = false;
    //demodConfig.ConfigureFromWaveform(waveform);
    
    FloatS1D ic, qc;
    VSA.Math.DeInterleaveComplex(capWave, ic, qc);
    VSA.Math.InterleaveComplex(ic, qc, capWave);
            
    FloatM1D capWaveM = capWave;
    FloatM1D refWaveM = waveform.refArray;
          
    VSA.Math.FrequencyCorrect(capWaveM, waveform.refSampleRate, 3.0); //to test the pilot tracking
    FloatM1D rampy = MATH.GenerateRamp(UnsignedS(capWaveM.GetSize()), FloatS(1.0),FloatS( 1.1));
          
    capWaveM*=rampy;
          
    FloatM1D ia, qa;
    VSA.Math.DeInterleaveComplex(capWaveM, ia, qa);
    VSA.Math.QuadraturePhaseCorrection(ia, qa, 0.5);
    VSA.Math.InterleaveComplex(ia, qa, capWaveM);
    
    // add time delay: 
    FloatM1D capWaveMTemp(capWaveM.GetSize(), 0.0);
    IntS    szCapWaveM = capWaveM.GetSize();
    sampleDelay = szCapWaveM - sampleDelay;
    FloatM1D it, qt;
    
    if (sampleDelay != 0)
    {
        VSA.Math.DeInterleaveComplex(capWaveM, it, qt);
        VSA.Math.TimeDelay(it,  waveform.refSampleRate, (-1/ waveform.refSampleRate)*sampleDelay);
        VSA.Math.TimeDelay(qt,  waveform.refSampleRate, (-1/ waveform.refSampleRate)*sampleDelay);
        VSA.Math.InterleaveComplex(it, qt, capWaveM);
    }
 
    NR5GEvmData results;
    VSA.Library.SetExecutionMode(MODE_PARALLEL);
//   VSA.Library.SetExecutionMode(MODE_SERIAL);
 
    // run the demodulator
    // TIME.StartTimer();
    VSA.NR5G.PUSCHDemod(capWaveM, waveform, waveform.refSampleRate, demodConfig, demodOpts, results, false);
    // FloatS demodTime = TIME.StopTimer(); 

    // std::cout<< "NR5GEvmTest::DemodulateNR5GPC::"<< waveNameEnum <<"::ModDemod time for mode "<< demodOpts.demodSyncMode << " is :" << demodTime <<std::endl;
    
    return(results);
}



NR5GEvmData DemodulateNR5G_ErrTest(WaveformsNr5g waveNameEnum, IntS triggerMode, IntS debugMode, IntS sampleDelay, BoolS dcOffset)
{

NR5GWaveformData waveform;
StringS     pathWave;
StringS     nameWave;
StringS     waveformPath;
 
StringS     waveformName;
IntS        waveformBaseEvm;
BoolS       useBandpassFilter;
FloatS      ifMeasFreq;
FloatS      waveformTimeShift;
 
waveformPath = GetWaveform_NR5G(waveNameEnum, waveformName);

    waveform.LoadFromFile("myWvf",waveformPath);
   
    FloatM1D cplxData;
    FloatM1D cplxDataResamp;
    VSA.Math.InterleaveComplex(waveform.iArray, waveform.qArray, cplxData);
    
    // Applying the channelizer to resample at reference sample rate
    Channelizer myChan(waveform.bbSampleRate, true);
    FloatS    newRefSampleRate = 122879310.344828;
    myChan.AddChannel(0.0,  110e6,  newRefSampleRate);
    myChan.Channelize(cplxData);
    myChan.RetrieveTimeDomain(0, cplxDataResamp);

    FloatS1D cplxWave   = cplxDataResamp[*ActiveSites.Begin()];  // waveform.refArray[SITE_1];
    FloatS1D capWave    = cplxWave;
    FloatS1D noise(capWave.GetSize());
    VSA.Math.GaussianNoise(0.0,10000.0, noise);         // creating noise to alter the waveform

    NR5GDemodConfiguration  demodConfig;
    NR5GDemodOptions        demodOpts;
    
    // options for the Demodulator
    switch (triggerMode)
    {
        case 0:
        {
            demodOpts.demodSyncMode = NR5G_FREE_RUN;
            break;
        }
        case 1:
        {
            demodOpts.demodSyncMode = NR5G_TRIGGERED;
            break;
        }
        case 2:
        {
            demodOpts.demodSyncMode = NR5G_TRIGGERED_BURST;
            break;
        }
        default: // if anything else is entered we default to FREE_RUN
        {
            std::cout<< "NR5GEvmTest::DemodulateNR5G_ErrTest::Error:: This sync Mode does not exist!Defaulting to FREE_RUN " << std::endl;
            demodOpts.demodSyncMode = NR5G_FREE_RUN;
            break;
        }
    }
    demodOpts.enableDcOffsetCorrection = false; // true; // false;
    demodOpts.debug = debugMode; //2; //0;    // 2;
    
    // configuration of the waveform
    demodConfig.channelBandwidth    = waveform.channelBandwidth;								//	demodConfig.channelBandwidth =  NR5G_BW_100MHZ;
    demodConfig.dmrsAddPos          = waveform.dmrsAddPos;            // demodConfig.dmrsAddPos = 0;
    demodConfig.dmrsConfiguration   = waveform.dmrsConfiguration;        // demodConfig.dmrsConfiguration = NR5G_DMRS_CONFIG_TYPE1;
    demodConfig.dmrsDuration        = waveform.dmrsDuration;           // demodConfig.dmrsDuration =  NR5G_DMRS_SINGLE_SYMBOL
    demodConfig.dmrsPosition        = waveform.dmrsPosition;            // demodConfig.dmrsPosition =  NR5G_DMRS_POS2;
    demodConfig.frequencyRange      = waveform.frequencyRange;          // demodConfig.frequencyRange = NR5G_FR1;
    demodConfig.numerology          = waveform.numerology;            // demodConfig.numerology =  NR5G_30KHZ_SCS;
    demodConfig.puschMappingType    = waveform.puschMappingType;        // demodConfig.puschMappingType = NR5G_PUSCH_TYPEA;
    demodConfig.transformPrecodingEnabled = waveform.transformPrecodingEnabled;  // demodConfig.transformPrecodingEnabled = false;
    //demodConfig.ConfigureFromWaveform(waveform);
    
    FloatS1D ic, qc;
    VSA.Math.DeInterleaveComplex(capWave, ic, qc);
    VSA.Math.InterleaveComplex(ic, qc, capWave);
            
    FloatM1D capWaveM = capWave;
    FloatM1D refWaveM = waveform.refArray;
          
    VSA.Math.FrequencyCorrect(capWaveM, waveform.refSampleRate, 3.0); //to test the pilot tracking
    FloatM1D rampy = MATH.GenerateRamp(UnsignedS(capWaveM.GetSize()), FloatS(1.0),FloatS( 1.1));
          
    capWaveM*=rampy;
          
    FloatM1D ia, qa;
    VSA.Math.DeInterleaveComplex(capWaveM, ia, qa);
    VSA.Math.QuadraturePhaseCorrection(ia, qa, 0.5);
    VSA.Math.InterleaveComplex(ia, qa, capWaveM);
    
    // add time delay: 
    FloatM1D capWaveMTemp(capWaveM.GetSize(), 0.0);
    IntS    szCapWaveM = capWaveM.GetSize();
    sampleDelay = szCapWaveM - sampleDelay;
    FloatM1D it, qt;
    
    if (sampleDelay != 0)
    {
        VSA.Math.DeInterleaveComplex(capWaveM, it, qt);
        VSA.Math.TimeDelay(it,  waveform.refSampleRate, (-1/ waveform.refSampleRate)*sampleDelay);
        VSA.Math.TimeDelay(qt,  waveform.refSampleRate, (-1/ waveform.refSampleRate)*sampleDelay);
        VSA.Math.InterleaveComplex(it, qt, capWaveM);
    }
 
    NR5GEvmData results;
    VSA.Library.SetExecutionMode(MODE_PARALLEL);
//   VSA.Library.SetExecutionMode(MODE_SERIAL);
 
    // run the demodulator
    // TIME.StartTimer();
    VSA.NR5G.PUSCHDemod(capWaveM, waveform, waveform.refSampleRate, demodConfig, demodOpts, results, false);
    // FloatS demodTime = TIME.StopTimer(); 

    // std::cout<< "NR5GEvmTest::DemodulateNR5G_ErrTest::"<< waveNameEnum <<"::ModDemod time for mode "<< demodOpts.demodSyncMode << " is :" << demodTime <<std::endl;
    
    return(results);
}



TMResultM NR5GEvmTest(WaveformsNr5g waveNameEnum, FloatS minEvm, FloatS maxEvm, IntS timeDelay, BoolS dcOffset, BoolS useConfigFromWave, BoolS enablePlot)
{
    TMResultM  localTMResult(TM_PASS);    

    NR5GEvmData results1;
    NR5GEvmData results2;
    NR5GEvmData results3;

    // NR5G_FREE_RUN 
    results1 =  DemodulateNR5G(waveNameEnum, 0, 0, timeDelay, dcOffset, useConfigFromWave, enablePlot);
    // NR5G_TRIGGERED 
    results2 =  DemodulateNR5G(waveNameEnum, 1, 0, timeDelay, dcOffset, useConfigFromWave, enablePlot);
    // NR5G_TRIGGERED_BURST 
    results3 =  DemodulateNR5G(waveNameEnum, 2, 0, timeDelay, dcOffset, useConfigFromWave, enablePlot);
    
    localTMResult |= DLOG.Value(UTL_VOID, results1.evmRmsPct, minEvm, maxEvm);
    localTMResult |= DLOG.Value(UTL_VOID, results2.evmRmsPct, minEvm, maxEvm);
    localTMResult |= DLOG.Value(UTL_VOID, results3.evmRmsPct, minEvm, maxEvm);

    if (localTMResult == TM_FAIL)
    {
        std::cout<<"NR5GEvmTest::"<< waveNameEnum <<"::Evm Free Run:       "<<results1.evmRmsPct<<std::endl;
        std::cout<<"NR5GEvmTest::"<< waveNameEnum <<"::Evm Triggered :     "<<results2.evmRmsPct<<std::endl;
        std::cout<<"NR5GEvmTest::"<< waveNameEnum <<"::Evm Triggered Burst:"<<results3.evmRmsPct<<std::endl; 
    }
        
    return(localTMResult);
}

TMResultM NR5GEvmTestPc(WaveformsNr5g waveNameEnum, FloatS minEvm, FloatS maxEvm, IntS timeDelay, BoolS dcOffset)
{
    TMResultM  localTMResult(TM_PASS);    

    NR5GEvmData results1;
    NR5GEvmData results2;
    NR5GEvmData results3;

    // NR5G_FREE_RUN 
    results1 =  DemodulateNR5GPC(waveNameEnum, 0, 0, timeDelay, dcOffset);
    // NR5G_TRIGGERED 
    results2 =  DemodulateNR5GPC(waveNameEnum, 1, 0, timeDelay, dcOffset);
    // NR5G_TRIGGERED_BURST 
    results3 =  DemodulateNR5GPC(waveNameEnum, 2, 0, timeDelay, dcOffset);
    
    localTMResult |= DLOG.Value(UTL_VOID, results1.evmRmsPct, minEvm, maxEvm);
    localTMResult |= DLOG.Value(UTL_VOID, results2.evmRmsPct, minEvm, maxEvm);
    localTMResult |= DLOG.Value(UTL_VOID, results3.evmRmsPct, minEvm, maxEvm);

    if (localTMResult == TM_FAIL)
    {
        std::cout<<"NR5GEvmTestPc::"<< waveNameEnum <<"::Evm Free Run:       "<<results1.evmRmsPct<<std::endl;
        std::cout<<"NR5GEvmTestPc::"<< waveNameEnum <<"::Evm Triggered :     "<<results2.evmRmsPct<<std::endl;
        std::cout<<"NR5GEvmTestPc::"<< waveNameEnum <<"::Evm Triggered Burst:"<<results3.evmRmsPct<<std::endl; 
    }
    
    return(localTMResult);
}

TMResultM NR5GEvmTest_Error(FloatS minEvm, FloatS maxEvm, IntS timeDelay, BoolS dcOffset)
{
    TMResultM  localTMResult(TM_PASS);    

    NR5GEvmData results1;
    NR5GEvmData results2;
    NR5GEvmData results3;

    // NR5G_FREE_RUN 
    results1 =  DemodulateNR5G_ErrTest(NR5G_SRESS_TBV3, 0, 0, timeDelay, dcOffset);
    // NR5G_TRIGGERED 
    results2 =  DemodulateNR5G_ErrTest(NR5G_SRESS_TBV3, 1, 0, timeDelay, dcOffset);
    // NR5G_TRIGGERED_BURST 
    results3 =  DemodulateNR5G_ErrTest(NR5G_SRESS_TBV3, 2, 0, timeDelay, dcOffset);
    
    localTMResult |= DLOG.Value(UTL_VOID, results1.evmRmsPct, minEvm, maxEvm);
    localTMResult |= DLOG.Value(UTL_VOID, results2.evmRmsPct, minEvm, maxEvm);
    localTMResult |= DLOG.Value(UTL_VOID, results3.evmRmsPct, minEvm, maxEvm);

    if (localTMResult == TM_FAIL)
    {
        std::cout<<"NR5GEvmTest::"<< NR5G_SRESS_TBV3 <<"::Evm Free Run:       "<<results1.evmRmsPct<<std::endl;
        std::cout<<"NR5GEvmTest::"<< NR5G_SRESS_TBV3 <<"::Evm Triggered :     "<<results2.evmRmsPct<<std::endl;
        std::cout<<"NR5GEvmTest::"<< NR5G_SRESS_TBV3 <<"::Evm Triggered Burst:"<<results3.evmRmsPct<<std::endl; 
    }
    
    return(localTMResult);
}

//=========================================================================================================================
//              UNIT TESTS for the background calculations : Nr5gCalc
//=========================================================================================================================

// running 3 calculations in parallel
TMResultM NR5GEvmTestBckgrndCalc3x(WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                WaveformsNr5g waveNameEnum2, FloatS minEvm2, FloatS maxEvm2,
                WaveformsNr5g waveNameEnum3, FloatS minEvm3, FloatS maxEvm3,
                 IntS timeDelay, 
                 BoolS dcOffset, 
                 IntS  demodSyncMode,
                 BoolS useConfigFromWave, 
                 BoolS enablePlot,
                 BoolS enableConstellationRes,
                 BoolS enableSaveTimeDomainRes)
{
    TMResultM  localTMResult(TM_PASS);    

NR5GWaveformData waveform1, waveform2, waveform3;
StringS     pathWave;
StringS     nameWave;
StringS     waveformPath;
StringS     waveformName1, waveformName2, waveformName3;
static bool firstRun = true;
// load 1st waveform
waveformPath = GetWaveform_NR5G(waveNameEnum1, waveformName1);
//waveformPath.Print();
waveform1.LoadFromFile("myWvf1",waveformPath);
    
// load 2nd waveform
waveformPath = GetWaveform_NR5G(waveNameEnum2, waveformName2);
//waveformPath.Print();
waveform2.LoadFromFile("myWvf2",waveformPath);
    
// load 3rd waveform
waveformPath = GetWaveform_NR5G(waveNameEnum3, waveformName3);
//waveformPath.Print();
waveform3.LoadFromFile("myWvf3",waveformPath);

FloatM1D simDataM1, simDataM2, simDataM3;
FloatM1D resampledSimDataM1, resampledSimDataM2, resampledSimDataM3;
     
//if(SYS.TesterSimulated())
if (true)
{
    VSA.Math.InterleaveComplex(waveform1.iArray, waveform1.qArray, simDataM1);
    VSA.Math.InterleaveComplex(waveform2.iArray, waveform2.qArray, simDataM2);
    VSA.Math.InterleaveComplex(waveform3.iArray, waveform3.qArray, simDataM3);
    
    Channelizer chan(waveform1.bbSampleRate, true);
    IntS chanNum = chan.AddChannel(0, waveform1.refSampleRate, waveform1.refSampleRate);
    chan.Channelize(simDataM1);
    chan.RetrieveTimeDomain(chanNum, resampledSimDataM1);
    
    Channelizer chan2(waveform2.bbSampleRate, true);
    IntS chanNum2 = chan2.AddChannel(0, waveform2.refSampleRate, waveform2.refSampleRate);
    chan2.Channelize(simDataM2);
    chan2.RetrieveTimeDomain(chanNum2, resampledSimDataM2);
    
    Channelizer chan3(waveform3.bbSampleRate, true);
    IntS chanNum3 = chan3.AddChannel(0, waveform3.refSampleRate, waveform3.refSampleRate);
    chan3.Channelize(simDataM3);
    chan3.RetrieveTimeDomain(chanNum3, resampledSimDataM3);
    
//        FloatM1D noise(simDataM.GetSize());
//        VSA.Math.GaussianNoise(0, 100, noise);
    //simDataM = simDataM + noise;
}

////////////////////////////////////////////////////
//                  Source Setup                //
/////////////////////////////////////////////////  
//PinM   SourcePin        ("RfMeasure");
FloatS frequency        (5e9);
FloatS level            (0.0);
//VSA.HW.SetSourcePowerMode(RF_POWER_PEAK);
//VSA.HW.SourceWaveform(SourcePin, "wave" , frequency, level, waveform1.iArray, waveform1.qArray, waveform1.bbSampleRate, 100MHz, true);

//std::cout<< "before PIN measure" << std::endl;
////////////////////////////////////////////////////
//                   Measure Setup                //
///////////////////////////////////////////////////
PinM MeasurePin1("RfMeasure"); 
PinM MeasurePin2("RfMeasure");  
PinM MeasurePin3("RfMeasure");  

//std::cout<< "after PIN measure" << std::endl;

FloatS measSampleRate   = waveform1.bbSampleRate; 
FloatS period           = waveform1.bbSamples/waveform1.bbSampleRate;
FloatS samples;
if(true) //SYS.TesterSimulated()) 
    { samples = resampledSimDataM1.GetSize()/2; }
else 
    { samples = MATH.Round(period*measSampleRate); }
    
FloatS LOOffset         = -250e6;
FloatS utpAverages      (1);
FloatS digFilter        (900e6);
FloatS ifFilter         (1000e6);
FloatS digLO            (MATH.Abs(LOOffset));
StringS setup("rfSetup");
RF.DefineSetup(setup, MeasurePin1, RF_MEASURE);
RF.ResolveSetup(setup);
RF.SelectSetup(setup); 
RF.SetDigitizer(MeasurePin1, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                            RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);                             
RF.SetMeasureUser(MeasurePin1, RF_SCALAR, level, frequency, LOOffset, RF_FILTER_LOW_PASS,
                  1e9, 400e6, RF_PERFORMANCE_HIGH_SNR);
RF.Prepare();
FloatS bandwidth        = measSampleRate;
RF.StartMeasure(MeasurePin1);
RF.Wait(MeasurePin1);


////////////////////////////////////////////////////
//Buffered Demod
///////////////////////////////////////////////////
Nr5gCalc calcObj ("nr5gCalc1", MeasurePin1 );
Nr5gCalc calcObj2("nr5gCalc2", MeasurePin2 );
Nr5gCalc calcObj3("nr5gCalc3", MeasurePin3 );

// =============== Set Signal Options =====================================================
calcObj.DemodLoadReferenceData(waveform1, true);
calcObj2.DemodLoadReferenceData(waveform2, true);
calcObj3.DemodLoadReferenceData(waveform3, true);

calcObj.SignalDescribeFromWaveform(waveform1);
calcObj2.SignalDescribeFromWaveform(waveform2);
calcObj3.SignalDescribeFromWaveform(waveform3);

// =============== Set Demod Options =====================================================
calcObj.DemodSetDcOffsetCorrection(dcOffset);
calcObj.DemodSetDebugFlag(0);
calcObj.SignalSetSampleRate(waveform1.refSampleRate);
calcObj.DemodEnableConstellationResult(enableConstellationRes);
calcObj.DemodEnableEvmResult(true);
calcObj.DemodEnableTimeDomainResult(enableSaveTimeDomainRes);

calcObj2.DemodSetDcOffsetCorrection(dcOffset);
calcObj2.DemodSetDebugFlag(0);
calcObj2.SignalSetSampleRate(waveform2.refSampleRate);
calcObj2.DemodEnableConstellationResult(enableConstellationRes);
calcObj2.DemodEnableEvmResult(true);
calcObj2.DemodEnableTimeDomainResult(enableSaveTimeDomainRes);

calcObj3.DemodSetDcOffsetCorrection(dcOffset);
calcObj3.DemodSetDebugFlag(0);
calcObj3.SignalSetSampleRate(waveform3.refSampleRate);
calcObj3.DemodEnableConstellationResult(enableConstellationRes);
calcObj3.DemodEnableEvmResult(true);
calcObj3.DemodEnableTimeDomainResult(enableSaveTimeDomainRes);

switch (demodSyncMode)
{
    case 0:
    {   calcObj.DemodSetSyncMode(NR5G_FREE_RUN);
        calcObj2.DemodSetSyncMode(NR5G_FREE_RUN);
        calcObj3.DemodSetSyncMode(NR5G_FREE_RUN);
        break;}
    case 1:
    {   calcObj.DemodSetSyncMode(NR5G_TRIGGERED);
        calcObj2.DemodSetSyncMode(NR5G_TRIGGERED);
        calcObj3.DemodSetSyncMode(NR5G_TRIGGERED);
        break;}
    case 2:
    {   calcObj.DemodSetSyncMode(NR5G_TRIGGERED_BURST);
        calcObj2.DemodSetSyncMode(NR5G_TRIGGERED_BURST);
        calcObj3.DemodSetSyncMode(NR5G_TRIGGERED_BURST);
        break;}
    default:
    {   std::cout<< "Error! This NR5G demodulator synchronization mode does not exist! " <<std::endl;
        break;}  
}

calcObj.DemodSetCalcSamples(resampledSimDataM1.GetSize()/2);
calcObj2.DemodSetCalcSamples(resampledSimDataM2.GetSize()/2);
calcObj3.DemodSetCalcSamples(resampledSimDataM3.GetSize()/2);

//    calcObj.Print();
// ============== Set results options  ===================================================

//std::cout<< "before startCalcs" << std::endl;
// ============== Start the calculations =================================================
VSA.HW.StartCalcs(  calcObj, RF_DATA_RAW, resampledSimDataM1);
VSA.HW.StartCalcs( calcObj2, RF_DATA_RAW,  resampledSimDataM2);
VSA.HW.StartCalcs( calcObj3, RF_DATA_RAW,  resampledSimDataM3);


//    // ============== Retrieve the results ===================================================
Nr5gResults nr5gRes1("nr5gCalc1", MeasurePin1 );
Nr5gResults nr5gRes2("nr5gCalc2", MeasurePin2 );
Nr5gResults nr5gRes3("nr5gCalc3", MeasurePin3 );

nr5gRes1.SetDataTimeOut(timeoutNR5G);
nr5gRes2.SetDataTimeOut(timeoutNR5G);
nr5gRes3.SetDataTimeOut(timeoutNR5G);

if (enablePlot)
{
    nr5gRes1.Plot("res-wv1");
    nr5gRes2.Plot("res-wv2");
    nr5gRes3.Plot("res-wv3");
}

localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.DemodGetRmsEvmPercent(), minEvm1, maxEvm1);
localTMResult |= DLOG.Value(UTL_VOID, nr5gRes2.DemodGetRmsEvmPercent(), minEvm2, maxEvm2);
localTMResult |= DLOG.Value(UTL_VOID, nr5gRes3.DemodGetRmsEvmPercent(), minEvm3, maxEvm3);

if (localTMResult == TM_FAIL)
{
    std::cout<<"NR5GEvmTestBckgrndCalc3x::"<< waveNameEnum1 <<"::DemodSyncMode::"<<demodSyncMode<<"::Evm :"<<nr5gRes1.DemodGetRmsEvmPercent()<<std::endl;
    std::cout<<"NR5GEvmTestBckgrndCalc3x::"<< waveNameEnum2 <<"::DemodSyncMode::"<<demodSyncMode<<"::Evm :"<<nr5gRes2.DemodGetRmsEvmPercent()<<std::endl;
    std::cout<<"NR5GEvmTestBckgrndCalc3x::"<< waveNameEnum3 <<"::DemodSyncMode::"<<demodSyncMode<<"::Evm :"<<nr5gRes3.DemodGetRmsEvmPercent()<<std::endl; 
}

VSA.HW.ClearCalcs();
                                              
return(localTMResult);
}


// running 1 calculation for 
TMResultM NR5GEvmTestBckgrndCalc(WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                 IntS timeDelay, 
                 BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                 BoolS useConfigFromWave, 
                 IntS  demodSyncMode,
                 BoolS enablePlot,
                 BoolS enableConstellationRes,
                 BoolS enableEvmRes,
                 BoolS enableSaveTimeDomainRes)
{
TMResultM  localTMResult(TM_PASS);    

NR5GWaveformData waveform1;
StringS     pathWave;
StringS     nameWave;
StringS     waveformPath;
StringS     waveformName1;
// load 1st waveform
waveformPath = GetWaveform_NR5G(waveNameEnum1, waveformName1);
waveform1.LoadFromFile("myWvf1",waveformPath);
    
FloatM1D simDataM1;
FloatM1D resampledSimDataM1;
     
//if(SYS.TesterSimulated())
if (true)
{
    VSA.Math.InterleaveComplex(waveform1.iArray, waveform1.qArray, simDataM1);
    
    Channelizer chan(waveform1.bbSampleRate, true);
    IntS chanNum = chan.AddChannel(0, waveform1.refSampleRate, waveform1.refSampleRate);
    chan.Channelize(simDataM1);
    chan.RetrieveTimeDomain(chanNum, resampledSimDataM1);
    
//        FloatM1D noise(simDataM.GetSize());
//        VSA.Math.GaussianNoise(0, 100, noise);
    //simDataM = simDataM + noise;
}

// add distortions to the measured time domain
FloatS1D ic, qc;
FloatS1D resampledSimDataS = resampledSimDataM1[SITE_1];
VSA.Math.DeInterleaveComplex(resampledSimDataS, ic, qc);
VSA.Math.InterleaveComplex(ic, qc, resampledSimDataS);
        
FloatM1D distortedSimDataM = resampledSimDataS;
//FloatM1D refWaveM = waveform.refArray;
      
VSA.Math.FrequencyCorrect(distortedSimDataM, waveform1.refSampleRate, 3.0); //to test the pilot tracking
FloatM1D rampy = MATH.GenerateRamp(UnsignedS(distortedSimDataM.GetSize()), FloatS(1.0),FloatS( 1.1));
      
distortedSimDataM*=rampy;
      
FloatM1D ia, qa;
VSA.Math.DeInterleaveComplex(distortedSimDataM, ia, qa);
VSA.Math.QuadraturePhaseCorrection(ia, qa, 0.5);
VSA.Math.InterleaveComplex(ia, qa, distortedSimDataM);



////////////////////////////////////////////////////
//                  Source Setup                //
/////////////////////////////////////////////////  
//PinM   SourcePin        ("RfSource");
FloatS frequency        (5e9);
FloatS level            (0.0);
//VSA.HW.SetSourcePowerMode(RF_POWER_PEAK);
//VSA.HW.SourceWaveform(SourcePin, "wave" , frequency, level, waveform1.iArray, waveform1.qArray, waveform1.bbSampleRate, 100MHz, true);

////////////////////////////////////////////////////
//                   Measure Setup                //
///////////////////////////////////////////////////
PinM MeasurePin1("RfMeasure"); 

FloatS measSampleRate   = waveform1.bbSampleRate; 
FloatS period           = waveform1.bbSamples/waveform1.bbSampleRate;
FloatS samples;
if(true) //SYS.TesterSimulated()) 
    { samples = distortedSimDataM.GetSize()/2; }
else 
    { samples = MATH.Round(period*measSampleRate); }
    
FloatS LOOffset         = -250e6;
FloatS utpAverages      (1);
FloatS digFilter        (900e6);
FloatS ifFilter         (1000e6);
FloatS digLO            (MATH.Abs(LOOffset));
StringS setup("rfSetup");
RF.DefineSetup(setup, MeasurePin1, RF_MEASURE);
RF.ResolveSetup(setup);
RF.SelectSetup(setup); 
RF.SetDigitizer(MeasurePin1, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                            RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);                             
RF.SetMeasureUser(MeasurePin1, RF_SCALAR, level, frequency, LOOffset, RF_FILTER_LOW_PASS,
                  1e9, 400e6, RF_PERFORMANCE_HIGH_SNR);
RF.Prepare();
FloatS bandwidth        = measSampleRate;
RF.StartMeasure(MeasurePin1);
RF.Wait(MeasurePin1);




////////////////////////////////////////////////////
//Buffered Demod
///////////////////////////////////////////////////
Nr5gCalc calcObj ("nr5gCalc1", MeasurePin1 );

// =============== Set Signal Options =====================================================
calcObj.DemodLoadReferenceData(waveform1, true); 
if (useConfigFromWave)
{   calcObj.SignalDescribeFromWaveform(waveform1); }
else // load each parameter of the waveform 
{
    calcObj.SignalSetChannelBandwidth(waveform1.channelBandwidth);
    calcObj.SignalSetDmrsAddPos(waveform1.dmrsAddPos);
    calcObj.SignalSetDmrsConfiguration(waveform1.dmrsConfiguration);
    calcObj.SignalSetDmrsDuration(waveform1.dmrsDuration);
    calcObj.SignalSetDmrsPosition(waveform1.dmrsPosition);
    calcObj.SignalSetFrequencyRange(waveform1.frequencyRange);
    calcObj.SignalSetNumerology(waveform1.numerology);
    calcObj.SignalSetPuschMappingType(waveform1.puschMappingType);
    calcObj.SignalSetTransformPrecodingEnabled(waveform1.transformPrecodingEnabled);
}

// =============== Set Demod Options =====================================================
calcObj.DemodSetDcOffsetCorrection(dcOffset);
calcObj.DemodSetDebugFlag(0);
calcObj.SignalSetSampleRate(waveform1.refSampleRate);
calcObj.DemodEnableConstellationResult(enableConstellationRes);
calcObj.DemodEnableEvmResult(enableEvmRes);
calcObj.DemodEnableTimeDomainResult(enableSaveTimeDomainRes);

switch (demodSyncMode)
{
    case 0:
    {   calcObj.DemodSetSyncMode(NR5G_FREE_RUN);
        break;}
    case 1:
    {   calcObj.DemodSetSyncMode(NR5G_TRIGGERED);
        break;}
    case 2:
    {   calcObj.DemodSetSyncMode(NR5G_TRIGGERED_BURST);
        break;}
    default:
    {   std::cout<< "Error! This NR5G demodulator synchronization mode does not exist! " <<std::endl;
        break;}  
}

//    calcObj.Print();
// ============== Set results options  ===================================================

// ============== Start the calculations =================================================
VSA.HW.StartCalcs( calcObj, RF_DATA_RAW,  distortedSimDataM);

//    // ============== Retrieve the results ===================================================
Nr5gResults nr5gRes1("nr5gCalc1", MeasurePin1 );
nr5gRes1.SetDataTimeOut(timeoutNR5G);

if (enablePlot)
{
    // Printing results and plotting:
    nr5gRes1.Print();
    nr5gRes1.Plot("res-wv1");
}

localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.DemodGetRmsEvmPercent(), minEvm1, maxEvm1);
if (localTMResult == TM_FAIL)
    std::cout<<"NR5GEvmTestBckgrndCalc::"<< waveNameEnum1 <<"::SyncMode=" << demodSyncMode<< "::Evm :       "<<nr5gRes1.DemodGetRmsEvmPercent()<<std::endl;

if (dcOffset)
{
    localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.DemodGetIQOffset(), minIQOffset, maxIQOffset);
    if (localTMResult == TM_FAIL)
        std::cout<<"NR5GEvmTestBckgrndCalc::"<< waveNameEnum1 <<"::SyncMode=" << demodSyncMode<< "::IQOffset= "<<nr5gRes1.DemodGetIQOffset() <<std::endl;
}


FloatM dataEvmVsSymbolDotProductExpected = 1;
FloatM dmrsEvmVsSymbolDotProductExpected = 1;
FloatM dataEvmVsSlotDotProductExpected = 1;
FloatM dmrsEvmVsSlotDotProductExpected = 1;
FloatM deltaDotProduct = 0.05;

if  (waveNameEnum1 == NR5GTDD_100_CP256)
{
    dataEvmVsSymbolDotProductExpected = 4.34128;
    dmrsEvmVsSymbolDotProductExpected = 0.323981;
    dataEvmVsSlotDotProductExpected = 0.310091;
    dmrsEvmVsSlotDotProductExpected = 0.323981;
}else
{  
    std::cout<<"NR5GEvmTestBckgrndCalc::"<< waveNameEnum1 <<"::SyncMode=" << demodSyncMode<< " error: this SUT was not set for the waveform! "<< std::endl;
}
FloatM1D    dataEvmVsSymbol = nr5gRes1.DemodGetDataEvmVsSymbol();
FloatM      dataEvmVsSymbolDotProduct;
dataEvmVsSymbolDotProduct = VSA.Math.DotProduct( dataEvmVsSymbol, dataEvmVsSymbol);

FloatM1D    dmrsEvmVsSymbol = nr5gRes1.DemodGetDmrsEvmVsSymbol();
FloatM      dmrsEvmVsSymbolDotProduct;
dmrsEvmVsSymbolDotProduct = VSA.Math.DotProduct( dmrsEvmVsSymbol, dmrsEvmVsSymbol);

FloatM1D    dmrsEvmVsSlot = nr5gRes1.DemodGetDmrsEvmVsSlot();
FloatM      dmrsEvmVsSlotDotProduct;
dmrsEvmVsSlotDotProduct = VSA.Math.DotProduct( dmrsEvmVsSlot, dmrsEvmVsSlot);

FloatM1D    dataEvmVsSlot = nr5gRes1.DemodGetDataEvmVsSlot();
FloatM      dataEvmVsSlotDotProduct;
dataEvmVsSlotDotProduct = VSA.Math.DotProduct( dataEvmVsSlot, dataEvmVsSlot);


localTMResult |= DLOG.Value(UTL_VOID, dataEvmVsSymbolDotProduct, dataEvmVsSymbolDotProductExpected-deltaDotProduct, dataEvmVsSymbolDotProductExpected+deltaDotProduct);
   if (localTMResult == TM_FAIL)
   {     std::cout<<"NR5GEvmTestBckgrndCalc::"<< waveNameEnum1 <<"::SyncMode=" << demodSyncMode<< "::dataEvmVsSymbolDotProductExpected= "<< dataEvmVsSymbolDotProductExpected <<std::endl;
   }
localTMResult |= DLOG.Value(UTL_VOID, dmrsEvmVsSymbolDotProduct, dmrsEvmVsSymbolDotProductExpected-deltaDotProduct, dmrsEvmVsSymbolDotProductExpected+deltaDotProduct);
   if (localTMResult == TM_FAIL)
   {     std::cout<<"NR5GEvmTestBckgrndCalc::"<< waveNameEnum1 
                    <<"::SyncMode=" << demodSyncMode
                    << "::dmrsEvmVsSymbolDotProductExpected= "<< dmrsEvmVsSymbolDotProductExpected 
                    << " :: resulted: "<< dmrsEvmVsSymbolDotProduct <<std::endl;
   }
localTMResult |= DLOG.Value(UTL_VOID, dataEvmVsSlotDotProduct, dataEvmVsSlotDotProductExpected-deltaDotProduct, dataEvmVsSlotDotProductExpected+deltaDotProduct);
   if (localTMResult == TM_FAIL)
   {     std::cout<<"NR5GEvmTestBckgrndCalc::"<< waveNameEnum1 
                    <<"::SyncMode=" << demodSyncMode
                    << "::dataEvmVsSlotDotProductExpected= "<< dataEvmVsSlotDotProductExpected 
                    << " :: resulted: "<< dataEvmVsSlotDotProduct <<std::endl;
   }
localTMResult |= DLOG.Value(UTL_VOID, dmrsEvmVsSlotDotProduct, dmrsEvmVsSlotDotProductExpected-deltaDotProduct, dmrsEvmVsSlotDotProductExpected+deltaDotProduct);
   if (localTMResult == TM_FAIL)
   {     std::cout<<"NR5GEvmTestBckgrndCalc::"<< waveNameEnum1 
                    <<"::SyncMode=" << demodSyncMode
                    << "::dmrsEvmVsSlotDotProductExpected= "<< dmrsEvmVsSlotDotProductExpected 
                    << " :: resulted: "<< dmrsEvmVsSlotDotProduct <<std::endl;
   }

return(localTMResult);
}

// running 1 calculation for 
TMResultM NR5GOldVsBckgrndCalc(WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1, FloatS expectedVal,
                 IntS timeDelay, 
                 BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                 BoolS useConfigFromWave, 
                 IntS  demodSyncMode,
                 BoolS enablePlot,
                 BoolS enableConstellationRes,
                 BoolS enableEvmRes,
                 BoolS enableSaveTimeDomainRes,
                 BoolS useDownsampler)
{
TMResultM  localTMResult(TM_PASS);    

NR5GWaveformData waveform1;
StringS     pathWave;
StringS     nameWave;
StringS     waveformPath;
StringS     waveformName1;
// load 1st waveform
waveformPath = GetWaveform_NR5G(waveNameEnum1, waveformName1);
waveform1.LoadFromFile("myWvf1",waveformPath);
    
FloatM1D simDataM1;
FloatM1D resampledSimDataM1;
     
//if(SYS.TesterSimulated())
VSA.Math.InterleaveComplex(waveform1.iArray, waveform1.qArray, simDataM1);
if (! useDownsampler)
{ 
    Channelizer chan(waveform1.bbSampleRate, true);
    IntS chanNum = chan.AddChannel(0, waveform1.refSampleRate, waveform1.refSampleRate);
    chan.Channelize(simDataM1);
    chan.RetrieveTimeDomain(chanNum, resampledSimDataM1);
    
//        FloatM1D noise(simDataM.GetSize());
//        VSA.Math.GaussianNoise(0, 100, noise);
    //simDataM = simDataM + noise;
}else{
    resampledSimDataM1 = simDataM1;
}

// add distortions to the measured time domain
FloatS1D ic, qc;
FloatS1D resampledSimDataS = resampledSimDataM1[SITE_1];
VSA.Math.DeInterleaveComplex(resampledSimDataS, ic, qc);
VSA.Math.InterleaveComplex(ic, qc, resampledSimDataS);
        
FloatM1D distortedSimDataM = resampledSimDataS;
//FloatM1D refWaveM = waveform.refArray;
      
VSA.Math.FrequencyCorrect(distortedSimDataM, waveform1.refSampleRate, 3.0); //to test the pilot tracking
FloatM1D rampy = MATH.GenerateRamp(UnsignedS(distortedSimDataM.GetSize()), FloatS(1.0),FloatS( 1.1));
      
distortedSimDataM*=rampy;
      
FloatM1D ia, qa;
VSA.Math.DeInterleaveComplex(distortedSimDataM, ia, qa);
VSA.Math.QuadraturePhaseCorrection(ia, qa, 0.5);
VSA.Math.InterleaveComplex(ia, qa, distortedSimDataM);



////////////////////////////////////////////////////
//                  Source Setup                //
/////////////////////////////////////////////////  
//PinM   SourcePin        ("RfSource");
FloatS frequency        (5e9);
FloatS level            (0.0);
//VSA.HW.SetSourcePowerMode(RF_POWER_PEAK);
//VSA.HW.SourceWaveform(SourcePin, "wave" , frequency, level, waveform1.iArray, waveform1.qArray, waveform1.bbSampleRate, 100MHz, true);

////////////////////////////////////////////////////
//                   Measure Setup                //
///////////////////////////////////////////////////
PinM MeasurePin1("RfMeasure"); 

FloatS measSampleRate   = waveform1.bbSampleRate; 
FloatS period           = waveform1.bbSamples/waveform1.bbSampleRate;
FloatS samples;
if(true) //SYS.TesterSimulated()) 
    { samples = distortedSimDataM.GetSize()/2; }
else 
    { samples = MATH.Round(period*measSampleRate); }
    
FloatS LOOffset         = -250e6;
FloatS utpAverages      (1);
FloatS digFilter        (900e6);
FloatS ifFilter         (1000e6);
FloatS digLO            (MATH.Abs(LOOffset));
StringS setup("rfSetup");
RF.DefineSetup(setup, MeasurePin1, RF_MEASURE);
RF.ResolveSetup(setup);
RF.SelectSetup(setup); 
RF.SetDigitizer(MeasurePin1, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                            RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);                             
RF.SetMeasureUser(MeasurePin1, RF_SCALAR, level, frequency, LOOffset, RF_FILTER_LOW_PASS,
                  1e9, 400e6, RF_PERFORMANCE_HIGH_SNR);
RF.Prepare();
FloatS bandwidth        = measSampleRate;
RF.StartMeasure(MeasurePin1);
RF.Wait(MeasurePin1);


// ******** Old Demodulator **********************************************************
NR5GDemodConfiguration  demodConfig;
NR5GDemodOptions        demodOpts;

demodOpts.enableDcOffsetCorrection = false; // true; // false;
demodOpts.debug = 0; //2; //0;    // 2;
demodConfig.ConfigureFromWaveform(waveform1);

// ******** New Demodulator **********************************************************
////////////////////////////////////////////////////
//Buffered Demod
///////////////////////////////////////////////////
Nr5gCalc calcObj ("nr5gCalc1", MeasurePin1 );

// =============== Set Signal Options =====================================================
calcObj.DemodLoadReferenceData(waveform1, true);  //, enablePrecompute);
if (useConfigFromWave)
{   calcObj.SignalDescribeFromWaveform(waveform1); }
else // load each parameter of the waveform 
{
    calcObj.SignalSetChannelBandwidth(waveform1.channelBandwidth);
    calcObj.SignalSetDmrsAddPos(waveform1.dmrsAddPos);
    calcObj.SignalSetDmrsConfiguration(waveform1.dmrsConfiguration);
    calcObj.SignalSetDmrsDuration(waveform1.dmrsDuration);
    calcObj.SignalSetDmrsPosition(waveform1.dmrsPosition);
    calcObj.SignalSetFrequencyRange(waveform1.frequencyRange);
    calcObj.SignalSetNumerology(waveform1.numerology);
    calcObj.SignalSetPuschMappingType(waveform1.puschMappingType);
    calcObj.SignalSetTransformPrecodingEnabled(waveform1.transformPrecodingEnabled);
}

if (! useDownsampler)
{   calcObj.SignalSetSampleRate(waveform1.refSampleRate);   }
else
{   calcObj.SignalSetSampleRate(waveform1.bbSampleRate);   }

// =============== Set Demod Options =====================================================
calcObj.DemodSetDcOffsetCorrection(dcOffset);
calcObj.DemodSetDebugFlag(0);
calcObj.DemodEnableConstellationResult(enableConstellationRes);
calcObj.DemodEnableEvmResult(enableEvmRes);
calcObj.DemodEnableTimeDomainResult(enableSaveTimeDomainRes);

switch (demodSyncMode)
{
    case 0:
    {   calcObj.DemodSetSyncMode(NR5G_FREE_RUN);
        demodOpts.demodSyncMode = NR5G_FREE_RUN;
        break;}
    case 1:
    {   calcObj.DemodSetSyncMode(NR5G_TRIGGERED);
        demodOpts.demodSyncMode = NR5G_TRIGGERED;
        break;}
    case 2:
    {   calcObj.DemodSetSyncMode(NR5G_TRIGGERED_BURST);
        demodOpts.demodSyncMode = NR5G_TRIGGERED_BURST;
        break;}
    default:
    {   std::cout<< "Error! This NR5G demodulator synchronization mode does not exist! " <<std::endl;
        break;}  
}

//    calcObj.Print();
// ============== Set results options  ===================================================

// ============== Start the calculations =================================================
VSA.HW.StartCalcs( calcObj, RF_DATA_RAW,  distortedSimDataM);

//    // ============== Retrieve the results ===================================================
Nr5gResults nr5gRes1("nr5gCalc1", MeasurePin1 );
nr5gRes1.SetDataTimeOut(timeoutNR5G);

if (enablePlot)
{   // Printing results and plotting:
    nr5gRes1.Print();
    nr5gRes1.Plot("res-wv1");
}


NR5GEvmData results;
VSA.Library.SetExecutionMode(MODE_PARALLEL);
FloatS  captureSampleRate;
if (useDownsampler)
{   captureSampleRate = waveform1.bbSampleRate; }
else
{   captureSampleRate = waveform1.refSampleRate; }

VSA.NR5G.PUSCHDemod(distortedSimDataM, waveform1, captureSampleRate, demodConfig, demodOpts, results, enablePlot);

// New Demod results
BoolM sameResult = ( nr5gRes1.DemodGetRmsEvmPercent() == results.evmRmsPct );
if ( sameResult.AnyEqual(false) )
{   localTMResult |= TM_FAIL;}
else
{   localTMResult |= TM_PASS;}

localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.DemodGetRmsEvmPercent(), minEvm1, maxEvm1);
if (dcOffset)
{   
    localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.DemodGetIQOffset(), minIQOffset, maxIQOffset);

    if (localTMResult == TM_FAIL)
        std::cout<<"NR5GOldVsBckgrndCalc::"<< waveNameEnum1 <<"::SyncMode=" << demodSyncMode<< "::IQOffset= "<<nr5gRes1.DemodGetIQOffset() <<std::endl;
}

VSA.HW.ClearCalcs();

return(localTMResult);
}

// running 1 calculation for 
TMResultM NR5GEvmTestBckgrndCalcNeg(WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                 IntS timeDelay, 
                 BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                 BoolS useConfigFromWave, 
                 IntS  demodSyncMode,
                 BoolS enablePlot,
                 BoolS enableConstellationRes,
                 BoolS enableEvmRes,
                 BoolS enableSaveTimeDomainRes,
                 BoolS enableNegTestClearCalcsResults = false)
{
TMResultM  localTMResult(TM_PASS);    

NR5GWaveformData waveform1;
StringS     pathWave;
StringS     nameWave;
StringS     waveformPath;
StringS     waveformName1;
// load 1st waveform
waveformPath = GetWaveform_NR5G(waveNameEnum1, waveformName1);
waveform1.LoadFromFile("myWvf1",waveformPath);
    
FloatM1D simDataM1;
FloatM1D resampledSimDataM1;
     
//if(SYS.TesterSimulated())
if (true)
{
    VSA.Math.InterleaveComplex(waveform1.iArray, waveform1.qArray, simDataM1);
    
    Channelizer chan(waveform1.bbSampleRate, true);
    IntS chanNum = chan.AddChannel(0, waveform1.refSampleRate, waveform1.refSampleRate);
    chan.Channelize(simDataM1);
    chan.RetrieveTimeDomain(chanNum, resampledSimDataM1);
    
//        FloatM1D noise(simDataM.GetSize());
//        VSA.Math.GaussianNoise(0, 100, noise);
    //simDataM = simDataM + noise;
}

// add distortions to the measured time domain
FloatS1D ic, qc;
FloatS1D resampledSimDataS = resampledSimDataM1[SITE_1];
VSA.Math.DeInterleaveComplex(resampledSimDataS, ic, qc);
VSA.Math.InterleaveComplex(ic, qc, resampledSimDataS);
        
FloatM1D distortedSimDataM = resampledSimDataS;
//FloatM1D refWaveM = waveform.refArray;
      
VSA.Math.FrequencyCorrect(distortedSimDataM, waveform1.refSampleRate, 3.0); //to test the pilot tracking
FloatM1D rampy = MATH.GenerateRamp(UnsignedS(distortedSimDataM.GetSize()), FloatS(1.0),FloatS( 1.1));
      
distortedSimDataM*=rampy;
      
FloatM1D ia, qa;
VSA.Math.DeInterleaveComplex(distortedSimDataM, ia, qa);
VSA.Math.QuadraturePhaseCorrection(ia, qa, 0.5);
VSA.Math.InterleaveComplex(ia, qa, distortedSimDataM);



////////////////////////////////////////////////////
//                  Source Setup                //
/////////////////////////////////////////////////  
//PinM   SourcePin        ("RfSource");
FloatS frequency        (5e9);
FloatS level            (0.0);
//VSA.HW.SetSourcePowerMode(RF_POWER_PEAK);
//VSA.HW.SourceWaveform(SourcePin, "wave" , frequency, level, waveform1.iArray, waveform1.qArray, waveform1.bbSampleRate, 100MHz, true);

////////////////////////////////////////////////////
//                   Measure Setup                //
///////////////////////////////////////////////////
PinM MeasurePin1("RfMeasure"); 

FloatS measSampleRate   = waveform1.bbSampleRate; 
FloatS period           = waveform1.bbSamples/waveform1.bbSampleRate;
FloatS samples;
if(true) //SYS.TesterSimulated()) 
    { samples = distortedSimDataM.GetSize()/2; }
else 
    { samples = MATH.Round(period*measSampleRate); }
    
FloatS LOOffset         = -250e6;
FloatS utpAverages      (1);
FloatS digFilter        (900e6);
FloatS ifFilter         (1000e6);
FloatS digLO            (MATH.Abs(LOOffset));
StringS setup("rfSetup");
RF.DefineSetup(setup, MeasurePin1, RF_MEASURE);
RF.ResolveSetup(setup);
RF.SelectSetup(setup); 
RF.SetDigitizer(MeasurePin1, measSampleRate, samples, digFilter, RF_HIGH_PRECISION, utpAverages,
                            RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);                             
RF.SetMeasureUser(MeasurePin1, RF_SCALAR, level, frequency, LOOffset, RF_FILTER_LOW_PASS,
                  1e9, 400e6, RF_PERFORMANCE_HIGH_SNR);
RF.Prepare();
FloatS bandwidth        = measSampleRate;
RF.StartMeasure(MeasurePin1);
RF.Wait(MeasurePin1);


////////////////////////////////////////////////////
//Buffered Demod
///////////////////////////////////////////////////
Nr5gCalc calcObj ("nr5gCalc1", MeasurePin1 );

// =============== Set Signal Options =====================================================
calcObj.DemodLoadReferenceData(waveform1, true);
if (useConfigFromWave)
{   calcObj.SignalDescribeFromWaveform(waveform1); }
else // load each parameter of the waveform 
{
    calcObj.SignalSetChannelBandwidth(waveform1.channelBandwidth);
    calcObj.SignalSetDmrsAddPos(waveform1.dmrsAddPos);
    calcObj.SignalSetDmrsConfiguration(waveform1.dmrsConfiguration);
    calcObj.SignalSetDmrsDuration(waveform1.dmrsDuration);
    calcObj.SignalSetDmrsPosition(waveform1.dmrsPosition);
    calcObj.SignalSetFrequencyRange(waveform1.frequencyRange);
    calcObj.SignalSetNumerology(waveform1.numerology);
    calcObj.SignalSetPuschMappingType(waveform1.puschMappingType);
    calcObj.SignalSetTransformPrecodingEnabled(waveform1.transformPrecodingEnabled);
}

// =============== Set Demod Options =====================================================
calcObj.DemodSetDcOffsetCorrection(dcOffset);
calcObj.DemodSetDebugFlag(0);
calcObj.SignalSetSampleRate(waveform1.refSampleRate);
calcObj.DemodEnableConstellationResult(enableConstellationRes);
calcObj.DemodEnableEvmResult(enableEvmRes);
calcObj.DemodEnableTimeDomainResult(enableSaveTimeDomainRes);

switch (demodSyncMode)
{
    case 0:
    {   calcObj.DemodSetSyncMode(NR5G_FREE_RUN);
        break;}
    case 1:
    {   calcObj.DemodSetSyncMode(NR5G_TRIGGERED);
        break;}
    case 2:
    {   calcObj.DemodSetSyncMode(NR5G_TRIGGERED_BURST);
        break;}
    default:
    {   std::cout<< "Error! This NR5G demodulator synchronization mode does not exist! " <<std::endl;
        break;}  
}

//    calcObj.Print();
// ============== Set results options  ===================================================

// ============== Start the calculations =================================================
VSA.HW.StartCalcs( calcObj, RF_DATA_RAW,  distortedSimDataM);

if (enableNegTestClearCalcsResults)
    VSA.HW.ClearCalcsResults();

//    // ============== Retrieve the results ===================================================
Nr5gResults nr5gRes1("nr5gCalc1", MeasurePin1 );
nr5gRes1.SetDataTimeOut(timeoutNR5G);
if (enablePlot)
{
    // Printing results and plotting:
    if (enableNegTestClearCalcsResults){
        NEGATIVE(nr5gRes1.Print());
        NEGATIVE(nr5gRes1.Plot("res-wv1"));
    }
    else{
        nr5gRes1.Print();
        nr5gRes1.Plot("res-wv1");
    }

}

if (enableNegTestClearCalcsResults)
{
    //std::cout << "In "<< __FUNCTION__ << ", nr5gRes1.GetRmsEvmPercent() : " << nr5gRes1.GetRmsEvmPercent() << std::endl;
    NEGATIVE(nr5gRes1.DemodGetRmsEvmPercent());
}
else
{
    std::cout<<"NR5GEvmTest::"<< waveNameEnum1 <<"::SyncMode=" << demodSyncMode<< "::Evm :       "<<nr5gRes1.DemodGetRmsEvmPercent()<<std::endl;
    localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.DemodGetRmsEvmPercent(), minEvm1, maxEvm1);
    if (dcOffset)
    {   std::cout<<"NR5GEvmTest::"<< waveNameEnum1 <<"::SyncMode=" << demodSyncMode<< "::IQOffset= "<<nr5gRes1.DemodGetIQOffset() <<std::endl;
        localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.DemodGetIQOffset(), minIQOffset, maxIQOffset);
    }
}

VSA.HW.ClearCalcs();

return(localTMResult);
}



// Testing the ACLR spectrum for the NR5G calculation.
// This function uses 
TMResultM NR5G_ACLR_TestWithNewObjects(WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                 IntS timeDelay, 
                 BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                 FloatM AclrUtra1L, FloatM AclrUtra2L, FloatM EUtraL, 
                 FloatM AclrUtra1U, FloatM AclrUtra2U, FloatM EUtraU,
                 FloatS aclrErrOffSet,
                 BoolS enableEVM,
                 BoolS enableACLR, 
                 BoolS enableDebug)
{
TMResultM  localTMResult(TM_PASS); 

NR5GWaveformData    waveform;
StringS             waveformPath;
StringS             waveformName1;
waveformPath = GetWaveform_NR5G(waveNameEnum1, waveformName1);
waveform.LoadFromFile("waveTag1",waveformPath);



//================================================================================
//                  Source Setup                
//============================================  ====================================
//PinM   SourcePin        = "RF_SRC";                     // ADD YOUR OWN source PIN name and make sure  that it exists in your adapter board
FloatS frequency        = 3.6e9;
FloatS level            = 0.0;
//VSA.NR5G.SetSourcePowerMode(RF_POWER_AVERAGE);
//VSA.NR5G.SetSourceSplitMode(true);
  
VSA.NR5G.EnableSourceIqCorrection();                // Enable the IQ correction of the waveform. It can be disabled in the program using VSA.NR5G.DisableSourceIqCorrection().
                                                    
//VSA.NR5G.SourceWaveform(SourcePin, "waveTag1" , waveform,  frequency, level, false);     // load the waveform only once
//================================================================================
//                   Measure Setup                
//================================================================================
PinM    MeasurePin      = "RfMeasure";                     // ADD YOUR OWN measure PIN name and make sure that it exists in your adapter board
FloatS  measSampleRate  = waveform.bbSampleRate; //waveform.refSampleRate; 
FloatS  period          = waveform.bbSamples/waveform.bbSampleRate;
FloatS  samples         = MATH.Round(period*measSampleRate); 
FloatS  LOOffset        = -250e6;
FloatS  utpAverages     = 1;
FloatS  digFilter       = 900e6;
FloatS  ifFilter        = 1000e6;
FloatS  digLO           = MATH.Abs(LOOffset);


VSA.NR5G.MeasureSetup(MeasurePin, level+waveform.bbPeakToAverage, frequency, LOOffset, measSampleRate, samples,  utpAverages, digFilter, ifFilter, -LOOffset);
VSA.NR5G.StartMeasure();

if (true)
{

// =============== Buffered Demodulator ===================================================
Nr5gCalc calcObj ("nr5gCalc1", MeasurePin );            // Create a calculation object named nr5gCalc1 for the Nr5g measurement
// =============== Set Signal Options =====================================================


calcObj.DemodLoadReferenceData(waveform, true);        // Load the reference data only once on the firs run. 
calcObj.SignalDescribeFromWaveform(waveform);           // Load the information about the waveform from the .urf object directly
calcObj.SignalSetSampleRate(measSampleRate);            // Set the sample rate of the measure    
 
// =============== Demod Options =========================================================
calcObj.DemodSetDcOffsetCorrection(true);
calcObj.DemodEnableEvmResult(enableEVM);
calcObj.DemodEnableTimeDomainResult(true);
calcObj.DemodSetSyncMode(NR5G_FREE_RUN);                // Other options: NR5G_TRIGGERED, NR5G_TRIGGERED_BURST
calcObj.DemodEnable(enableEVM);                              // Enable the Nr5G demodulator.
 
calcObj.AclrEnable(enableACLR);

// be dafult the aclr number of samples is assigned to the length of the measured array from the digitizer. 
//calcObj.AclrSetCalcSamples(samples);

//std::cout<< " samples  in the Nr5g test:  " << samples <<std::endl;
//    UnsignedS offset(unsigned(samples/5));
//    calcObj.AclrSetOffsetSamples(offset);
    
}

FloatM1D timeDomainM(UTL_VOID);  
if(SYS.TesterSimulated())                               // If on a simulator use the reference time domain as the input to the demodulator
{
    timeDomainM = waveform.refArray;
    timeDomainM.Resize(samples*2);                      // *2 because on a tester we are retrieving a complex measurement
}

if (1)
{
Nr5gCalc calcObj ("nr5gCalc1", MeasurePin ); 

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
nr5gRes1.SetDataTimeOut(timeoutNR5G);                   // Extend the time to wait for the results if needed. 

//FloatM AclrUtra1, FloatM AclrUtra2, FloatM EUtra, 
//                 FloatM aclrOffsetU1, FloatM aclrOffsetU2, FloatM aclrOffsetEU,

FloatM min_ACLR_U1_LCh(AclrUtra1L-aclrErrOffSet), min_ACLR_U1_UCh(AclrUtra1U-aclrErrOffSet);
FloatM max_ACLR_U1_LCh(AclrUtra1L+aclrErrOffSet), max_ACLR_U1_UCh(AclrUtra1U+aclrErrOffSet);
FloatM min_ACLR_U2_LCh(AclrUtra2L-aclrErrOffSet), min_ACLR_U2_UCh(AclrUtra2U-aclrErrOffSet);
FloatM max_ACLR_U2_LCh(AclrUtra2L+aclrErrOffSet), max_ACLR_U2_UCh(AclrUtra2U+aclrErrOffSet);
FloatM min_ACLR_EU_LCh(EUtraL-aclrErrOffSet), min_ACLR_EU_UCh(EUtraU-aclrErrOffSet);
FloatM max_ACLR_EU_LCh(EUtraL+aclrErrOffSet), max_ACLR_EU_UCh(EUtraU+aclrErrOffSet);

localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_1, LOWER_CHANNEL), min_ACLR_U1_LCh, max_ACLR_U1_LCh);
localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_1, UPPER_CHANNEL), min_ACLR_U1_UCh, max_ACLR_U1_UCh);
//localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_1,  DUAL_CHANNEL), min_ACLR_U1_DCh, max_ACLR_U1_DCh);


localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_2, LOWER_CHANNEL), min_ACLR_U2_LCh, max_ACLR_U2_LCh);
localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_2, UPPER_CHANNEL), min_ACLR_U2_UCh, max_ACLR_U2_UCh);
//localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_2,  DUAL_CHANNEL), min_ACLR_U2_DCh, max_ACLR_U2_DCh);


localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_EUTRA, LOWER_CHANNEL), min_ACLR_EU_LCh, max_ACLR_EU_LCh);
localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_EUTRA, UPPER_CHANNEL), min_ACLR_EU_UCh, max_ACLR_EU_UCh);
//localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_EUTRA,  DUAL_CHANNEL), min_ACLR_EU_DCh, max_ACLR_EU_DCh);


if (localTMResult == TM_FAIL)
{
    std::cout<<"UTRA_1 LowerCh expected: "<< AclrUtra1L <<" resulted: "<< nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_1, LOWER_CHANNEL) <<std::endl;
    std::cout<<"UTRA_1 UpperCh expected: "<< AclrUtra1U <<" resulted: "<< nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_1, UPPER_CHANNEL) <<std::endl;
    
    
    std::cout<<"UTRA_2 LowerCh expected: "<< AclrUtra2L <<" resulted: "<< nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_2, LOWER_CHANNEL) <<std::endl;
    std::cout<<"UTRA_2 UpperCh expected: "<< AclrUtra2U <<" resulted: "<< nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_2, UPPER_CHANNEL) <<std::endl;
    
    
    std::cout<<"EUTRA LowerCh expected: "<< EUtraL <<" resulted: "<< nr5gRes1.GetAclrResult(NR5G_ACLR_EUTRA, LOWER_CHANNEL) <<std::endl;
    std::cout<<"EUTRA UpperCh expected: "<< EUtraU << " resulted: "<< nr5gRes1.GetAclrResult(NR5G_ACLR_EUTRA, UPPER_CHANNEL) <<std::endl;
}

    
//std::cout << "Abs ACLR: UTRA_1 LowerCh  : " << nr5gRes1.GetAclrResultAbs(NR5G_ACLR_UTRA_1, LOWER_CHANNEL) << std::endl;
//std::cout << "Abs ACLR: UTRA_1 UpperCh  : " << nr5gRes1.GetAclrResultAbs(NR5G_ACLR_UTRA_1, UPPER_CHANNEL) << std::endl;
//std::cout << "Abs ACLR: UTRA_1 DualCh   : " << nr5gRes1.GetAclrResultAbs(NR5G_ACLR_UTRA_1, DUAL_CHANNEL) << std::endl;
//    
//std::cout << "Abs ACLR: UTRA_2 LowerCh  : "<< nr5gRes1.GetAclrResultAbs(NR5G_ACLR_UTRA_2, LOWER_CHANNEL) << std::endl;
//std::cout << "Abs ACLR: UTRA_2 UpperCh  : "<< nr5gRes1.GetAclrResultAbs(NR5G_ACLR_UTRA_2, UPPER_CHANNEL) << std::endl;
//std::cout << "Abs ACLR: UTRA_2 DualCh   : "<< nr5gRes1.GetAclrResultAbs(NR5G_ACLR_UTRA_2, DUAL_CHANNEL) << std::endl;
//    
//std::cout << "Abs ACLR: UTRA LowerCh    : "<< nr5gRes1.GetAclrResultAbs(NR5G_ACLR_EUTRA, LOWER_CHANNEL) << std::endl;
//std::cout << "Abs ACLR: UTRA UpperCh    : "<< nr5gRes1.GetAclrResultAbs(NR5G_ACLR_EUTRA, UPPER_CHANNEL) << std::endl;
//std::cout << "Abs ACLR: UTRA DualCh     : "<< nr5gRes1.GetAclrResultAbs(NR5G_ACLR_EUTRA, DUAL_CHANNEL) << std::endl;



  if (enableEVM) {
    // Individual EVM results
    FloatM  evmValue = nr5gRes1.DemodGetRmsEvmPercent();
    FloatM  iqOffset = nr5gRes1.DemodGetIQOffset();

    localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.DemodGetRmsEvmPercent(), minEvm1, maxEvm1);
  }

if (enableDebug)
{   
    if (1)
    {
        Nr5gCalc calcObj ("nr5gCalc1", MeasurePin );
        calcObj.Print();                                    // Prints on the Dataviewer all the settings of the Nr5gCalc object
    }
    std::cout << "   \n " << std::endl;
    nr5gRes1.Print();                                   // Prints the EVM results on the Dataviewer 
    nr5gRes1.Plot();                                    // Plots the received waveform and the EVM results in the DataAnalysis tab
    nr5gRes1.PlotAclrResults();
}

}


VSA.HW.ClearCalcs();

return (localTMResult);

}


TMResultM NR5G_TestResampler(WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                 IntS timeDelay, 
                 BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                 FloatM AclrUtra1L, FloatM AclrUtra2L, FloatM EUtraL, 
                 FloatM AclrUtra1U, FloatM AclrUtra2U, FloatM EUtraU,
                 FloatS aclrErrOffSet,
                 BoolS  enableEVM,
                 BoolS  enableACLR,
                 IntS   resamplerMode, 
                 BoolS  enableDebug)
{
TMResultM  localTMResult(TM_PASS); 

NR5GWaveformData    waveform;
StringS             waveformPath;
StringS             waveformName1;
waveformPath = GetWaveform_NR5G(waveNameEnum1, waveformName1);
waveform.LoadFromFile("waveTag1",waveformPath);



//================================================================================
//                  Source Setup                
//============================================  ====================================
//PinM   SourcePin        = "RF_SRC";                     // ADD YOUR OWN source PIN name and make sure  that it exists in your adapter board
FloatS frequency        = 3.6e9;
FloatS level            = 0.0;
//VSA.NR5G.SetSourcePowerMode(RF_POWER_AVERAGE);
//VSA.NR5G.SetSourceSplitMode(true);
  
VSA.NR5G.EnableSourceIqCorrection();                // Enable the IQ correction of the waveform. It can be disabled in the program using VSA.NR5G.DisableSourceIqCorrection().
                                                    
//VSA.NR5G.SourceWaveform(SourcePin, "waveTag1" , waveform,  frequency, level, false);     // load the waveform only once
//================================================================================
//                   Measure Setup                
//================================================================================
PinM    MeasurePin      = "RfMeasure";                     // ADD YOUR OWN measure PIN name and make sure that it exists in your adapter board
FloatS  measSampleRate  = waveform.bbSampleRate; //waveform.refSampleRate; 
FloatS  period          = waveform.bbSamples/waveform.bbSampleRate;
FloatS  samples         = MATH.Round(period*measSampleRate); 
FloatS  LOOffset        = -250e6;
FloatS  utpAverages     = 1;
FloatS  digFilter       = 900e6;
FloatS  ifFilter        = 1000e6;
FloatS  digLO           = MATH.Abs(LOOffset);


VSA.NR5G.MeasureSetup(MeasurePin, level+waveform.bbPeakToAverage, frequency, LOOffset, measSampleRate, samples,  utpAverages, digFilter, ifFilter, -LOOffset);
VSA.NR5G.StartMeasure();

if (true)
{

// =============== Buffered Demodulator ===================================================
Nr5gCalc calcObj ("nr5gCalc1", MeasurePin );            // Create a calculation object named nr5gCalc1 for the Nr5g measurement
// =============== Set Signal Options =====================================================
calcObj.DemodLoadReferenceData(waveform, true);        // Load the reference data only once on the firs run. 
calcObj.SignalDescribeFromWaveform(waveform);           // Load the information about the waveform from the .urf object directly
calcObj.SignalSetSampleRate(measSampleRate);            // Set the sample rate of the measure    
 
// =============== Demod Options =========================================================
calcObj.DemodSetDcOffsetCorrection(true);
calcObj.DemodEnableEvmResult(enableEVM);
calcObj.DemodEnableTimeDomainResult(true);
calcObj.DemodSetSyncMode(NR5G_FREE_RUN);                // Other options: NR5G_TRIGGERED, NR5G_TRIGGERED_BURST
calcObj.DemodEnable(enableEVM);                              // Enable the Nr5G demodulator.
 
calcObj.AclrEnable(enableACLR);

switch (resamplerMode)
{
    case 1:
    {
        calcObj.DemodSetResamplingMode(NR5G_RESAMPLE_REF);
        break;
    }
    default:
    {   
        calcObj.DemodSetResamplingMode(NR5G_DOWNSAMPLE_ONLY);
        break;
    }
}

// be dafult the aclr number of samples is assigned to the length of the measured array from the digitizer. 
//calcObj.AclrSetCalcSamples(samples);

//std::cout<< " samples  in the Nr5g test:  " << samples <<std::endl;
//    UnsignedS offset(unsigned(samples/5));
//    calcObj.AclrSetOffsetSamples(offset);
    
}

FloatM1D timeDomainM(UTL_VOID);  
if(SYS.TesterSimulated()) 
{
    FloatM1D ia, qa;
    ia = waveform.iArray;
    qa = waveform.qArray;
    
    VSA.Math.InterleaveComplex(ia, qa, timeDomainM);
    
//    timeDomainM = waveform.refArray;
//    timeDomainM.Resize(samples*2);                      // *2 because on a tester we are retrieving a complex measurement
}

if (1)
{
Nr5gCalc calcObj ("nr5gCalc1", MeasurePin ); 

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
nr5gRes1.SetDataTimeOut(timeoutNR5G);                            // Extend the time to wait for the results if needed. 

//FloatM AclrUtra1, FloatM AclrUtra2, FloatM EUtra, 
//                 FloatM aclrOffsetU1, FloatM aclrOffsetU2, FloatM aclrOffsetEU,

if (enableACLR)
{
FloatM min_ACLR_U1_LCh(AclrUtra1L-aclrErrOffSet), min_ACLR_U1_UCh(AclrUtra1U-aclrErrOffSet);
FloatM max_ACLR_U1_LCh(AclrUtra1L+aclrErrOffSet), max_ACLR_U1_UCh(AclrUtra1U+aclrErrOffSet);
FloatM min_ACLR_U2_LCh(AclrUtra2L-aclrErrOffSet), min_ACLR_U2_UCh(AclrUtra2U-aclrErrOffSet);
FloatM max_ACLR_U2_LCh(AclrUtra2L+aclrErrOffSet), max_ACLR_U2_UCh(AclrUtra2U+aclrErrOffSet);
FloatM min_ACLR_EU_LCh(EUtraL-aclrErrOffSet), min_ACLR_EU_UCh(EUtraU-aclrErrOffSet);
FloatM max_ACLR_EU_LCh(EUtraL+aclrErrOffSet), max_ACLR_EU_UCh(EUtraU+aclrErrOffSet);

localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_1, LOWER_CHANNEL), min_ACLR_U1_LCh, max_ACLR_U1_LCh);
localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_1, UPPER_CHANNEL), min_ACLR_U1_UCh, max_ACLR_U1_UCh);
//localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_1,  DUAL_CHANNEL), min_ACLR_U1_DCh, max_ACLR_U1_DCh);


localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_2, LOWER_CHANNEL), min_ACLR_U2_LCh, max_ACLR_U2_LCh);
localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_2, UPPER_CHANNEL), min_ACLR_U2_UCh, max_ACLR_U2_UCh);
//localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_2,  DUAL_CHANNEL), min_ACLR_U2_DCh, max_ACLR_U2_DCh);


localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_EUTRA, LOWER_CHANNEL), min_ACLR_EU_LCh, max_ACLR_EU_LCh);
localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_EUTRA, UPPER_CHANNEL), min_ACLR_EU_UCh, max_ACLR_EU_UCh);
//localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.GetAclrResult(NR5G_ACLR_EUTRA,  DUAL_CHANNEL), min_ACLR_EU_DCh, max_ACLR_EU_DCh);


if (localTMResult == TM_FAIL)
{
    std::cout<<"UTRA_1 LowerCh expected: "<< AclrUtra1L <<" resulted: "<< nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_1, LOWER_CHANNEL) <<std::endl;
    std::cout<<"UTRA_1 UpperCh expected: "<< AclrUtra1U <<" resulted: "<< nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_1, UPPER_CHANNEL) <<std::endl;
    
    
    std::cout<<"UTRA_2 LowerCh expected: "<< AclrUtra2L <<" resulted: "<< nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_2, LOWER_CHANNEL) <<std::endl;
    std::cout<<"UTRA_2 UpperCh expected: "<< AclrUtra2U <<" resulted: "<< nr5gRes1.GetAclrResult(NR5G_ACLR_UTRA_2, UPPER_CHANNEL) <<std::endl;
    
    
    std::cout<<"EUTRA LowerCh expected: "<< EUtraL <<" resulted: "<< nr5gRes1.GetAclrResult(NR5G_ACLR_EUTRA, LOWER_CHANNEL) <<std::endl;
    std::cout<<"EUTRA UpperCh expected: "<< EUtraU << " resulted: "<< nr5gRes1.GetAclrResult(NR5G_ACLR_EUTRA, UPPER_CHANNEL) <<std::endl;
}

}   
//std::cout << "Abs ACLR: UTRA_1 LowerCh  : " << nr5gRes1.GetAclrResultAbs(NR5G_ACLR_UTRA_1, LOWER_CHANNEL) << std::endl;
//std::cout << "Abs ACLR: UTRA_1 UpperCh  : " << nr5gRes1.GetAclrResultAbs(NR5G_ACLR_UTRA_1, UPPER_CHANNEL) << std::endl;
//std::cout << "Abs ACLR: UTRA_1 DualCh   : " << nr5gRes1.GetAclrResultAbs(NR5G_ACLR_UTRA_1, DUAL_CHANNEL) << std::endl;
//    
//std::cout << "Abs ACLR: UTRA_2 LowerCh  : "<< nr5gRes1.GetAclrResultAbs(NR5G_ACLR_UTRA_2, LOWER_CHANNEL) << std::endl;
//std::cout << "Abs ACLR: UTRA_2 UpperCh  : "<< nr5gRes1.GetAclrResultAbs(NR5G_ACLR_UTRA_2, UPPER_CHANNEL) << std::endl;
//std::cout << "Abs ACLR: UTRA_2 DualCh   : "<< nr5gRes1.GetAclrResultAbs(NR5G_ACLR_UTRA_2, DUAL_CHANNEL) << std::endl;
//    
//std::cout << "Abs ACLR: UTRA LowerCh    : "<< nr5gRes1.GetAclrResultAbs(NR5G_ACLR_EUTRA, LOWER_CHANNEL) << std::endl;
//std::cout << "Abs ACLR: UTRA UpperCh    : "<< nr5gRes1.GetAclrResultAbs(NR5G_ACLR_EUTRA, UPPER_CHANNEL) << std::endl;
//std::cout << "Abs ACLR: UTRA DualCh     : "<< nr5gRes1.GetAclrResultAbs(NR5G_ACLR_EUTRA, DUAL_CHANNEL) << std::endl;



if (enableEVM) 
{
    // Individual EVM results
    FloatM  evmValue = nr5gRes1.DemodGetRmsEvmPercent();
    FloatM  iqOffset = nr5gRes1.DemodGetIQOffset();

    localTMResult |= DLOG.Value(UTL_VOID, nr5gRes1.DemodGetRmsEvmPercent(), minEvm1, maxEvm1);
}
if (enableDebug)
{   
    if (1)
    {
        Nr5gCalc calcObj ("nr5gCalc1", MeasurePin );
        calcObj.Print();                                    // Prints on the Dataviewer all the settings of the Nr5gCalc object
    }
    std::cout << "   \n " << std::endl;
    nr5gRes1.Print();                                   // Prints the EVM results on the Dataviewer 
    nr5gRes1.Plot();                                    // Plots the received waveform and the EVM results in the DataAnalysis tab
    nr5gRes1.PlotAclrResults();
}

}


VSA.HW.ClearCalcs();

return (localTMResult);

}




TMResultM NR5G_TestResamplerV2(WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                 IntS timeDelay, 
                 BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                 FloatM AclrUtra1L, FloatM AclrUtra2L, FloatM EUtraL, 
                 FloatM AclrUtra1U, FloatM AclrUtra2U, FloatM EUtraU,
                 FloatS aclrErrOffSet,
                 BoolS  enableEVM,
                 IntS   resamplerMode, 
                 BoolS  enableDebug)
{
TMResultM  localTMResult(TM_PASS); 

NR5GWaveformData    waveform;
StringS             waveformPath;
StringS             waveformName1;
waveformPath = GetWaveform_NR5G(waveNameEnum1, waveformName1);
waveform.LoadFromFile("waveTag1",waveformPath);



//================================================================================
//                  Source Setup                
//============================================  ====================================
//PinM   SourcePin        = "RF_SRC";                     // ADD YOUR OWN source PIN name and make sure  that it exists in your adapter board
FloatS frequency        = 3.6GHz;
FloatS level            = 0.0;

  
VSA.NR5G.EnableSourceIqCorrection();                // Enable the IQ correction of the waveform. It can be disabled in the program using VSA.NR5G.DisableSourceIqCorrection().
                                                    
//VSA.NR5G.SourceWaveform(SourcePin, "waveTag1" , waveform,  frequency, level, false);     // load the waveform only once
//================================================================================
//                   Measure Setup                
//================================================================================
PinM    MeasurePin      = "RfMeasure";                     // ADD YOUR OWN measure PIN name and make sure that it exists in your adapter board 
FloatS  measSampleRate  = waveform.bbSampleRate; //waveform.refSampleRate; 
FloatS  measSampleRate2 = waveform.bbSampleRate*2; //waveform.refSampleRate;
FloatS  period          = waveform.bbSamples/waveform.bbSampleRate;
FloatS  samples         = MATH.Round(period*measSampleRate); 
FloatS  samples2        = MATH.Round(period*measSampleRate2); 
FloatS  LOOffset        = -250MHz;
FloatS  utpAverages     = 1;
FloatS  digFilter       = 900MHz;
FloatS  ifFilter        = 1000MHz;
FloatS  digLO           = MATH.Abs(LOOffset);


VSA.NR5G.MeasureSetup(MeasurePin, level+waveform.bbPeakToAverage, frequency, LOOffset, measSampleRate, samples,  utpAverages, digFilter, ifFilter, -LOOffset);

VSA.NR5G.StartMeasure();

VSA.HW.ClearCalcs();

// =============== Buffered Demodulator ===================================================
Nr5gCalc calcObj ("nr5gResampler", MeasurePin );            // Create a calculation object named nr5gCalc1 for the Nr5g measurement 
// =============== Set Signal Options =====================================================
calcObj.DemodLoadReferenceData(waveform, true);        // Load the reference data only once on the firs run. 
calcObj.SignalDescribeFromWaveform(waveform);           // Load the information about the waveform from the .urf object directly
calcObj.SignalSetSampleRate(measSampleRate);            // Set the sample rate of the measure    
// =============== Demod Options =========================================================
calcObj.DemodSetDcOffsetCorrection(true);
calcObj.DemodEnableConstellationResult(enableEVM);
calcObj.DemodEnableEvmResult(enableEVM);
calcObj.DemodEnableTimeDomainResult(true);
calcObj.DemodSetSyncMode(NR5G_FREE_RUN);                // Other options: NR5G_TRIGGERED, NR5G_TRIGGERED_BURST
calcObj.DemodEnable(enableEVM);                              // Enable the Nr5G demodulator.


switch (resamplerMode)
{
    case 1:
    {
        calcObj.DemodSetResamplingMode(NR5G_RESAMPLE_REF);
        break;
    }
    default:
    {   
        calcObj.DemodSetResamplingMode(NR5G_DOWNSAMPLE_ONLY);
        break;
    }
}


FloatM1D timeDomainM(UTL_VOID);  
FloatM1D timeDomainM2(UTL_VOID);  

FloatM1D ia, qa;
ia = waveform.iArray;
qa = waveform.qArray;
    
VSA.Math.InterleaveComplex(ia, qa, timeDomainM);
    
FloatM1D tempArray = timeDomainM;
    
// Resmple waveform to Ref Fs
Channelizer myChan(waveform.bbSampleRate, true);//setup chanellizer with input sample rate
myChan.AddChannel(0.0,  measSampleRate2,  measSampleRate2);// setup chanellizer with output sample rate
myChan.Channelize(tempArray);//resample waveform
myChan.RetrieveTimeDomain(0, timeDomainM2); //retrieve resampled waveform
 

// ============== Start the calculations =================================================
VSA.NR5G.StartCalcs( calcObj, RF_DATA_CALIBRATED, timeDomainM); // Start the calculation from the calcObj. It can have up to two calc objects


// Retrieve results from 1st run of the calc
// ============== Retrieve the results ===================================================
Nr5gResults nr5gRes1("nr5gResampler", MeasurePin );         // Create an object to retrieve and store the EVM results for the calculation object called "nr5gCalc1".
                                                        // The result object can be created anywhere in the program after the Nr5gCalc object has been created and StartCalcs has been called.
nr5gRes1.SetDataTimeOut(timeoutNR5G);                            // Extend the time to wait for the results if needed. 

// Individual EVM results
FloatM  evmValue = nr5gRes1.DemodGetRmsEvmPercent();
FloatM  iqOffset = nr5gRes1.DemodGetIQOffset();
FloatM  evmPercent = nr5gRes1.DemodGetRmsEvmPercent();

if (enableDebug)
{
    nr5gRes1.Print();
    std::cout<< "EVM value : "<< evmValue <<std::endl;
}


StringS testId = "nr5gResampler";
StringS1D numOfBuffersListA = DATABUFF.GetNames();
IntS numOfBuffersA = numOfBuffersListA.GetSize();
if (enableDebug)
    numOfBuffersA.Print();
std::string s1;
std::string s2 = std::string(testId);
int numBufferCounter = 0;
for(int i=0; i<numOfBuffersA; i++)
{
    s1 = std::string(numOfBuffersListA[i]);
    if (enableDebug)
        std::cout<< "Buff Name A: "<< s1 <<std::endl;
    if (s1.find(s2) != std::string::npos) 
        numBufferCounter++;
}
numOfBuffersA = numBufferCounter;

if (enableDebug)
    std::cout<< "Number of Buffers: "<< numOfBuffersA <<std::endl;


 // 2nd run of the calc with the new measure sample rate
calcObj.SignalSetSampleRate(measSampleRate2); 
calcObj.DemodSetCalcSamples(samples2);
VSA.NR5G.MeasureSetup(MeasurePin, level+waveform.bbPeakToAverage, frequency, LOOffset, measSampleRate2, samples2,  utpAverages, digFilter, ifFilter, -LOOffset);

VSA.NR5G.StartCalcs( calcObj, RF_DATA_CALIBRATED, timeDomainM2);

Nr5gResults nr5gRes2("nr5gResampler", MeasurePin );        
nr5gRes2.SetDataTimeOut(timeoutNR5G);  

FloatM  evmValue2 = nr5gRes2.DemodGetRmsEvmPercent();
if (enableDebug)
    std::cout<< "EVM value 2: "<< evmValue2 <<std::endl;

StringS1D numOfBuffersListB = DATABUFF.GetNames();
IntS numOfBuffersB = numOfBuffersListB.GetSize();
if (enableDebug)
    numOfBuffersB.Print();
numBufferCounter = 0;
for(int i=0; i<numOfBuffersB; i++)
{
    s1 = std::string(numOfBuffersListB[i]);
    if (enableDebug)
        std::cout<< "Buff Name B: "<< s1 <<std::endl;
    if (s1.find(s2) != std::string::npos) 
        numBufferCounter++;
}
numOfBuffersB = numBufferCounter;
if (enableDebug)
    std::cout<< "Number of Buffers: "<< numOfBuffersB <<std::endl;



// 3rd run of the calc with the measure sample rate the same as 1st run of the calc

calcObj.SignalSetSampleRate(measSampleRate); 
calcObj.DemodSetCalcSamples(samples);
VSA.NR5G.MeasureSetup(MeasurePin, level+waveform.bbPeakToAverage, frequency, LOOffset, measSampleRate, samples,  utpAverages, digFilter, ifFilter, -LOOffset);

VSA.NR5G.StartCalcs( calcObj, RF_DATA_CALIBRATED, timeDomainM);

Nr5gResults nr5gRes3("nr5gResampler", MeasurePin );        
nr5gRes2.SetDataTimeOut(timeoutNR5G);  

FloatM  evmValue3 = nr5gRes3.DemodGetRmsEvmPercent();
if (enableDebug)
    std::cout<< "EVM value 3: "<< evmValue3 <<std::endl;
localTMResult |= DLOG.Value(UTL_VOID, evmValue , evmValue3-(std::numeric_limits<double>::epsilon()), evmValue3+(std::numeric_limits<double>::epsilon()));


StringS1D numOfBuffersListC = DATABUFF.GetNames();
IntM numOfBuffersC = numOfBuffersListC.GetSize();
if (enableDebug)
    numOfBuffersC.Print();
numBufferCounter = 0;
for(int i=0; i<numOfBuffersC; i++)
{
    s1 = std::string(numOfBuffersListC[i]);
    if (enableDebug)
        std::cout<< "Buff Name C: "<< s1 <<std::endl;
    if (s1.find(s2) != std::string::npos) 
        numBufferCounter++;
}
numOfBuffersC = numBufferCounter;
if (enableDebug)
    std::cout<< "Number of Buffers: "<< numOfBuffersC <<std::endl;

localTMResult |= DLOG.Value(UTL_VOID, numOfBuffersC , numOfBuffersB-(std::numeric_limits<double>::epsilon()), numOfBuffersB+(std::numeric_limits<double>::epsilon()));
localTMResult |= DLOG.Value(UTL_VOID, evmPercent, minEvm1, maxEvm1);

if (enableDebug)
{   
    Nr5gCalc calcObj ("nr5gResampler", MeasurePin );
    calcObj.Print();                                    // Prints on the Dataviewer all the settings of the Nr5gCalc object
  
    std::cout << "   \n " << std::endl;
    nr5gRes1.Print();                                   // Prints the EVM results on the Dataviewer 
    nr5gRes1.Plot();                                    // Plots the received waveform and the EVM results in the DataAnalysis tab
    nr5gRes1.PlotAclrResults();
}



VSA.HW.ClearCalcs();

return (localTMResult);

}

// NR5G_ACLR_EVM Inputs: 
//      BoolS negativeTest:
//          The boolean set to true will indicate the function will check the ModDemodTest.err to see if the error exists.
//          Performing a negative test bypasses the ACLR and EVM range check and the input values can be set to zero.
//          If the boolean negativeTest is false, then the function will measure the EVM and/or ACLR results are within the range defined.   
//      BoolS AclrEnable:
//          This boolean is passed to the function call myCalc.AclrEnable(AclrEnable);
//      BoolS EvmResultsEnable:
//          This boolean is passed to the function call myCalc.DemodEnableEvmResult(EvmResultsEnable);
//      BoolS DemodEnable:       
//          This boolean is passed to the function call myCalc.DemodEnable(DemodEnable);
//      BoolS DemodLoadReferenceEnable:
//          If enabled, the myCalc.DemodLoadReferenceData() is called
//      BoolS TimeDomainEnable:
//          This boolean is passed to the function call myCalc.DemodEnableTimeDomainResult(TimeDomainEnable)
//      FloatM AclrUtra1L, FloatM AclrUtra2L, FloatM EUtraL, FloatM AclrUtra1U, FloatM AclrUtra2U, FloatM EUtraU, FloatS aclrErrOffSet, 
//          These values define the range of ACLR measurements when the ACLR is enabled. 
//      FloatS minEvm, FloatS maxEvm:
//          These values define the range of EVM measurements when EVM is enabled (DemodEnable(true), DemodEnableEvmResult(true), DemodLoadReferenceData(sourceWave))
//      StringS calcName:
//          Name the calc object to easily find the source of the error. 

TMResultM NR5G_ACLR_EVM(BoolS negativeTest,
                        BoolS AclrEnable,
                        BoolS EvmResultsEnable,
                        BoolS DemodEnable,
                        BoolS DemodLoadReferenceEnable,
                        BoolS TimeDomainEnable,
                        FloatS minTimeDomain, FloatS maxTimeDomain, 
                        BoolS ConstellationEnable,
                        FloatS minConstellation, FloatS maxConstellation,                         
                        FloatM AclrUtra1L, FloatM AclrUtra2L, FloatM EUtraL,
                        FloatM AclrUtra1U, FloatM AclrUtra2U, FloatM EUtraU,
                        FloatS aclrErrOffSet, FloatS minEvm, FloatS maxEvm, StringS calcName) 
{
   TMResultM            localTMResult(TM_PASS);
    StringS             waveformPath;
    StringS             waveformName1;
    PinM                measurePin = "RfMeasure";
    StringS             waveformIDStr = "nr5g_wave_" + CONV.IntToString(NR5GTDD_80_CP256);
 
    RfModulation::RfWaveformInfo sourceWave(waveformIDStr);
    RfModulation::Nr5gWaveformInfo measureWave(sourceWave);
 
    waveformPath = GetWaveform_NR5G(NR5GTDD_80_CP256, waveformName1);
    sourceWave.LoadWaveform(waveformPath);

    FloatS  measSampleRate  = measureWave.GetRefSampleRate();
    FloatS  period          = sourceWave.GetPeriod()[*ActiveSites.Begin()];
    FloatS  samples         = MATH.Round(period*measSampleRate);
    FloatS  loOffset        = -250MHz;
    FloatS  utpAverages     = 1;
    FloatS  msrLevel        = sourceWave.GetPeakToAverage()[*ActiveSites.Begin()];
    FloatS  centerFreq      = 3.6GHz;
    MeasureFilterCombo filters (900MHz, 1GHz, 400MHz);

    FloatM1D timeDomainM(UTL_VOID);
    timeDomainM = measureWave.GetRefArray();
    timeDomainM.Resize(samples*2);                      // *2 because on a tester we are retrieving a complex measurement

    VSA.HW.MeasureSetup(measurePin, msrLevel, centerFreq, loOffset, measSampleRate, samples, utpAverages, filters, -loOffset);
    VSA.HW.StartMeasure();
    RF.Wait(measurePin);

    // CALCULATIONS SETUP
    Nr5gCalc myCalc   (calcName, measurePin);
    if (DemodLoadReferenceEnable)
        myCalc.DemodLoadReferenceData(sourceWave);

    myCalc.AclrEnable(AclrEnable);
    myCalc.DemodEnableEvmResult(EvmResultsEnable);
    myCalc.DemodEnable(DemodEnable);

    myCalc.SignalDescribeFromWaveform(sourceWave);      // Get Signal settings from waveform object
    myCalc.SignalSetSampleRate(measSampleRate);         // Set Signal sample rate for measure/calculations
    myCalc.AclrSetCalcSamples(samples);
    myCalc.AclrSetOffsetSamples(0);
    myCalc.DemodEnableConstellationResult(ConstellationEnable);
    myCalc.DemodEnableTimeDomainResult(TimeDomainEnable);

    if (!negativeTest) {
        VSA.HW.StartCalcs(myCalc, RF_DATA_CALIBRATED, timeDomainM);

        Nr5gResults myResults(calcName, measurePin);
        myResults.SetDataTimeOut(timeoutNR5G);

        if (!DemodEnable && TimeDomainEnable) {
            FloatM1D timeDomainResult;
            FloatM dotProductResult;
            timeDomainResult = myResults.DemodGetMeasuredTimeDomain();
            dotProductResult = VSA.Math.DotProduct(timeDomainResult, timeDomainResult);
            localTMResult |= DLOG.Value(UTL_VOID, dotProductResult, minTimeDomain, maxTimeDomain);     
            if (localTMResult == TM_FAIL)
            {
                std::cout<<"Waveform Path: " << waveformPath << std::endl;
                std::cout<<"NR5G_ACLR_EVM: Time Result Dot Product expected between "<< minTimeDomain <<" and " << maxTimeDomain << " resulted: "<< dotProductResult <<std::endl;
            }
        }

        if (DemodEnable && EvmResultsEnable)
        {
            FloatM evm1 = myResults.DemodGetDataEvm();
            localTMResult |= DLOG.Value(UTL_VOID, myResults.DemodGetDataEvm(), minEvm, maxEvm);

            if (localTMResult == TM_FAIL)
            {
                std::cout<<"Waveform Path: " << waveformPath << std::endl;
                std::cout<<"NR5G_ACLR_EVM: EVM expected between "<< minEvm <<" and " << maxEvm << " resulted: "<< myResults.DemodGetDataEvm() <<std::endl;
            }

        }
        if (AclrEnable) {
            FloatM min_ACLR_U1_LCh(AclrUtra1L-aclrErrOffSet), min_ACLR_U1_UCh(AclrUtra1U-aclrErrOffSet);
            FloatM max_ACLR_U1_LCh(AclrUtra1L+aclrErrOffSet), max_ACLR_U1_UCh(AclrUtra1U+aclrErrOffSet);
            FloatM min_ACLR_U2_LCh(AclrUtra2L-aclrErrOffSet), min_ACLR_U2_UCh(AclrUtra2U-aclrErrOffSet);
            FloatM max_ACLR_U2_LCh(AclrUtra2L+aclrErrOffSet), max_ACLR_U2_UCh(AclrUtra2U+aclrErrOffSet);
            FloatM min_ACLR_EU_LCh(EUtraL-aclrErrOffSet), min_ACLR_EU_UCh(EUtraU-aclrErrOffSet);
            FloatM max_ACLR_EU_LCh(EUtraL+aclrErrOffSet), max_ACLR_EU_UCh(EUtraU+aclrErrOffSet);

            localTMResult |= DLOG.Value(UTL_VOID, myResults.GetAclrResult(NR5G_ACLR_UTRA_1, LOWER_CHANNEL), min_ACLR_U1_LCh, max_ACLR_U1_LCh);
            localTMResult |= DLOG.Value(UTL_VOID, myResults.GetAclrResult(NR5G_ACLR_UTRA_1, UPPER_CHANNEL), min_ACLR_U1_UCh, max_ACLR_U1_UCh);

            localTMResult |= DLOG.Value(UTL_VOID, myResults.GetAclrResult(NR5G_ACLR_UTRA_2, LOWER_CHANNEL), min_ACLR_U2_LCh, max_ACLR_U2_LCh);
            localTMResult |= DLOG.Value(UTL_VOID, myResults.GetAclrResult(NR5G_ACLR_UTRA_2, UPPER_CHANNEL), min_ACLR_U2_UCh, max_ACLR_U2_UCh);

            localTMResult |= DLOG.Value(UTL_VOID, myResults.GetAclrResult(NR5G_ACLR_EUTRA, LOWER_CHANNEL), min_ACLR_EU_LCh, max_ACLR_EU_LCh);
            localTMResult |= DLOG.Value(UTL_VOID, myResults.GetAclrResult(NR5G_ACLR_EUTRA, UPPER_CHANNEL), min_ACLR_EU_UCh, max_ACLR_EU_UCh);

            if (localTMResult == TM_FAIL)
            {
                std::cout<<"Waveform Path: " << waveformPath << std::endl;

                std::cout<<"NR5G_ACLR_EVM: UTRA_1 LowerCh expected: "<< AclrUtra1L <<" resulted: "<< myResults.GetAclrResult(NR5G_ACLR_UTRA_1, LOWER_CHANNEL) <<std::endl;
                std::cout<<"NR5G_ACLR_EVM: UTRA_1 UpperCh expected: "<< AclrUtra1U <<" resulted: "<< myResults.GetAclrResult(NR5G_ACLR_UTRA_1, UPPER_CHANNEL) <<std::endl;

                std::cout<<"NR5G_ACLR_EVM: UTRA_2 LowerCh expected: "<< AclrUtra2L <<" resulted: "<< myResults.GetAclrResult(NR5G_ACLR_UTRA_2, LOWER_CHANNEL) <<std::endl;
                std::cout<<"NR5G_ACLR_EVM: UTRA_2 UpperCh expected: "<< AclrUtra2U <<" resulted: "<< myResults.GetAclrResult(NR5G_ACLR_UTRA_2, UPPER_CHANNEL) <<std::endl;

                std::cout<<"NR5G_ACLR_EVM: EUTRA LowerCh expected: "<< EUtraL <<" resulted: "<< myResults.GetAclrResult(NR5G_ACLR_EUTRA, LOWER_CHANNEL) <<std::endl;
                std::cout<<"NR5G_ACLR_EVM: EUTRA UpperCh expected: "<< EUtraU << " resulted: "<< myResults.GetAclrResult(NR5G_ACLR_EUTRA, UPPER_CHANNEL) <<std::endl;
            }
        }
        VSA.HW.ClearCalcs();
        return localTMResult;
    }
    else
    {
        // If the EVM is not configured correctly, then check that the evm is set to the default value
        if (DemodEnable && !EvmResultsEnable && DemodLoadReferenceEnable)
        {
            VSA.HW.StartCalcs(myCalc, RF_DATA_CALIBRATED, timeDomainM);
            Nr5gResults myResults(calcName, measurePin);
            myResults.SetDataTimeOut(timeoutNR5G);
            FloatM evm1 = myResults.DemodGetDataEvm();
            if (evm1 == 999.99) {
                VSA.HW.ClearCalcs();
                return localTMResult;
            } else {
                std::cout << "NR5G_ACLR_EVM: Resulting EVM does not equal default value of 999.99" << std::endl;                
                VSA.HW.ClearCalcs();
                return TM_FAIL;
            }
        }        
        // If DemodLoadReferenceData is not called while DemodEnable is true
        // then calling StartCalcs should cause an error.
        if (DemodEnable && !DemodLoadReferenceEnable)
        {
            VSA.HW.StartCalcs(myCalc, RF_DATA_CALIBRATED, timeDomainM);
            VSA.HW.ClearCalcs();
            return localTMResult;
        }
        // This covers cases where the user misconfigures the EVM settings, an error occurs 
        if (!DemodEnable || !EvmResultsEnable || !DemodLoadReferenceEnable)
        {
            VSA.HW.StartCalcs(myCalc, RF_DATA_CALIBRATED, timeDomainM);
            Nr5gResults myResults(calcName, measurePin);
            myResults.SetDataTimeOut(timeoutNR5G);
            FloatM evm1 = myResults.DemodGetDataEvm();
            VSA.HW.ClearCalcs();
            return localTMResult;
        }
        if (ConstellationEnable) {
            VSA.HW.StartCalcs(myCalc, RF_DATA_CALIBRATED, timeDomainM);
            VSA.HW.ClearCalcs();
            return localTMResult;
        }
    }
    // Error to catch cases that are not accounted for in this test.
    // If you reach this point in the code, you may need to alter the code to catch the case.
    std::cout << "NR5G_ACLR_EVM: Reached the end of Function. Clearing Calc and returning false" << std::endl;
    VSA.HW.ClearCalcs();
    return TM_FAIL;
}