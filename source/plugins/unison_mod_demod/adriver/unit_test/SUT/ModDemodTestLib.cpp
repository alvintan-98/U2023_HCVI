////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) COHU Inc  2020
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//

#include <RunTimeData.hxx>

#include <unit_test/LtxSutMacros.h>
#include "map"
#include "vector"
#include <stdexcept>
#include <UTL_ModDemod.h>

using namespace std;

#include <DlogMod.cpp>
#include <Routines.cpp>
#include <profileTT.cpp>

static bool DoLTEOnly = false;
#include <Demod_Test_Dot11.cpp>
#include "Demod_Test_WlanIOT.cpp"

// // The plotter unit tests are self-contained here
#include "Demod_Test_Plotter.cpp"


TEST(Initialize_For_Testing)
{
    //Some tests will generate stderr messages, so redirect to /dev/null
    freopen("/dev/null", "w", stderr);
}

TEST(Demod_Test_ObjSize)
{

//DO NOT modify the size checks in this test.
//This test makes sure we are not changing the binary size of user facing objects. 
//If you fail this test you have broken something. Make changes to your code, not this test. 

    std::cout << std::endl << "Begin of TEST(Demod_Test_ObjSize)" << std::endl;
    CHECK(sizeof(Dot11AxWaveformData)== 736);
    CHECK(sizeof(Dot11AxWaveformDataPc)== 784);
    CHECK(sizeof(Dot11axDemodOptions)== 16);
    CHECK(sizeof(Dot11axDemodConfiguration)== 16);
    CHECK(sizeof(Dot11BWaveformData)== 592);
    CHECK(sizeof(OfdmEvmData)== 576);
    CHECK(sizeof(Dot11OfdmWaveformData)== 784);
    CHECK(sizeof(EdgeEvmData)== 192);
    CHECK(sizeof(EdgeWaveformData)== 1104);
    CHECK(sizeof(RfEnvelope)== 320);
    CHECK(sizeof(GDemodEvmData)== 192);
    CHECK(sizeof(ModDemodGDemod)== 1);
    CHECK(sizeof(GsmDemodData)== 448);
    CHECK(sizeof(GsmPlotData)== 832);
    CHECK(sizeof(IqCalibration)== 2432);
    CHECK(sizeof(IqCalibrationRegistrar)== 8);
    CHECK(sizeof(NighthawkFmBandIqCalibration)== 112);
    CHECK(sizeof(NighthawkFmBandIqCalibrationRegistrar)== 8);
    CHECK(sizeof(Dot11AcIqCalibration)== 2432);
    CHECK(sizeof(Dot11AcIqCalibrationRegistrar)== 8);
    CHECK(sizeof(IqCorrector)== 16);
    CHECK(sizeof(SimpleCorrector)== 16);
    CHECK(sizeof(IqCorrectorRegistrar)== 8);
    CHECK(sizeof(LteEvmData)== 512);
    CHECK(sizeof(LteDemodOptions)== 192);
    CHECK(sizeof(LteWaveformData)== 1040);
    CHECK(sizeof(LteAclrResults)== 448);
    CHECK(sizeof(LtemEvmData)== 1088);
    CHECK(sizeof(LtemDemodOptions)== 384);
    CHECK(sizeof(LtemWaveformData)== 1040);
    CHECK(sizeof(LtemAclrResults)== 448);
    CHECK(sizeof(ModDemodNsd)== 1);
    CHECK(sizeof(ImdResults)== 704);
    CHECK(sizeof(ObwResults)== 256);
    CHECK(sizeof(TonePowerResults)== 192);
    CHECK(sizeof(RfPowerSpectrum)== 848);
    CHECK(sizeof(CalPoint)== 32);
    CHECK(sizeof(CalFreqRecorder)== 48);
    CHECK(sizeof(ModDemodSpectrum)== 1);
    CHECK(sizeof(RfTriggerSource)== 16);
    CHECK(sizeof(ConnectSyncRefOnlyTriggerSource)== 80);
    CHECK(sizeof(ManualStartTriggerSource)== 16);
    CHECK(sizeof(CpuTriggerSource)== 144);
    CHECK(sizeof(EnvelopeTriggerSource)== 280);
    CHECK(sizeof(DigitalPinTriggerSource)== 400);
    CHECK(sizeof(DigitalPatternTriggerSource)== 144);
    CHECK(sizeof(SystemTriggerSource)== 208);
    CHECK(sizeof(WaveCorrector)== 24);
    CHECK(sizeof(RfWaveform)== 8);
    CHECK(sizeof(FmStereoWaveformData)== 1112);
    CHECK(sizeof(WcdmaEvmData)== 192);
    CHECK(sizeof(WcdmaWaveformData)== 1104);
    CHECK(sizeof(WcdmaAclrResults)== 320);
    CHECK(sizeof(ZigbeeEvmData)== 256);
    CHECK(sizeof(ZigbeeWaveformData)== 592);
    CHECK(sizeof(ZigbeeDemodOptions)== 192);
    CHECK(sizeof(VSA)== 35016);
    CHECK(sizeof(MD_MATH) ==240);
    CHECK(sizeof(DECT) ==2240);
    CHECK(sizeof(ModDemodBQpsk) ==1);
    CHECK(sizeof(BasicRfWaveform) ==592);
    CHECK(sizeof(BluetootheWaveformData) ==592);
    CHECK(sizeof(BluetoothData) ==320);
    CHECK(sizeof(BluetoothModCharResults) ==1088);
    CHECK(sizeof(BluetoothEdrDemodResults) ==1088);
    CHECK(sizeof(BluetoothEdrDemodOptions) ==448);
    CHECK(sizeof(BluetoothLeDemodOptions) ==200);
    CHECK(sizeof(BluetoothLeDemodResults) ==1472);
    CHECK(sizeof(BluetoothLeDemodPlotData) ==1536);
    CHECK(sizeof(BluetoothBrDemodPlotData) ==1152);
    CHECK(sizeof(BluetoothEdrDemodPlotData) ==2176);
    CHECK(sizeof(Cdma2kWaveformData) ==1040);
    CHECK(sizeof(Cdma2kEvmData) ==192);
    CHECK(sizeof(Cdma2kAclrResults) ==320);
    CHECK(sizeof(Channelizer) ==560);
    CHECK(sizeof(ChannelParameters) ==192);
    CHECK(sizeof(NR5GDemodOptions) ==392);
    CHECK(sizeof(NR5GEvmData) ==1168);
    CHECK(sizeof(NR5GWaveformData) ==760);
    CHECK(sizeof(NR5GWaveformDataPc) ==792);
    CHECK(sizeof(NR5GDemodConfiguration) ==36);
    CHECK(sizeof(LteCalc) == 16);
    CHECK(sizeof(LteResults) == 16);
    CHECK(sizeof(ModDemodLtem) == 2320);
    CHECK(sizeof(RfModulation::RfWaveformInfo) == 8);
    CHECK(sizeof(RfModulation::WlanWaveformInfo) == 8);
    CHECK(sizeof(RfModulation::Nr5gWaveformInfo) == 8);
    CHECK(sizeof(RfModulation::LteWaveformInfo) == 8);
    CHECK(sizeof(RfModulation::BluetoothWaveformInfo) == 8);
    CHECK(sizeof(RfModulation::CdmaWaveformInfo) == 8);
    CHECK(sizeof(RfModulation::EdgeWaveformInfo) == 8);
    CHECK(sizeof(BaseRfMeasurement) == 16);
    CHECK(sizeof(RfModulation::RfWaveformInfo) == 8);
    CHECK(sizeof(LteRFMeasurement) == 16);
    CHECK(sizeof(Nr5gRFMeasurement) == 16);
    CHECK(sizeof(HarmonicRFMeasurement) == 16);
    CHECK(sizeof(RFSource) == 8);
    CHECK(sizeof(MeasureGroup) == 8);
    
    CHECK(sizeof(ModDemodEdge) == 2248);

}

TEST(WlanIot_Test_LowLevelDsp)
{
    std::cout << std::endl << "Begin of TEST(WlanIot_Test_LowLevelDsp)" <<std::endl;
    
    TMResultM result = WlanIotDSPTest();

    CHECK(result == TM_PASS);
}
TEST(WlanIot_Test_WlanIotDSPTestReusingCalcs)
{
    std::cout << std::endl << "Begin of TEST(WlanIot_Test_WlanIotDSPTestReusingCalcs)" <<std::endl;
    
    TMResultM result = WlanIotDSPTestReusingCalcs();

    CHECK(result == TM_PASS);
}
TEST(WlanIot_Test_WlanTxCalcUnisonBasicTest)
{
    std::cout << std::endl << "Begin of TEST(WlanIot_Test_WlanTxCalcUnisonBasicTest)" <<std::endl;
    
    TMResultM result = WlanTxCalcUnisonBasicTest();

    CHECK(result == TM_PASS);
}
TEST(WlanIot_Test_WlanTxCalcUnisonIqImpairments)
{
    std::cout << std::endl << "Begin of TEST(WlanIot_Test_WlanTxCalcUnisonIqImpairments)" <<std::endl;
    
    TMResultM result = WlanIot_Test_WlanTxCalcUnisonIqImpairments();

    CHECK(result == TM_PASS);
}



TEST(Demod_Test_EhtBeta2TestWaveforms)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_EhtBeta2TestWaveforms)" << std::endl;
    TMResultM result = EhtBeta2TestWaveforms();
    CHECK(result == TM_PASS);
}


TEST(Demod_Test_EhtBeta2)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_EhtBeta2)" << std::endl;
    TMResultM result = EhtBeta2Test();
    CHECK(result == TM_PASS);
}

TEST(Demod_Test_EhtBeta2IncorrectParametersPpduFormat)
{

    std::cout << std::endl << "Begin of TEST(Demod_Test_EhtBeta2IncorrectParametersPpduFormat)" << std::endl;
    // std::cout << " ---- FYI... This test will print out ERROR messages. These messages are expected due to the Demod getting incorrect input parameters! ---"<< std::endl;
    TMResultM result = EhtBeta2IncorrectParametersPpduFormat();
    CHECK(result == TM_PASS);
}

TEST(Demod_Test_EhtBeta2IncorrectParametersBw)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_EhtBeta2IncorrectParametersBw)" << std::endl;
    TMResultM result = EhtBeta2IncorrectParametersBw();
    CHECK(result == TM_PASS);
}

TEST(Demod_Test_EhtBeta2IncorrectParametersBwUp)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_EhtBeta2IncorrectParametersBwUp)" << std::endl;
    // std::cout << " ---- FYI... This test will print out ERROR messages. These messages are expected due to the Demod getting incorrect input parameters! ---"<< std::endl;
    TMResultM result = EhtBeta2IncorrectParametersBwUp();
    CHECK(result == TM_PASS);
}


// *******************************************************************************

TEST(Demod_Test_AxSampleClockCorrection)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_AxSampleClockCorrection)" << std::endl;
    TMResultM result = AxSampleClockCorrectionTest();
    CHECK(result == TM_PASS);


}


// *******************************************************************************
TEST(Demod_Test_SitelessDot11)
{

    std::cout << std::endl << "Begin of TEST(Demod_Test_SitelessDot11)" << std::endl;

    TMResultM rslt1 = AxBaseBandSitelessTest();
    CHECK(rslt1 == TM_PASS);

 
}


// *******************************************************************************
TEST(Demod_Test_bufferedCalcWlan)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_bufferedCalcWlan)" << std::endl;
    TMResultM rslt1 = bufferedCalcWlan();
    CHECK(rslt1 == TM_PASS);

}


// ***************************************************************************** 


TEST(Demod_Test_bufferedCalcWlanPreCompute)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_bufferedCalcWlanPreCompute)" << std::endl;
    TMResultM rslt1 = bufferedCalcWlanPreCompute();
    CHECK(rslt1 == TM_PASS);

}


// ***************************************************************************** 

TEST(Demod_Test_bufferedCalcWlanEqualizerTrainingModePPDU)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_bufferedCalcWlanEqualizerTrainingModePPDU)" << std::endl;
    TMResultM rslt1 = bufferedCalcWlanEqualizerTrainingModePPDU();
    CHECK(rslt1 == TM_PASS);

}

TEST(Demod_Test_bufferedCalcWlanClearCals)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_bufferedCalcWlanClearCals)" << std::endl;
    TMResultM rslt1 = bufferedCalcWlanClearCals();
    CHECK(rslt1 == TM_PASS);


}


// *****************************************************************************

TEST(Demod_Test_bufferedCalcWlanWaveformWithMeasurementOffsetAndFiltering)
{
    //The waveform used in this test originated from a customer and allows us to make sure the 
    //demodulator works when the sybols require an offset to avoid corrupted sections due to filtering
    std::cout << std::endl << "Begin of TEST(Demod_Test_bufferedCalcWlanWaveformWithMeasurementOffsetAndFiltering)" << std::endl;
    TMResultM rslt1 = bufferedCalcWlanWaveformWithMeasurementOffsetAndFiltering();
    CHECK(rslt1 == TM_PASS);

}


// // *****************************************************************************

TEST(Demod_Test_bufferedCalcWlanEhtBeta3)
{   
    //The waveform using in this test is an EHTBETA2 with 2 EHT-SIG symbols
    std::cout << std::endl << "Begin of TEST(Demod_Test_bufferedCalcWlanEhtBeta3)" << std::endl;
    TMResultM rslt1 = bufferedCalcWlanEhtBeta3();
    CHECK(rslt1 == TM_PASS);

}

// // *****************************************************************************

TEST(Demod_Test_triggeredBurstTimeDelayed)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_triggeredBurstTimeDelayed)" << std::endl;
    // std::cout << " ---- FYI... This test will print out ERROR messages. These messages are expected due to the Demod getting incorrect input parameters! ---"<< std::endl;
    TMResultM rslt1 = triggeredBurstTimeDelayed();
    CHECK(rslt1 == TM_PASS);
}

// // *****************************************************************************

TEST(Demod_Test_freeRunTestNumTones)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_freeRunTestNumTones)" << std::endl;
    // std::cout << " ---- FYI... This test will print out ERROR messages. These messages are expected due to the Demod getting incorrect input parameters! ---"<< std::endl;
    TMResultM rslt1 = freeRunTestNumTones();
    CHECK(rslt1 == TM_PASS);

}

// // *****************************************************************************

TEST(Demod_Test_freeRunTimeDelayedWithRefAndCapSameSize)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_freeRunTimeDelayedWithRefAndCapSameSize)" << std::endl;
    TMResultM rslt1 = freeRunTimeDelayedWithRefAndCapSameSize();
    CHECK(rslt1 == TM_PASS);

}

// // *****************************************************************************

TEST(Demod_Test_freeRunTimeDelayedWithRefSizeLessThanCapSize)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_freeRunTimeDelayedWithRefSizeLessThanCapSize)" << std::endl;
    TMResultM rslt1 = freeRunTimeDelayedWithRefSizeLessThanCapSize();
    CHECK(rslt1 == TM_PASS);

}

// // *****************************************************************************

TEST(Demod_Test_resampleReferenceUp)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_resampleReferenceUp)" << std::endl;
    TMResultM rslt1 = resampleReferenceUp();
    CHECK(rslt1 == TM_PASS);
}

TEST(Demod_Test_resampleReferenceLoop)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_resampleReferenceLoop)" << std::endl;
    TMResultM rslt1 = resampleReferenceLoop();
    CHECK(rslt1 == TM_PASS);
}

TEST(Demod_Test_wlanUnsupportedResampleRateNEGATIVE)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_wlanUnsupportedResampleRateNEGATIVE)" << std::endl;
    // std::cout << " ---- FYI... This test will print out ERROR messages. These messages are expected due to the Demod getting incorrect input parameters! ---"<< std::endl;
    TMResultM rslt1 = wlanUnsupportedResampleRateNEGATIVE();
    CHECK(rslt1 == TM_PASS);
}

TEST(Demod_Test_resampleReferenceDown)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_resampleReferenceDown)" << std::endl;
    TMResultM rslt1 = resampleReferenceDown();
    CHECK(rslt1 == TM_PASS);
}


// *****************************************************************************

