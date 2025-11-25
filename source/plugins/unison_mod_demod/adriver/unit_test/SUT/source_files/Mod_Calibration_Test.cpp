#include <UTL_ModDemod.h>
#include "/vobs/source/plugins/unison_mod_demod/adriver/mod_calibration/MathSupport.h"
#include "/vobs/source/plugins/unison_mod_demod/adriver/mod_calibration/IqModCalibration.h"

#include "support_lib/rf/rfUnitTestDebug.h"


FloatM testEvm(Dot11AxWaveformData &waveData, FloatM1D &capture) {
    Channelizer chan(waveData.bbSampleRate, true);
    IntS index = chan.AddChannel(0, waveData.refSampleRate, waveData.refSampleRate);
    chan.Channelize(capture);
    FloatM1D captureForEvm;
    chan.RetrieveTimeDomain(index, captureForEvm);

    
    Dot11axDemodConfiguration config(waveData);
    OfdmEvmData results;
    Dot11axDemodOptions options;
    options.dbg = 0;

    VSA.DOT11.AX.OfdmDemod(captureForEvm, waveData.refArray , waveData.refSampleRate , config, options, results, false );
    return results.evm;
};

FloatM testEvm(NR5GWaveformData &waveData, FloatM1D &capture) {
    Channelizer chan(waveData.bbSampleRate, true);
    IntS index = chan.AddChannel(0, waveData.refSampleRate, waveData.refSampleRate);
    chan.Channelize(capture);
    FloatM1D captureForEvm;
    chan.RetrieveTimeDomain(index, captureForEvm);

    NR5GDemodConfiguration config;
    NR5GDemodOptions opts;
    NR5GEvmData results;
    config.ConfigureFromWaveform(waveData);
    
    opts.demodSyncMode = NR5G_FREE_RUN;
    opts.enableDcOffsetCorrection = false;
    
    VSA.NR5G.PUSCHDemod(captureForEvm, waveData.refArray, waveData.refSampleRate, config, opts, results, true);
    return results.dataEvmRmsPct;
};

template<class WaveType>
FloatM TestTimeDomainCorrection(WaveType &Wave)
{
    
    FloatM1D data;
    VSA.Math.InterleaveComplex(Wave.iArray, Wave.qArray, data);

     UnsignedS previousSize = data.GetSize();
    CAL_ALGORITHM::WaveCompressor shrinkWave;
    data = shrinkWave.CompressWaveform(data, Wave.bbSampleRate);
   

    UnsignedS goodSize = VSA.Math.FindFftSize(data.GetSize()/2);

    
    //Baseband channel
    auto addChannelImpairments = [&Wave](const FloatM1D &complexArray){
        FloatM1D iArray, qArray;
        FloatM1D impairedData = complexArray;
        VSA.Math.DeInterleaveComplex(impairedData, iArray, qArray);
        VSA.Math.QuadraturePhaseCorrection(iArray, qArray, 3.0);
        VSA.Math.SkewIQ(iArray, qArray, Wave.bbSampleRate, 400e-12);
        VSA.Math.TimeDelay(iArray, Wave.bbSampleRate, 50.234e-6);
        VSA.Math.TimeDelay(qArray, Wave.bbSampleRate, 50.234e-6);
        VSA.Math.InterleaveComplex(iArray, qArray, impairedData);
        
        FloatM1D noise(impairedData.GetSize());
        VSA.Math.GaussianNoise(0, 0.002, noise);
        impairedData += noise;
        return impairedData;
    };
    
    //start of correction 
    data.Resize(goodSize*2);
    FloatM1D capture = addChannelImpairments(data);
    FloatM1D errorArray(data.GetSize());
    
    
    SignalInfo waveInfo;
    waveInfo.CalculateSignalParams(Wave.iArray, Wave.qArray, Wave.bbSampleRate, Wave.waveIdString);
    
    CAL_ALGORITHM::CalcTimeDomainErrorGeneric (capture , data , errorArray , waveInfo);


    FloatM1D predistortedWave = data + errorArray;
    VSA.Math.NormalizeToRss ( predistortedWave );
    predistortedWave = shrinkWave.DecompressWaveform(predistortedWave, Wave.bbSampleRate);
    //end of correction
    

    testEvm(Wave, capture);
    
    capture.Resize(previousSize);
    FloatM uncorrectedEvm = testEvm(Wave, capture);
    
    FloatM1D correctedCapture = addChannelImpairments(predistortedWave);
    
    FloatM correctedEvm = testEvm(Wave, correctedCapture);
    
    // std::cout << "Uncorrected Evm = " << uncorrectedEvm << std::endl;
    // std::cout <<"Corrected Evm = " << correctedEvm << std::endl;
    return correctedEvm;
    
}

