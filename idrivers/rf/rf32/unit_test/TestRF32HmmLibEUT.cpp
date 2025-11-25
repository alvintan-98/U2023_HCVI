//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestRF32HmmLibEUT.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2014-08-01 bjoss
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"

#define TEST_PINS           false
#define TEST_DEFAULTS       false
#define TEST_SYNTAX         false
#define TEST_SETUPS         false
#define TEST_SOURCE         false
#define TEST_MEASURE        false
#define TEST_CONSTRAINTS    false
#define TEST_ERROR_MSGS     false
#define TEST_INITIALIZE     false
#define TEST_ADD_CAL_FREQ   false
#define TEST_RF_USER_CAL    false

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace 
{
	template <typename E> EnumM<E>    EM    (E v1)              { EnumM<E>    v;    v[SITE_1] = v1; v[SITE_2] = v1;                                             						return v; }
	template <typename E> EnumM<E>    EM    (E v1, E v2)        { EnumM<E>    v;    v[SITE_1] = v1; v[SITE_2] = v2;                                             						return v; }

	PinM p12;
	PinM p34;
	PinM p56;
	PinM p78;
	PinML p1234;
	PinML p5678;
	PinM p9_11;
	PinM p13_15;
	PinM p10_12;
	PinM p14_16;
	PinML pODD;
	PinML pEVEN;
	bool RF32IsHB = false;
	int	setupNum = -1;

}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#if TEST_PINS
TEST(Pins)
{
  // display test
  printf("##### Pins ########################################################\n");

  // create pins

    p12 = "pinsrc12";
    CHECK(p12.Valid());
    p34 = "pinsrc34";
    CHECK(p34.Valid());
    p56 = "pinmsr56";
    CHECK(p56.Valid());
    p78 = "pinmsr78";
    CHECK(p78.Valid());
    p1234 += p12;
    p1234 += p34;
    CHECK(p1234.Valid());
    p5678 += p56;
    p5678 += p78;
    CHECK(p5678.Valid());

    p9_11 = "pin9_11";
    CHECK(p9_11.Valid());
    p13_15 = "pin13_15";
    CHECK(p13_15.Valid());
    p10_12 = "pin10_12";
    CHECK(p10_12.Valid());
    p14_16 = "pin14_16";
    CHECK(p14_16.Valid());

    pODD += p9_11;
    pODD += p13_15;
    CHECK(pODD.Valid());
    pEVEN += p10_12;
    pEVEN += p14_16;
    CHECK(pEVEN.Valid());

	UTL_DRIVER_MANAGER	*pUDM 		= UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_DRIVER 			*pDSPDrvr 	= pUDM->GetDriver( "dighb" );

    RF32IsHB = (pDSPDrvr == NULL) ? false : true;
    CHECK(RF32IsHB);
}
#endif

#if TEST_DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Defaults)
{
	printf("##### Defaults ####################################################\n");

}
#endif