TEST(Demod_Test_wlanMaskAndEvmSignalLargerThanMask)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_wlanMaskAndEvmSignalLargerThanMask)" << std::endl;
    TMResultM rslt1 = wlanMaskAndEvmSignalLargerThanMask();
    CHECK(rslt1 == TM_PASS);
}

TEST(Demod_Test_wlanMaskOnlySignalLargerThanMask)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_wlanMaskOnlySignalLargerThanMask)" << std::endl;
    TMResultM rslt1 = wlanMaskOnlySignalLargerThanMask();
    CHECK(rslt1 == TM_PASS);
}

TEST(Demod_Test_wlanMaskAndEvmSignalShorterThanMaskNEGATIVE)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_wlanMaskAndEvmSignalShorterThanMaskNEGATIVE)" << std::endl;
    TMResultM rslt1 = wlanMaskAndEvmSignalShorterThanMaskNEGATIVE();
    CHECK(rslt1 == TM_PASS);
}

TEST(Demod_Test_wlanMaskOnlySignalShorterThanMask)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_wlanMaskOnlySignalShorterThanMask)" << std::endl;
    TMResultM rslt1 = wlanMaskOnlySignalShorterThanMask();
    CHECK(rslt1 == TM_PASS);
}

TEST(Demod_Test_wlanMaskAndEvmWithOffsetsAndSameRefSampRateNEGATIVE)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_wlanMaskAndEvmWithOffsetsAndSameRefSampRateNEGATIVE)" << std::endl;
    TMResultM rslt1 = wlanMaskAndEvmWithOffsetsAndSameRefSampRateNEGATIVE();
    CHECK(rslt1 == TM_PASS);
}

// *****************************************************************************


TEST(Demod_Test_wlanLoadReferenceArray)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_wlanLoadReferenceArray)" << std::endl;
    TMResultM rslt1 = wlanLoadReferenceArray();
    CHECK(rslt1 == TM_PASS);

}

// *****************************************************************************


TEST(Demod_Test_wlanCalcObjectBinarySizes)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_wlanCalcObjectBinarySizes)" << std::endl;
    TMResultM rslt1 = wlanCalcObjectBinarySizes();
    CHECK(rslt1 == TM_PASS);

}

// // *****************************************************************************

TEST(Demod_Test_wlanOldDemodHETB)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_wlanOldDemodHETB)" << std::endl;
    TMResultM rslt1 = wlanOldDemodHETB();
    CHECK(rslt1 == TM_PASS);

}

// // *****************************************************************************

TEST(Demod_Test_wlanHETB)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_wlanHETB)" << std::endl;
    TMResultM rslt1 = wlanHETB();
    CHECK(rslt1 == TM_PASS);

}

// // *****************************************************************************

TEST(wlanEqualizerSmoother)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_wlanEqualizerSmoother)" << std::endl;
    TMResultM rslt1 = wlanEqualizerSmoother();
    CHECK(rslt1 == TM_PASS);

}

// *****************************************************************************

TEST(Demod_Test_Dot11)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_Dot11)" << std::endl;
    EV_CURTP -> SetMajorId(8000000);
    TMResultM rslt1 = AxBaseBandTest(Dot11AxWave::dot11ax_11_HESU40M_298us_596us, "AX_40MHz_shortburst", 0, false);
    CHECK(rslt1 == TM_PASS);
    TMResultM rslt2 = AxBaseBandTest(Dot11AxWave::dot11ax_11_HESU160M_271us_542us, "AX_160MHz_shortburst", 9, true);
    CHECK(rslt2 == TM_PASS);
    
 
    
    // std::cout << "End   of TEST(Demod_Test_Dot11)" << std::endl;
}

TEST(Dot11_AX_LEG)
{
    if (DoLTEOnly)
        return;
    std::cout << std::endl << "Begin of TEST(Dot11_AX_LEG)" << std::endl;
    EV_CURTP -> SetMajorId(13000000);
    TMResultM rslt1 = AxBaseBandTest(Dot11AxWave::dot11ax_6_LEG20M_272us_544us, "AC_LEG20MHz", 1100, false);
    CHECK(rslt1 == TM_PASS);
    TMResultM rslt2 = AxBaseBandTest(Dot11AxWave::dot11ax_0_HT20M_272us_276us, "AC_HT20MHz", 1200, false);
    CHECK(rslt2 == TM_PASS);
    TMResultM rslt3 = AxBaseBandTest(Dot11AxWave::dot11ax_0_VHT20M_276us_552us, "AC_VHT20MHz", 1300, false);
    CHECK(rslt3 == TM_PASS);
    TMResultM rslt4 = AxBaseBandTest(Dot11AxWave::dot11ax_7_HT40M_272us_544us, "AC_HT40MHz", 1400, false);
    CHECK(rslt4 == TM_PASS);
    TMResultM rslt5 = AxBaseBandTest(Dot11AxWave::dot11ax_9_VHT40M_276us_552us, "AC_VHT40MHz", 1500, false);
    CHECK(rslt5 == TM_PASS);
    TMResultM rslt6 = AxBaseBandTest(Dot11AxWave::dot11ax_9_VHT80M_276us_552us, "AC_VHT80MHz", 1600, false);
    CHECK(rslt6 == TM_PASS);
    TMResultM rslt7 = AxBaseBandTest(Dot11AxWave::dot11ax_9_VHT160M_276us_552us, "AC_VHT160_MHz", 1700, false);
    CHECK(rslt7 == TM_PASS);
    TMResultM rslt8 = AxBaseBandTest(Dot11AxWave::dot11ax_7_GHT20M_300us_600us, "AC_GHT20MHz", 1800, false);
    CHECK(rslt8 == TM_PASS);
    TMResultM rslt9 = AxBaseBandTest(Dot11AxWave::dot11ax_7_GHT40M_300us_600us, "AC_GHT40MHz", 1900, false);
    CHECK(rslt9 == TM_PASS);
    // std::cout << "End   of TEST(Dot11_AX_LEG)" << std::endl;
}

TEST(Dot11_AC)
{
    if (DoLTEOnly)
        return;
    std::cout << std::endl << "Begin of TEST(Dot11_AC)" << std::endl;
    EV_CURTP -> SetMajorId(10000000);
    TMResultM rslt1 = AcBaseBandTest(Dot11AcWave::dot11ac_6_LEG20M_272us_544us, "AC_LEG20MHz", 100);
    CHECK(rslt1 == TM_PASS);
    TMResultM rslt2 = AcBaseBandTest(Dot11AcWave::dot11ac_0_HT20M_272us_276us, "AC_HT20MHz", 200);
    CHECK(rslt2 == TM_PASS);
    TMResultM rslt3 = AcBaseBandTest(Dot11AcWave::dot11ac_0_VHT20M_276us_552us, "AC_VHT20MHz", 300);
    CHECK(rslt3 == TM_PASS);
    TMResultM rslt4 = AcBaseBandTest(Dot11AcWave::dot11ac_7_HT40M_272us_544us, "AC_HT40MHz", 400);
    CHECK(rslt4 == TM_PASS);
    TMResultM rslt5 = AcBaseBandTest(Dot11AcWave::dot11ac_9_VHT40M_276us_552us, "AC_VHT40MHz", 500);
    CHECK(rslt5 == TM_PASS);
    TMResultM rslt6 = AcBaseBandTest(Dot11AcWave::dot11ac_9_VHT80M_276us_552us, "AC_VHT80MHz", 600);
    CHECK(rslt6 == TM_PASS);
    TMResultM rslt7 = AcBaseBandTest(Dot11AcWave::dot11ac_9_VHT160M_276us_552us, "AC_VHT160_MHz", 700);
    CHECK(rslt7 == TM_PASS);
    TMResultM rslt8 = AcBaseBandTest(Dot11AcWave::dot11ac_7_GHT20M_300us_600us, "AC_GHT20MHz", 800);
    CHECK(rslt8 == TM_PASS);
    TMResultM rslt9 = AcBaseBandTest(Dot11AcWave::dot11ac_7_GHT40M_300us_600us, "AC_GHT40MHz", 900);
    CHECK(rslt9 == TM_PASS);
    // std::cout << "End   of TEST(Dot11_AC)" << std::endl;
}

// ***************************************************************************** 
#include <Demod_Test_NR5G.cpp>