TMResultM TestTimeDomainCorrectionDot11()
{
    TMResultM  localTMResult(TM_FAIL);
    Dot11AxWaveformData wavedot11;
    wavedot11.LoadFromFile("testErrCorrect", "./waveforms/dot11ax_11_HESU160M_active_271.6_total_542.4_250MSource_200MMsr.urf");
    
    FloatM evmPercent = TestTimeDomainCorrection<Dot11AxWaveformData>(wavedot11);
    
    if(evmPercent < 1.0)
        localTMResult = TM_PASS;
        
    return localTMResult;
}

TMResultM TestTimeDomainCorrectionNr5g()
{
    TMResultM  localTMResult(TM_FAIL);
    NR5GWaveformData waveNr5g;
    waveNr5g.LoadFromFile("testErrCorrect", "./waveforms/nr5g_cpofdm_256qam_fr1_100MHz_30kHz_S1_rb273_rboff0_filt-wide_fs245.76MHz_ref122.88MHz.urf");
    
    FloatM evmPercent = TestTimeDomainCorrection<NR5GWaveformData>(waveNr5g);
    
    if(evmPercent < 1.0)
        localTMResult = TM_PASS;
        
    return localTMResult;
}

template<class WaveType>
FloatM TestIqCalibrationSim(WaveType &Wave)
{
    Sites sitesIn = ActiveSites;

    RunTime.SetActiveSites(SITE_1);
    //start of correction
    FloatM1D refI = Wave.iArray;
    FloatM1D refQ = Wave.qArray; 
    FloatM1D capture = UTL::APPS::AddChannelImpairments(refI, refQ, Wave.bbSampleRate);
    
    testEvm(Wave, capture);
    FloatM uncorrectedEvm = testEvm(Wave, capture);

    WaveCorrector testCal;
    testCal.SetDbg(16); //simulate cal with impairment

    PinM source("RfSource");
    testCal.ApplyCorrection(Wave.iArray, Wave.qArray, Wave.bbSampleRate, 100e6, 5e9, source, true, "testWave"); 
      
    FloatM1D correctedCapture = UTL::APPS::AddChannelImpairments(Wave.iArray, Wave.qArray, Wave.bbSampleRate);
    
    FloatM correctedEvm = testEvm(Wave, correctedCapture);
    
    // std::cout << "Uncorrected Evm = " << uncorrectedEvm << std::endl;
    // std::cout <<"Corrected Evm = " << correctedEvm << std::endl;

    RunTime.SetActiveSites(sitesIn); //restoring active sites

    return correctedEvm;
}

TMResultM TestIqCal()
{
    TMResultM  localTMResult(TM_FAIL);

    Dot11AxWaveformData wavedot11;
    wavedot11.LoadFromFile("testErrCorrect", "./waveforms/dot11ax_11_HESU160M_active_271.6_total_542.4_250MSource_200MMsr.urf");
    
    FloatM evmPercent = TestIqCalibrationSim<Dot11AxWaveformData>(wavedot11);
    
    if(evmPercent < 1.0)
        localTMResult = TM_PASS;
        
    return localTMResult;
}

TMResultM TestIqCalError()
{
    Sites sitesIn = ActiveSites;

    TMResultM  localTMResult(TM_PASS);
    WaveCorrector testCal;
    testCal.SetDbg(16); //simulate cal with impairment
    FloatM1D iArray(1000), qArray(1000);
    PinM source("RfSource");
    FloatS sampleRate(100e6);
    RunTime.SetActiveSites(SITE_1);
    NEGATIVE(testCal.ApplyCorrection(iArray, qArray, sampleRate, 100e6, 5e9, source, false, "testWave"));
    
    RunTime.SetActiveSites(sitesIn); //restoring active sites
    
    return localTMResult;
}