#if TEST_SYNTAX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNTAX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Syntax)
{
	// display test
	printf("##### Syntax ######################################################\n");

	// variables
	BoolS bs;
	BoolM bm;
	BoolM1D bm1;
	FloatM fm;
	FloatM1D fm1;
	StringS ss;
	StringM sm;
	StringM1D sm1;
	UnsignedS us;
	UnsignedM um;
	UnsignedM1D um1;
	ConnectStateM csm;
	ConnectStateM1D csm1;

	// setups
	printf("----- DefineSetup -------------------------------------------------\n");
	RF.DefineSetup("setup", p9_11, RF_SOURCE_CW); RF.DeleteSetup("setup");
	setupNum++;
	RF.DefineSetup("setup", p9_11, RF_SOURCE_MOD, RF_GEN_SPLIT); RF.DeleteSetup("setup");
	setupNum++;
	RF.DefineSetup("setup", p9_11, p13_15, RF_MEASURE); RF.DeleteSetup("setup");
	setupNum++;
	RF.DefineSetup("setup", p9_11, p13_15, RF_SOURCE_2TONE, RF_GEN_RESERVED); RF.DeleteSetup("setup");
	setupNum++;
	RF.DefineSetup("setup", p9_11, p13_15, RF_MEASURE_EXTENDED); RF.DeleteSetup("setup");
	setupNum++;
	RF.DefineSetup("setup", p9_11, RF_SOURCE_CW);
	setupNum++;
	printf("----- ResolveSetup ------------------------------------------------\n");
	//RF.ResolveSetup("setup", "map");
	RF.ResolveSetup("setup");
	printf("----- GetSetupMode ------------------------------------------------\n");
	RFSetupModeS gsms = RF.GetSetupMode(p9_11);
	printf("----- GetResourceMode ---------------------------------------------\n");
	RFResourceModeS grms = RF.GetResourceMode(p9_11);
	printf("----- SelectSetup -------------------------------------------------\n");
	RF.SelectSetup("setup");
	printf("----- GetCurrentSetup ---------------------------------------------\n");
	ss = RF.GetCurrentSetup(RF_SETUP_SRC);
	printf("----- GetCurrentSetupID ---------------------------------------------\n");
	IntS id = RF.GetCurrentSetupID(RF_SETUP_SRC);
	printf("----- GetSetups ---------------------------------------------------\n");
	StringS1D ss1(10, "junk");
	ss1 = RF.GetSetups();
	printf("----- DeleteSetup -------------------------------------------------\n");
	RF.DeleteSetup("setup");

	// source (setups needed)
	printf("----- SetSource ---------------------------------------------------\n");
	RF.DefineSetup("setup", pODD, RF_SOURCE_CW, RF_GEN_SPLIT);
	setupNum++;
	RF.ResolveSetup("setup");
	RF.SetSource(pODD, FM(-10.0, -20.0), FM(1e9, 2e9));
	RF.SetSource(pODD, FM(-10.0, -20.0), FM(1e9, 2e9), RF_PERFORMANCE_HIGH_LINEARITY);
	RF.SetSource(pODD, FM1D(-10.0, -20.0, -10.0, -20.0), FM1D(1e9, 2e9, 1e9, 2e9));
	RF.SetSource(pODD, FM1D(-10.0, -20.0, -10.0, -20.0), FM1D(1e9, 2e9, 1e9, 2e9), RF_PERFORMANCE_HIGH_SNR);
	RF.DeleteSetup("setup");
	RF.DefineSetup("setup", pODD, RF_SOURCE_2TONE_MOD, RF_GEN_SPLIT);
	setupNum++;
	RF.ResolveSetup("setup");
	RF.SetSource(pODD, FM(-10.0, -20.0), FM(1e9, 2e9), FM(-30.0, -40.0), FM(3e9, 4e9));
	RF.SetSource(pODD, FM(-10.0, -20.0), FM(1e9, 2e9), FM(-30.0, -40.0), FM(3e9, 4e9), RF_PERFORMANCE_HIGH_LINEARITY);
	RF.SetSource(pODD, FM1D(-10.0, -20.0, -10.0, -20.0), FM1D(1e9, 2e9, 1e9, 2e9), FM1D(-30.0, -40.0, -30.0, -40.0), FM1D(3e9, 4e9, 3e9, 4e9));
	RF.SetSource(pODD, FM1D(-10.0, -20.0, -10.0, -20.0), FM1D(1e9, 2e9, 1e9, 2e9), FM1D(-30.0, -40.0, -30.0, -40.0), FM1D(3e9, 4e9, 3e9, 4e9), RF_PERFORMANCE_HIGH_SNR);
	printf("----- GetSourceLevel ----------------------------------------------\n");
	fm = RF.GetSourceLevel(pODD[1]);
	fm1 = RF.GetSourceLevel(pODD);
	fm = RF.GetSourceLevel(pODD[1], RFToneS(RF_TONE_1));
	fm1 = RF.GetSourceLevel(pODD, RFToneS(RF_TONE_2));
	printf("----- GetSourceFrequency ------------------------------------------\n");
	fm = RF.GetSourceFrequency(pODD[1]);
	fm1 = RF.GetSourceFrequency(pODD);
	fm = RF.GetSourceFrequency(pODD[1], RF_TONE_1);
	fm1 = RF.GetSourceFrequency(pODD, RF_TONE_2);
	printf("----- GetSourceConnectState ---------------------------------------\n");
	csm = RF.GetSourceConnectState(pODD[1]);
	csm1 = RF.GetSourceConnectState(pODD);
	printf("----- EnableModulation --------------------------------------------\n");
	RF.EnableModulation(pODD);
	printf("----- DisableModulation -------------------------------------------\n");
	RF.DisableModulation(pODD);
	printf("----- GetModulationState ------------------------------------------\n");
	bm = RF.GetModulationState(pODD[1]);
	bm1 = RF.GetModulationState(pODD);
	printf("----- SetSourceLevelOffset ----------------------------------------\n");
	RF.SetSourceLevelOffset(pODD, FM(1.0, 2.0));
	RF.SetSourceLevelOffset(pODD, FM1D(1.0, 2.0, 3.0, 4.0));
	printf("----- GetSourceLevelOffset ----------------------------------------\n");
	fm = RF.GetSourceLevelOffset(pODD[0]);
	fm1 = RF.GetSourceLevelOffset(pODD);


	printf("----- SetSourceNoise ----------------------------------------------\n");
	RF.SetSourceNoise(pODD, FM(1e9, 2e9));
	RF.SetSourceNoise(pODD, FM1D(1e9, 2e9, 3e9, 4e9));
	printf("----- GetSourceNoiseFrequency -------------------------------------\n");
	fm = RF.GetSourceNoiseFrequency(pODD[1]);
	fm1 = RF.GetSourceNoiseFrequency(pODD);
	printf("----- SetNoiseSource ----------------------------------------------\n");
	RF.SetNoiseSource(pODD, RFNoiseSourceS(RF_NOISE_OFF));
	RF.SetNoiseSource(pODD, RFNoiseSourceS(RF_NOISE_ON));
	printf("----- GetNoiseSource ----------------------------------------------\n");
	RFNoiseSourceM nsm = RF.GetNoiseSource(pODD[1]);
	RFNoiseSourceM1D nsm1 = RF.GetNoiseSource(pODD);
	printf("----- GetSourceNoiseConnectState ----------------------------------\n");
	csm = RF.GetSourceNoiseConnectState(pODD[1]);
	csm1 = RF.GetSourceNoiseConnectState(pODD);
	printf("----- ConnectDutClk ----------------------------------------------\n");
	RF.ConnectDutClk(pODD );
	RF.ConnectDutClk(pODD );
	printf("----- SetSourceDutClk ----------------------------------------------\n");
	RF.SetSourceDutClk(pODD, FM(-10.0, -15.0), FM(1e9, 2e9));
	RF.SetSourceDutClk(pODD, FM1D(-10.0, -20.0, -15.0, -5.0), FM1D(1e9, 2e9, 3e9, 4e9));
	printf("----- DisconnectDutClk ----------------------------------------------\n");
	RF.DisconnectDutClk(pODD );
	RF.DisconnectDutClk(pODD );
	printf("----- SendGeneratorCommand ----------------------------------------\n");
	RF.SendGeneratorCommand(pODD, "A");
	RF.SendGeneratorCommand(pODD, "A", RFToneS(RF_TONE_2));
	printf("----- ReadGeneratorResponse ---------------------------------------\n");
	sm = RF.ReadGeneratorResponse(pODD[1]);
	sm1 = RF.ReadGeneratorResponse(pODD);
	sm = RF.ReadGeneratorResponse(pODD[1], RFToneS(RF_TONE_1));
	sm1 = RF.ReadGeneratorResponse(pODD, RFToneS(RF_TONE_2));

	// awg
	printf("----- DefineWaveform ----------------------------------------------\n");
	RF.DefineWaveform("wave1", pODD, FM(1e6), FM(10e6), RF_MODULATION_I_Q, RF_TONE_1);
	RF.DefineWaveform("wave2", pODD, FM(1e6), FM(10e6), RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);
	printf("----- GetWaveformSampleRate ---------------------------------------\n");
	fm = RF.GetWaveformSampleRate("wave1", RF_MODULATION_I, RF_TONE_1);
	printf("----- GetWaveformFilterFrequency ----------------------------------\n");
	RF.GetWaveformFilterFrequency("wave1", RF_MODULATION_I, RF_TONE_1);
	printf("----- GetWaveformMaxVoltage ---------------------------------------\n");
	fm = RF.GetWaveformMaxVoltage("wave1", RF_MODULATION_I, RF_TONE_1);
	printf("----- GetWaveformModulationMode -----------------------------------\n");
	RF.GetWaveformModulationMode("wave1", RF_TONE_1);
	printf("----- DefineComplexWaveform ---------------------------------------\n");
	RF.DefineComplexWaveform("wave", pODD, FM(1e6), FM(10e6), RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_BOTH));
	printf("----- SetAWGUpconversion ------------------------------------------\n");
	RF.SetAWGUpconversion(pODD, FM(1.0), DSPQInversionS(DSP_Q_NORMAL), RF_MODULATION_I_Q);
	printf("----- GetAWGCarrier -----------------------------------------------\n");
	fm = RF.GetAWGCarrier(pODD[0], RF_MODULATION_I, RF_TONE_1);
	fm1 = RF.GetAWGCarrier(pODD, RF_MODULATION_Q, RF_TONE_2);
	printf("----- GetAWGQInversion --------------------------------------------\n");
	DSPQInversionM qim = RF.GetAWGQInversion(pODD[0], RF_MODULATION_Q, RF_TONE_1);
	DSPQInversionM1D qim1 = RF.GetAWGQInversion(pODD, RF_MODULATION_I, RF_TONE_2);
	printf("----- DefineSineWaveform ------------------------------------------\n");
	RF.DefineSineWaveform("wave4", pODD, FM(20e6), FM(1e3), FM(0.1), RF_MODULATION_I_Q, RF_TONE_1);
	RF.DefineSineWaveform("wave5", pODD, FM(20e6), FM(1e3), FM(0.1), RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);
	printf("----- GetWaveformFrequency ----------------------------------------\n");
	RF.GetWaveformFrequency("wave4", RF_MODULATION_I, RF_TONE_1);
	printf("----- GetWaveformPhase --------------------------------------------\n");
	fm = RF.GetWaveformPhase("wave4", RF_MODULATION_I, RF_TONE_1);
	printf("----- GetWaveforms ------------------------------------------------\n");
	ss1 = RF.GetWaveforms(pODD);
	printf("----- LoadWaveform ------------------------------------------------\n");
	RF.LoadWaveform("wave4", RF_TONE_1);
	RF.LoadWaveform("wave5", true, RF_TONE_1);
	RF.LoadWaveform("wave1", FM1D(0.1, 0.2, 0.3, 0.4), FM1D(0.1, 0.2, 0.3, 0.4), RF_TONE_1);
	RF.LoadWaveform("wave1", FM1D(0.1, 0.2, 0.3, 0.4), FM1D(0.1, 0.2, 0.3, 0.4), true, RF_TONE_1);
	printf("----- DeleteWaveform ----------------------------------------------\n");
	RF.DeleteWaveform("wave5");
	printf("----- DefineSequence ----------------------------------------------\n");
	RF.DefineSequence("sequence1", p9_11, FM(1e6), FM(10e6), RF_MODULATION_I, RF_TONE_1);
	RF.DefineSequence("sequence2", p9_11, FM(1e6), FM(10e6), RF_SAMPLING_AUTO, RF_MODULATION_I, RF_TONE_1);
	printf("----- AddSequenceWavelet ------------------------------------------\n");
	DSPSequenceSetupStruct dsss;
	dsss.WaveformName = "wave1";
	dsss.WaveletName = "label1";
	RF.AddSequenceWavelet("sequence1", dsss, RF_MODULATION_I, RF_TONE_1);
	printf("----- GetSequenceWaveletSettings ----------------------------------\n");
	dsss = RF.GetSequenceWaveletSettings("sequence1", 0, RF_MODULATION_I, RF_TONE_1);
	printf("----- GetSequenceWaveletCount -------------------------------------\n");
	us = RF.GetSequenceWaveletCount("sequence1", RF_MODULATION_I, RF_TONE_1);
	printf("----- GetSequences ------------------------------------------------\n");
	ss1 = RF.GetSequences(pODD);
	printf("----- DeleteSequence ----------------------------------------------\n");
	RF.DeleteSequence("sequence2");
	printf("----- ConnectAWG --------------------------------------------------\n");
	RF.ConnectAWG(p9_11, RF_MODULATION_I, RF_TONE_1);
	printf("----- DisconnectAWG -----------------------------------------------\n");
	RF.DisconnectAWG(p9_11);
	printf("----- GetAWGConnectState ------------------------------------------\n");
	csm = RF.GetAWGConnectState(p9_11, RF_MODULATION_I, RF_TONE_1);
	csm1 = RF.GetAWGConnectState(PinML(p9_11), RF_MODULATION_I, RF_TONE_1);
	printf("----- SelectWaveform ----------------------------------------------\n");
	RF.SelectWaveform("wave1", p9_11, RF_MODULATION_I, RF_TONE_1);
	RF.SelectWaveform("wave1", p9_11, 0, 1, RF_MODULATION_I, RF_TONE_1);
	printf("----- SetAWGStaticDCOnStop ----------------------------------------\n");
	RF.SetAWGStaticDCOnStop(p9_11, FloatM(0.5), RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_1));
	printf("----- StartAWG ----------------------------------------------------\n");
	RF.StartAWG(p9_11, RF_MODULATION_I, RF_TONE_1);
	printf("----- StopAWG -----------------------------------------------------\n");
	RF.StopAWG(p9_11, RF_MODULATION_I, RF_TONE_1);
	RF.StopAWG(p9_11, BoolM(true), RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_1));
	printf("----- SetWaveformSampleRate ---------------------------------------\n");
	RF.SetWaveformSampleRate("wave1", FM(10e6, 20e6), RF_MODULATION_I, RF_TONE_1);
	printf("----- SetWaveformFilterFrequency ----------------------------------\n");
	RF.SetWaveformFilterFrequency("wave1", FM(20e6, 40e6), RF_MODULATION_I, RF_TONE_1);
	printf("----- SetAWGCommonModeOffset --------------------------------------\n");
	RF.SetAWGCommonModeOffset(p9_11, FM(1.0), RF_MODULATION_I, RF_TONE_1);
	RF.SetAWGCommonModeOffset(p9_11, FM1D(0.1, 0.2, 0.3, 0.4), RF_MODULATION_I, RF_TONE_1);
	printf("----- GetAWGCommonModeOffset --------------------------------------\n");
	fm = RF.GetAWGCommonModeOffset(p9_11, RF_MODULATION_I, RF_TONE_1);
	fm1 = RF.GetAWGCommonModeOffset(pODD, RF_MODULATION_I, RF_TONE_1);
	printf("----- SetAWGGain --------------------------------------------------\n");
	RF.SetAWGGain(pODD, FM(1.0), DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1);
	RF.SetAWGGain(pODD, FM1D(1.0, 1.0, 2.0, 2.0), DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1);
	printf("----- GetAWGGain --------------------------------------------------\n");
	fm = RF.GetAWGGain(pODD[0], DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1);
	fm1 = RF.GetAWGGain(pODD, DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1);
	printf("----- SetWaveformLoopCount ----------------------------------------\n");
	RF.SetWaveformLoopCount("wave1", UM(1), RF_MODULATION_I, RF_TONE_1);
	printf("----- GetWaveformLoopCount ----------------------------------------\n");
	um1 = RF.GetWaveformLoopCount("wave1", RF_MODULATION_I, RF_TONE_1);
	printf("----- EnableAWGMarker ---------------------------------------------\n");
	RF.EnableAWGMarker(pODD, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1);
	printf("----- DisableAWGMarker --------------------------------------------\n");
	RF.DisableAWGMarker(pODD, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1);
	printf("----- GetAWGMarkerState -------------------------------------------\n");
	bm1 = RF.GetAWGMarkerState(pODD, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1);
	printf("----- LoadAWGMarkers ----------------------------------------------\n");
	RF.LoadAWGMarkers("wave1", pODD, UnsignedM2D(4, 1), RF_MODULATION_I, RF_TONE_1);
	printf("----- ClearAWGMarker ----------------------------------------------\n");
	RF.ClearAWGMarker("wave1", pODD, RF_MODULATION_I, RF_TONE_1);
	RF.ClearAWGMarker("wave1", pODD, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1);
	printf("----- GetAWGInterpolationRatio ------------------------------------\n");
	um = RF.GetAWGInterpolationRatio(pODD[0], RF_MODULATION_I, RF_TONE_1);
	um1 = RF.GetAWGInterpolationRatio(pODD, RF_MODULATION_I, RF_TONE_1);
	printf("----- GetAWGUpconversionMode --------------------------------------\n");
	RF.DeleteSequence("sequence1");
	bm = RF.GetAWGUpconversionMode(pODD[0], RF_MODULATION_I, RF_TONE_1);
	bm1 = RF.GetAWGUpconversionMode(pODD, RF_MODULATION_I, RF_TONE_1);
	RF.DeleteWaveform("wave1");
	RF.DeleteWaveform("wave2");
	RF.DeleteWaveform("wave3");
	RF.DeleteWaveform("wave4");
	RF.DeleteSetup("setup");

	// measure
	{
		printf("-- RF_MEASURE -----------------------------------------------------\n");
		RF.DefineSetup("setup", pODD, RF_MEASURE);
		setupNum++;
		RF.ResolveSetup("setup");
		printf("----- SetMeasure --------------------------------------------------\n");
		RF.SetMeasure(pODD, RF_SCALAR, FM(-1.0, -2.0), FloatM(1e9), FloatM(100e3), 1, RF_AVERAGE_UTP, RF_SYNC_MODE_ASYNCHRONOUS);
		RF.SetMeasure(pODD, RF_INCIDENT, FM1D(-1.0, -2.0, -1.0, -2.0), FloatM1D(2, 1e9), FloatM1D(2, 100e3), 1, RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS);
		printf("----- GetMeasureMode ----------------------------------------------\n");
		RFMeasureModeM mmm = RF.GetMeasureMode(pODD[0]);
		RFMeasureModeM1D mmm1 = RF.GetMeasureMode(pODD);
		printf("----- GetMeasureLevel ---------------------------------------------\n");
		fm = RF.GetMeasureLevel(pODD[0]);
		fm1 = RF.GetMeasureLevel(pODD);
		printf("----- GetMeasureFrequency -----------------------------------------\n");
		fm = RF.GetMeasureFrequency(pODD[0]);
		fm1 = RF.GetMeasureFrequency(pODD);
		printf("----- GetMeasureResolutionBandwidth -------------------------------\n");
		fm = RF.GetMeasureResolutionBandwidth(pODD[0]);
		fm1 = RF.GetMeasureResolutionBandwidth(pODD);
		printf("----- GetMeasureAverages ------------------------------------------\n");
		um = RF.GetMeasureAverages(pODD[0]);
		um1 = RF.GetMeasureAverages(pODD);
		printf("----- GetMeasureAverageMode ---------------------------------------\n");
		RFAverageModeM mamm = RF.GetMeasureAverageMode(pODD[0]);
		RFAverageModeM1D mamm1 = RF.GetMeasureAverageMode(pODD);
		printf("----- ReadPower ---------------------------------------------------\n");
		RF.Prepare();
		RF.StartMeasure(pODD);
		FloatM rp1;
		RF.ReadPower(pODD[0], rp1, UTL_VOID);
		RF.ReadPower(pODD[0], rp1, FloatM(0.0));
		FloatM1D rp2;
		RF.ReadPower(pODD, rp2, UTL_VOID);
		RF.ReadPower(pODD, rp2, UTL_VOID);
		RF.ReadPower(pODD, rp2, FloatM1D(2, 0.0));
		FloatM1D rp3;
		RF.ReadPower(pODD, rp3, FloatM1D(2, 0.0));
		printf("----- SetMeasureUser ----------------------------------------------\n");
		RF.SetMeasureUser(pODD, RF_REFLECTED, FM(-1.0, -2.0), FloatM(1e9), FloatM(1e3), RFFilterTypeS(RF_FILTER_BAND_PASS), FM(1e3), FM(1e3), RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS);
		RF.SetMeasureUser(pODD, RF_SCALAR, FM1D(-1.0, -2.0, -1.0, -2.0), FloatM1D(2, 1e9), FloatM1D(2, 1e3), RFFilterTypeS(RF_FILTER_BAND_PASS), FM1D(1e3, 1e3, 1e3, 1e3), FM1D(1e3, 1e3, 1e3, 1e3), RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS);
		RF.SetMeasureUser(pODD, RFMeasureModeS(RF_SCALAR), FM(-1.0, -2.0), FloatM(1e9), FloatM(1e3), FM(1e3), RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS);
		RF.SetMeasureUser(pODD, RFMeasureModeS(RF_SCALAR), FM1D(-1.0, -2.0, -1.0, -2.0), FloatM1D(2, 1e9), FloatM1D(2, 1e3), FM1D(1e3, 1e3, 1e3, 1e3), RF_PERFORMANCE_HIGH_SNR, RF_SYNC_MODE_SYNCHRONOUS);
		printf("----- GetMeasureLOOffset ------------------------------------------\n");
		fm = RF.GetMeasureLOOffset(pODD[0]);
		fm1 = RF.GetMeasureLOOffset(pODD);
		printf("----- GetMeasureFilterType ----------------------------------------\n");
		RFFilterTypeM ftm = RF.GetMeasureFilterType(pODD[0]);
		RFFilterTypeM1D ftm1 = RF.GetMeasureFilterType(pODD);
		printf("----- GetMeasureFilterFrequency -----------------------------------\n");
		fm = RF.GetMeasureFilterFrequency(pODD[0]);
		fm1 = RF.GetMeasureFilterFrequency(pODD);
		printf("----- GetMeasureDiplexerFrequency ---------------------------------\n");
		fm = RF.GetMeasureDiplexerFrequency(pODD[0]);
		fm1 = RF.GetMeasureDiplexerFrequency(pODD);
		printf("----- GetMeasureOccupiedBandwidth ---------------------------------\n");
		fm = RF.GetMeasureOccupiedBandwidth(pODD[0]);
		fm1 = RF.GetMeasureOccupiedBandwidth(pODD);
		printf("----- SetDigitizer ------------------------------------------------\n");
		RF.SetDigitizer(pODD, FloatS(1.2e6), UnsignedS(128), FloatS(40e6), RF_HIGH_PRECISION, 128, RF_AVERAGE_UTP, 2, false);
		RF.Prepare();
		RF.SetDigitizer(p9_11, FloatS(1.3e6), UnsignedS(256), FloatS(41e6), RF_HIGH_PRECISION, 128, RF_AVERAGE_UTP, 4, FloatS(1e6), RF_IF_FREQUENCY, FloatS(1e3));
		RF.Prepare();
		printf("----- GetMeasureSampleRate ----------------------------------------\n");
		fm = RF.GetMeasureSampleRate(pODD[0]);
		fm1 = RF.GetMeasureSampleRate(pODD);
		printf("----- GetMeasureSamples -------------------------------------------\n");
		um = RF.GetMeasureSamples(pODD[0]);
		um1 = RF.GetMeasureSamples(pODD);
		printf("----- GetDigitizerFilterFrequency ---------------------------------\n");
		fm = RF.GetDigitizerFilterFrequency(pODD[0]);
		fm1 = RF.GetDigitizerFilterFrequency(pODD);
		printf("----- GetDigitizerPrecision ---------------------------------------\n");
		RFPrecisionM dpm = RF.GetDigitizerPrecision(pODD[0]);
		RFPrecisionM1D dpm1 = RF.GetDigitizerPrecision(pODD);
		printf("----- GetDigitizerCarrier -----------------------------------------\n");
		fm = RF.GetDigitizerCarrier(pODD[0]);
		fm1 = RF.GetDigitizerCarrier(pODD);
		printf("----- GetDigitizerLOFrequency -------------------------------------\n");
		fm = RF.GetDigitizerLOFrequency(pODD[0]);
		fm1 = RF.GetDigitizerLOFrequency(pODD);
		printf("----- GetDigitizerIFFrequency -------------------------------------\n");
		fm = RF.GetDigitizerIFFrequency(pODD[0]);
		fm1 = RF.GetDigitizerIFFrequency(pODD);
		printf("----- GetDigitizerConverterRate -----------------------------------\n");
		fm = RF.GetDigitizerConverterRate(pODD[0]);
		fm1 = RF.GetDigitizerConverterRate(pODD);
		printf("----- GetDigitizerDecimationRatio ---------------------------------\n");
		um = RF.GetDigitizerDecimationRatio(pODD[1]);
		um1 = RF.GetDigitizerDecimationRatio(pODD);
		printf("----- GetDigitizerLoops -------------------------------------------\n");
		um = RF.GetDigitizerLoops(pODD[1]);
		um1 = RF.GetDigitizerLoops(pODD);
		printf("----- SetMeasureLOFrequency ---------------------------------------\n");
		RF.SetMeasureLOFrequency(p9_11, FloatS(1.3e9), FloatS(1.012e6));
		printf("----- GetMeasureIFFrequency ---------------------------------------\n");
		CHECK_EQUAL(FM(1.012e6), RF.GetMeasureIFFrequency(p9_11));
		printf("----- GetMeasureLOFrequency ---------------------------------------\n");
		CHECK_EQUAL(FM(1.3e9 + 1.012e6), RF.GetMeasureLOFrequency(p9_11));
		printf("----- GetMeasureLevelOffset ---------------------------------------\n");
		CHECK_EQUAL(FM(1.012e6), RF.GetMeasureLOOffset(p9_11));
		printf("----- SetInvalidMeasureValue --------------------------------------\n");
		printf("----- GetInvalidMeasureValue --------------------------------------\n");
		RF.SetInvalidMeasureValue(p9_11, -1111.11);
		CHECK_EQUAL(-1111.11, RF.GetInvalidMeasureValue(p9_11));
		RF.SetInvalidMeasureValue(p9_11, -9999.99);
		CHECK_EQUAL(-9999.99, RF.GetInvalidMeasureValue(p9_11));
		printf("----- SetTimeout --------------------------------------------------\n");
		RF.SetTimeout(2.5);
		printf("----- GetTimeout --------------------------------------------------\n");
		CHECK_EQUAL(2.5, RF.GetTimeout());
		RF.SetTimeout(1.25);
		CHECK_EQUAL(1.25, RF.GetTimeout());
		printf("----- ReadDigitizerOverrangeFlag ----------------------------------\n");
		RF.ReadDigitizerOverrangeFlag(pODD[0], bm, UTL_VOID);
		RF.ReadDigitizerOverrangeFlag(pODD[0], bm, BM(true, true));
		RF.ReadDigitizerOverrangeFlag(pODD, bm1, UTL_VOID);
		RF.ReadDigitizerOverrangeFlag(pODD, bm1, BM1D(true, true, true, true));
		RF.DeleteSetup("setup");
	}

	// measure extended
	{
		printf("-- RF_MEASURE_EXTENDED --------------------------------------------\n");
		RF.DefineSetup("setup", pODD, RF_MEASURE_EXTENDED);
		setupNum++;
		RF.ResolveSetup("setup");
		printf("----- SetMeasure --------------------------------------------------\n");
		RF.SetMeasure(pODD, RF_SCALAR, FM(-1.0, -2.0), FloatM(10e9), FloatM(100e3), 1, RF_AVERAGE_UTP, RF_SYNC_MODE_ASYNCHRONOUS);
		RF.SetMeasure(pODD, RF_INCIDENT, FM1D(-1.0, -2.0, -1.0, -2.0), FloatM1D(2, 10e9), FloatM1D(2, 100e3), 1, RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS);
		printf("----- GetMeasureMode ----------------------------------------------\n");
		RFMeasureModeM mmm = RF.GetMeasureMode(pODD[0]);
		RFMeasureModeM1D mmm1 = RF.GetMeasureMode(pODD);
		printf("----- GetMeasureLevel ---------------------------------------------\n");
		fm = RF.GetMeasureLevel(pODD[0]);
		fm1 = RF.GetMeasureLevel(pODD);
		printf("----- GetMeasureFrequency -----------------------------------------\n");
		fm = RF.GetMeasureFrequency(pODD[0]);
		fm1 = RF.GetMeasureFrequency(pODD);
		printf("----- GetMeasureResolutionBandwidth -------------------------------\n");
		fm = RF.GetMeasureResolutionBandwidth(pODD[0]);
		fm1 = RF.GetMeasureResolutionBandwidth(pODD);
		printf("----- GetMeasureAverages ------------------------------------------\n");
		um = RF.GetMeasureAverages(pODD[0]);
		um1 = RF.GetMeasureAverages(pODD);
		printf("----- GetMeasureAverageMode ---------------------------------------\n");
		RFAverageModeM mamm = RF.GetMeasureAverageMode(pODD[0]);
		RFAverageModeM1D mamm1 = RF.GetMeasureAverageMode(pODD);
		printf("----- ReadPower ---------------------------------------------------\n");
		RF.Prepare();
		RF.StartMeasure(pODD);
		FloatM rp1;
		RF.ReadPower(pODD[0], rp1, UTL_VOID);
		RF.ReadPower(pODD[0], rp1, FloatM(0.0));
		FloatM1D rp2;
		RF.ReadPower(pODD, rp2, UTL_VOID);
		RF.ReadPower(pODD, rp2, UTL_VOID);
		RF.ReadPower(pODD, rp2, FloatM1D(2, 0.0));
		FloatM1D rp3;
		RF.ReadPower(pODD, rp3, FloatM1D(2, 0.0));
		printf("----- SetMeasureUser ----------------------------------------------\n");
		RF.SetMeasureUser(pODD, RF_REFLECTED, FM(-1.0, -2.0), FloatM(10e9), FloatM(1e3), RFFilterTypeS(RF_FILTER_BAND_PASS), FM(1e3), FM(1e3), RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS);
		RF.SetMeasureUser(pODD, RF_SCALAR, FM1D(-1.0, -2.0, -1.0, -2.0), FloatM1D(2, 10e9), FloatM1D(2, 1e3), RFFilterTypeS(RF_FILTER_BAND_PASS), FM1D(1e3, 1e3, 1e3, 1e3), FM1D(1e3, 1e3, 1e3, 1e3), RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS);
		RF.SetMeasureUser(pODD, RFMeasureModeS(RF_SCALAR), FM(-1.0, -2.0), FloatM(10e9), FloatM(1e3), FM(1e3), RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS);
		RF.SetMeasureUser(pODD, RFMeasureModeS(RF_SCALAR), FM1D(-1.0, -2.0, -1.0, -2.0), FloatM1D(2, 10e9), FloatM1D(2, 1e3), FM1D(1e3, 1e3, 1e3, 1e3), RF_PERFORMANCE_HIGH_SNR, RF_SYNC_MODE_SYNCHRONOUS);
		printf("----- GetMeasureLOOffset ------------------------------------------\n");
		fm = RF.GetMeasureLOOffset(pODD[0]);
		fm1 = RF.GetMeasureLOOffset(pODD);
		printf("----- GetMeasureFilterType ----------------------------------------\n");
		RFFilterTypeM ftm = RF.GetMeasureFilterType(pODD[0]);
		RFFilterTypeM1D ftm1 = RF.GetMeasureFilterType(pODD);
		printf("----- GetMeasureFilterFrequency -----------------------------------\n");
		fm = RF.GetMeasureFilterFrequency(pODD[0]);
		fm1 = RF.GetMeasureFilterFrequency(pODD);
		printf("----- GetMeasureDiplexerFrequency ---------------------------------\n");
		fm = RF.GetMeasureDiplexerFrequency(pODD[0]);
		fm1 = RF.GetMeasureDiplexerFrequency(pODD);
		printf("----- GetMeasureOccupiedBandwidth ---------------------------------\n");
		fm = RF.GetMeasureOccupiedBandwidth(pODD[0]);
		fm1 = RF.GetMeasureOccupiedBandwidth(pODD);
		printf("----- SetDigitizer ------------------------------------------------\n");
		RF.SetDigitizer(pODD, FloatS(1.2e6), UnsignedS(128), FloatS(40e6), RF_HIGH_PRECISION, 128, RF_AVERAGE_UTP, 2, false);
		RF.Prepare();
		RF.SetDigitizer(p9_11, FloatS(1.3e6), UnsignedS(256), FloatS(41e6), RF_HIGH_PRECISION, 128, RF_AVERAGE_UTP, 4, FloatS(1e6), RF_IF_FREQUENCY, FloatS(1e3));
		RF.Prepare();
		printf("----- GetMeasureSampleRate ----------------------------------------\n");
		fm = RF.GetMeasureSampleRate(pODD[0]);
		fm1 = RF.GetMeasureSampleRate(pODD);
		printf("----- GetMeasureSamples -------------------------------------------\n");
		um = RF.GetMeasureSamples(pODD[0]);
		um1 = RF.GetMeasureSamples(pODD);
		printf("----- GetDigitizerFilterFrequency ---------------------------------\n");
		fm = RF.GetDigitizerFilterFrequency(pODD[0]);
		fm1 = RF.GetDigitizerFilterFrequency(pODD);
		printf("----- GetDigitizerPrecision ---------------------------------------\n");
		RFPrecisionM dpm = RF.GetDigitizerPrecision(pODD[0]);
		RFPrecisionM1D dpm1 = RF.GetDigitizerPrecision(pODD);
		printf("----- GetDigitizerCarrier -----------------------------------------\n");
		fm = RF.GetDigitizerCarrier(pODD[0]);
		fm1 = RF.GetDigitizerCarrier(pODD);
		printf("----- GetDigitizerLOFrequency -------------------------------------\n");
		fm = RF.GetDigitizerLOFrequency(pODD[0]);
		fm1 = RF.GetDigitizerLOFrequency(pODD);
		printf("----- GetDigitizerIFFrequency -------------------------------------\n");
		fm = RF.GetDigitizerIFFrequency(pODD[0]);
		fm1 = RF.GetDigitizerIFFrequency(pODD);
		printf("----- GetDigitizerConverterRate -----------------------------------\n");
		fm = RF.GetDigitizerConverterRate(pODD[0]);
		fm1 = RF.GetDigitizerConverterRate(pODD);
		printf("----- GetDigitizerDecimationRatio ---------------------------------\n");
		um = RF.GetDigitizerDecimationRatio(pODD[1]);
		um1 = RF.GetDigitizerDecimationRatio(pODD);
		printf("----- GetDigitizerLoops -------------------------------------------\n");
		um = RF.GetDigitizerLoops(pODD[1]);
		um1 = RF.GetDigitizerLoops(pODD);
		printf("----- SetMeasureLOFrequency ---------------------------------------\n");
		RF.SetMeasureLOFrequency(p9_11, FloatS(10.3e9), FloatS(1.012e6));
		printf("----- GetMeasureIFFrequency ---------------------------------------\n");
		CHECK_EQUAL(FM(1.012e6), RF.GetMeasureIFFrequency(p9_11));
		printf("----- GetMeasureLOFrequency ---------------------------------------\n");
		CHECK_EQUAL(FM(10.3e9 + 1.012e6), RF.GetMeasureLOFrequency(p9_11));
		printf("----- GetMeasureLevelOffset ---------------------------------------\n");
		CHECK_EQUAL(FM(1.012e6), RF.GetMeasureLOOffset(p9_11));
		printf("----- SetInvalidMeasureValue --------------------------------------\n");
		printf("----- GetInvalidMeasureValue --------------------------------------\n");
		RF.SetInvalidMeasureValue(p9_11, -1111.11);
		CHECK_EQUAL(-1111.11, RF.GetInvalidMeasureValue(p9_11));
		RF.SetInvalidMeasureValue(p9_11, -9999.99);
		CHECK_EQUAL(-9999.99, RF.GetInvalidMeasureValue(p9_11));
		printf("----- SetTimeout --------------------------------------------------\n");
		RF.SetTimeout(2.5);
		printf("----- GetTimeout --------------------------------------------------\n");
		CHECK_EQUAL(2.5, RF.GetTimeout());
		RF.SetTimeout(1.25);
		CHECK_EQUAL(1.25, RF.GetTimeout());
		printf("----- ReadDigitizerOverrangeFlag ----------------------------------\n");
		RF.ReadDigitizerOverrangeFlag(pODD[0], bm, UTL_VOID);
		RF.ReadDigitizerOverrangeFlag(pODD[0], bm, BM(true, true));
		RF.ReadDigitizerOverrangeFlag(pODD, bm1, UTL_VOID);
		RF.ReadDigitizerOverrangeFlag(pODD, bm1, BM1D(true, true, true, true));
	}

	// miscellaneous
	printf("----- SetPathMode -------------------------------------------------\n");
	//RF.SetPathMode(pODD, RF_PATH_LOCKED);
	//RF.SetPathMode(pODD, RF_PATH_NORMAL);
	printf("----- Initialize --------------------------------------------------\n");
	RF.Initialize();
	printf("----- Initialize Partial-------------------------------------------\n");
	RF.Initialize(RF_INITIALIZE_PARTIAL);
	printf("----- Terminate ---------------------------------------------------\n");
	RF.Terminate(pODD);
	printf("----- SetQuietMode ------------------------------------------------\n");
	RF.SetQuietMode(false);
	printf("----- GetQuietMode ------------------------------------------------\n");
	bs = RF.GetQuietMode();
	printf("----- GetPathMode -------------------------------------------------\n");
	RFPathModeM pmm = RF.GetPathMode(pODD[0]);
	RFPathModeM1D pmm1 = RF.GetPathMode(pODD);
	printf("----- ConnectIFOutput ---------------------------------------------\n");
	RF.ConnectIFOutput(pODD[0], RF_IF_TO_ANALOG_MONITOR);
	printf("----- DisconnectIFOutput ------------------------------------------\n");
	RF.DisconnectIFOutput(pODD[0]);
	printf("----- GetIFOutputConnectState -------------------------------------\n");
	csm = RF.GetIFOutputConnectState(pODD[0]);
	csm1 = RF.GetIFOutputConnectState(pODD);

	// AutoLoadBoard
	printf("----- AutoLoadBoard -----------------------------------------------\n");
	RFAutoCalStatusS status1 = RF.OpenAutoCalLoadBoard();
	RFAutoCalStatusS status2 = RF.OpenAutoCalLoadBoard(BoolS(true));
	RFAutoCalStatusS status3 = RF.OpenAutoCalLoadBoard(BoolS(false));
	RFAutoCalTypeS type = RF.GetAutoCalLoadBoardType();
	status1 = RF.CloseAutoCalLoadBoard();


	// OverrangeFlag
	printf("----- ReadDigitizerOverrangeFlag ----------------------------------\n");
	BoolM1D overRangeFlagM1D(pODD.GetNumPins(), false);
	BoolM1D simDataM1D(pODD.GetNumPins(), true);
	BoolM overRangeFlagM(false);
	BoolM simDataM(true);


	RF.ReadDigitizerOverrangeFlag(pODD, overRangeFlagM1D, simDataM1D);
	CHECK_EQUAL(simDataM1D, overRangeFlagM1D);
	RF.ReadDigitizerOverrangeFlag(pODD, overRangeFlagM1D);
	CHECK_EQUAL(BoolM1D(pODD.GetNumPins(), false), overRangeFlagM1D);


	RF.ReadDigitizerOverrangeFlag(pODD[0], overRangeFlagM, simDataM);
	CHECK_EQUAL(simDataM, overRangeFlagM);
	RF.ReadDigitizerOverrangeFlag(pODD[0], overRangeFlagM);
	CHECK_EQUAL(BoolM(false), overRangeFlagM);


	RF.ReadDigitizerOverrangeFlag(pODD[1], overRangeFlagM, simDataM);
	CHECK_EQUAL(simDataM, overRangeFlagM);
	RF.ReadDigitizerOverrangeFlag(pODD[1], overRangeFlagM);
	CHECK_EQUAL(BoolM(false), overRangeFlagM);

	RF.DeleteSetup("setup");
}
#endif