TEST(Test_NR5G)
{
    
    std::cout << std::endl << "Begin of TEST(Test_NR5G)" << std::endl;
    //    TMResultM NR5GEvmTest(WaveformsNr5g waveNameEnum, FloatS minEvm, FloatS maxEvm, IntS timeDelay, BoolS dcOffset, BoolS useConfigFromWave, BoolS enablePlot)

    // 100 MHz waveform, loads the parameters of the waveform using: ConfigureFromWaveform() 
    // plot is enabled <----  timing is off due to plotting
    // std::cout << std::endl << "Plotting is enabled for the next test on waveform 0, timing will be off." << std::endl;
    TMResultM rslt1 = NR5GEvmTest(NR5GTDD_100_CP256, 0.55, 0.56, 0, false, true, true);
    CHECK(rslt1 == TM_PASS);
    
//    std::cout<< "Test_NR5G after rslt1 ! " <<std::endl;
    
    // 100 MHz waveform with precompute
    TMResultM rslt2 = NR5GEvmTestPc(NR5GTDD_100_CP256, 0.55, 0.56, 0, false);
    CHECK(rslt2 == TM_PASS);
    
//    std::cout<< "Test_NR5G after rslt2 ! " <<std::endl;
    
    // Testing at the maximum delay, where the synchronization still works. After the delay of 8618 samples, the EVM goes bad. 
    // You have to increment the delay in odd values, so not to swap the I and Q samples. 
    TMResultM rslt3 = NR5GEvmTest(NR5G_SRESS_TB, 0.55, 0.559, 8618, false, false, false);
    CHECK(rslt3 == TM_PASS);
    
//    std::cout<< "Test_NR5G after rslt3 ! " <<std::endl;
    
    // 100 MHz waveform with DCOffsetOn 
    TMResultM rslt4 = NR5GEvmTest(NR5GTDD_100_CP256, 0.55, 0.56, 0, true, false, false);
    CHECK(rslt4 == TM_PASS);
    
//    std::cout<< "Test_NR5G after rslt4 ! " <<std::endl;
    
    // std::cout<< "\n FYI : The next test will print ERROR messages !  " <<std::endl;
    // Stress test : prints out the error when the waveform is delayed enough not to find the sync for the TRIGGERED BURST mode. Other modes work with the same delay. 
    TMResultM rslt5 = NR5GEvmTest_Error(0, 20, 3000, false);
    CHECK(rslt5 == TM_PASS);
    
//    std::cout<< "Test_NR5G after rslt5 ! " <<std::endl;
    
    // 20 MHz waveform, 64QAM, 25RB to the right
    TMResultM rslt6 = NR5GEvmTest(NR5G_RIGHT, 0.7, 0.79, 0, false, false, false);
    CHECK(rslt6 == TM_PASS);
    
//    std::cout<< "Test_NR5G after rslt6 ! " <<std::endl;
    
    // 100 MHz waveform, QPSK, 21RB to the left 
    TMResultM rslt7 = NR5GEvmTest(NR5G_LEFT, 0.29, 0.38, 0, false, false, false);
    CHECK(rslt7 == TM_PASS);
    
//    std::cout<< "Test_NR5G after rslt7 ! " <<std::endl;
    
    // std::cout<< "============> Nr5gCalc Tests <============" << std::endl;
    
    TMResultM rslt8 = NR5GEvmTestBckgrndCalc3x(
                NR5GTDD_100_CP256, 0.0020, 0.0056,  //WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                NR5G_RIGHT, 0.170,  0.185,  //WaveformsNr5g waveNameEnum2, FloatS minEvm2, FloatS maxEvm2,
                NR5G_LEFT,  0.01, 0.02,  //WaveformsNr5g waveNameEnum3, FloatS minEvm3, FloatS maxEvm3,
                0,                              // IntS timeDelay, 
                false,                          // BoolS dcOffset,
                0,                              // BoolS demodSyncMode, 
                true,                           // BoolS useConfigFromWave, 
                false,                          // BoolS enablePlot,
                false,                          // BoolS enableConstellationRes,
                false);                         // BoolS enableSaveTimeDomainRes);
    CHECK(rslt8 == TM_PASS);
    
//    std::cout<< "Test_NR5G after rslt8 ! " <<std::endl;
    
    TMResultM rslt9 = NR5GEvmTestBckgrndCalc( 
                NR5GTDD_100_CP256, 0.55, 0.56,  //WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                0,                                  //IntS timeDelay, 
                true, -180, 0,                  // BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                false,                               // BoolS useConfigFromWave, 
                0,                                  // IntS  demodSyncMode,
                false,                              // BoolS enablePlot,
                true,                               // BoolS enableConstellationRes,
                true,                               // BoolS enableEvmRes,
                true);                              // BoolS enableSaveTimeDomainRes)
    CHECK(rslt9 == TM_PASS);
    
//    std::cout<< "Test_NR5G after rslt1 ! " <<std::endl;
    
    TMResultM rslt10 = NR5GEvmTestBckgrndCalc( 
                NR5GTDD_100_CP256, 0.55, 0.56,  //WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                0,                                  //IntS timeDelay, 
                true, -180, 0,                   // BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                true,                               // BoolS useConfigFromWave, 
                1,                                  // IntS  demodSyncMode,
                false,                              // BoolS enablePlot,
                true,                               // BoolS enableConstellationRes,
                true,                               // BoolS enableEvmRes,
                true);                              // BoolS enableSaveTimeDomainRes)
    CHECK(rslt10 == TM_PASS);
     
    TMResultM rslt11 = NR5GEvmTestBckgrndCalc( 
                NR5GTDD_100_CP256, 0.55, 0.56,  //WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                0,                                  //IntS timeDelay, 
                true, -180, 0,                   // BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                true,                               // BoolS useConfigFromWave, 
                2,                                  // IntS  demodSyncMode,
                false,                              // BoolS enablePlot,
                true,                               // BoolS enableConstellationRes,
                true,                               // BoolS enableEvmRes,
                true);                              // BoolS enableSaveTimeDomainRes)
    CHECK(rslt11 == TM_PASS);
 
 
    TMResultM rslt12 = NR5GEvmTestBckgrndCalc( 
                NR5GTDD_100_CP256, 0.55, 0.56,  //WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                0,                                  //IntS timeDelay, 
                true, -180, 0,                   // BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                true,                               // BoolS useConfigFromWave, 
                0,                                  // IntS  demodSyncMode,
                false,                              // BoolS enablePlot,
                true,                               // BoolS enableConstellationRes,
                true,                               // BoolS enableEvmRes,
                true);                              // BoolS enableSaveTimeDomainRes)
    CHECK(rslt12 == TM_PASS);
 
    // std::cout<<"====== Nr5GCalc tests using precompute !"<<std::endl;
    TMResultM rslt13 = NR5GEvmTestBckgrndCalc( 
                NR5GTDD_100_CP256, 0.55, 0.56,  //WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                0,                                  //IntS timeDelay, 
                true, -180, 0,                   // BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                true,                               // BoolS useConfigFromWave, 
                0,                                  // IntS  demodSyncMode,
                false,                              // BoolS enablePlot,
                true,                               // BoolS enableConstellationRes,
                true,                               // BoolS enableEvmRes,
                true);                              // BoolS enableSaveTimeDomainRes)
    CHECK(rslt13 == TM_PASS);
#if 0
    // std::cout<<"====== Nr5GCalc Negative test for ClearCalcsResults !"<<std::endl;
    TMResultM rslt14 = NR5GEvmTestBckgrndCalcNeg( 
                NR5GTDD_100_CP256, 0.55, 0.56,  //WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                0,                                  //IntS timeDelay, 
                true, -180, 0,                   // BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                true,                               // BoolS useConfigFromWave, 
                0,                                  // IntS  demodSyncMode,
                false,                              // BoolS enablePlot,
                true,                               // BoolS enableConstellationRes,
                true,                               // BoolS enableEvmRes,
                true,                               // BoolS enableSaveTimeDomainRes
                true);                              // BoolS enableNegTestClearCalcsResults)
    CHECK(rslt14 == TM_PASS);
#endif
    
    // std::cout<< "====== Nr5GCalc Normal Demodulator vs Background Demodulator + downsampler:USED ====== " <<std::endl;
    // comparison test OLD vs NEW demod 
    TMResultM rslt15 = NR5GOldVsBckgrndCalc(
                NR5GTDD_100_CP256, 0.715, 0.735, 0.729635,  //WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                0,                              //IntS timeDelay, 
                false, -180, 0,                 //BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                true,                           //BoolS useConfigFromWave, 
                0,                              //IntS  demodSyncMode,
                false,                          //BoolS enablePlot,
                false,                          //BoolS enableConstellationRes,
                true,                           //BoolS enableEvmRes,
                false,                          //BoolS enableSaveTimeDomainRes,
                true);                          //BoolS useDownsampler);
    CHECK(rslt15 == TM_PASS);
    
    // unit test that will test for a waveform with 2 slots ! ! ! 
    TMResultM rslt16 = NR5GOldVsBckgrndCalc(
                NR5GTDD_50_CP256, 0.719, 0.729, 0.724227,  //WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                0,                              //IntS timeDelay, 
                false, -180, 0,                 //BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                true,                           //BoolS useConfigFromWave, 
                0,                              //IntS  demodSyncMode,
                false,                          //BoolS enablePlot,
                false,                          //BoolS enableConstellationRes,
                true,                           //BoolS enableEvmRes,
                false,                          //BoolS enableSaveTimeDomainRes,
                true);                          //BoolS useDownsampler);
    CHECK(rslt16 == TM_PASS);
    // std::cout << "End   of TEST(Test_NR5G)" << std::endl;

    std::cout << std::endl << "Begin of TEST(Demod_NR5G_Background_ACLR)" << std::endl;
    
    // EVM and ACLR results enabled together
    TMResultM rslt17 = NR5G_ACLR_TestWithNewObjects(
                 NR5GTDD_80_CP256, 0, 100,      // WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                 0,                             // IntS timeDelay, 
                 false, 0, 100,                 // BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                 -45.5106, -50.2973, -41.3656,     // FloatM AclrUtra1, FloatM AclrUtra2, FloatM EUtra, 
                 -46.2048, -50.6638, -41.7004,             //FloatM aclrOffsetU1, FloatM aclrOffsetU2, FloatM aclrOffsetEU,
                 0.05,
                 true,                          // BoolS enableEVM,
                 true,                          // BoolS enableACLR, 
                 false);                        // BoolS enableDebug)
                 
    CHECK(rslt17 == TM_PASS);
    // ONLY ACLR results enabled
    TMResultM rslt18 = NR5G_ACLR_TestWithNewObjects(
                 NR5GTDD_80_CP256, 990, 1000,      // WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                 0,                             // IntS timeDelay, 
                 false, 0, 100,                 // BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                 -45.5106, -50.2973, -41.3656,     // FloatM AclrUtra1, FloatM AclrUtra2, FloatM EUtra, 
                 -46.2048, -50.6638, -41.7004,             //FloatM aclrOffsetU1, FloatM aclrOffsetU2, FloatM aclrOffsetEU,
                 0.05,                          // FloatS aclrErrOffSet,
                 false,                          // BoolS enableEVM,
                 true,                          // BoolS enableACLR, 
                 false);                        // BoolS enableDebug)
                 
    CHECK(rslt18 == TM_PASS);
    
    TMResultM rslt19 = NR5G_TestResampler(
                 NR5GTDD_50_CP256, 0.00166338, 0.00186338,    //0.724227,
                 0,                                 //IntS timeDelay, 
                 false, 0, 100,                     //BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                 -45.5106, -50.2973, -41.3656,      //FloatM AclrUtra1L, FloatM AclrUtra2L, FloatM EUtraL, 
                 -45.5106, -50.2973, -41.3656,      //FloatM AclrUtra1U, FloatM AclrUtra2U, FloatM EUtraU,
                 0.05,                              //FloatS aclrErrOffSet,
                 true,                              // BoolS  enableEVM,
                 false,                             // BoolS  enableACLR,
                 1,                                 // IntS   resamplerMode, 
                 false);                             // BoolS  enableDebug)
    CHECK(rslt19 == TM_PASS);  
    
    
    // test new waveform BW = 35MHz
    TMResultM rslt20 = NR5G_ACLR_TestWithNewObjects(
                 NR5GTDD_35_CP64, 0, 5e-13,      // WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                 0,                             // IntS timeDelay, 
                 false, 0, 100,                 // BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                 -999, -999, -999,     // FloatM AclrUtra1, FloatM AclrUtra2, FloatM EUtra, 
                 -999, -999, -999,             //FloatM aclrOffsetU1, FloatM aclrOffsetU2, FloatM aclrOffsetEU,
                 0.05,
                 true,                          // BoolS enableEVM,
                 false,                          // BoolS enableACLR, 
                 false);                        // BoolS enableDebug)
                 
    CHECK(rslt20 == TM_PASS);
 
    // test new waveform BW = 45MHz
    TMResultM rslt21 = NR5G_ACLR_TestWithNewObjects(
                 NR5GTDD_45_CP16, 0, 7.4435e-12,      // WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                 0,                             // IntS timeDelay, 
                 false, 0, 100,                 // BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                 -43.8381, -49.1013, -40.4552,     // FloatM AclrUtra1, FloatM AclrUtra2, FloatM EUtra, 
                 -43.8305, -48.8334, -40.3072,             //FloatM aclrOffsetU1, FloatM aclrOffsetU2, FloatM aclrOffsetEU,
                 0.05,
                 true,                          // BoolS enableEVM,
                 true,                          // BoolS enableACLR, 
                 false);                        // BoolS enableDebug)
                  
    // test new waveform BW = 70MHz
    TMResultM rslt22 = NR5G_ACLR_TestWithNewObjects(
                 NR5GTDD_70_QPSK, 0, 5.13671e-12,      // WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                 0,                             // IntS timeDelay, 
                 false, 0, 100,                 // BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                 -46.2728, -50.5532, -42.0323,     // FloatM AclrUtra1, FloatM AclrUtra2, FloatM EUtra, 
                 -48.8187, -53.0514, -44.0138,             //FloatM aclrOffsetU1, FloatM aclrOffsetU2, FloatM aclrOffsetEU,
                 0.05,
                 true,                          // BoolS enableEVM,
                 true,                          // BoolS enableACLR, 
                 false);                        // BoolS enableDebug)
                 
    CHECK(rslt22 == TM_PASS);

    // TestResampler, multiple calcs that reuse a waveform and use a different sample rate. 
    TMResultM rslt23 = NR5G_TestResamplerV2(
                 NR5GTDD_50_CP256, 0.00166338, 0.00186338,    //0.724227,
                 0,                                 //IntS timeDelay, 
                 false, 0, 100,                     //BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                 -45.5106, -50.2973, -41.3656,      //FloatM AclrUtra1L, FloatM AclrUtra2L, FloatM EUtraL, 
                 -45.5106, -50.2973, -41.3656,      //FloatM AclrUtra1U, FloatM AclrUtra2U, FloatM EUtraU,
                 0.05,                              //FloatS aclrErrOffSet,
                 true,                              // BoolS  enableEVM,
                 1,                                 // IntS   resamplerMode, 
                 false);                             // BoolS  enableDebug)
    CHECK(rslt23 == TM_PASS);
 
    TMResultM rslt24 = NR5GEvmTest(NR5GTDD_100_CP1024, 0.642488, 0.742488, 0, false, false, false);
    CHECK(rslt24 == TM_PASS);

    TMResultM rslt25 = NR5GEvmTest(NR5GTDD_20_CP1024, 0.643787, 0.743787, 0, false, false, false);
    CHECK(rslt25 == TM_PASS);

        // Test 1024QAM waveform with BW = 100MHz
    TMResultM rslt26 = NR5G_ACLR_TestWithNewObjects( // Used for ACLR testing only
                 NR5GTDD_100_CP1024, 0,9999,      // WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                 0,                             // IntS timeDelay, 
                 false, 0, 100,                 // BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                 -48.2826, -52.5554, -43.5347,     // FloatM AclrUtra1, FloatM AclrUtra2, FloatM EUtra, 
                 -46.8899, -51.3458, -42.521,             //FloatM aclrOffsetU1, FloatM aclrOffsetU2, FloatM aclrOffsetEU,                
                 0.05,
                 false,                          // BoolS enableEVM,
                 true,                          // BoolS enableACLR, 
                 false);                        // BoolS enableDebug)


    CHECK(rslt26 == TM_PASS);       
    // Test 1024QAM waveform with BW = 20MHz
    TMResultM rslt27 = NR5G_ACLR_TestWithNewObjects( // Used for ACLR testing only
                 NR5GTDD_20_CP1024, 0, 9999,      // WaveformsNr5g waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,
                 0,                             // IntS timeDelay, 
                 false, 0, 100,                 // BoolS dcOffset, FloatS minIQOffset, FloatS maxIQOffset, 
                 -40.5414, -46.1125, -37.8072,     // FloatM AclrUtra1, FloatM AclrUtra2, FloatM EUtra, 
                 -40.3578, -45.856, -37.6022,              //FloatM aclrOffsetU1, FloatM aclrOffsetU2, FloatM aclrOffsetEU,
                 0.05,
                 false,                          // BoolS enableEVM,
                 true,                          // BoolS enableACLR, 
                 false);                        // BoolS enableDebug)
                 
    CHECK(rslt27 == TM_PASS);      
    // SPR 193566: NR5G function that tests ACLR / EVM measurements and negative test for catching errors in configuration.
    
    // AclrEnable->true, EvmResultsEnable->false, DemodEnable->false, DemodLoadReferenceEnable->false 
    // #1 ACLR results can be retrieved WITHOUT calling DemodLoadReferenceData (test coverage for SPR 193566)
    TMResultM rslt28 = NR5G_ACLR_EVM(false, true, false, false, false, false, 0, 0, false, 0, 0, -45.5106, -50.2973, -41.3656,
                                                                        -46.2048, -50.6638, -41.7004, 0.05, 0, 0, "NR5G_ACLR_EVM_calc1");
    CHECK(rslt28 == TM_PASS);

    // AclrEnable->true, EvmResultsEnable->false, DemodEnable->false, DemodLoadReferenceEnable->true 
    // #2 ACLR results can be retrieved WHEN calling DemodLoadReferenceData, (test coverage for SPR 193566)
    TMResultM rslt29 = NR5G_ACLR_EVM(false, true, false, false, true, false, 0, 0, false, 0, 0, -45.5106, -50.2973, -41.3656,
                                                                        -46.2048, -50.6638, -41.7004, 0.05,0,0, "NR5G_ACLR_EVM_calc2");
    CHECK(rslt29 == TM_PASS);

    // #3 Negative Test: AclrEnable->true, EvmResultsEnable->true, DemodEnable->false, DemodLoadReferenceEnable->false (test coverage for SPR 193566)
    // Error Note: DemodEnable is disabled. When measuring EVM and/or constellation, DemodEnable must be true!
    TMResultM rslt30 = NR5G_ACLR_EVM(true, true, true, false, false, false,0,0, false,0,0,0,0,0,0,0,0,0,0,0, "NR5G_ACLR_EVM_calc3");
    CHECK(rslt30 == TM_PASS);

    // #4 Negative Test: AclrEnable->true, EvmResultsEnable->false, DemodEnable->true, DemodLoadReferenceEnable->false (test coverage for SPR 193566)
    // Error Note: Invalid reference sample rate. Reference sample rate should be greater than 0! Use DemodLoadReferenceData() to update reference sample rate.
    TMResultM rslt31 = NR5G_ACLR_EVM(true, true, false, true, false, false, 0, 0, false, 0, 0,-45.5106, -50.2973, -41.3656,
                                                                        -46.2048, -50.6638, -41.7004, 0.05, 0,0, "NR5G_ACLR_EVM_calc4");
    CHECK(rslt31 == TM_PASS);

    // AclrEnable->false, EvmResultsEnable->true, DemodEnable->true, DemodLoadReferenceEnable->true   
    // #5 EVM results can be retrieved WITHOUT enabling ACLR (test coverage for SPR 193566)
    TMResultM rslt32 = NR5G_ACLR_EVM(false, false, true, true, true, false, 0, 0, false, 0, 0, 0, 0, 0, 0, 0, 0, 0.05, 0, 3.15956e-14, "NR5G_ACLR_EVM_calc5");
    CHECK(rslt32 == TM_PASS);

    // #6 Negative Test: AclrEnable->false, EvmResultsEnable->true, DemodEnable->true, DemodLoadReferenceEnable->false (test coverage for SPR 193566)
    // Error Note: Invalid reference sample rate. Reference sample rate should be greater than 0! Use DemodLoadReferenceData() to update reference sample rate.
    TMResultM rslt33 = NR5G_ACLR_EVM(true, false, true, true, false, false, 0, 0, false, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "NR5G_ACLR_EVM_calc6");
    CHECK(rslt33 == TM_PASS);

    // #7 Negative Test: AclrEnable->false, EvmResultsEnable->false, DemodEnable->false, DemodLoadReferenceEnable->true (test coverage for SPR 193566)
    // Error Note: DemodEnable is disabled. When measuring EVM and/or constellation, DemodEnable must be true!
    TMResultM rslt34 = NR5G_ACLR_EVM(true, false, false, false, true, false, 0, 0, false, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "NR5G_ACLR_EVM_calc7");
    CHECK(rslt34 == TM_PASS);

    // #8 Negative Test: AclrEnable->true, EvmResultsEnable->true, DemodEnable->false, DemodLoadReferenceEnable->true (test coverage for SPR 193566)
    // Error Note: DemodEnable is disabled. When measuring EVM and/or constellation, DemodEnable must be true!
    TMResultM rslt35 = NR5G_ACLR_EVM(true, true, true, false, true, false, 0, 0, false, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "NR5G_ACLR_EVM_calc8");
    CHECK(rslt35 == TM_PASS);

    // AclrEnable->true, EvmResultsEnable->true, DemodEnable->true, DemodLoadReferenceEnable->true   
    // #9 ACLR and EVM results can be retreived when configured properly (test coverage for SPR 193566)
    TMResultM rslt36 = NR5G_ACLR_EVM(false, true, true, true, true, false, 0, 0, false, 0, 0, -45.5106, -50.2973, -41.3656,
                                                                        -46.2048, -50.6638, -41.7004, 0.05, 0, 3.15956e-14, "NR5G_ACLR_EVM_calc9");
    CHECK(rslt36 == TM_PASS);

    // #10 Negative Test: AclrEnable->true, EvmResultsEnable->true, DemodEnable->true, DemodLoadReferenceEnable->false  (test coverage for SPR 193566)
    // Error Note: Invalid reference sample rate. Reference sample rate should be greater than 0! Use DemodLoadReferenceData() to update reference sample rate.
    TMResultM rslt37 = NR5G_ACLR_EVM(true, true, true, true, false, false, 0, 0, false, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "NR5G_ACLR_EVM_calc10");
    CHECK(rslt37 == TM_PASS);

    // #11 Negative Test: AclrEnable->false, EvmResultsEnable->true, DemodEnable->false, DemodLoadReferenceEnable->true (test coverage for SPR 193566)
    // Error Note: DemodEnable is disabled. When measuring EVM and/or constellation, DemodEnable must be true!
    TMResultM rslt38 = NR5G_ACLR_EVM(true, false, true, false, true, false, 0, 0, false, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "NR5G_ACLR_EVM_calc11");
    CHECK(rslt38 == TM_PASS);

    // #12 Negative Test: AclrEnable->false, EvmResultsEnable->false, DemodEnable->true, DemodLoadReferenceEnable->true (test coverage for SPR 193566)
    // Error Note: Demodulator runs normally, but the results are still retrieved and returns 999.99.
    TMResultM rslt39 = NR5G_ACLR_EVM(true, false, false, true, true, false, 0, 0, false, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "NR5G_ACLR_EVM_calc12");
    CHECK(rslt39 == TM_PASS); // TODO Test all the other evm calls, 

    // AclrEnable->true, EvmResultsEnable->false, DemodEnable->true, DemodLoadReferenceEnable->true   
    // #13 ACLR can be retrieved if GetEvmDataResults() (test coverage for SPR 193566)
    TMResultM rslt40 = NR5G_ACLR_EVM(false, true, false, true, true, false, 0, 0, false, 0, 0, -45.5106, -50.2973, -41.3656,
                                                                        -46.2048, -50.6638, -41.7004, 0.05, 0, 0, "NR5G_ACLR_EVM_calc13");
    CHECK(rslt40 == TM_PASS);

    // #14 Negative Test: AclrElnable->fase, EvmResultsEnable->true, DemodEnable->false, DemodLoadReferenceEnable->false (test coverage for SPR 193566)
    // Error Note: DemodEnable is disabled. When measuring EVM and/or constellation, DemodEnable must be true!
    TMResultM rslt41 = NR5G_ACLR_EVM(true, false, true, false, false, false, 0, 0, false, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "NR5G_ACLR_EVM_calc14");
    CHECK(rslt41 == TM_PASS);

    // #15 Negative Test: AclrEnable->false, EvmResultsEnable->false, DemodEnable->true, DemodLoadReferenceEnable->false (test coverage for SPR 193566)
    // Error Note: Invalid reference sample rate. Reference sample rate should be greater than 0! Use DemodLoadReferenceData() to update reference sample rate.
    TMResultM rslt42 = NR5G_ACLR_EVM(true, false, false, true, false, false, 0, 0, false, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "NR5G_ACLR_EVM_calc15");
    CHECK(rslt42 == TM_PASS);

    // #16 Negative Test: AclrEnable->false, EvmResultsEnable->false, DemodEnable->false, DemodLoadReferenceEnable->false (test coverage for SPR 193566)
    // Error Note: DemodEnable is disabled. When measuring EVM and/or constellation, DemodEnable must be true!
    TMResultM rslt43 = NR5G_ACLR_EVM(true, false, false, false, false, false, 0, 0, false, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "NR5G_ACLR_EVM_calc16");
    CHECK(rslt43 == TM_PASS);

    // #17 Testing that Time Domain array can be retrieved when Demod is disabled (test coverage for SPR 193566)
    // AclrEnable->false, EvmResultsEnable->false, DemodEnable->false, DemodLoadReferenceEnable->false 
    TMResultM rslt44 = NR5G_ACLR_EVM(false, false, false, false, false, true, 3e8, 4e8, false, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "NR5G_ACLR_EVM_calc17");
    CHECK(rslt44 == TM_PASS);

    // #18 Negative Test: Testing that calling constellation array fails when Demod is disabled (test coverage for SPR 193566)
    // Error Note: DemodEnable is disabled. When measuring EVM and/or constellation, DemodEnable must be true!
    TMResultM rslt45 = NR5G_ACLR_EVM(true, false, false, false, false, false, 0, 0, true, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "NR5G_ACLR_EVM_calc18");
    CHECK(rslt45 == TM_PASS);    

    // #19 Testing that ACLR and constellation can be retrieved (test coverage for SPR 193566)
    // AclrEnable->true, EvmResultsEnable->false, DemodEnable->true, DemodLoadReferenceEnable->true     
    TMResultM rslt46 = NR5G_ACLR_EVM(false, true, false, true, true, false, 0, 0, true, 10, 100, -45.5106, -50.2973, -41.3656,
                                                                        -46.2048, -50.6638, -41.7004, 0.05, 0, 0, "NR5G_ACLR_EVM_calc19");
    CHECK(rslt46 == TM_PASS);

}

 
// ***************************************************************************** 
#include <Demod_Test_WCDMA.cpp>