#if TEST_SETUPS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SETUPS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Setups)
{
  // display test
  printf("##### Setups ######################################################\n");

  // defaults
  printf("----- Defaults ----------------------------------------------------\n");
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == UTL_VOID);
	CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);
  CHECK(RF.GetSetups() == UTL_VOID);

  // add source setup
  printf("----- Add Source --------------------------------------------------\n");
  RF.DefineSetup("src", p9_11, RF_SOURCE_CW);
	setupNum++;
  RF.ResolveSetup("src");
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "src");
	CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);
  CHECK(RF.GetSetups() == S1D("src"));
  CHECK(RF.GetSetupMode(p9_11) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(p9_11) == RF_DEFAULT_MODE);
  RF.SelectSetup("src");
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "src");
	CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);

  // add measure setup
  printf("----- Add Measure -------------------------------------------------\n");
  RF.DefineSetup("msr", p10_12, RF_MEASURE);
	setupNum++;
  RF.ResolveSetup("msr");
	CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "src");
  CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == "msr");
  CHECK_EQUAL( setupNum - 1, RF.GetCurrentSetupID( RF_SETUP_SRC ) );
  CHECK_EQUAL( setupNum, 	 RF.GetCurrentSetupID( RF_SETUP_MSR ) );

  CHECK(RF.GetSetups() == S1D("src", "msr"));
	CHECK(RF.GetSetupMode(p9_11) == RF_SOURCE_CW);
  CHECK(RF.GetSetupMode(p10_12) == RF_MEASURE);

  // remove setups
  printf("----- Remove Setups -----------------------------------------------\n");
  RF.DeleteSetup("msr");
  CHECK(RF.GetSetups() == S1D("src"));
	CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "src");
  CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);
  printf("----- Remove Source -----------------------------------------------\n");
  RF.DeleteSetup("src");
  CHECK(RF.GetSetups() == UTL_VOID);
	CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == UTL_VOID);
	CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);

  // add source/measure setup
  printf("----- Source/Measure Setup ----------------------------------------\n");
  RF.DefineSetup("srcmsr", pODD, RF_SOURCE_CW, RF_GEN_SPLIT);
  RF.DefineSetup("srcmsr", pEVEN, RF_MEASURE);
	setupNum++;
  RF.ResolveSetup("srcmsr");
  CHECK_EQUAL( setupNum, RF.GetCurrentSetupID( RF_SETUP_SRC ) );
  CHECK_EQUAL( setupNum, RF.GetCurrentSetupID( RF_SETUP_MSR ) );
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "srcmsr");
	CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == "srcmsr");
  CHECK(RF.GetSetups() == S1D("srcmsr"));
  CHECK(RF.GetSetupMode(p9_11) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(p9_11) == RF_GEN_SPLIT);
  CHECK(RF.GetSetupMode(p13_15) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(p13_15) == RF_GEN_SPLIT);
  CHECK(RF.GetSetupMode(pODD) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(pODD) == RF_GEN_SPLIT);
  CHECK(RF.GetSetupMode(p10_12) == RF_MEASURE);
  CHECK(RF.GetResourceMode(p10_12) == RF_DEFAULT_MODE);
	CHECK(RF.GetSetupMode(p14_16) == RF_MEASURE);
	CHECK(RF.GetResourceMode(p14_16) == RF_DEFAULT_MODE);
	CHECK(RF.GetSetupMode(pEVEN) == RF_MEASURE);
	CHECK(RF.GetResourceMode(pEVEN) == RF_DEFAULT_MODE);

  // remove source/measure setup
  printf("----- Remove Source/Measure ---------------------------------------\n");
  RF.DeleteSetup("srcmsr");
  CHECK(RF.GetSetups() == UTL_VOID);
	CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == UTL_VOID);
	CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);
}
#endif

#if TEST_SOURCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SOURCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Source)
{
  // display test
  printf("##### Source Setup ################################################\n");

  // modulation setup
  printf("----- Source ------------------------------------------------------\n");
  RF.DefineSetup("setup", p9_11, RF_SOURCE_CW);
	setupNum++;
  RF.ResolveSetup("setup");
  CHECK(RF.GetSetupMode(p9_11) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(p9_11) == RF_DEFAULT_MODE);
  RF.SetSource(p9_11, -1.2, 1.25e9);
  CHECK(RF.GetSourceLevel(p9_11) == FM(-1.2));
  CHECK(RF.GetSourceFrequency(p9_11) == FM(1.25e9));
  CHECK(RF.GetSourceConnectState(p9_11) == EM<CONNECT_STATE>(CONNECT_ON));
	CHECK(RF.GetPathMode(p9_11) == EM<RF_PATH_MODE>(RF_PATH_NORMAL));
  RF.SetSourceLevelOffset(p9_11, 1.2);
  CHECK(RF.GetSourceLevelOffset(p9_11) == FM(1.2));
	RF.SetPathMode(p9_11, RF_PATH_LOCKED);
	CHECK(RF.GetPathMode(p9_11) == EM<RF_PATH_MODE>(RF_PATH_LOCKED));
  RF.DeleteSetup("setup");

  // noise setup
  printf("----- Source Noise ------------------------------------------------\n");
	RF.DefineSetup("src", p9_11, RF_SOURCE_CW);
	RF.ResolveSetup("src");
	RF.SetSource(p9_11, -10.0, 1e9);
	CHECK(RF.GetNoiseSource(p9_11) == EM<RF_NOISE_SOURCE>(RF_NOISE_OFF));
	CHECK(RF.GetSourceNoiseConnectState(p9_11) == EM<CONNECT_STATE>(CONNECT_OFF));
	CHECK(RF.GetSourceConnectState(p9_11) == EM<CONNECT_STATE>(CONNECT_ON));
	RF.DefineSetup("src", p9_11, RF_SOURCE_NOISE);
	RF.ResolveSetup("src");
	RF.SetSourceNoise(p9_11, 1e9);
	CHECK(RF.GetSourceNoiseConnectState(p9_11) == EM<CONNECT_STATE>(CONNECT_ON));
	CHECK(RF.GetNoiseSource(p9_11) == EM<RF_NOISE_SOURCE>(RF_NOISE_OFF));
	CHECK(RF.GetSourceConnectState(p9_11) == EM<CONNECT_STATE>(CONNECT_OFF));
	RF.SetNoiseSource(p9_11, RF_NOISE_ON);
	CHECK(RF.GetNoiseSource(p9_11) == EM<RF_NOISE_SOURCE>(RF_NOISE_ON));
	CHECK(RF.GetSourceNoiseConnectState(p9_11) == EM<CONNECT_STATE>(CONNECT_ON));
	RF.SetNoiseSource(p9_11, RF_NOISE_OFF);
	CHECK(RF.GetNoiseSource(p9_11) == EM<RF_NOISE_SOURCE>(RF_NOISE_OFF));
	CHECK(RF.GetSourceNoiseConnectState(p9_11) == EM<CONNECT_STATE>(CONNECT_ON));
	RF.SetNoiseSource(p9_11, RF_NOISE_ON);
	CHECK(RF.GetNoiseSource(p9_11) == EM<RF_NOISE_SOURCE>(RF_NOISE_ON));
	CHECK(RF.GetSourceNoiseConnectState(p9_11) == EM<CONNECT_STATE>(CONNECT_ON));
	RF.DefineSetup("src", p9_11, RF_SOURCE_CW);
	RF.ResolveSetup("src");
	RF.SetSource(p9_11, -10.0, 1e9);
	CHECK(RF.GetNoiseSource(p9_11) == EM<RF_NOISE_SOURCE>(RF_NOISE_OFF));
	CHECK(RF.GetSourceNoiseConnectState(p9_11) == EM<CONNECT_STATE>(CONNECT_OFF));
	CHECK(RF.GetSourceConnectState(p9_11) == EM<CONNECT_STATE>(CONNECT_ON));
	RF.DeleteSetup("src");

	// modulation setup
	printf("----- Modulation --------------------------------------------------\n");
	RF.DefineSetup("setup", p9_11, RF_SOURCE_MOD);
	RF.ResolveSetup("setup");
	CHECK(RF.GetSetupMode(p9_11) == RF_SOURCE_MOD);
	RF.SetSource(p9_11, -1.2, 1.25e9);
	RF.EnableModulation(p9_11);
	CHECK(RF.GetModulationState(p9_11) == BM(true, true));
	RF.DisableModulation(p9_11);
	CHECK(RF.GetModulationState(p9_11) == BM(false));
	RF.ConnectAWG(p9_11, RF_MODULATION_I);
	CHECK(RF.GetAWGConnectState(p9_11, RF_MODULATION_I) == EM<CONNECT_STATE>(CONNECT_ON));
	CHECK(RF.GetAWGConnectState(p9_11, RF_MODULATION_Q) == EM<CONNECT_STATE>(CONNECT_OFF));
	RF.DisconnectAWG(p9_11);
	CHECK(RF.GetAWGConnectState(p9_11, RF_MODULATION_I) == EM<CONNECT_STATE>(CONNECT_OFF));
	CHECK(RF.GetAWGConnectState(p9_11, RF_MODULATION_Q) == EM<CONNECT_STATE>(CONNECT_OFF));
	//CHECK(RF.GetAWGCarrier(p9_11, RF_MODULATION_I) == FM(5e9));
	//CHECK(RF.GetAWGQInversion(p9_11, RF_MODULATION_I) == EM<DSP_Q_INVERSION>(DSP_Q_NORMAL));

	printf("----- Waveforms ---------------------------------------------------\n");
  RF.DefineWaveform("wave", p9_11, 100e6, 20e6, RF_MODULATION_I_Q);
  CHECK(RF.GetWaveformSampleRate("wave", RF_MODULATION_I) == FM(100e6));
  CHECK_CLOSE( FloatM(20e6), RF.GetWaveformFilterFrequency("wave", RF_MODULATION_I), 1e-6 );
	RF.SetWaveformSampleRate("wave", 80e6, RF_MODULATION_I);
	CHECK(RF.GetWaveformSampleRate("wave", RF_MODULATION_I) == FM(80e6));
	RF.SetWaveformFilterFrequency("wave", 25e6, RF_MODULATION_I);
	CHECK_CLOSE(FloatM(25e6), RF.GetWaveformFilterFrequency("wave", RF_MODULATION_I), 1e-6);
	CHECK_CLOSE(FloatM(20e6), RF.GetWaveformFilterFrequency("wave", RF_MODULATION_Q), 1e-6);
  CHECK(RF.GetWaveformMaxVoltage("wave", RF_MODULATION_I) == FM(1.0));
  CHECK(RF.GetWaveformModulationMode("wave") == RFModulationModeM(RF_MODULATION_I_Q));
  RF.DeleteWaveform("wave");
  RF.DefineComplexWaveform("wave", p9_11, 100e6, 20e6, RF_MODULATION_I_Q);
  RF.DeleteWaveform("wave");
  RF.DefineSineWaveform("wave", p9_11, 20e6, 1e3, 0.1, RF_MODULATION_I_Q);
  CHECK_CLOSE(FloatM(1e3), RF.GetWaveformFrequency("wave", RF_MODULATION_I), 1e-6);
  CHECK_CLOSE(FloatM(0.1), RF.GetWaveformPhase    ("wave", RF_MODULATION_I), 1e-6);
	RF.DeleteWaveform("wave");
    
  printf("----- Markers -----------------------------------------------------\n");
	RF.DefineWaveform("wave", p9_11, 100e6, 20e6, RF_MODULATION_I);
	FloatM1D data(16);
	RF.LoadWaveform("wave", data, UTL_VOID, RF_TONE_1);
  UnsignedM2D	markerData(2, 2, 0);
  markerData[ SITE_1 ][ 0 ][ 0 ] = 4;
  markerData[ SITE_2 ][ 0 ][ 0 ] = 2;
  RF.LoadAWGMarkers( "wave", p9_11, markerData, true, RF_MODULATION_I, RF_TONE_1 );  
  RF.ClearAWGMarker( "wave", p9_11, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1 );  
  RF.DeleteWaveform("wave");
  RF.DeleteSetup("setup");
}
#endif