TEST(Test_WCDMA)
{
    if (DoLTEOnly)
        return;
    std::cout << std::endl << "Begin of TEST(Test_WCDMA)" << std::endl;
    EV_CURTP -> SetMajorId(7000000);
    TMResultM rslt1 = TestWCDMA(WCDMAWAVE(WcdmaWave::WCDMA_TC3_1SLOT_4xOsr), 3000);
    CHECK(rslt1 == TM_PASS);
    // std::cout << "End   of TEST(Test_WCDMA)" << std::endl;
}

// ***************************************************************************** 
#include <Demod_Test_Zigbee.cpp>

TEST(Test_Zigbee)
{
    if (DoLTEOnly)
        return;
    std::cout << std::endl << "Begin of TEST(Test_Zigbee)" << std::endl;
    EV_CURTP -> SetMajorId(3000000);
    TMResultM rslt1 = TestZigbee(ZIGBEEWAVE(ZigbeeWave::ZigBeeOqpsk_16MFS_8192samp), 4000);
    CHECK(rslt1 == TM_PASS);
    TMResultM rslt2 = TestZigbee(ZIGBEEWAVE(ZigbeeWave::ZigBeeOqpsk_16MFS_8192samp_burstDC50), 4100);
    CHECK(rslt2 == TM_PASS);
    // std::cout << "End   of TEST(Test_Zigbee)" << std::endl;
}

// ***************************************************************************** 


#include <Demod_Test_Edge.cpp>

TEST(Test_GSM)
{

    std::cout<< std::endl << "Begin of TEST(Test_GSM)" << std::endl;
    TMResultM result = TestGSM();
    CHECK(result == TM_PASS);

}

// ***************************************************************************** 

TEST(Test_Edge)
{
    if (DoLTEOnly)
        return;
    std::cout << std::endl << "Begin of TEST(Test_Edge)" << std::endl;
    EV_CURTP -> SetMajorId(4000000);
    TMResultM rslt1 = TestEDGE(EdgeWave::EDGE_156Symbols_OSR32_etsiFilter_pwrmask_slot0, 5000);
    CHECK(rslt1 == TM_PASS);
    // std::cout << "End   of TEST(Test_Edge)" << std::endl;
}

// ***************************************************************************** 
#include <Demod_Test_Bluetooth.cpp>

TEST(Test_Bluetooth)
{
    if (DoLTEOnly)
        return;
    std::cout << std::endl << "Begin of TEST(Test_Bluetooth)" << std::endl;
    EV_CURTP -> SetMajorId(16000000);
    TMResultM rslt1 = TestBluetooth(BTWave::BTLE_PDU0x0F_1slot_32xOSRSrc, 6000);
    CHECK(rslt1 == TM_PASS);
    TMResultM rslt2 = TestBluetooth(BTWave::BTLE_PDU0xAA_1slot_32xOSRSrc, 6100);
    CHECK(rslt2 == TM_PASS);
    TMResultM rslt3 = TestBluetooth(BTWave::BTLE_0F_cmplxBluetoothLeCapture20dB, 6200);
    CHECK(rslt3 == TM_PASS);
    TMResultM rslt4 = TestBluetooth(BTWave::BTLE_AA_cmplxBluetoothLeCapture20dB, 6300);
    CHECK(rslt4 == TM_PASS);
    // std::cout << "End   of TEST(Test_Bluetooth)" << std::endl;
}

// ***************************************************************************** 
#include <Demod_Test_Lte.cpp>

double xxGetTime()
{
    struct timeval value;
    double Ret = 0.0;
    if (gettimeofday(&value, NULL) == 0) 
        Ret = ((double) value.tv_sec + ((double) value.tv_usec * 1e-6));
    return Ret;
}


TEST(Test_LTE_Siteless)
{
    std::cout << std::endl << "Begin of TEST(Test_LTE_Siteless)" << std::endl;

    TMResultM rslt1 =LteSitelessTest();
    CHECK(rslt1 == TM_PASS);

    // std::cout << "End   of TEST(Test_LTE_Siteless)" << std::endl;

}

TEST(Test_LTE)
{
    std::cout << std::endl << "Begin of TEST(Test_LTE)" << std::endl;
    EV_CURTP -> SetMajorId(6000000);
// Some of these test blocks below are commented out because they currently take way too much time to execute in an SUT.
// int rowNum = 1; double t1, t2;
// t1 = xxGetTime();
    TMResultM rslt1 = LteBaseBandTest(LteWave::lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_0_SF_1_FDD, "5MHz_CP_NCP_RB_1_RBOffset_0_SF_1_FDD", false);
    CHECK(rslt1 == TM_PASS); 
    TMResultM rslt2 = LteCorruptionTest(LteWave::lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_0_SF_1_FDD, "Ctest");
    CHECK(rslt2 == TM_PASS); 
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
    TMResultM rslt3 = LteBaseBandTest(LteWave::lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD, "5MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD", false);
    CHECK(rslt3 == TM_PASS); 
    TMResultM rslt4 = LteCorruptionTest(LteWave::lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD, "Ctest");
    CHECK(rslt4 == TM_PASS); 
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
    TMResultM rslt5 = LteBaseBandTest(LteWave::lteUplink_bw_5MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD, "5MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD", false);
    CHECK(rslt5 == TM_PASS); 
    TMResultM rslt6 = LteCorruptionTest(LteWave::lteUplink_bw_5MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD, "Ctest");
    CHECK(rslt6 == TM_PASS); 
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
    TMResultM rslt7 = LteBaseBandTest(LteWave::lteUplink_bw_5MHz_CP_NCP_RB_8_RBOffset_17_SF_1_FDD, "5MHz_CP_NCP_RB_8_RBOffset_17_SF_1_FDD", false);
    CHECK(rslt7 == TM_PASS); 
    TMResultM rslt8 = LteCorruptionTest(LteWave::lteUplink_bw_5MHz_CP_NCP_RB_8_RBOffset_17_SF_1_FDD, "Ctest");
    CHECK(rslt8 == TM_PASS); 
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
//    TMResultM rslt9 = LteBaseBandTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_0_SF_4_TDD_UDC1, "10MHz_CP_NCP_RB_1_RBOffset_0_SF_4_TDD_UDC1", false);
//    CHECK(rslt9 == TM_PASS);
//    TMResultM rslt10 = LteCorruptionTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_0_SF_4_TDD_UDC1, "Ctest");
//    CHECK(rslt10 == TM_PASS);
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
    TMResultM rslt11 = LteBaseBandTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD, "10MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD", false);
    CHECK(rslt11 == TM_PASS); 
    TMResultM rslt12 = LteCorruptionTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD, "Ctest");
    CHECK(rslt12 == TM_PASS); 
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
//    TMResultM rslt13 = LteBaseBandTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_4_TDD, "10MHz_CP_NCP_RB_1_RBOffset_24_SF_4_TDD", false);
//    CHECK(rslt13 == TM_PASS);
//    TMResultM rslt14 = LteCorruptionTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_4_TDD, "Ctest");
//    CHECK(rslt14 == TM_PASS);
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
    TMResultM rslt15 = LteBaseBandTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_25_SF_1_FDD, "10MHz_CP_NCP_RB_1_RBOffset_25_SF_1_FDD", false);
    CHECK(rslt15 == TM_PASS); 
    TMResultM rslt16 = LteCorruptionTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_25_SF_1_FDD, "Ctest");
    CHECK(rslt16 == TM_PASS); 
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
//    TMResultM rslt17 = LteBaseBandTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_49_SF_4_TDD_UDC1, "10MHz_CP_NCP_RB_1_RBOffset_49_SF_4_TDD_UDC1", false);
//    CHECK(rslt17 == TM_PASS);
//    TMResultM rslt18 = LteCorruptionTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_49_SF_4_TDD_UDC1, "Ctest");
//    CHECK(rslt18 == TM_PASS);
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
    TMResultM rslt19 = LteBaseBandTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD, "10MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD", false);
    CHECK(rslt19 == TM_PASS); 
    TMResultM rslt20 = LteCorruptionTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD, "Ctest");
    CHECK(rslt20 == TM_PASS); 
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
    TMResultM rslt21 = LteBaseBandTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_42_SF_1_FDD, "10MHz_CP_NCP_RB_8_RBOffset_42_SF_1_FDD", false);
    CHECK(rslt21 == TM_PASS); 
    TMResultM rslt22 = LteCorruptionTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_42_SF_1_FDD, "Ctest");
    CHECK(rslt22 == TM_PASS); 
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
    TMResultM rslt23 = LteBaseBandTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_1_FDD, "10MHz_CP_NCP_RB_12_RBOffset_19_SF_1_FDD", false);
    CHECK(rslt23 == TM_PASS); 
    TMResultM rslt24 = LteCorruptionTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_1_FDD, "Ctest");
    CHECK(rslt24 == TM_PASS); 
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
//    TMResultM rslt25 = LteBaseBandTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_4_TDD, "10MHz_CP_NCP_RB_12_RBOffset_19_SF_4_TDD", false);
//    CHECK(rslt25 == TM_PASS);
//    TMResultM rslt26 = LteCorruptionTest(LteWave::lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_4_TDD, "Ctest");
//    CHECK(rslt26 == TM_PASS);
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
    TMResultM rslt27 = LteBaseBandTest(LteWave::LTE_1p4Mhz_UL_ECP_QPSK_FRB_2SLOT, "1p4Mhz_UL_ECP_QPSK_FRB_2SLOT", false);
    CHECK(rslt27 == TM_PASS); 
    TMResultM rslt28 = LteCorruptionTest(LteWave::LTE_1p4Mhz_UL_ECP_QPSK_FRB_2SLOT, "Ctest");
    CHECK(rslt28 == TM_PASS); 
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
    TMResultM rslt29 = LteBaseBandTest(LteWave::LTE_1p4Mhz_UL_ECP_QPSK_L1RB_2SLOT, "1p4Mhz_UL_ECP_QPSK_L1RB_2SLOT", false);
    CHECK(rslt29 == TM_PASS); 
    TMResultM rslt30 = LteCorruptionTest(LteWave::LTE_1p4Mhz_UL_ECP_QPSK_L1RB_2SLOT, "Ctest");
    CHECK(rslt30 == TM_PASS); 
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
    TMResultM rslt31 = LteBaseBandTest(LteWave::LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT, "1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT", false);
    CHECK(rslt31 == TM_PASS); 
    TMResultM rslt32 = LteCorruptionTest(LteWave::LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT, "Ctest");
    CHECK(rslt32 == TM_PASS); 
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
//    TMResultM rslt33 = LteBaseBandTest(LteWave::LTE_CA40MHz_2x20MHz_9p9MHzOffs_NCP_20Slot_qpsk_FDD_CC0Ref_HiSilicon, "CA40MHz_2x20MHz_9p9MHzOffs_NCP_20Slot_qpsk_FDD", false);
//    CHECK(rslt33 == TM_PASS);
//    TMResultM rslt34 = LteCorruptionTest(LteWave::LTE_CA40MHz_2x20MHz_9p9MHzOffs_NCP_20Slot_qpsk_FDD_CC0Ref_HiSilicon, "Ctest");
//    CHECK(rslt34 == TM_PASS);
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
    TMResultM rslt35 = LteBaseBandTest(LteWave::lte_fdd_15MHz_UL_NCP_75rb_2slot_122p88MHzSrc_23p04MHzMsr, "15MHz_UL_NCP_75rb_2slot_122p88MHzSrc_23p04MHzMsr", false);
    CHECK(rslt35 == TM_PASS); 
    TMResultM rslt36 = LteCorruptionTest(LteWave::lte_fdd_15MHz_UL_NCP_75rb_2slot_122p88MHzSrc_23p04MHzMsr, "Ctest");
    CHECK(rslt36 == TM_PASS); 
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
//    TMResultM rslt37 = LteBaseBandTest(LteWave::lteUplink_bw_15MHz_CP_NCP_RB_75_RBOffset_0_SF_4_TDD, "15MHz_CP_NCP_RB_75_RBOffset_0_SF_4_TDD", false);
//    CHECK(rslt37 == TM_PASS);
//    TMResultM rslt38 = LteCorruptionTest(LteWave::lteUplink_bw_15MHz_CP_NCP_RB_75_RBOffset_0_SF_4_TDD, "Ctest");
//    CHECK(rslt38 == TM_PASS);
// t2 = xxGetTime();
// fprintf(stdout, "Row numbers %2d - %2d took %fs\n", rowNum, rowNum+1, t2 - t1); rowNum += 2; t1 = xxGetTime();
    //onStop();
    
    TMResultM rslt37 = LteBaseBandBackgroundCalcsTest(LteWave::lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_0_SF_1_FDD, "lteUplink_bw_5MHz_CP_NCP_RB_1_RBOffset_0_SF_1_FDD", false);
    CHECK(rslt37 == TM_PASS);
    StringS capturePath1p4MHz = "./waveforms/rawData/Lte_Capture_1p4MHz.txt";
    TMResultM rslt38 = LteBaseBandBackgroundCalcsAclrTest(capturePath1p4MHz, LteWave::lteUplink_fdd_1p4MHz_rb6_rboff0_ncp_fs21p12MHz_ref21p12MHz, "lte-ul_fdd_1.4MHz_cell0_rb6_rboff0_seed1_ncp_filt-wide_fs21.12MHz_ref21.12MHz", false);
    CHECK(rslt38 == TM_PASS);
    StringS capturePath20MHz = "./waveforms/rawData/Lte_Capture_20MHz.txt"; 
    TMResultM rslt39 = LteBaseBandBackgroundCalcsAclrTest(capturePath20MHz, LteWave::lteUplink_fdd_20MHz_rb100_rboff0_ncp_fs59p52MHz_ref59p52MHz, "lte-ul_fdd_20MHz_cell0_rb100_rboff0_seed1_ncp_filt-wide_fs59.52MHz_ref59.52MHz", false);
    CHECK(rslt39 == TM_PASS);
    
    
    TMResultM rslt40 = LteEvmTestBckgrndCalc3x(
            LteWave::LTE_1p4Mhz_UL_ECP_QPSK_FRB_2SLOT, 1.2e-05, 1.4e-05,  //LTEWAVE waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,  
            LteWave::LTE_1p4Mhz_UL_ECP_QPSK_L1RB_2SLOT, 1.10e-05, 1.30e-05,  //LTEWAVE waveNameEnum2, FloatS minEvm2, FloatS maxEvm2, 
            LteWave::LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT, 1.0e-5, 1.2e-5,  //LTEWAVE waveNameEnum3, FloatS minEvm3, FloatS maxEvm3,    
            false,                          // BoolS dcOffset,
            0);                             // BoolS demodSyncMode 
                        
    CHECK(rslt40 == TM_PASS);
    
    /*
    TMResultM rslt40 = LteEvmTestBckgrndCalc3x(
            LteWave::lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_0_SF_1_FDD, 1.80e-05, 1.90e-05,  //LTEWAVE waveNameEnum1, FloatS minEvm1, FloatS maxEvm1,  
            LteWave::lteUplink_bw_10MHz_CP_NCP_RB_8_RBOffset_42_SF_1_FDD, 1.40e-05, 1.60e-05,  //LTEWAVE waveNameEnum2, FloatS minEvm2, FloatS maxEvm2, 
            LteWave::lteUplink_bw_10MHz_CP_NCP_RB_12_RBOffset_19_SF_1_FDD, 0.2, 0.3,  //LTEWAVE waveNameEnum3, FloatS minEvm3, FloatS maxEvm3,    
            false,                          // BoolS dcOffset,
            0);                             // BoolS demodSyncMode, 
                       
    CHECK(rslt40 == TM_PASS);
    */
    
    const StringS captureWaveformPath("./waveforms/rawData/ALTA_LTE1M4_UL_16QAM_6RB0_NCP_R337_stripped.txt");
    const StringS refWaveformPath("./waveforms/rawData/ALTA_LTE1M4_UL_16QAM_6RB0_NCP_R337_stripped.txt");
    TMResultM rslt41 = LteBaseBandBackgroundCalcCaptureTest(captureWaveformPath, refWaveformPath, 1.4e6, 1.92e6, 
                                        LTE_BANDWIDTH::LTE_BW_1p4MHZ, LTE_CP_TYPE::LTE_NCP, LTE_LINK_DIRECTION::LTE_UPLINK,
                                        LTE_FRAME_STRUCTURE::LTE_FRAME_FDD);
    CHECK(rslt41 == TM_PASS);
    
    /*
    const StringS noResampleCapturePath("./waveforms/rawData/Lte_Capture_Bw1p4MHz_CaptureFs11p52MHz.bin"); 
    const StringS resampleCapturePath("./waveforms/rawData/Lte_Capture_Bw1p4MHz_NCP_CaptureFs88p32MHz.bin");
    const FloatS  noResampleCaptureSampleRate(11.52MHz);
    const FloatS  resampleCaptureSampleRate(88.32MHz);
    const StringS refWvfPath("./waveforms/lte-ul_fdd_1.4MHz_cell0_rb6_rboff0_seed1_ncp_filt-wide_fs11.52MHz_ref11.52MHz.urf");
    */
    
    TMResultM rslt42 = LteBackgroundCalcsRefResamplerTest(LTE_BW_1p4MHZ, LTE_NCP, "./waveforms/rawData/Lte_Capture_Bw1p4MHz_NCP_CaptureFs11p52MHz.bin", "./waveforms/rawData/Lte_Capture_Bw1p4MHz_NCP_CaptureFs88p32MHz.bin", 
                        11.52e6, 88.32e6, "./waveforms/lte-ul_fdd_1.4MHz_cell0_rb6_rboff0_seed1_ncp_filt-wide_fs11.52MHz_ref11.52MHz.urf"); 
    CHECK(rslt42 == TM_PASS); // Bw 1.4MHz NCP
    TMResultM rslt43 = LteBackgroundCalcsRefResamplerTest(LTE_BW_3MHZ, LTE_NCP, "./waveforms/rawData/Lte_Capture_Bw3MHz_NCP_CaptureFs13p44MHz.bin", "./waveforms/rawData/Lte_Capture_Bw3MHz_NCP_CaptureFs88p32MHz.bin", 
                        13.44e6, 88.32e6, "./waveforms/lte-ul_fdd_3MHz_cell0_rb15_rboff0_seed1_ncp_filt-wide_fs13.44MHz_ref13.44MHz.urf"); 
    CHECK(rslt43 == TM_PASS); // Bw 3MHz NCP   
    TMResultM rslt44 = LteBackgroundCalcsRefResamplerTest(LTE_BW_5MHZ, LTE_NCP, "./waveforms/rawData/Lte_Capture_Bw5MHz_NCP_CaptureFs24p96MHz.bin", "./waveforms/rawData/Lte_Capture_Bw5MHz_NCP_CaptureFs88p32MHz.bin", 
                        24.96e6, 88.32e6, "./waveforms/lte-ul_fdd_5MHz_cell0_rb25_rboff0_seed1_ncp_filt-wide_fs24.96MHz_ref24.96MHz.urf"); 
    CHECK(rslt44 == TM_PASS); // Bw 5MHz NCP
    TMResultM rslt45 = LteBackgroundCalcsRefResamplerTest(LTE_BW_10MHZ, LTE_NCP, "./waveforms/rawData/Lte_Capture_Bw10MHz_NCP_CaptureFs30p72MHz.bin", "./waveforms/rawData/Lte_Capture_Bw10MHz_NCP_CaptureFs88p32MHz.bin", 
                        30.72e6, 88.32e6, "./waveforms/lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs30.72MHz_ref30.72MHz.urf"); 
    CHECK(rslt45 == TM_PASS); // Bw 10MHz NCP  
    TMResultM rslt46 = LteBackgroundCalcsRefResamplerTest(LTE_BW_15MHZ, LTE_NCP, "./waveforms/rawData/Lte_Capture_Bw15MHz_NCP_CaptureFs44p16MHz.bin", "./waveforms/rawData/Lte_Capture_Bw15MHz_NCP_CaptureFs88p32MHz.bin", 
                        44.16e6, 88.32e6, "./waveforms/lte-ul_fdd_15MHz_cell0_rb75_rboff0_seed1_ncp_filt-wide_fs44.16MHz_ref44.16MHz.urf"); 
    CHECK(rslt46 == TM_PASS); // Bw 15MHz NCP
    TMResultM rslt47 = LteBackgroundCalcsRefResamplerTest(LTE_BW_20MHZ, LTE_NCP, "./waveforms/rawData/Lte_Capture_Bw20MHz_NCP_CaptureFs59p52MHz.bin", "./waveforms/rawData/Lte_Capture_Bw20MHz_NCP_CaptureFs88p32MHz.bin", 
                        59.52e6, 88.32e6, "./waveforms/lte-ul_fdd_20MHz_cell0_rb100_rboff0_seed1_ncp_filt-wide_fs59.52MHz_ref59.52MHz.urf"); 
    CHECK(rslt47 == TM_PASS); // Bw 20MHz NCP
    TMResultM rslt48 = LteBackgroundCalcsRefResamplerTest(LTE_BW_1p4MHZ, LTE_ECP, "./waveforms/rawData/Lte_Capture_Bw1p4MHz_ECP_CaptureFs11.52MHz.bin", "./waveforms/rawData/Lte_Capture_Bw1p4MHz_ECP_CaptureFs88.32MHz.bin", 
                        11.52e6, 88.32e6, "./waveforms/lte-ul_fdd_1.4MHz_cell0_rb6_rboff0_seed1_ecp_filt-wide_fs11.52MHz_ref11.52MHz.urf"); 
    CHECK(rslt48 == TM_PASS); // Bw 1.4MHz ECP    
    TMResultM rslt49 = LteBackgroundCalcsRefResamplerTest(LTE_BW_3MHZ, LTE_ECP, "./waveforms/rawData/Lte_Capture_Bw3MHz_ECP_CaptureFs13.44MHz.bin", "./waveforms/rawData/Lte_Capture_Bw3MHz_ECP_CaptureFs88.32MHz.bin", 
                        13.44e6, 88.32e6, "./waveforms/lte-ul_fdd_3MHz_cell0_rb15_rboff0_seed1_ecp_filt-wide_fs13.44MHz_ref13.44MHz.urf"); 
    CHECK(rslt49 == TM_PASS); // Bw 3MHz ECP   
    TMResultM rslt50 = LteBackgroundCalcsRefResamplerTest(LTE_BW_5MHZ, LTE_ECP, "./waveforms/rawData/Lte_Capture_Bw5MHz_ECP_CaptureFs24.96MHz.bin", "./waveforms/rawData/Lte_Capture_Bw5MHz_ECP_CaptureFs88.32MHz.bin", 
                        24.96e6, 88.32e6, "./waveforms/lte-ul_fdd_5MHz_cell0_rb25_rboff0_seed1_ecp_filt-wide_fs24.96MHz_ref24.96MHz.urf"); 
    CHECK(rslt50 == TM_PASS); // Bw 5MHz ECP
    TMResultM rslt51 = LteBackgroundCalcsRefResamplerTest(LTE_BW_10MHZ, LTE_ECP, "./waveforms/rawData/Lte_Capture_Bw10MHz_ECP_CaptureFs30.72MHz.bin", "./waveforms/rawData/Lte_Capture_Bw10MHz_ECP_CaptureFs88.32MHz.bin", 
                        30.72e6, 88.32e6, "./waveforms/lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ecp_filt-wide_fs30.72MHz_ref30.72MHz.urf"); 
    CHECK(rslt51 == TM_PASS); // Bw 10MHz ECP  
    TMResultM rslt52 = LteBackgroundCalcsRefResamplerTest(LTE_BW_15MHZ, LTE_ECP, "./waveforms/rawData/Lte_Capture_Bw15MHz_ECP_CaptureFs44.16MHz.bin", "./waveforms/rawData/Lte_Capture_Bw15MHz_ECP_CaptureFs88.32MHz.bin", 
                        44.16e6, 88.32e6, "./waveforms/lte-ul_fdd_15MHz_cell0_rb75_rboff0_seed1_ecp_filt-wide_fs44.16MHz_ref44.16MHz.urf"); 
    CHECK(rslt52 == TM_PASS); // Bw 15MHz ECP
    TMResultM rslt53 = LteBackgroundCalcsRefResamplerTest(LTE_BW_20MHZ, LTE_ECP, "./waveforms/rawData/Lte_Capture_Bw20MHz_ECP_CaptureFs59.52MHz.bin", "./waveforms/rawData/Lte_Capture_Bw20MHz_ECP_CaptureFs88.32MHz.bin", 
                        59.52e6, 88.32e6, "./waveforms/lte-ul_fdd_20MHz_cell0_rb100_rboff0_seed1_ecp_filt-wide_fs59.52MHz_ref59.52MHz.urf"); 
    CHECK(rslt53 == TM_PASS); // Bw 20MHz ECP
    //Test DemodLoadReferenceData from Array
    TMResultM rslt54 = LteBackgroundCalcsRefResamplerTest(LTE_BW_20MHZ, LTE_ECP, "./waveforms/rawData/Lte_Capture_Bw20MHz_ECP_CaptureFs59.52MHz.bin", "./waveforms/rawData/Lte_Capture_Bw20MHz_ECP_CaptureFs88.32MHz.bin", 
                        59.52e6, 88.32e6, "./waveforms/lte-ul_fdd_20MHz_cell0_rb100_rboff0_seed1_ecp_filt-wide_fs59.52MHz_ref59.52MHz.urf", true); 
    CHECK(rslt54 == TM_PASS); // Bw 20MHz ECP
    // Negative tests
    TMResultM rslt55 = LteBackgroundCalcsRefResamplerNegTest(LTE_BW_20MHZ, LTE_ECP, "./waveforms/rawData/Lte_Capture_Bw20MHz_ECP_CaptureFs59.52MHz.bin", "./waveforms/rawData/Lte_Capture_Bw20MHz_ECP_CaptureFs100MHz.bin", 
                        59.52e6, 100e6, "./waveforms/lte-ul_fdd_20MHz_cell0_rb100_rboff0_seed1_ecp_filt-wide_fs59.52MHz_ref59.52MHz.urf"); 
    CHECK(rslt55 == TM_PASS); // Fractional FFT error negative test

    TMResultM rslt56 = LteBackgroundCalcsRefResamplerNegTest(LTE_BW_20MHZ, LTE_NCP, "./waveforms/rawData/Lte_Capture_Bw20MHz_NCP_CaptureFs59.52MHz.bin", "./waveforms/rawData/Lte_Capture_Bw20MHz_NCP_CaptureFs83.7MHz.bin", 
                        59.52e6, 83.7e6, "./waveforms/lte-ul_fdd_20MHz_cell0_rb100_rboff0_seed1_ncp_filt-wide_fs59.52MHz_ref59.52MHz.urf"); 
    CHECK(rslt56 == TM_PASS); // Fractional CP error negative test
    
    TMResultM rslt57 = LteBackgroundCalcsMeasureSetupTest("./waveforms/rawData/LTE5F_25_EVM_CplxSamples7680_Fs15p36MHz.bin", FloatS(30.72MHz), UnsignedS(15360), 
										 LTE_BW_5MHZ, LTE_ECP, LTE_UPLINK, LTE_TDD_UD_CONFIG_1, LTE_FRAME_FDD, false, true); // Negative test for insufficient capture samples demod status error message  
    CHECK(rslt57 == TM_PASS);
        
    //std::cout << "End   of TEST(Test_LTE)" << std::endl;
}

// ***************************************************************************** 



#include <TestBufferSpectrum.cpp>