#if TEST_MEASURE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MEASURE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Measure)
{
  printf("##### Measure #####################################################\n");

	BoolM bm;   
	FloatM fm;   
	FloatM1D ft, ff, ftd, ffd, fth, ffh, ftu, ffu, ftny, ffny, ftnt, ffnt, ft1, ff1, ft2, ff2;
	FloatM1D f1, f2, fny, fnt;

	printf("----- SetMeasure --------------------------------------------------\n");
	RF.DefineSetup("msr", p10_12, RF_MEASURE);
	RF.ResolveSetup("msr");
	RF.SetMeasure(p10_12, RF_REFLECTED, -10.0, 1.2e9, 30.0e3, 4, RF_AVERAGE_UTP);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p10_12));
	CHECK_EQUAL(RF32IsHB ? 245.76e6 : 61.44e6, RF.GetDigitizerConverterRate(p10_12));
	CHECK_EQUAL(RF32IsHB ? 64 : 16, RF.GetDigitizerDecimationRatio(p10_12));
	CHECK_EQUAL(1e9, RF.GetDigitizerFilterFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p10_12));
	CHECK_EQUAL(1, RF.GetDigitizerLoops(p10_12));
	CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(p10_12));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p10_12));
	CHECK_EQUAL(4, RF.GetMeasureAverages(p10_12));
	CHECK_EQUAL(37, RF.GetMeasureBin(p10_12));
	CHECK_EQUAL(7e6, RF.GetMeasureDiplexerFrequency(p10_12));
	CHECK_EQUAL(1e6, RF.GetMeasureFilterFrequency(p10_12));
	CHECK_EQUAL(RF_FILTER_BAND_PASS, RF.GetMeasureFilterType(p10_12));
	CHECK_EQUAL(1.2e9, RF.GetMeasureFrequency(p10_12));
	CHECK_EQUAL(1, RF.GetMeasureHarmonic(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p10_12));
	CHECK_EQUAL(1.20111e9, RF.GetMeasureLOFrequency(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureLOOffset(p10_12));
	CHECK_EQUAL(-10.0, RF.GetMeasureLevel(p10_12));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p10_12));
	CHECK_EQUAL(30e3, RF.GetMeasureResolutionBandwidth(p10_12));
	CHECK_EQUAL(3.84e6, RF.GetMeasureSampleRate(p10_12));
	CHECK_EQUAL(128, RF.GetMeasureSamples(p10_12));
	RF.StartMeasure(p10_12);
	RF.Wait(p10_12);
	//RF.ReadCalFactorsIF(p10_12, fm1d);
	//RF.ReadCalFactorsIF(p10_12, 1.11e6, fm);
	//RF.ReadCalFactorsIF(p10_12, 1.11e6, 1e3, fm);
	RF.ReadCalFactorsRF(p10_12, fm); CHECK_EQUAL(0.0, fm);
	RF.ReadDigitizerOverrangeFlag(p10_12, bm, UTL_VOID); 
	CHECK_EQUAL(false, fm);
	RF.ReadPower(p10_12, fm, UTL_VOID); 
	CHECK_EQUAL(-210.0, fm);
	RF.ReadPowerUser(p10_12, 1.11e6, fm, UTL_VOID); 
	CHECK_EQUAL(-210.0, fm);
	RF.ReadPowerUser(p10_12, 1.11e6, 1e3, fm, UTL_VOID); 
	CHECK_EQUAL(-210.0, fm);
	RF.ReadTimeDomain(p10_12, RF_DATA_CALIBRATED, ft, UTL_VOID);
	RF.ReadTimeDomain(p10_12, 2, 5, RF_DATA_CALIBRATED, ft, UTL_VOID);
	RF.ReadFrequencyDomain(p10_12, RF_FFT, RF_DATA_CALIBRATED, ff, UTL_VOID);
	RF.ReadFrequencyDomain(p10_12, RF_POWER_FFT, RF_DATA_CALIBRATED, ff, UTL_VOID);
	RF.ReadFrequencyDomain(p10_12, RF_LOG_DBM, RF_DATA_CALIBRATED, ff, UTL_VOID);
	RF.ReadFrequencyDomain(p10_12, RF_LOG_DBC, RF_DATA_CALIBRATED, ff, UTL_VOID);


	printf("----- SetMeasureHarmonics -----------------------------------------\n");
	RF.SetMeasureHarmonic(p10_12, -7.0, 1.21e9, 4, 10e3, 64);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p10_12));
	CHECK_EQUAL(RF32IsHB ? 163.84e6 : 81.92e6, RF.GetDigitizerConverterRate(p10_12));
	CHECK_EQUAL(RF32IsHB ? 32 : 16, RF.GetDigitizerDecimationRatio(p10_12));
	CHECK_EQUAL(1e9, RF.GetDigitizerFilterFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p10_12));
	CHECK_EQUAL(1, RF.GetDigitizerLoops(p10_12));
	CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(p10_12));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p10_12));
	CHECK_EQUAL(64, RF.GetMeasureAverages(p10_12));
	CHECK_EQUAL(111, RF.GetMeasureBin(p10_12));
	CHECK_EQUAL(7e6, RF.GetMeasureDiplexerFrequency(p10_12));
	CHECK_EQUAL(1e6, RF.GetMeasureFilterFrequency(p10_12));
	CHECK_EQUAL(RF_FILTER_BAND_PASS, RF.GetMeasureFilterType(p10_12));
	CHECK_EQUAL(1.21e9, RF.GetMeasureFrequency(p10_12));
	CHECK_EQUAL(4, RF.GetMeasureHarmonic(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p10_12));
	CHECK_EQUAL(4.84111e9, RF.GetMeasureLOFrequency(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureLOOffset(p10_12));
	CHECK_EQUAL(-7.0, RF.GetMeasureLevel(p10_12));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p10_12));
	CHECK_EQUAL(10e3, RF.GetMeasureResolutionBandwidth(p10_12));
	CHECK_EQUAL(5.12e6, RF.GetMeasureSampleRate(p10_12));
	CHECK_EQUAL(512, RF.GetMeasureSamples(p10_12));
	RF.StartMeasure(p10_12);
	//RF.ReadCalFactorsIF(p10_12, fm1d);
	//RF.ReadCalFactorsIF(p10_12, 1.11e6, fm);
	//RF.ReadCalFactorsIF(p10_12, 1.11e6, 1e3, fm);
	RF.ReadCalFactorsRF(p10_12, fm); CHECK_EQUAL(0.0, fm);
	RF.ReadDigitizerOverrangeFlag(p10_12, bm, UTL_VOID); 
	RF.ReadPower(p10_12, fm, UTL_VOID); 
	RF.ReadPowerUser(p10_12, 1.11e6, 1e3, fm, UTL_VOID);
	RF.ReadTimeDomain(p10_12, RF_DATA_CALIBRATED, fth, UTL_VOID);
	RF.ReadFrequencyDomain(p10_12, RF_LOG_DBM, RF_DATA_CALIBRATED, ffh, UTL_VOID);    
	RF.DeleteSetup("msr");


	printf("----- Testing RF_MEASURE_EXTENDED ------------\n");
	printf("----- SetMeasureHarmonics with 9GHz Harmonic Freq ------------<<<<<\n");
	RF.DefineSetup("msr", p10_12, RF_MEASURE_EXTENDED);
	RF.ResolveSetup("msr");
	RF.SetMeasureHarmonic(p10_12, -7.0, 2.25e9, 4, 10e3, 64);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p10_12));
	CHECK_EQUAL(RF32IsHB ? 163.84e6 : 81.92e6, RF.GetDigitizerConverterRate(p10_12));
	CHECK_EQUAL(RF32IsHB ? 32 : 16, RF.GetDigitizerDecimationRatio(p10_12));
	CHECK_EQUAL(1e9, RF.GetDigitizerFilterFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p10_12));
	CHECK_EQUAL(1, RF.GetDigitizerLoops(p10_12));
	CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(p10_12));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p10_12));
	CHECK_EQUAL(64, RF.GetMeasureAverages(p10_12));
	CHECK_EQUAL(111, RF.GetMeasureBin(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureDiplexerFrequency(p10_12));
	CHECK_EQUAL(50e6, RF.GetMeasureFilterFrequency(p10_12));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p10_12));
	CHECK_EQUAL(2.25e9, RF.GetMeasureFrequency(p10_12));
	CHECK_EQUAL(4, RF.GetMeasureHarmonic(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p10_12));
	CHECK_EQUAL(9.00111e+09, RF.GetMeasureLOFrequency(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureLOOffset(p10_12));
	CHECK_EQUAL(-7.0, RF.GetMeasureLevel(p10_12));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p10_12));
	CHECK_EQUAL(10e3, RF.GetMeasureResolutionBandwidth(p10_12));
	CHECK_EQUAL(5.12e6, RF.GetMeasureSampleRate(p10_12));
	CHECK_EQUAL(512, RF.GetMeasureSamples(p10_12));
	RF.StartMeasure(p10_12);
	//RF.ReadCalFactorsIF(p10_12, fm1d);
	//RF.ReadCalFactorsIF(p10_12, 1.11e6, fm);
	//RF.ReadCalFactorsIF(p10_12, 1.11e6, 1e3, fm);
	RF.ReadCalFactorsRF(p10_12, fm); CHECK_EQUAL(0.0, fm);
	RF.ReadDigitizerOverrangeFlag(p10_12, bm, UTL_VOID); 
	RF.ReadPower(p10_12, fm, UTL_VOID); 
	RF.ReadPowerUser(p10_12, 1.11e6, 1e3, fm, UTL_VOID);
	RF.ReadTimeDomain(p10_12, RF_DATA_CALIBRATED, fth, UTL_VOID);
	RF.ReadFrequencyDomain(p10_12, RF_LOG_DBM, RF_DATA_CALIBRATED, ffh, UTL_VOID);    
    
	printf("----- SetMeasureUser with 9GHz Harmonic Freq to use HMM 50MHz Filter-----<<<<<\n");
	RF.SetMeasureUser(p10_12, RF_REFLECTED, -7.0, 2.25e9, 1.11e6, RF_FILTER_LOW_PASS, 50e6, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 4);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p10_12));
	CHECK_EQUAL(RF32IsHB ? 163.84e6 : 81.92e6, RF.GetDigitizerConverterRate(p10_12));
	CHECK_EQUAL(RF32IsHB ? 32 : 16, RF.GetDigitizerDecimationRatio(p10_12));
	CHECK_EQUAL(1e9, RF.GetDigitizerFilterFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p10_12));
	CHECK_EQUAL(1, RF.GetDigitizerLoops(p10_12));
	CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(p10_12));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p10_12));
	CHECK_EQUAL(64, RF.GetMeasureAverages(p10_12));
	CHECK_EQUAL(111, RF.GetMeasureBin(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureDiplexerFrequency(p10_12));
	CHECK_EQUAL(50e6, RF.GetMeasureFilterFrequency(p10_12));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p10_12));
	CHECK_EQUAL(2.25e9, RF.GetMeasureFrequency(p10_12));
	CHECK_EQUAL(4, RF.GetMeasureHarmonic(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p10_12));
	CHECK_EQUAL(9.00111e+09, RF.GetMeasureLOFrequency(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureLOOffset(p10_12));
	CHECK_EQUAL(-7.0, RF.GetMeasureLevel(p10_12));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p10_12));
	CHECK_EQUAL(10e3, RF.GetMeasureResolutionBandwidth(p10_12));
	CHECK_EQUAL(5.12e6, RF.GetMeasureSampleRate(p10_12));
	CHECK_EQUAL(512, RF.GetMeasureSamples(p10_12));
	RF.StartMeasure(p10_12);
	RF.ReadCalFactorsRF(p10_12, fm); CHECK_EQUAL(0.0, fm);
	RF.ReadDigitizerOverrangeFlag(p10_12, bm, UTL_VOID); 
	RF.ReadPower(p10_12, fm, UTL_VOID); 
	RF.ReadPowerUser(p10_12, 1.11e6, 1e3, fm, UTL_VOID);
	RF.ReadTimeDomain(p10_12, RF_DATA_CALIBRATED, fth, UTL_VOID);
	RF.ReadFrequencyDomain(p10_12, RF_LOG_DBM, RF_DATA_CALIBRATED, ffh, UTL_VOID);    

	printf("----- SetMeasureUser with 9GHz Harmonic Freq to use HMM 200MHz Filter----<<<<<\n");
	RF.SetMeasureUser(p10_12, RF_REFLECTED, -7.0, 2.25e9, 1.11e6, RF_FILTER_LOW_PASS, 200e6, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 4);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p10_12));
	CHECK_EQUAL(RF32IsHB ? 163.84e6 : 81.92e6, RF.GetDigitizerConverterRate(p10_12));
	CHECK_EQUAL(RF32IsHB ? 32 : 16, RF.GetDigitizerDecimationRatio(p10_12));
	CHECK_EQUAL(1e9, RF.GetDigitizerFilterFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p10_12));
	CHECK_EQUAL(1, RF.GetDigitizerLoops(p10_12));
	CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(p10_12));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p10_12));
	CHECK_EQUAL(64, RF.GetMeasureAverages(p10_12));
	CHECK_EQUAL(111, RF.GetMeasureBin(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureDiplexerFrequency(p10_12));
	CHECK_EQUAL(200e6, RF.GetMeasureFilterFrequency(p10_12));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p10_12));
	CHECK_EQUAL(2.25e9, RF.GetMeasureFrequency(p10_12));
	CHECK_EQUAL(4, RF.GetMeasureHarmonic(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p10_12));
	CHECK_EQUAL(9.00111e+09, RF.GetMeasureLOFrequency(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureLOOffset(p10_12));
	CHECK_EQUAL(-7.0, RF.GetMeasureLevel(p10_12));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p10_12));
	CHECK_EQUAL(10e3, RF.GetMeasureResolutionBandwidth(p10_12));
	CHECK_EQUAL(5.12e6, RF.GetMeasureSampleRate(p10_12));
	CHECK_EQUAL(512, RF.GetMeasureSamples(p10_12));
	RF.StartMeasure(p10_12);
	RF.ReadCalFactorsRF(p10_12, fm); CHECK_EQUAL(0.0, fm);
	RF.ReadDigitizerOverrangeFlag(p10_12, bm, UTL_VOID); 
	RF.ReadPower(p10_12, fm, UTL_VOID); 
	RF.ReadPowerUser(p10_12, 1.11e6, 1e3, fm, UTL_VOID);
	RF.ReadTimeDomain(p10_12, RF_DATA_CALIBRATED, fth, UTL_VOID);
	RF.ReadFrequencyDomain(p10_12, RF_LOG_DBM, RF_DATA_CALIBRATED, ffh, UTL_VOID);    

	printf("----- SetMeasureUser with 9GHz Harmonic Freq to use HMM 800MHz Filter----<<<<<\n");
	RF.SetMeasureUser(p10_12, RF_REFLECTED, -7.0, 2.25e9, 1.11e6, RF_FILTER_LOW_PASS, 800e6, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 4);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p10_12));
	CHECK_EQUAL(RF32IsHB ? 163.84e6 : 81.92e6, RF.GetDigitizerConverterRate(p10_12));
	CHECK_EQUAL(RF32IsHB ? 32 : 16, RF.GetDigitizerDecimationRatio(p10_12));
	CHECK_EQUAL(1e9, RF.GetDigitizerFilterFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p10_12));
	CHECK_EQUAL(1, RF.GetDigitizerLoops(p10_12));
	CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(p10_12));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p10_12));
	CHECK_EQUAL(64, RF.GetMeasureAverages(p10_12));
	CHECK_EQUAL(111, RF.GetMeasureBin(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureDiplexerFrequency(p10_12));
	CHECK_EQUAL(800e6, RF.GetMeasureFilterFrequency(p10_12));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p10_12));
	CHECK_EQUAL(2.25e9, RF.GetMeasureFrequency(p10_12));
	CHECK_EQUAL(4, RF.GetMeasureHarmonic(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p10_12));
	CHECK_EQUAL(9.00111e+09, RF.GetMeasureLOFrequency(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureLOOffset(p10_12));
	CHECK_EQUAL(-7.0, RF.GetMeasureLevel(p10_12));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p10_12));
	CHECK_EQUAL(10e3, RF.GetMeasureResolutionBandwidth(p10_12));
	CHECK_EQUAL(5.12e6, RF.GetMeasureSampleRate(p10_12));
	CHECK_EQUAL(512, RF.GetMeasureSamples(p10_12));
	RF.StartMeasure(p10_12);
	RF.ReadCalFactorsRF(p10_12, fm); CHECK_EQUAL(0.0, fm);
	RF.ReadDigitizerOverrangeFlag(p10_12, bm, UTL_VOID); 
	RF.ReadPower(p10_12, fm, UTL_VOID); 
	RF.ReadPowerUser(p10_12, 1.11e6, 1e3, fm, UTL_VOID);
	RF.ReadTimeDomain(p10_12, RF_DATA_CALIBRATED, fth, UTL_VOID);
	RF.ReadFrequencyDomain(p10_12, RF_LOG_DBM, RF_DATA_CALIBRATED, ffh, UTL_VOID);    

	printf("----- SetMeasureUser with 9GHz Harmonic Freq and 25MHz Occupied Bandwidth to use HMM 50MHz Filter-----<<<<<\n");
	RF.SetMeasureUser(p10_12, RF_REFLECTED, -7.0, 2.25e9, 1.11e6, 25e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 4);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p10_12));
	CHECK_EQUAL(RF32IsHB ? 163.84e6 : 81.92e6, RF.GetDigitizerConverterRate(p10_12));
	CHECK_EQUAL(RF32IsHB ? 32 : 16, RF.GetDigitizerDecimationRatio(p10_12));
	CHECK_EQUAL(1e9, RF.GetDigitizerFilterFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p10_12));
	CHECK_EQUAL(1, RF.GetDigitizerLoops(p10_12));
	CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(p10_12));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p10_12));
	CHECK_EQUAL(64, RF.GetMeasureAverages(p10_12));
	CHECK_EQUAL(111, RF.GetMeasureBin(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureDiplexerFrequency(p10_12));
	CHECK_EQUAL(50e6, RF.GetMeasureFilterFrequency(p10_12));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p10_12));
	CHECK_EQUAL(2.25e9, RF.GetMeasureFrequency(p10_12));
	CHECK_EQUAL(4, RF.GetMeasureHarmonic(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p10_12));
	CHECK_EQUAL(9.00111e+09, RF.GetMeasureLOFrequency(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureLOOffset(p10_12));
	CHECK_EQUAL(-7.0, RF.GetMeasureLevel(p10_12));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p10_12));
	CHECK_EQUAL(25e6, RF.GetMeasureOccupiedBandwidth(p10_12));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p10_12));
	CHECK_EQUAL(10e3, RF.GetMeasureResolutionBandwidth(p10_12));
	CHECK_EQUAL(5.12e6, RF.GetMeasureSampleRate(p10_12));
	CHECK_EQUAL(512, RF.GetMeasureSamples(p10_12));
	RF.StartMeasure(p10_12);
	RF.ReadCalFactorsRF(p10_12, fm); CHECK_EQUAL(0.0, fm);
	RF.ReadDigitizerOverrangeFlag(p10_12, bm, UTL_VOID); 
	RF.ReadPower(p10_12, fm, UTL_VOID); 
	RF.ReadPowerUser(p10_12, 1.11e6, 1e3, fm, UTL_VOID);
	RF.ReadTimeDomain(p10_12, RF_DATA_CALIBRATED, fth, UTL_VOID);
	RF.ReadFrequencyDomain(p10_12, RF_LOG_DBM, RF_DATA_CALIBRATED, ffh, UTL_VOID);    

	printf("----- SetMeasureUser with 9GHz Harmonic Freq and 100MHz Occupied Bandwidth to use HMM 200MHz Filter-----<<<<<\n");
	RF.SetMeasureUser(p10_12, RF_REFLECTED, -7.0, 2.25e9, 1.11e6, 100e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 4);
	RF.Prepare();
	CHECK_EQUAL(200e6, RF.GetMeasureFilterFrequency(p10_12));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p10_12));
	CHECK_EQUAL(2.25e9, RF.GetMeasureFrequency(p10_12));
	CHECK_EQUAL(4, RF.GetMeasureHarmonic(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(p10_12));
	CHECK_EQUAL(9.00111e+09, RF.GetMeasureLOFrequency(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureLOOffset(p10_12));
	CHECK_EQUAL(-7.0, RF.GetMeasureLevel(p10_12));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p10_12));
	CHECK_EQUAL(100e6, RF.GetMeasureOccupiedBandwidth(p10_12));
	CHECK_EQUAL(10e3, RF.GetMeasureResolutionBandwidth(p10_12));
	RF.StartMeasure(p10_12);

	printf("----- SetMeasureUser with 16GHz Harmonic Freq and 100MHz Occupied Bandwidth to use HMM 200MHz Filter-----<<<<<\n");
	RF.SetMeasureUser(p10_12, RF_REFLECTED, -7.0, 8e9, 1.11e6, 100e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 2);
	RF.Prepare();
	CHECK_EQUAL(200e6, RF.GetMeasureFilterFrequency(p10_12));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p10_12));
	CHECK_EQUAL(8e9, RF.GetMeasureFrequency(p10_12));
	CHECK_EQUAL(2, RF.GetMeasureHarmonic(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(p10_12));
	CHECK_EQUAL(16.00111e+09, RF.GetMeasureLOFrequency(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureLOOffset(p10_12));
	CHECK_EQUAL(-7.0, RF.GetMeasureLevel(p10_12));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p10_12));
	CHECK_EQUAL(100e6, RF.GetMeasureOccupiedBandwidth(p10_12));
	CHECK_EQUAL(10e3, RF.GetMeasureResolutionBandwidth(p10_12));
	RF.StartMeasure(p10_12);

	printf("----- SetMeasureUser with 18GHz Harmonic Freq and 100MHz Occupied Bandwidth to use HMM 200MHz Filter-----<<<<<\n");
	RF.SetMeasureUser(p10_12, RF_REFLECTED, -7.0, 6e9, 1.11e6, 100e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 3);
	RF.Prepare();
	CHECK_EQUAL(200e6, RF.GetMeasureFilterFrequency(p10_12));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p10_12));
	CHECK_EQUAL(6e9, RF.GetMeasureFrequency(p10_12));
	CHECK_EQUAL(3, RF.GetMeasureHarmonic(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(p10_12));
	CHECK_EQUAL((18.00111e9), RF.GetMeasureLOFrequency(p10_12));
	CHECK_EQUAL(1.11e6, RF.GetMeasureLOOffset(p10_12));
	CHECK_EQUAL(-7.0, RF.GetMeasureLevel(p10_12));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p10_12));
	CHECK_EQUAL(100e6, RF.GetMeasureOccupiedBandwidth(p10_12));
	CHECK_EQUAL(10e3, RF.GetMeasureResolutionBandwidth(p10_12));
	RF.StartMeasure(p10_12);

	printf("----- SetMeasureUser with 21GHz Harmonic Freq ------>>>>   Error Expected Harmonic Frequency out of range  <<<<<------\n");
	RF.SetMeasureUser(p10_12, RF_REFLECTED, -7.0, 7e9, 1.11e6, 100e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 3);
	RF.DeleteSetup("msr");

	printf("----- SetMeasureUser with 16GHz Harmonic Freq Non-HMM Pin ------>>>>   Error Expected Invalid HMM RF Pins  <<<<<------ \n");
	RF.DefineSetup("msr", p78, RF_MEASURE_EXTENDED);
	RF.ResolveSetup("msr");
	RF.SetMeasureUser(p78, RF_REFLECTED, -7.0, 8e9, 1.11e6, 100e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 2);
	RF.DeleteSetup("msr");

	printf("----- SetMeasureHarmonics with 9GHz Harmonic Freq to use HMM and Log Amp Detector------>>>>   Error Expected ------------<<<<<\n");
	RF.DefineSetup("msr_det", p10_12, RF_MEASURE_LOG_AMP);
	RF.ResolveSetup("msr_det");
	RF.SetMeasureHarmonic(p10_12, 0, 2.25e9, 4, 10e3, 64);
	RF.DeleteSetup("msr_det");

	printf("----- SPR 159043 ---- SetMeasureUser Harmonic with level less than -10dBm ------\n");
	RF.DefineSetup("msr", p10_12, RF_MEASURE);
	RF.ResolveSetup("msr");
	RF.SetMeasureUser(p10_12, RF_REFLECTED, -17.0, 2e9, 1.11e6, 100e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 3);
	RF.Prepare();
	CHECK_EQUAL(3, RF.GetMeasureHarmonic(p10_12));
	CHECK_EQUAL(-17.0, RF.GetMeasureLevel(p10_12));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p10_12));

	printf("----- SPR 159043 ---- SetMeasureHarmonics with level less than -10dBm -----------\n");
	RF.SetMeasureHarmonic(p10_12, -17.0, 1.21e9, 4, 10e3, 64);
	RF.Prepare();
	CHECK_EQUAL(4, RF.GetMeasureHarmonic(p10_12));
	CHECK_EQUAL(-17.0, RF.GetMeasureLevel(p10_12));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p10_12));
	RF.DeleteSetup("msr");
}
#endif