TEST(TEST_SPECTRUM)
{
    std::cout << std::endl << "Begin of TEST(TestSpectrum)" << std::endl;
    TMResultM specResult1 = ModulatedBufferedSpecTest(SPEC_TEST_1_TEST_NAME, SPEC_TEST_1_CAP_NAME, SPEC_TEST_1_SAMPLE_RATE, SPEC_TEST_1_RBW, true);
    CHECK(specResult1 == TM_PASS);
    TMResultM specResult2 = ModulatedBufferedSpecTest(SPEC_TEST_2_TEST_NAME, SPEC_TEST_2_CAP_NAME, SPEC_TEST_2_SAMPLE_RATE, SPEC_TEST_2_RBW, false);
    CHECK(specResult2 == TM_PASS);
    TMResultM specResult3 = CwSpectrumBufferedTest(SPEC_TEST_3_TEST_NAME, SPEC_TEST_3_CAP_NAME, SPEC_TEST_3_SAMPLE_RATE, SPEC_TEST_3_RBW, true);
    CHECK(specResult3 == TM_PASS);
    TMResultM specResult4 = CwSpectrumBufferedTest(SPEC_TEST_4_TEST_NAME, SPEC_TEST_4_CAP_NAME, SPEC_TEST_4_SAMPLE_RATE, SPEC_TEST_4_RBW, false);
    CHECK(specResult4 == TM_PASS);
    
    
    TMResultM specResult5 = ModulatedSpecTest(SPEC_TEST_1_TEST_NAME, SPEC_TEST_1_CAP_NAME, SPEC_TEST_1_SAMPLE_RATE, SPEC_TEST_1_RBW, true);
    CHECK(specResult5 == TM_PASS);
    TMResultM specResult6 = ModulatedSpecTest(SPEC_TEST_2_TEST_NAME, SPEC_TEST_2_CAP_NAME, SPEC_TEST_2_SAMPLE_RATE, SPEC_TEST_2_RBW, false);
    CHECK(specResult6 == TM_PASS);
    TMResultM specResult7 = CwSpectrumTest(SPEC_TEST_3_TEST_NAME, SPEC_TEST_3_CAP_NAME, SPEC_TEST_3_SAMPLE_RATE, SPEC_TEST_3_RBW, true);
    CHECK(specResult7 == TM_PASS);
    TMResultM specResult8 = CwSpectrumTest(SPEC_TEST_4_TEST_NAME, SPEC_TEST_4_CAP_NAME, SPEC_TEST_4_SAMPLE_RATE, SPEC_TEST_4_RBW, false);
    CHECK(specResult8 == TM_PASS);
    
    TMResultM specResult9 = TwoToneSpectrumTest(SPEC_TEST_TT_TEST_NAME, SPEC_TEST_TT_CAP_NAME, SPEC_TEST_TT_SAMPLE_RATE, SPEC_TEST_TT_RBW);
    CHECK(specResult9 == TM_PASS);
    
    
    TMResultM specResult10 = MaskTest(SPEC_TEST_1_TEST_NAME, SPEC_TEST_1_CAP_NAME, SPEC_TEST_1_SAMPLE_RATE, SPEC_TEST_1_RBW, true);
    CHECK(specResult1 == TM_PASS);
    TMResultM specResult11 = MaskTest(SPEC_TEST_2_TEST_NAME, SPEC_TEST_2_CAP_NAME, SPEC_TEST_2_SAMPLE_RATE, SPEC_TEST_2_RBW, false);
    CHECK(specResult11 == TM_PASS);
    
    TMResultM specResult12 = TwoToneSpectrumTestBuffered(SPEC_TEST_TT_TEST_NAME, SPEC_TEST_TT_CAP_NAME, SPEC_TEST_TT_SAMPLE_RATE, SPEC_TEST_TT_RBW);
    CHECK(specResult12 == TM_PASS);
    
    TMResultM specResult13 = BufferedAclrTest(SPEC_TEST_1_TEST_NAME, SPEC_TEST_1_CAP_NAME, SPEC_TEST_1_SAMPLE_RATE, SPEC_TEST_1_RBW, true);
    CHECK(specResult13 == TM_PASS);

    
    TMResultM specResult14 = ClearCalsResultsNegativeTest(SPEC_TEST_1_TEST_NAME, SPEC_TEST_1_CAP_NAME, SPEC_TEST_1_SAMPLE_RATE, SPEC_TEST_1_RBW, true);
    CHECK(specResult14 == TM_PASS);
    
    TMResultM specResult15 = BufferedDoubleSpectrumTest(SPEC_TEST_1_TEST_NAME);
    CHECK(specResult15 == TM_PASS);
    
    TMResultM specResult16 = BufferedSpecDisabledTest(SPEC_TEST_1_TEST_NAME, SPEC_TEST_1_CAP_NAME, SPEC_TEST_1_SAMPLE_RATE, SPEC_TEST_1_RBW, true);;
    CHECK(specResult16 == TM_PASS);

    // std::cout << "End   of TEST(TestSpectrum)" << std::endl;

}

// ***************************************************************************** 

//#include <TestBufferSpectrum.cpp>


TEST(PvT)
{
    std::cout << std::endl << "Begin of TEST(PvT)" << std::endl;
    TMResultM pvtResult1 = ModulatedBufferedPvTTest(SPEC_TEST_1_TEST_NAME, SPEC_TEST_1_CAP_NAME, SPEC_TEST_1_SAMPLE_RATE, true);
    CHECK(pvtResult1 == TM_PASS);
    //onStop();
}


TEST(Test_LOOP_CALCS)
{
    std::cout << std::endl << "Begin of TEST(LOOP_CALCS)" << std::endl;
    TMResultM spectrumLoop = UTSweepTestSpectrum();
    CHECK(spectrumLoop == TM_PASS);
    
    TMResultM spectrumPeakLoop = UTSweepPeakHoldTestSpectrum();
    CHECK(spectrumPeakLoop == TM_PASS);
    
    TMResultM pvtLoop = UTSweepTestPvt();
    CHECK(pvtLoop == TM_PASS);
    
}
// ***************************************************************************** 

//#include <TestBufferSpectrum.cpp>
#if 0
TEST(TestNegative)
{
    //std::cout<< "IsSpecialEnvBuild: " << IsSpecialEnvBuild() << std::endl;
    std::cout << std::endl << "Begin of TEST(TestNegative)" << std::endl;
    TMResultM nTest = BufferedNegativeTest(SPEC_TEST_1_TEST_NAME, SPEC_TEST_1_CAP_NAME, SPEC_TEST_1_SAMPLE_RATE, SPEC_TEST_1_RBW, true);
    CHECK(nTest == TM_PASS);
    nTest = BufferedNegativeSetupTest(SPEC_TEST_1_TEST_NAME, SPEC_TEST_1_CAP_NAME, SPEC_TEST_1_SAMPLE_RATE, SPEC_TEST_1_RBW, true);
    CHECK(nTest == TM_PASS);
    nTest = BufferedNegativeCaptureSizeErrorTest(SPEC_TEST_1_TEST_NAME, SPEC_TEST_1_CAP_NAME, SPEC_TEST_1_SAMPLE_RATE, SPEC_TEST_1_RBW, true);
    CHECK(nTest == TM_PASS);
    nTest = BufferedNegativeNoSetupTest(SPEC_TEST_1_TEST_NAME);
    CHECK(nTest == TM_PASS);
    // std::cout << "End   of TEST(TestNegative)" << std::endl;
}
#endif
 

// ***************************************************************************** 

TEST(Test_GetDigitizerType)
{
    //PrintTestName();
    std::cout << std::endl << "Begin of TEST(Test_GetDigitizerType)" << std::endl;
    
    std::map<IntS, StringS> digMap;
    digMap[3] = "WDSP";
    digMap[2] = "HB";
    digMap[1] = "HSB";

    StringS testerName = SYS.GetTesterName();
    // std::cout << "Tester: " << testerName << std::endl;
    IntS retVal = VSA.HW.GetDigitizerType();
    // std::cout << "GetDigitizerType :: " << retVal << " (" << digMap[retVal] << ")" << std::endl;

    TMResultM testResult(TM_FAIL);
    if (retVal == IntS(3))
        testResult = TM_PASS;
    
    CHECK(testResult == TM_PASS);
    // std::cout << std::endl << "End  of TEST(Test_GetDigitizerType)" << std::endl;
}

// ***************************************************************************** 


#include <Demod_Test_Dect.cpp>

TEST(Dect)
{
    std::cout << std::endl << "Begin of TEST(Dect)" << std::endl;
    WaveType waveType;
    BasicRfWaveform wave; 
    TMResultM dectResult;
    
    //excercise all options with ideal
    //              impairment,waveform type, equalization, freq correction, phase tracking, mag tracking, trigger, data, testnum, stfCoverSequence
    waveType = WaveType::beta1_mu1_mcs_4;
    wave = GetWaveform(waveType);
    dectResult = TestEvm(Impairment::ideal, waveType, STF_ONLY, false, false, false, DECT_FREE_RUN,wave,0, false);
    CHECK(dectResult ==  TM_PASS);
    dectResult = TestEvm(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_TRIGGERED,wave,1, false);
    CHECK(dectResult ==  TM_PASS);
    dectResult = TestEvmBuffered(Impairment::ideal, waveType, STF_ONLY, false, false, false, DECT_FREE_RUN,wave,0, false);
    CHECK(dectResult ==  TM_PASS);
    dectResult = TestEvmBuffered(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_TRIGGERED,wave,1, false);
    CHECK(dectResult ==  TM_PASS);
    dectResult = TestEvmBuffered(Impairment::ideal, waveType, STF_AND_DRS, false, false, false, DECT_FREE_RUN,wave, 4, false);
    CHECK(dectResult ==  TM_PASS);
    dectResult = TestEvm(Impairment::ideal, waveType, STF_AND_DRS, false, false, false, DECT_FREE_RUN,wave, 4, false);
    CHECK(dectResult ==  TM_PASS);
    
    waveType = WaveType::beta1_mu1_mcs_0;
    wave = GetWaveform(waveType);
    dectResult = TestEvm(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_TRIGGERED,wave,2, false);
    CHECK(dectResult ==  TM_PASS);

    waveType = WaveType::beta1_mu1_mcs_1;
    wave = GetWaveform(waveType);
    dectResult = TestEvm(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_TRIGGERED,wave,3, false);
    CHECK(dectResult ==  TM_PASS);
    

    // STF COVERAGE SEQUENCE
    // The following unit tests are exact the same as above, and use the exact same waveforms with the caveat that their STF has been changed and 
    //now has the new STF coverage sequence (latest standard version June, 2023)

    //excercise all options with ideal
    //              impairment,waveform type, equalization, freq correction, phase tracking, mag tracking, trigger, data, testnum, stfCoverSequence(should be true if waveform has STF coverage sequence)
    waveType = WaveType::beta1_mu1_mcs_4_StfCoverageSequenceEnabled;
    wave = GetWaveform(waveType);
    dectResult = TestEvm(Impairment::ideal, waveType, STF_ONLY, false, false, false, DECT_FREE_RUN,wave,0, true);
    CHECK(dectResult ==  TM_PASS);
    dectResult = TestEvm(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_TRIGGERED,wave,1, true);
    CHECK(dectResult ==  TM_PASS);
    dectResult = TestEvmBuffered(Impairment::ideal, waveType, STF_ONLY, false, false, false, DECT_FREE_RUN,wave,0, true);
    CHECK(dectResult ==  TM_PASS);
    dectResult = TestEvmBuffered(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_TRIGGERED,wave,1, true);
    CHECK(dectResult ==  TM_PASS);
    dectResult = TestEvmBuffered(Impairment::ideal, waveType, STF_AND_DRS, false, false, false, DECT_FREE_RUN,wave, 4, true);
    CHECK(dectResult ==  TM_PASS);
    dectResult = TestEvm(Impairment::ideal, waveType, STF_AND_DRS, false, false, false, DECT_FREE_RUN,wave, 4, true);
    CHECK(dectResult ==  TM_PASS);
    
    waveType = WaveType::beta1_mu1_mcs_0_StfCoverageSequenceEnabled;
    wave = GetWaveform(waveType);
    dectResult = TestEvm(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_TRIGGERED,wave,2, true);
    CHECK(dectResult ==  TM_PASS);

    waveType = WaveType::beta1_mu1_mcs_1_StfCoverageSequenceEnabled;
    wave = GetWaveform(waveType);
    dectResult = TestEvm(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_TRIGGERED,wave,3, true);
    CHECK(dectResult ==  TM_PASS);


    //CUSTOMER waveform captures with STF COVERAGE SEQUENCE [DECT_FREE_RUN only]
    waveType = WaveType::beta1_mu1_mcs_1_fromCustomerStfCoverageSequenceEnabled;
    wave = GetWaveform(waveType);
    dectResult = TestEvm(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_FREE_RUN, wave, 5, true);
    CHECK(dectResult ==  TM_PASS);

    waveType = WaveType::beta1_mu1_mcs_2_fromCustomerStfCoverageSequenceEnabled;
    wave = GetWaveform(waveType);
    dectResult = TestEvm(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_FREE_RUN, wave, 6, true);
    CHECK(dectResult ==  TM_PASS);
    
    waveType = WaveType::beta1_mu1_mcs_3_fromCustomerStfCoverageSequenceEnabled;
    wave = GetWaveform(waveType);
    dectResult = TestEvm(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_FREE_RUN, wave, 7, true);
    CHECK(dectResult ==  TM_PASS);
    
    waveType = WaveType::beta1_mu1_mcs_4_fromCustomerStfCoverageSequenceEnabled;
    wave = GetWaveform(waveType);
    dectResult = TestEvm(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_FREE_RUN, wave, 8, true);
    CHECK(dectResult ==  TM_PASS);
    
    //[buffered calcs] CUSTOMER waveform captures with STF COVERAGE SEQUENCE [DECT_FREE_RUN only]
    waveType = WaveType::beta1_mu1_mcs_1_fromCustomerStfCoverageSequenceEnabled;
    wave = GetWaveform(waveType);
    dectResult = TestEvmBuffered(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_FREE_RUN, wave, 5, true);
    CHECK(dectResult ==  TM_PASS);

    waveType = WaveType::beta1_mu1_mcs_2_fromCustomerStfCoverageSequenceEnabled;
    wave = GetWaveform(waveType);
    dectResult = TestEvmBuffered(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_FREE_RUN, wave, 6, true);
    CHECK(dectResult ==  TM_PASS);
    
    waveType = WaveType::beta1_mu1_mcs_3_fromCustomerStfCoverageSequenceEnabled;
    wave = GetWaveform(waveType);
    dectResult = TestEvmBuffered(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_FREE_RUN, wave, 7, true);
    CHECK(dectResult ==  TM_PASS);
    
    waveType = WaveType::beta1_mu1_mcs_4_fromCustomerStfCoverageSequenceEnabled;
    wave = GetWaveform(waveType);
    dectResult = TestEvmBuffered(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_FREE_RUN, wave, 8, true);
    CHECK(dectResult ==  TM_PASS);
    dectResult = TestEvmBuffered(Impairment::ideal, waveType, STF_AND_DRS, true, true, true, DECT_FREE_RUN, wave, 9, true);
    CHECK(dectResult ==  TM_PASS);
    dectResult = TestEvmBuffered(Impairment::ideal, waveType, STF_ONLY, true, true, true, DECT_FREE_RUN, wave, 10, true);
    CHECK(dectResult ==  TM_PASS);

    //NOISE only DECT_FREE_RUN and DECT_TRIGGERED
    waveType = WaveType::DECTnoiseOnly;
    wave = GetWaveform(waveType);
    dectResult = TestEvm(Impairment::ideal, waveType, STF_AND_DRS, true, true, true, DECT_FREE_RUN, wave, 11, true);
    CHECK(dectResult ==  TM_PASS);
    dectResult = TestEvm(Impairment::ideal, waveType, STF_ONLY, true, true, true, DECT_TRIGGERED, wave, 11, true);
    CHECK(dectResult ==  TM_PASS);
    dectResult = TestEvm(Impairment::ideal, waveType, STF_AND_DRS, true, true, true, DECT_FREE_RUN, wave, 11, false);
    CHECK(dectResult ==  TM_PASS);
    dectResult = TestEvm(Impairment::ideal, waveType, STF_ONLY, true, true, true, DECT_TRIGGERED, wave, 11, false);
    CHECK(dectResult ==  TM_PASS);

    //Reusing Calcs
    //This test actually runs 3 cals (2 different calc objects loading 
    //different waveforms and reuses the first calc to load a third waveform). Also, it used FREE_RUN
    //and TRIGGERED modes interchangeably to check the results based on the coded results lists.
    waveType = WaveType::beta1_mu1_mcs_1_StfCoverageSequenceEnabled;
    wave = GetWaveform(waveType);
    WaveType anotherWaveType = WaveType::beta1_mu1_mcs_4_fromCustomerStfCoverageSequenceEnabled;
    BasicRfWaveform anotherWave = GetWaveform(anotherWaveType);
    dectResult = TestEvmBufferedReusingCalcs(Impairment::ideal, waveType, anotherWaveType, ALL_SYMBOLS, true, true, true, DECT_FREE_RUN, wave, anotherWave, 3, 8, true);
    CHECK(dectResult ==  TM_PASS);

    //MULTI-BURST
    waveType = WaveType::multiBurst_beta1_mu1_mcs_1_FREERUN_StfCoverageSequenceEnabled;
    wave = GetWaveform(waveType);
    dectResult = TestEvmBuffered(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_FREE_RUN, wave, 12, true);
    CHECK(dectResult ==  TM_PASS);

    //STF COVERAGE SEQUENCE DISABLED
    waveType = WaveType::beta1_mu1_mcs_1_fromCustomerStfCoverageSequenceDisabled;
    wave = GetWaveform(waveType);
    dectResult = TestEvm(Impairment::ideal, waveType, ALL_SYMBOLS, true, true, true, DECT_FREE_RUN, wave, 13, false);
    CHECK(dectResult ==  TM_PASS);

    std::cout << "End   of TEST(Dect)" << std::endl;
}