#if TEST_CONSTRAINTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTRAINTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Constraints)
{
  // display test
  printf("##### Invalid Constraints #########################################\n");
  RF.DefineSetup("setup", pODD, RF_SOURCE_2TONE_MOD, RF_GEN_SPLIT);
  RF.DefineSetup("setup", p10_12, RF_MEASURE);
  RF.ResolveSetup("setup");

  printf("----- Level Tone 1 ------------------------------------------------\n");
  RF.SetSource(pODD, -200, 1e9, -20, 2e9);
  RF.SetSource(pODD, 40, 1e9, -20, 2e9);
  printf("----- Frequency Tone 1 --------------------------------------------\n");
  RF.SetSource(pODD, -20, 1e5, -20, 1e9);
  RF.SetSource(pODD, -20, 9e9, -20, 1e9);
  printf("----- Level Tone 2 ------------------------------------------------\n");
  RF.SetSource(pODD, -10, 2e9, -100, 3e9);
  RF.SetSource(pODD, -10, 2e9, 50, 3e9);
  printf("----- Frequency Tone 2 --------------------------------------------\n");
  RF.SetSource(pODD, -10, 2e9, -20, 1e3);
  RF.SetSource(pODD, -10, 2e9, -20, 9e9);
  printf("----- Measure Mode ------------------------------------------------\n");
  RF.SetMeasure(p10_12, (RF_MEASURE_MODE)100, -20.0, 1.2e9, 30.0e3);
  printf("----- Frequency ---------------------------------------------------\n");
  RF.SetMeasure(p10_12, RF_REFLECTED, -20.0, 9e6, 30.0e3);
  RF.SetMeasure(p10_12, RF_REFLECTED, -20.0, 8.1e9, 30.0e3);
  printf("----- Resolution Bandwidth ----------------------------------------\n");
  RF.SetMeasure(p10_12, RF_REFLECTED, -20.0, 1.2e9, -1);
  RF.SetMeasure(p10_12, RF_REFLECTED, -20.0, 1.2e9, 101.0e3);
  printf("----- Averages ----------------------------------------------------\n");
  RF.SetMeasure(p10_12, RF_REFLECTED, -20.0, 1.2e9, 30.0e3, 0, RF_AVERAGE_POWER);
  RF.SetMeasure(p10_12, RF_REFLECTED, -20.0, 1.2e9, 30.0e3, 65537, RF_AVERAGE_POWER);
  printf("----- Average Mode ------------------------------------------------\n");
  RF.SetMeasure(p10_12, RF_REFLECTED, -20.0, 1.2e9, 30.0e3, 4, (RF_AVERAGE_MODE)100);
  printf("----- Measure Mode ------------------------------------------------\n");
  RF.SetMeasureUser(p10_12, (RF_MEASURE_MODE)100, -14, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  printf("----- Level -------------------------------------------------------\n");
  RF.SetMeasureUser(p10_12, RF_INCIDENT, -175.0, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  RF.SetMeasureUser(p10_12, RF_INCIDENT, 24.0, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  printf("----- Frequency ---------------------------------------------------\n");
  RF.SetMeasureUser(p10_12, RF_INCIDENT, -14.0, 9e6, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  RF.SetMeasureUser(p10_12, RF_INCIDENT, -14.0, 8.1e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  printf("----- LO Offset ---------------------------------------------------\n");
  RF.SetMeasureUser(p10_12, RF_INCIDENT, -14.0, 1.33e9, -301e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  RF.SetMeasureUser(p10_12, RF_INCIDENT, -14.0, 1.33e9, 301e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  printf("----- Filter Type -------------------------------------------------\n");
  RF.SetMeasureUser(p10_12, RF_INCIDENT, -14.0, 1.33e9, -1.2e6, (RF_FILTER_TYPE)100, 44e6, 19e6);
  printf("----- Filter Frequency --------------------------------------------\n");
  RF.SetMeasureUser(p10_12, RF_INCIDENT, -14.0, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, -1, 19e6);
  printf("----- Diplexer Frequency ------------------------------------------\n");
  RF.SetMeasureUser(p10_12, RF_INCIDENT, -14.0, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, -1);
  printf("----- Occupied Bandwidth ------------------------------------------\n");
  RF.SetMeasureUser(p10_12, RF_INCIDENT, -14.0, 1.33e9, -1.2e6, -1);
  RF.SetMeasureUser(p10_12, RF_INCIDENT, -14.0, 1.33e9, -1.2e6, 201e6);
  printf("----- Harmonic Number ---------------------------------------------\n");
  RF.SetMeasureUser(p10_12, RF_REFLECTED, -14, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 0);
  printf("----- Sample Rate -------------------------------------------------\n");
  RF.SetDigitizer(p10_12, 762.0, 8192, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  RF.SetDigitizer(p10_12, 736e6, 8192, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  printf("----- Samples -----------------------------------------------------\n");
  RF.SetDigitizer(p10_12, 50e6, 0, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  RF.SetDigitizer(p10_12, 50e6, 16*1024*1024+1, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  printf("----- Filter Frequency --------------------------------------------\n");
  RF.SetDigitizer(p10_12, 50e6, 8192, -1, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  printf("----- Precision ---------------------------------------------------\n");
  RF.SetDigitizer(p10_12, 50e6, 8192, 19e6, (RF_PRECISION)100, 1, RF_AVERAGE_UTP, 1, false);
	RF.DeleteSetup("setup");

}
#endif

#if TEST_ERROR_MSGS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Error Messages
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ErrorMessages)
{
  // display test
  printf("##### Error Messages ##############################################\n");
  RF.DefineSetup("setup", pODD, RF_SOURCE_2TONE, RF_GEN_SPLIT);
  RF.DefineSetup("setup", p10_12, RF_MEASURE);
  RF.ResolveSetup("setup");

  printf("----- Frequency ---------------------------------------------------\n");
  RF.SetMeasure(p10_12, RF_SCALAR, FM1D(-20.0, -30.0), FM1D(1e9, 2e9), FM1D(30.0e3, 30.0e3));
  printf("----- Resolution Bandwidth ----------------------------------------\n");
  RF.SetMeasure(p10_12, RF_SCALAR, FM1D(-20.0, -30.0), FM1D(1e9, 1e9), FM1D(30.0e3, 100.0e3));

  // SPR 137759
	printf("----- SPR 137759: Invalid Setup name -----------------------------\n");
	StringS1D preExistingSetups = RF.GetSetups();
	while (preExistingSetups != UTL_VOID)
	{
		RF.DeleteSetup(preExistingSetups[0]);
		preExistingSetups = RF.GetSetups();
	}
	StringS noname;
	RF.DefineSetup(noname, "pinsrc12", RF_SOURCE_CW);
	StringS1D Setups = RF.GetSetups();
	CHECK_EQUAL(UTL_VOID, Setups); 

	RF.DeleteSetup("setup");
	RF.DefineSetup("setup", p10_12, RF_MEASURE_EXTENDED);
	RF.ResolveSetup("setup");

	// SPR 158950
	printf("----- SPR 158950: HB Bandpass Filter in Extended Measure --------\n");
	RF.SetDigitizer(p10_12, 16e6, 8192, (DSPFilterTypeS)DSP_FILTER_BANDPASS, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
}
#endif


#if TEST_INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Initialize)
{
  // display test
  printf("##### Initialize ##################################################\n");

	// initialize hardware
	RF.Initialize();

	// check source defaults (have to create a setup)
  printf("----- Source Defaults ---------------------------------------------\n");
  CHECK(RF.GetSourceLevel(p9_11)							== FM(0.0));
  CHECK(RF.GetSourceFrequency(p9_11)					== FM(0.0));
  CHECK(RF.GetSourceConnectState(p9_11)				== EM<CONNECT_STATE>(CONNECT_OFF));
  CHECK(RF.GetModulationState(p9_11) == BM(false));
  CHECK(RF.GetSourceLevelOffset(p9_11) == FM(0.0));
	CHECK(RF.GetSourceNoiseFrequency(p9_11)			== FM(0.0));
  CHECK(RF.GetNoiseSource(p9_11) == EM<RF_NOISE_SOURCE>(RF_NOISE_OFF));
  CHECK(RF.GetSourceNoiseConnectState(p9_11) == EM<CONNECT_STATE>(CONNECT_OFF));

	// check source modulation defaults (need a setup)
	printf("----- Modulation Defaults -----------------------------------------\n");
	RF.DefineSetup("setup", p9_11, RF_SOURCE_MOD);
	RF.ResolveSetup("setup");
	// FIX CHECK(RF.GetAWGCarrier(p9_11, RF_MODULATION_I) 											== FM(0.0));
	CHECK(RF.GetAWGQInversion(p9_11, RF_MODULATION_I) 									== EM<DSP_Q_INVERSION>(DSP_Q_NORMAL));
  // FIX CHECK(RF.GetAWGConnectState(p9_11, RF_MODULATION_I) == EM<CONNECT_STATE>(CONNECT_OFF));
  // FIX CHECK(RF.GetAWGCommonModeOffset(p9_11, RF_MODULATION_I) == FM(0.0));
  // FIX CHECK(RF.GetAWGGain(p9_11, DSP_ANALOG_GAIN, RF_MODULATION_I) == FM(1.0));
  CHECK(RF.GetAWGGain(p9_11, DSP_DIGITAL_GAIN, RF_MODULATION_I) == FM(1.0));
  // FIX CHECK(RF.GetAWGInterpolationRatio(p9_11, RF_MODULATION_I) == UM(1));
	CHECK(RF.GetAWGMarkerState(p9_11, DSP_MARKER_1, RF_MODULATION_I)		== BM(false));
	CHECK(RF.GetAWGMarkerState(p9_11, DSP_MARKER_2, RF_MODULATION_I) 		== BM(false));
	CHECK(RF.GetAWGMarkerState(p9_11, DSP_MARKER_ALL, RF_MODULATION_I)	== BM(false));
  // FIX CHECK(RF.GetAWGInterpolationRatio(p9_11, RF_MODULATION_I) 					== UM(1));
	CHECK(RF.GetAWGUpconversionMode(p9_11, RF_MODULATION_I) 						== BM(false));
  RF.DeleteSetup("setup");

  // check measure defaults
  printf("----- Measure Defaults --------------------------------------------\n");
  CHECK(RF.GetMeasureMode(p10_12) == EM<RF_MEASURE_MODE>(RF_SCALAR));
  CHECK(RF.GetMeasureLevel(p10_12) == FM(0.0));
  CHECK(RF.GetMeasureFrequency(p10_12) == FM(0.0));
  CHECK(RF.GetMeasureResolutionBandwidth(p10_12) == FM(0.0));
  CHECK(RF.GetMeasureAverages(p10_12) == UM(1));
  CHECK(RF.GetMeasureAverageMode(p10_12) == EM<RF_AVERAGE_MODE>(RF_AVERAGE_UTP));
  CHECK(RF.GetMeasureLOOffset(p10_12) == FM(0.0));
  CHECK(RF.GetMeasureFilterType(p10_12) == EM<RF_FILTER_TYPE>(RF_FILTER_BAND_PASS));
  CHECK(RF.GetMeasureFilterFrequency(p10_12) == FM(0.0));
  CHECK(RF.GetMeasureDiplexerFrequency(p10_12) == FM(0.0));
  CHECK(RF.GetMeasureOccupiedBandwidth(p10_12) == FM(0.0));
  CHECK(RF.GetMeasureSampleRate(p10_12) == FM(0.0));
  CHECK(RF.GetMeasureSamples(p10_12) == UM(1));
  CHECK(RF.GetDigitizerPrecision(p10_12) == EM<RF_PRECISION>(RF_LOW_PRECISION));
  CHECK(RF.GetDigitizerCarrier(p10_12) == FM(0.0));
  CHECK(RF.GetDigitizerLOFrequency(p10_12) == FM(0.0));
  CHECK(RF.GetDigitizerIFFrequency(p10_12) == FM(0.0));
  CHECK(RF.GetDigitizerLoops(p10_12) == UM(1));
  CHECK(RF.GetMeasureNoiseSourceFrequency(p10_12) == FM(0.0));
  CHECK(RF.GetMeasureNoiseDUTGain(p10_12) == FM(0.0));
  CHECK(RF.GetMeasureSequenceMode(p10_12) == EM<RF_SEQUENCE_MODE>(RF_SEQUENCE_INTERNAL));
  CHECK(RF.GetMeasureVectorWait(p10_12) == FM(0.0));
  CHECK(RF.GetMeasureHarmonic(p10_12) == UM(1));
  CHECK(RF.GetMeasureIFFrequency(p10_12) == FM(0.0));
  CHECK(RF.GetMeasureBin(p10_12) == UM(1));
  CHECK(RF.GetMeasureLOFrequency(p10_12) 					== FM(0.0));
  CHECK(RF.GetMeasureLevelOffset(p10_12) == FM(0.0));
  CHECK(RF.GetMeasureRFGain(p10_12) == FM(0.0));
  CHECK(RF.GetMeasureIFGain(p10_12) == FM(0.0));
  CHECK(RF.GetInvalidMeasureValue(p10_12) == FM(UTL_FAIL_VALUE));
  CHECK(RF.GetQuietMode() == false);
  CHECK(RF.GetPathMode(p10_12) == EM<RF_PATH_MODE>(RF_PATH_NORMAL));
  CHECK(RF.GetIFOutputConnectState(p10_12) == EM<CONNECT_STATE>(CONNECT_OFF));

	// check measure digitizer defaults (need setup)
	printf("----- Digitizer Defaults ------------------------------------------\n");
	RF.DefineSetup("setup", p10_12, RF_MEASURE);
	RF.ResolveSetup("setup");
	// FIX CHECK(RF.GetDigitizerConverterRate(p10_12) == FM(0.0));
	// FIX CHECK(RF.GetDigitizerDecimationRatio(p10_12) == UM(0, 0));
	// FIX CHECK(RF.GetDigitizerFilterFrequency(p10_12) == FM(0.0));
  RF.DeleteSetup("setup");
}
#endif



#if TEST_ADD_CAL_FREQ
TEST(AddCalFreq)
{
    printf("##### AddCalFreq ##################################################\n");
    int ii = 0;

    StringS csvFile("/tmp/RF32AddCalFreqTest.csv");

    // RF_CAL_SETUP_MODE_SOURCE
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_SOURCE, 0, UTL_VOID, 100e6);
    for (ii=1; ii <=32; ii++)
    {
	RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_SOURCE, ii, ii*100e6);
    }
    
    // RF_CAL_SETUP_MODE_MEASURE
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, 0, ii*100e6);
    for (ii=1; ii <= 32; ii++)
    {
	RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, ii, ii*100e6);
    }

    // RF_CAL_SETUP_MODE_NOISE
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_NOISE, 0, ii*100e6);
    for (ii=1; ii <= 32; ii++)
    {
	RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_NOISE, ii, ii*100e6);
    }

    // RF_CAL_SETUP_MODE_VECTOR w/ 1port
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_VECTOR, 0, (ii*100e6)+0.123456789012345);
    for (ii=1; ii <= 32; ii++)
    {
	RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_VECTOR, ii, (ii*100e6)+0.246802468024680);
    }

    // RF_CAL_SETUP_MODE_VECTOR w/ 2 ports
    for (ii=1; ii <= 31; ii+=2)
    {
	RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_VECTOR, ii, ii+1, (ii*100e6)+0.123456789012345);
    }

    // RF_CAL_SETUP_MODE_VECTOR w/ 2 ports and Level
    for (ii=1; ii <= 31; ii+=2)
    {
	RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_VECTOR, ii, ii+1, ii*100e6, ii+0.123456789012345);
    }


    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_ALL, 9.90123456789012345e9);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_1  , 8.89012345678901234e9);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_2  , 4.45678901234567890e9);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_3  , 2.23456789012345678e9);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_4  , 1.12345678901234567e9);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_5  , 100.111111111111111e6);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_10 , 10.2222222222222222e6);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_15 , 1.33333333333333333e6);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_20 , 100.444444444444444e3);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_25 , 10.5555555555555555e3);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_30 , 1.66666666666666666e3);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_32 , 100.777777777777777e0);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_ALL, 10.8888888888888888e0);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_ALL, 1.99999999999999999e0);
}
#endif