// ***************************************************************************** 

#include <Mod_Calibration_Test.cpp>

TEST(ModulationIqCal)
{
    std::cout << std::endl << "Begin of TEST(ModulationIqCal)" << std::endl;
    TMResultM modTestDot11 = TestTimeDomainCorrectionDot11();
    CHECK(modTestDot11 == TM_PASS);
    TMResultM modTest5g = TestTimeDomainCorrectionNr5g();
    CHECK(modTest5g == TM_PASS);
    
    TMResultM fullIqCal = TestIqCal();
    CHECK(fullIqCal == TM_PASS);
    TMResultM errorTest = TestIqCalError();
    CHECK(errorTest == TM_PASS);
    // std::cout << "End   of TEST(ModulationIqCal)" << std::endl;
}

TEST(New_Waveform_Management)
{
    std::cout << "Begin of TEST(Waveform Loading)" << std::endl;

    RfModulation::RfWaveformInfo wave("waveformTest");
    BoolS loaded = wave.IsWaveformLoaded();
    CHECK(loaded == false);

    wave.LoadWaveform( "./waveforms/dot11be_ehtbeta_mcs13_bw160MHz_ltf4x_gi0p8us_fs250MHz_ref190MHz_seed1_339.2us_339.2us_cp40.urf");
    loaded = wave.IsWaveformLoaded();
    CHECK(loaded == true);
    
    RfModulation::RfWaveformInfo wave1("lte_1");
    wave1.LoadWaveform("./waveforms/LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT.urf");

    RfModulation::RfWaveformInfo wave2("lte_2");
    wave2.LoadWaveform("./waveforms/lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_24_SF_1_FDD_qpsk_SourceFs_184320000_RefFs_11520000_carrier0.urf");

    RfModulation::RfWaveformInfo wave3("5g");
    wave3.LoadWaveform("./waveforms/nr5g_cpofdm_256qam_fr1_100MHz_30kHz_S1_rb273_rboff0_filt-wide_fs245.76MHz_ref122.88MHz.urf");

    RfModulation::RfWaveformInfo legWave("legacyWave");
    legWave.LoadWaveform( "./waveforms/dot11ac_9_VHT80M_antenna_1_active_300.400000_total_300.080000_fs_250MHzSrc_100MHzMsr.urf");

    CHECK_EQUAL("waveformTest", wave.GetWaveId());
    CHECK_EQUAL(2.5e8, wave.GetSampleRate());
    CHECK_CLOSE(156609669, wave.GetBandwidth(), 1e2);
    CHECK_CLOSE(-0.382266, wave.GetIArray()[10], 1e-6);
    CHECK_CLOSE(-0.256272, wave.GetQArray()[10], 1e-6);
    CHECK_CLOSE(11.2314, wave.GetPeakToAverage(), 1e-6);
    CHECK_CLOSE(0.0003392, wave.GetPeriod(), 1e-6);
    CHECK_EQUAL(84800, wave.GetSamples());
    CHECK_EQUAL(0, wave.GetBurstStartMarker()[0]);
    CHECK_EQUAL(84799, wave.GetBurstStopMarker()[0]);
    CHECK_CLOSE(0.0, wave.GetCentroid(), 30e3);
    CHECK_CLOSE(156609669/2+wave.GetCentroid(), wave.GetAwgChannelBandwidth(), 1e2);


    RfModulation::WlanWaveformInfo wlanInfo(wave);
    CHECK_EQUAL("waveformTest", wlanInfo.GetWaveId());
    CHECK_EQUAL(BW_160, wlanInfo.GetChannelBandwidth());
    CHECK_EQUAL(CP_1_16TH, wlanInfo.GetCyclicPrefix());
    CHECK_EQUAL(HE_LTF_4X, wlanInfo.GetLtfLength());
    CHECK_EQUAL(EHT_BETA2, wlanInfo.GetPpduFormat());
    CHECK_CLOSE(-0.660616, wlanInfo.GetRefArray()[10], 1e-6);
    CHECK_EQUAL(1.9e8, wlanInfo.GetRefSampleRate());


    RfModulation::WlanWaveformInfo dot11AcInfo(legWave);
    CHECK_EQUAL("legacyWave", dot11AcInfo.GetWaveId());
    CHECK_EQUAL(BW_80, dot11AcInfo.GetChannelBandwidth());
    CHECK_EQUAL(CP_1_4TH, dot11AcInfo.GetCyclicPrefix());
    CHECK_EQUAL(HE_LTF_1X, dot11AcInfo.GetLtfLength());
    CHECK_EQUAL(VHT, dot11AcInfo.GetPpduFormat());
    CHECK_CLOSE(-0.0128443, dot11AcInfo.GetRefArray()[10], 1e-6);
    CHECK_EQUAL(1e8, dot11AcInfo.GetRefSampleRate());

    RfModulation::LteWaveformInfo lteWave1(wave1);
    CHECK_EQUAL("lte_1", lteWave1.GetWaveId());
    CHECK_EQUAL(LTE_BW_1p4MHZ, lteWave1.GetChannelBandwidth());
    CHECK_EQUAL(LTE_ECP, lteWave1.GetCpType());
    CHECK_EQUAL(LTE_FRAME_UNDEFINED, lteWave1.GetFrameStructure());
    CHECK_EQUAL(LTE_UPLINK, lteWave1.GetLinkDirection());
    CHECK_CLOSE(0.109766, lteWave1.GetRefArray()[10], 1e-6);
    CHECK_EQUAL(3.84e6, lteWave1.GetRefSampleRate());
    CHECK_EQUAL(LTE_TDD_UD_CONFIG_NONE, lteWave1.GetUdConfig());


    RfModulation::LteWaveformInfo lteWave2(wave2);
    CHECK_EQUAL("lte_2", lteWave2.GetWaveId());
    CHECK_EQUAL(LTE_BW_10MHZ, lteWave2.GetChannelBandwidth());
    CHECK_EQUAL(LTE_NCP, lteWave2.GetCpType());
    CHECK_EQUAL(LTE_FRAME_FDD, lteWave2.GetFrameStructure());
    CHECK_EQUAL(LTE_UPLINK, lteWave2.GetLinkDirection());
    CHECK_CLOSE(0.00226033, lteWave2.GetRefArray()[10], 1e-6);
    CHECK_EQUAL(11.52e6, lteWave2.GetRefSampleRate());
    CHECK_EQUAL(LTE_TDD_UD_CONFIG_NONE, lteWave2.GetUdConfig());


    RfModulation::Nr5gWaveformInfo nr5g(wave3);
    CHECK_EQUAL("5g", nr5g.GetWaveId());
    CHECK_EQUAL(NR5G_BW_100MHZ, nr5g.GetChannelBandwidth());
    CHECK_EQUAL( 0, nr5g.GetDmrsAddPosition());
    CHECK_EQUAL( NR5G_DMRS_CONFIG_TYPE1, nr5g.GetDmrsConfiguration());
    CHECK_EQUAL( NR5G_DMRS_SINGLE_SYMBOL, nr5g.GetDmrsDuration());
    CHECK_EQUAL( NR5G_DMRS_POS2, nr5g.GetDmrsPosition());
    CHECK_EQUAL( NR5G_FR1, nr5g.GetFrequencyRange());
    CHECK_EQUAL( NR5G_30KHZ_SCS, nr5g.GetNumerology());
    CHECK_EQUAL( NR5G_PUSCH_TYPEA, nr5g.GetPuschType());
    CHECK_CLOSE( -29.8918, nr5g.GetRefArray()[10] , 1e-4);
    CHECK_EQUAL( 1.2288e8, nr5g.GetRefSampleRate());
    CHECK_EQUAL( false, nr5g.GetTransformPrecoding());


    RfModulation::RfWaveformInfo wave4("cdma");
    wave4.LoadWaveform("./waveforms/WCDMA_TC3_1SLOT_4xOsr.urf");
    RfModulation::CdmaWaveformInfo cdma(wave4);
    CHECK_EQUAL("cdma", cdma.GetWaveId());
    CHECK_EQUAL(1.536e7, cdma.GetReferenceSampleRate());
    CHECK_EQUAL(3.84e6, cdma.GetChipRate());
    CHECK_CLOSE(6.91414e-7, cdma.GetFilter()[10], 1e-12);
    CHECK_CLOSE(-0.29721, cdma.GetIdealI()[10], 1e-6);
    CHECK_CLOSE(0.495487, cdma.GetIdealQ()[10], 1e-6);
    CHECK_EQUAL(1, cdma.GetNumSlots());
    CHECK_EQUAL(4, cdma.GetOversamplingRatio());


    RfModulation::RfWaveformInfo wave5("edge");
    wave5.LoadWaveform("./waveforms/EDGE_156Symbols_OSR32_etsiFilter_pwrmask_slot0.urf");
    RfModulation::EdgeWaveformInfo edge(wave5);
    CHECK_EQUAL("edge", edge.GetWaveId());
    CHECK_CLOSE(8.66667e6, edge.GetReferenceSampleRate(), 1e2);
    CHECK_CLOSE(270833, edge.GetChipRate(), 1);
    CHECK_CLOSE(7.7486e-7, edge.GetFilter()[10], 1e-12);
    CHECK_CLOSE(-0.459278, edge.GetIdealI()[10], 1e-6);
    CHECK_CLOSE(-0.755765, edge.GetIdealQ()[10], 1e-6);
    CHECK_EQUAL(4096, edge.GetSliceSize());
    CHECK_EQUAL(32, edge.GetOversamplingRatio());

    CHECK_EQUAL(static_cast<unsigned>(RfModulation::InfoType::WLAN), static_cast<unsigned>(wave.GetWaveformInfo(0)));
    CHECK_EQUAL(static_cast<unsigned>(RfModulation::InfoType::LTE), static_cast<unsigned>(wave1.GetWaveformInfo(0)));
    CHECK_EQUAL(static_cast<unsigned>(RfModulation::InfoType::LTE), static_cast<unsigned>(wave2.GetWaveformInfo(0)));
    CHECK_EQUAL(static_cast<unsigned>(RfModulation::InfoType::NR5G), static_cast<unsigned>(wave3.GetWaveformInfo(0)));
    CHECK_EQUAL(static_cast<unsigned>(RfModulation::InfoType::CDMA), static_cast<unsigned>(wave4.GetWaveformInfo(0)));
    CHECK_EQUAL(static_cast<unsigned>(RfModulation::InfoType::EDGE), static_cast<unsigned>(wave5.GetWaveformInfo(0)));
    CHECK_EQUAL(static_cast<unsigned>(RfModulation::InfoType::WLAN), static_cast<unsigned>(legWave.GetWaveformInfo(0)));


}

// ***************************************************************************** 

#include <Demod_Test_RfMeasurements.cpp>


TEST(testn)
{
    std::cout << std::endl << "Begin of TEST(RfPowerSweep)" << std::endl;
    TMResultM testRan;
    testRan = UTRfPowerSweep(MeasurePower::ENVELOPE, RfSourceMode::CW, MeasureTriggerMode::TRIGGER_BUS );
    CHECK(testRan == TM_PASS);
    testRan = UTRfPowerSweep(MeasurePower::SPECTRUM, RfSourceMode::CW, MeasureTriggerMode::TRIGGER_BUS );
    CHECK(testRan == TM_PASS);
    testRan = UTRfPowerSweep(MeasurePower::ENVELOPE, RfSourceMode::MODULATED, MeasureTriggerMode::TRIGGER_BUS, "LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT.urf" );
    CHECK(testRan == TM_PASS);
    testRan = UTRfPowerSweep(MeasurePower::SPECTRUM, RfSourceMode::MODULATED, MeasureTriggerMode::TRIGGER_BUS, "LTE_1p4Mhz_UL_ECP_QPSK_R1RB_2SLOT.urf" );
    CHECK(testRan == TM_PASS);
    testRan = UTRfPowerSweep(MeasurePower::ENVELOPE, RfSourceMode::CW, MeasureTriggerMode::TRIGGER_SOFTWARE );
    CHECK(testRan == TM_PASS);
    testRan = UTRfPowerSweep(MeasurePower::SPECTRUM, RfSourceMode::CW, MeasureTriggerMode::TRIGGER_SOFTWARE );
    CHECK(testRan == TM_PASS);
    testRan = UTRfPowerSweep(MeasurePower::ENVELOPE, RfSourceMode::MODULATED, MeasureTriggerMode::TRIGGER_BUS, "cw_burst100us_ramp10us_period100us_fs82MHz.urf" );
    // // testRan = UTRfPowerSweep(MeasurePower::ENVELOPE, RfSourceMode::MODULATED, MeasureTriggerMode::TRIGGER_SOFTWARE );
    // // CHECK(testRan == TM_PASS);
    // // testRan = UTRfPowerSweep(MeasurePower::SPECTRUM, RfSourceMode::MODULATED, MeasureTriggerMode::TRIGGER_SOFTWARE );
    // // CHECK(testRan == TM_PASS);

    // // PinML measurements
    Sites sitesIn = ActiveSites;
    RunTime.SetActiveSites(SITE_1);
    testRan = UTRfPowerSweepDualPin(MeasurePower::ENVELOPE, RfSourceMode::CW, MeasureTriggerMode::TRIGGER_BUS);
    CHECK(testRan == TM_PASS);
    testRan = UTRfPowerSweepDualPin(MeasurePower::SPECTRUM, RfSourceMode::CW, MeasureTriggerMode::TRIGGER_BUS);
    CHECK(testRan == TM_PASS);
    testRan = UTRfPowerSweepDualPin(MeasurePower::ENVELOPE, RfSourceMode::MODULATED, MeasureTriggerMode::TRIGGER_BUS);
    CHECK(testRan == TM_PASS);
    testRan = UTRfPowerSweepDualPin(MeasurePower::SPECTRUM, RfSourceMode::MODULATED, MeasureTriggerMode::TRIGGER_BUS);
    CHECK(testRan == TM_PASS);
    testRan = UTRfPowerSweepDualPin(MeasurePower::ENVELOPE, RfSourceMode::CW, MeasureTriggerMode::TRIGGER_SOFTWARE);
    CHECK(testRan == TM_PASS);
    testRan = UTRfPowerSweepDualPin(MeasurePower::SPECTRUM, RfSourceMode::CW, MeasureTriggerMode::TRIGGER_SOFTWARE);
    CHECK(testRan == TM_PASS);
    // testRan = UTRfPowerSweepDualPin(MeasurePower::ENVELOPE, RfSourceMode::MODULATED, MeasureTriggerMode::TRIGGER_SOFTWARE);
    // CHECK(testRan == TM_PASS);
    // testRan = UTRfPowerSweepDualPin(MeasurePower::SPECTRUM, RfSourceMode::MODULATED, MeasureTriggerMode::TRIGGER_SOFTWARE);
    // CHECK(testRan == TM_PASS);
   // 
     RunTime.SetActiveSites(sitesIn); //restoring active sites
}

#include <Demod_Test_StartCalcs.cpp>

TEST(StartCalcsFromArray)
{
    std::cout << std::endl << "Begin of TEST(StartCalcsFromArray)" << std::endl << std::endl;
    
    //std::cout << "@tst1" << std::endl;
    TMResultM result1 = testStartCalcsFromArray(); //Basic test for StartCalcs from array with default calc/mask samples and offsets values
    CHECK(result1 == TM_PASS);
    //std::cout << "@tst2" << std::endl;
    TMResultM result2 = testStartCalcsFromArrayWithCalcOffset(); //StartCalcs from array (calcSamples + calcOffset) = measureSamples
    CHECK(result2 == TM_PASS);   
    //std::cout << "@tst3" << std::endl;
    TMResultM result3 = testStartCalcsFromArrayWithCalcOffsetNegative(); //NEGATIVE test for StartCalcs from array with (calcSamples + calcOffset) > measureSamples
    CHECK(result3 == TM_PASS);   
    //std::cout << "@tst4" << std::endl;
    TMResultM result4 = testStartCalcsFromArrayWithCalcAndMaskOffsets1(); //StartCalcs from array with (Samples + offset) <= measureSamples and calcOffset > maskOffset
    CHECK(result4 == TM_PASS);   
    //std::cout << "@tst5" << std::endl;
    TMResultM result5 = testStartCalcsFromArrayWithCalcAndMaskOffsets2(); //StartCalcs from array with (Samples + offset) <= measureSamples and calcOffset < maskOffset
    CHECK(result5 == TM_PASS);
    //std::cout << "@tst6" << std::endl;
    TMResultM result6 = testStartCalcsFromArrayWithCalcAndMaskOffsetsNegative1(); //NEGATIVE test StartCalcs from array with (calcSamples + calcOffset) < measureSamples and (maskSamples + maskOffset) > measureSamples and calcOffset > maskOffset
    CHECK(result6 == TM_PASS);
    //std::cout << "@tst7" << std::endl;
    TMResultM result7 = testStartCalcsFromArrayWithCalcAndMaskOffsetsNegative2(); //NEGATIVE test for StartCalcs from array with (Samples + offset) > measureSamples and calcOffset = maskOffset
    CHECK(result7 == TM_PASS);
    //std::cout << "@tst8" << std::endl;
    TMResultM result8 = testStartCalcsFromArrayWithCalcAndMaskOffsetsNegative3(); //NEGATIVE test for StartCalcs from array with (Samples + offset) > measureSamples and calcOffset > maskOffset
    CHECK(result8 == TM_PASS);
    //std::cout << "@tst9" << std::endl;
    TMResultM result9 = testStartCalcsFromArrayWithCalcSamplesOverflowNegative(); //NEGATIVE test for StartCalcs from array with calcSamples > measureSamples 
    CHECK(result9 == TM_PASS);    
    //std::cout << "@tst10" << std::endl;
    TMResultM result10 = testStartCalcsFromArrayWithCalcOffsetOverflowNegative(); //NEGATIVE test for StartCalcs from array with calcOffset > measureSamples
    CHECK(result10 == TM_PASS); 
    //Lopp Calcs
    //std::cout << "@tst11" << std::endl;
    TMResultM result11 = testStartCalcsFromArrayWithMultipleCaptures(); // Test for StartCalcs from array with multiple captures
    CHECK(result11 == TM_PASS);
    //std::cout << "@tst12" << std::endl;
    TMResultM result12 = testStartCalcsFromArrayWithMultipleCapturesNegative(); //Negative test for StartCalcs from array with multiple captures
    CHECK(result12 == TM_PASS);
    //LTE Calc with separated reference and user array calcs
    //std::cout << "@tst13" << std::endl;
    TMResultM result13 = testStartCalcsFromArrayNoMeasureSetup(); //Basic test for StartCalcs from array with default calc/mask samples and offsets values, with LTE waveform and capture and no Measure Setup
    CHECK(result13 == TM_PASS);
    //std::cout << "End   of TEST(StartCalcsFromArray)" << std::endl;
}

#if 0

// ***************************************************************************** 
#include <testn.cpp>

TEST(testn)
{
    std::cout << std::endl << "Begin of TEST(testn)" << std::endl;
    std::cout << "End   of TEST(testn)" << std::endl;
}

// ***************************************************************************** 

#include <testn.cpp>

TEST(testn)
{
    std::cout << std::endl << "Begin of TEST(testn)" << std::endl;
    std::cout << "End   of TEST(testn)" << std::endl;
}

// ***************************************************************************** 

#include <testn.cpp>

TEST(testn)
{
    std::cout << std::endl << "Begin of TEST(testn)" << std::endl;
    std::cout << "End   of TEST(testn)" << std::endl;
}

// ***************************************************************************** 

#endif

// ***************************************************************************** 

#include <Demod_Test_Math.cpp>

TEST(Demod_Test_mathPolyFit)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_Math_testPolyFit)" << std::endl;
    TMResultM rslt1 = testPolyFit();
    CHECK(rslt1 == TM_PASS); 
}
// ***************************************************************************** 

TEST(Demod_Test_oldBLEDemodTest1)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_oldBLEDemodTest1)" << std::endl;
    TMResultM rslt1 = oldBLEDemodTest1();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_oldBLEDemodTest2)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_oldBLEDemodTest2)" << std::endl;
    TMResultM rslt1 = oldBLEDemodTest2();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_oldBLEDemodTest3)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_oldBLEDemodTest3)" << std::endl;
    TMResultM rslt1 = oldBLEDemodTest3();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_oldBLEDemodTest4)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_oldBLEDemodTest4)" << std::endl;
    TMResultM rslt1 = oldBLEDemodTest4();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_oldBLEDemodTest5_1M_customer)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_oldBLEDemodTest5_1M_customer)" << std::endl;
    TMResultM rslt1 = oldBLEDemodTest5_1M_customer();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_oldBLEDemodTest6_1M_customer)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_oldBLEDemodTest6_1M_customer)" << std::endl;
    TMResultM rslt1 = oldBLEDemodTest6_1M_customer();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_oldBLEDemodTest1_2M_customer)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_oldBLEDemodTest1_2M_customer)" << std::endl;
    TMResultM rslt1 = oldBLEDemodTest1_2M_customer();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_oldBLEDemodTest2_2M_customer)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_oldBLEDemodTest2_2M_customer)" << std::endl;
    TMResultM rslt1 = oldBLEDemodTest2_2M_customer();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_oldBLEDemodTest3_2M_customer)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_oldBLEDemodTest3_2M_customer)" << std::endl;
    TMResultM rslt1 = oldBLEDemodTest3_2M_customer();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_oldBLEDemodTest4_2M_customer)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_oldBLEDemodTest4_2M_customer)" << std::endl;
    TMResultM rslt1 = oldBLEDemodTest4_2M_customer();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_backgroundedBLEDemodTest1)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_backgroundedBLEDemodTest1)" << std::endl;
    TMResultM rslt1 = backgroundedBLEDemodTest1();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_backgroundedBLEDemodTest2)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_backgroundedBLEDemodTest2)" << std::endl;
    TMResultM rslt1 = backgroundedBLEDemodTest2();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_backgroundedBLEDemodTest3)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_backgroundedBLEDemodTest3)" << std::endl;
    TMResultM rslt1 = backgroundedBLEDemodTest3();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_backgroundedBLEDemodTest4)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_backgroundedBLEDemodTest4)" << std::endl;
    TMResultM rslt1 = backgroundedBLEDemodTest4();
    CHECK(rslt1 == TM_PASS); 
}
// *****************************************************************************

TEST(Demod_Test_backgroundedBLEDemodTest5_1M_customer)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_backgroundedBLEDemodTest5_1M_customer)" << std::endl;
    TMResultM rslt1 = backgroundedBLEDemodTest5_1M_customer();
    CHECK(rslt1 == TM_PASS); 
}
// *****************************************************************************

TEST(Demod_Test_backgroundedBLEDemodTest6_1M_customer)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_backgroundedBLEDemodTest6_1M_customer)" << std::endl;
    TMResultM rslt1 = backgroundedBLEDemodTest6_1M_customer();
    CHECK(rslt1 == TM_PASS); 
}
// ***************************************************************************** 

TEST(Demod_Test_backgroundedBLEDemodTest1_2M_customer)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_backgroundedBLEDemodTest1_2M_customer)" << std::endl;
    TMResultM rslt1 = backgroundedBLEDemodTest1_2M();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_backgroundedBLEDemodTest2_2M_customer)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_backgroundedBLEDemodTest2_2M_customer)" << std::endl;
    TMResultM rslt1 = backgroundedBLEDemodTest2_2M();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_backgroundedBLEDemodTest3_2M_customer)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_backgroundedBLEDemodTest3_2M_customer)" << std::endl;
    TMResultM rslt1 = backgroundedBLEDemodTest3_2M();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_backgroundedBLEDemodTest4_2M_customer)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_backgroundedBLEDemodTest4_2M_customer)" << std::endl;
    TMResultM rslt1 = backgroundedBLEDemodTest4_2M();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_backgroundedBLEDemodTest_1M_resamplerUp)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_backgroundedBLEDemodTest_1M_resamplerUp)" << std::endl;
    TMResultM rslt1 = backgroundedBLEDemodTest_1M_resamplerUp();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(Demod_Test_backgroundedBLEDemodTest_1M_resamplerDown)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_backgroundedBLEDemodTest_1M_resamplerDown)" << std::endl;
    TMResultM rslt1 = backgroundedBLEDemodTest_1M_resamplerDown();
    CHECK(rslt1 == TM_PASS); 
}
// ***************************************************************************** 

TEST(Demod_Test_backgroundedBLEDemodTest_1M_resamplerUp_Fs96M_droppingSITES)
{
    // This test will generate stderr messages, so redirect to /dev/null
    freopen("/dev/null", "w", stderr);

    std::cout << std::endl << "Begin of TEST(Demod_Test_backgroundedBLEDemodTest_1M_resamplerUp_Fs96M_droppingSITES)" << std::endl;
    TMResultM rslt1 = backgroundedBLEDemodTest_1M_resamplerUp_Fs96M_droppingSITES();
    CHECK(rslt1 == TM_PASS); 
}
// ***************************************************************************** 

TEST(Demod_Test_backgroundedBLEDemodTest_noisySITES)
{
    // This test will generate stderr messages, so redirect to /dev/null
    freopen("/dev/null", "w", stderr);
    
    std::cout << std::endl << "Begin of TEST(Demod_Test_backgroundedBLEDemodTest_noisySITES)" << std::endl;
    TMResultM rslt1 = backgroundedBLEDemodTest_noisySITES();
    CHECK(rslt1 == TM_PASS); 
}
// ***************************************************************************** 

TEST(Demod_Test_backgroundedBLEDemodTest_reusingCalcObjs)
{
    std::cout << std::endl << "Begin of TEST(Demod_Test_backgroundedBLEDemodTest_reusingCalcObjs)" << std::endl;
    TMResultM rslt1 = backgroundedBLEDemodTest_reusingCalcObjs();
    CHECK(rslt1 == TM_PASS); 
}

// ***************************************************************************** 

TEST(UTRfPowerSweepNegative)
{
    std::cout << std::endl << "Begin of TEST(UTRfPowerSweepNegative)" << std::endl;
    UTRfPowerSweepNegative(ErrType::INVALID_POINTS);
}

TEST(nbiotTest)
{
    std::cout << std::endl << "Begin of TEST(nbiotTest)" << std::endl;
    TMResultM rslt1 = nbiotTest();
    CHECK(rslt1 == TM_PASS); 
}

TEST(timeAlignmentTest)
{
    std::cout << std::endl << "Begin of TEST(timeAlignmentTest)" << std::endl;
    TMResultM rslt1 = timeAlignmentTest();
    CHECK(rslt1 == TM_PASS); 
    std::cout << std::endl; //last test only
}

TEST(LteRfMeasurements)
{
    std::cout << std::endl << "Begin of TEST(LteRfMeasurements)" << std::endl << std::endl;
    TMResultM result = UTRf_LteMeasurement("LteRfMeasure_1");
    CHECK(result == TM_PASS);
    result = UTRf_LteMeasurement_Manual("LteRfMeasure_2");
    CHECK(result == TM_PASS);
    result = UTRf_LteMeasurementHarmonic("LteRfMeasure_harm_1");
    CHECK(result == TM_PASS);
    result = UTRf_LteMeasurementHarmonic_Manual("LteRfMeasure_harm_2");
    CHECK(result == TM_PASS);
    result = UTRf_LteMeasurement_NEGATIVE();
    CHECK(result == TM_PASS);
    result = UTRf_LteMeasurementSpecOpt("LteRfMess_SpecOpt");
    CHECK(result == TM_PASS);
}

TEST(RfSource)
{
    std::cout << std::endl << "Begin of TEST(RfSource)" << std::endl;
    UTRf_RFSource_CW();
    UTRf_RFSource_MOD();
    UTRf_RFSource_TRIG();
    TMResultM result = UTRf_RFSource_MULTI();
    CHECK(result == TM_PASS);
}

// ******************************************************************************

TEST(Nr5gRfMeasurements)
{
    std::cout << std::endl << "Begin of TEST(Nr5gRfMeasurements)" << std::endl;
    TMResultM result = UTRf_Nr5gMeasurement("Nr5gRfMeasure_1");
    CHECK(result == TM_PASS);
    
    result = UTRf_Nr5gMeasurementManual("Nr5gRfMeasure_2");
    CHECK(result == TM_PASS);

    
    result =    UTRf_Nr5gMeasurementHarmonic_Manual("Nr5gRfMeasure_harm_1");
    CHECK(result == TM_PASS);
    result =    UTRf_Nr5gMeasurementHarmonic("Nr5gRfMeasure_harm_2");
    CHECK(result == TM_PASS);
    
    result =  UTRf_Nr5gMeasurement_NEGATIVE();
    CHECK(result == TM_PASS);

    // Runs with the Spectrum Optimization Enabled. 
    // The results are off from the previous run of Nr5gRfMeasure in function UTRf_Nr5gMeasurementManual with the same waveform. 
    // The results are off, because there is no decimation filter applied to the waveform on the measure side, which the Spectrum Optimization would compensate for. 
    result =  UTRf_Nr5gMeasurementSpecOpt("Nr5gRfMeasurement_SpecOpt");
    CHECK(result == TM_PASS);
    
    //test TimeDomain, retrieve TimeDomain, when all other measurements are off.
    result =  UTRf_Nr5gMeasurementEvmDisabled("Nr5gRfMeas_TimeDomainOnly", true, false, false);
    CHECK(result == TM_PASS);

    //test Constellation, retrieve Constellation, when all other measurements are off.
    result =  UTRf_Nr5gMeasurementEvmDisabled("Nr5gRfMeas_ConstellationOnly", false, true, false);
    CHECK(result == TM_PASS);    

    //test TimeDomain, retrieve TimeDomain, and power measure is enabled when all other measurements are off.
    result =  UTRf_Nr5gMeasurementEvmDisabled("Nr5gRfMeas_TimeDomainOnlyWPowerEn", true, false, true);
    CHECK(result == TM_PASS);     
    
    //test Constellation, retrieve Constellation, and power measure is enabled when all other measurements are off.
    result =  UTRf_Nr5gMeasurementEvmDisabled("Nr5gRfMeas_ConstellationOnlyWPowerEn", false, true, true);
    CHECK(result == TM_PASS);        

    //test Constellation and TimeDomain, retrieve Constellation and TimeDomain, and power measure is enabled.
    result =  UTRf_Nr5gMeasurementEvmDisabled("Nr5gRfMeas_ConstellationAndTimeWPowerEn", true, true, true);
    CHECK(result == TM_PASS);          
    
    //test Constellation and TimeDomain, retrieve Constellation and TimeDomain, and power measure is disabled.
    result =  UTRf_Nr5gMeasurementEvmDisabled("Nr5gRfMeas_ConstellationAndTime", true, true, false);
    CHECK(result == TM_PASS);        
}

TEST(GroupMeasurements)
{
    std::cout << std::endl << "Begin of TEST(GroupMeasurements)" << std::endl << std::endl;
    TMResultM result = UTRf_MeasureGroups("Free_Run_");
    CHECK(result == TM_PASS);
    result = UTRf_MeasureGroupsTrig("Triggered_");
    CHECK(result == TM_PASS);
    
}

TEST(TestEdgeSWORFS){
    std::cout<< std::endl << "Begin of TEST(TestEdgeSWORFS)" << std::endl;
    TMResultM result = TestEdgeSWORFS();
    CHECK(result == TM_PASS);
}
