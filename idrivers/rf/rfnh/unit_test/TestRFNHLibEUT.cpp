//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestRFNHLibEUT.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-10-30 jfulco created as TestRF32LibEUT.cpp
// 2014-03-25 bjoss adapted from TestRF32LibEUT.cpp for Nighthawk RF
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

//#include <UTLErrorHandlerSA.hxx>
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS     BS   (bool v1)                                    { BoolS     v;      v = v1;                                                                                 return v; }
UnsignedS US   (unsigned int v1)                            { UnsignedS v;      v = v1;                                                                                 return v; }
FloatS    FS   (double v1)                                  { FloatS    v;      v = v1;                                                                                 return v; }
StringS   SS   (const char* v1)                             { StringS   v;      v = v1;                                                                                 return v; }
StringS1D S1D (const char* v1)                              { StringS1D v(1);   v[0] = v1;                                                                              return v; }
StringS1D S1D (const char* v1, const char* v2)              { StringS1D v(2);   v[0] = v1;            v[1] = v2;                                                        return v; }
BoolM     BM   (bool v1, bool v2)                           { BoolM     v;      v[SITE_1] = v1;       v[SITE_2] = v2;                                                   return v; }
UnsignedM UM   (unsigned int v1, unsigned int v2)           { UnsignedM v;      v[SITE_1] = v1;       v[SITE_2] = v2;                                                   return v; }
FloatM    FM   (double v1, double v2)                       { FloatM    v;      v[SITE_1] = v1;       v[SITE_2] = v2;                                                   return v; }
BoolM1D   BM1D (bool v1, bool v2, bool v3, bool v4)         { BoolM1D   v(2);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    v[SITE_1][1] = v3;    v[SITE_2][1] = v4;    return v; }
FloatM1D  FM1D (double v1, double v2)                       { FloatM1D  v(2);   v[SITE_1][0] = v1;v[SITE_1][1] = v2; return v; }
FloatM1D  FM1D (double v1, double v2, double v3, double v4) { FloatM1D  v(2);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    v[SITE_1][1] = v3;    v[SITE_2][1] = v4;    return v; }

template <typename E> EnumS<E>    ES    (E v1)                    { EnumS<E>    v;    v = v1;                                                                     return v; }
template <typename E> EnumM<E>    EM    (E v1, E v2)              { EnumM<E>    v;    v[SITE_1] = v1; v[SITE_2] = v2;                                             return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2)              { EnumM1D<E>  v(1); v[SITE_1][0] = v1; v[SITE_2][0] = v2;                                       return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2, E v3, E v4)  { EnumM1D<E>  v(2); v[SITE_1][0] = v1; v[SITE_2][0] = v2; v[SITE_1][1] = v3; v[SITE_2][1] = v4; return v; }


  void DebugDumpSyncTable(const char *Name)
  {
    BaseSymbol *symb = TR_FindSymbol(Name);
    if (symb != NULL) 
    {
      symb -> DebugDump(stdout, 0, "");
    }
  }
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TESTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

PinM p12;
PinM p34;
PinM p56;
PinML p1234;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Pins)
{
  // display test
  printf("##### Pins ########################################################\n");

  // create pins
  p12 = "pinsrc12";
  CHECK(p12.Valid());
  p34 = "pinsrc34";
  CHECK(p34.Valid());
  p1234 += p12;
  p1234 += p34;
  CHECK(p1234.Valid());
  p56 = "pinmsr56";
  CHECK(p56.Valid());
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Defaults)
{
  int waitt = 0;
  while(waitt)
  {
    TIME.Wait(1);
    printf("Waiting\n");
  }
  
  // display test
  printf("##### Defaults ####################################################\n");
  // check source defaults (have to create a setup)
  printf("----- Source Defaults ---------------------------------------------\n");
  CHECK(RF.GetSourceLevel(p12)							== FM(0.0, 0.0));
  CHECK(RF.GetSourceFrequency(p12)					== FM(0.0, 0.0));
  CHECK(RF.GetSourceConnectState(p12)				== EM<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
  CHECK(RF.GetModulationState(p12) == BM(false, false));
  CHECK(RF.GetSourceLevelOffset(p12) == FM(0.0, 0.0));

  // check source modulation defaults (need a setup)
  printf("----- Modulation Defaults -----------------------------------------\n");
  RF.DefineSetup("setup", p12, RF_SOURCE_MOD);
  RF.ResolveSetup("setup");
  CHECK(RF.GetAWGCarrier(p12, RF_MODULATION_I) 											== FM(0.0, 0.0));
  CHECK(RF.GetAWGQInversion(p12, RF_MODULATION_I) 									== EM<DSP_Q_INVERSION>(DSP_Q_NORMAL, DSP_Q_NORMAL));
  CHECK(RF.GetAWGConnectState(p12, RF_MODULATION_I) == EM<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
  CHECK(RF.GetAWGCommonModeOffset(p12, RF_MODULATION_I) == FM(0.0, 0.0));
  CHECK(RF.GetAWGGain(p12, DSP_ANALOG_GAIN, RF_MODULATION_I) == FM(1.0, 1.0));
  CHECK(RF.GetAWGGain(p12, DSP_DIGITAL_GAIN, RF_MODULATION_I) == FM(0.0, 0.0));
  CHECK(RF.GetAWGInterpolationRatio(p12, RF_MODULATION_I) == UM(1, 1));
  CHECK(RF.GetAWGMarkerState(p12, DSP_MARKER_1, RF_MODULATION_I)		== BM(false, false));
  CHECK(RF.GetAWGMarkerState(p12, DSP_MARKER_2, RF_MODULATION_I) 		== BM(false, false));
  CHECK(RF.GetAWGMarkerState(p12, DSP_MARKER_ALL, RF_MODULATION_I)	== BM(false, false));
  CHECK(RF.GetAWGInterpolationRatio(p12, RF_MODULATION_I) == UM(1, 1));
  CHECK(RF.GetAWGUpconversionMode(p12, RF_MODULATION_I) 						== BM(false, false));
  CHECK(RF.GetAWGSamplingMode(p12, RF_MODULATION_I) == EM<RF_SAMPLING_MODE>(RF_SAMPLING_AUTO, RF_SAMPLING_AUTO));

  RF.DeleteSetup("setup");

  // check measure defaults
  printf("----- Measure Defaults --------------------------------------------\n");
  CHECK(RF.GetMeasureMode(p56) == EM<RF_MEASURE_MODE>(RF_SCALAR, RF_SCALAR));
  CHECK(RF.GetMeasureLevel(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureFrequency(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureResolutionBandwidth(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureAverages(p56) == UM(1, 1));
  CHECK(RF.GetMeasureAverageMode(p56) == EM<RF_AVERAGE_MODE>(RF_AVERAGE_UTP, RF_AVERAGE_UTP));
  CHECK(RF.GetMeasureLOOffset(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureFilterType(p56) == EM<RF_FILTER_TYPE>(RF_FILTER_BAND_PASS, RF_FILTER_BAND_PASS));
  CHECK(RF.GetMeasureFilterFrequency(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureDiplexerFrequency(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureOccupiedBandwidth(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureSampleRate(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureSamples(p56) == UM(1, 1));
  CHECK(RF.GetDigitizerPrecision(p56) == EM<RF_PRECISION>(RF_HIGH_PRECISION, RF_HIGH_PRECISION));
  CHECK(RF.GetDigitizerCarrier(p56) == FM(0.0, 0.0));
  CHECK(RF.GetDigitizerLOFrequency(p56) == FM(0.0, 0.0));
  CHECK(RF.GetDigitizerIFFrequency(p56) == FM(0.0, 0.0));
  CHECK(RF.GetDigitizerLoops(p56) == UM(1, 1));
  //not supported CHECK(RF.GetMeasureNoiseSourceFrequency(p56) == FM(0.0, 0.0));
  //not supported CHECK(RF.GetMeasureNoiseDUTGain(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureSequenceMode(p56) == EM<RF_SEQUENCE_MODE>(RF_SEQUENCE_INTERNAL, RF_SEQUENCE_INTERNAL));
  //not supported CHECK(RF.GetMeasureVectorWait(p56) == FM(0.0, 0.0));
  //not supported CHECK(RF.GetMeasureHarmonic(p56) == UM(1, 1));
  CHECK(RF.GetMeasureIFFrequency(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureBin(p56) == UM(1, 1));
  CHECK(RF.GetMeasureLOFrequency(p56) 					== FM(0.0, 0.0));
  CHECK(RF.GetMeasureLevelOffset(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureRFGain(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureIFGain(p56) == FM(0.0, 0.0));
  CHECK(RF.GetInvalidMeasureValue(p56) == FM(0.0, 0.0));
  CHECK(RF.GetTimeout() == FS(1.0));
  CHECK(RF.GetQuietMode() == BS(false));
  CHECK(RF.GetPathMode(p56) == EM<RF_PATH_MODE>(RF_PATH_NORMAL, RF_PATH_NORMAL));
  CHECK(RF.GetIFOutputConnectState(p56) == EM<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));

  // check measure digitizer defaults (need setup)
  printf("----- Digitizer Defaults ------------------------------------------\n");
  RF.DefineSetup("setup", p56, RF_MEASURE);
  RF.ResolveSetup("setup");
  CHECK(RF.GetDigitizerConverterRate(p56) == FM(0.0, 0.0));
  CHECK_EQUAL( UM(0, 0), RF.GetDigitizerDecimationRatio(p56) ); 
  //not supported CHECK(RF.GetDigitizerFilterFrequency(p56) == FM(0.0, 0.0));
  RF.DeleteSetup("setup");
}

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

  // setups
  printf("----- DefineSetup -------------------------------------------------\n");
  RF.DefineSetup(SS("setup"),  p12, RFSetupModeS(RF_SOURCE_CW));
	RF.DeleteSetup(SS("setup"));
  RF.DefineSetup(SS("setup"), p12, RFSetupModeS(RF_SOURCE_MOD), RFResourceModeS(RF_GEN_SPLIT));
	RF.DeleteSetup(SS("setup"));
  RF.DefineSetup(SS("setup"), p12, p34, RFSetupModeS(RF_MEASURE));
	RF.DeleteSetup(SS("setup"));
  RF.DefineSetup(SS("setup"), p12, p34, RFSetupModeS(RF_SOURCE_2TONE), RFResourceModeS(RF_GEN_RESERVED));
	RF.DeleteSetup(SS("setup"));
	RF.DefineSetup(SS("setup"),  p12, RFSetupModeS(RF_SOURCE_CW));
  
  printf("----- ResolveSetup ------------------------------------------------\n");
	RF.ResolveSetup(SS("setup"));
    //SerMapIter MapIter("map");
	//RF.ResolveSetup(SS("setup"), SS("map"));
  
  printf("----- GetSetupMode ------------------------------------------------\n");
  RFSetupModeS gsms = RF.GetSetupMode(p12);
  printf("----- GetResourceMode ---------------------------------------------\n");
  RFResourceModeS grms = RF.GetResourceMode(p12);
  printf("----- SelectSetup -------------------------------------------------\n");
  RF.SelectSetup(SS("setup"));
  printf("----- GetCurrentSetup ---------------------------------------------\n");
  ss = RF.GetCurrentSetup(RF_SETUP_SRC);
  printf("----- GetSetups ---------------------------------------------------\n");
  StringS1D ss1(10, "junk");
  ss1 = RF.GetSetups();
  printf("----- DeleteSetup -------------------------------------------------\n");
  RF.DeleteSetup(SS("setup"));

  // source (setups needed)
  printf("----- SetSource ---------------------------------------------------\n");
  RF.DefineSetup("setup", p1234, RF_SOURCE_CW);
  RF.ResolveSetup("setup");

  RF.SetSource(p1234, FM(-10.0, -20.0), FM(1e9, 2e9));
  RF.SetSource(p1234, FM(-10.0, -20.0), FM(1e9, 2e9), RF_PERFORMANCE_HIGH_LINEARITY);
  RF.SetSource(p1234, FM1D(-10.0, -20.0, -10.0, -20.0), FM1D(1e9, 2e9, 1e9, 2e9));
  RF.SetSource(p1234, FM1D(-10.0, -20.0, -10.0, -20.0), FM1D(1e9, 2e9, 1e9, 2e9), RF_PERFORMANCE_HIGH_SNR);
  RF.DeleteSetup("setup");

  RF.DefineSetup("setup", p1234, RF_SOURCE_MOD);
  RF.ResolveSetup("setup");
  RF.SetSource(p1234, FM(-10.0, -20.0), FM(1e9, 2e9));
  RF.SetSource(p1234, FM(-10.0, -20.0), FM(1e9, 2e9),RF_PERFORMANCE_HIGH_LINEARITY);
  RF.SetSource(p1234, FM1D(-10.0, -20.0, -10.0, -20.0), FM1D(1e9, 2e9, 1e9, 2e9));
  RF.SetSource(p1234, FM1D(-10.0, -20.0, -10.0, -20.0), FM1D(1e9, 2e9, 1e9, 2e9),RF_PERFORMANCE_HIGH_SNR);

  
  printf("----- GetSourceLevel ----------------------------------------------\n");
  fm = RF.GetSourceLevel(p1234[1]);
  fm1 = RF.GetSourceLevel(p1234);
  fm = RF.GetSourceLevel(p1234[1], RFToneS(RF_TONE_1));

  printf("----- GetSourceFrequency ------------------------------------------\n");
  fm = RF.GetSourceFrequency(p1234[1]);
  fm1 = RF.GetSourceFrequency(p1234);
  fm = RF.GetSourceFrequency(p1234[1], RF_TONE_1);

  printf("----- GetSourceConnectState ---------------------------------------\n");
  ConnectStateM csm = RF.GetSourceConnectState(p1234[1]);
  ConnectStateM1D csm1 = RF.GetSourceConnectState(p1234);

  printf("----- EnableModulation --------------------------------------------\n");
  RF.EnableModulation(p1234);

  printf("----- DisableModulation -------------------------------------------\n");
  RF.DisableModulation(p1234);

  printf("----- GetModulationState ------------------------------------------\n");
  bm = RF.GetModulationState(p1234[1]);
  bm1 = RF.GetModulationState(p1234);

  printf("----- SetSourceLevelOffset ----------------------------------------\n");
  RF.SetSourceLevelOffset(p1234, FM(1.0, 2.0));
  RF.SetSourceLevelOffset(p1234, FM1D(1.0, 2.0, 3.0, 4.0));

  printf("----- GetSourceLevelOffset ----------------------------------------\n");
  fm = RF.GetSourceLevelOffset(p1234[0]);
  fm1 = RF.GetSourceLevelOffset(p1234);

  // awg
  printf("----- DefineWaveform ----------------------------------------------\n");
  //BOB Temp 6.25Mhz min sample rate based on 100Mhz clock rate/16 max hardware interpolation
  RF.DefineWaveform(SS("wave1"), p1234, FM(6.25e6, 6.25e6), FM(10e6, 10e6), RF_MODULATION_I_Q, RF_TONE_1);
  RF.DefineWaveform(SS("wave2"), p1234, FM(6.26e6, 6.25e6), FM(10e6, 10e6), RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- GetWaveformSampleRate ---------------------------------------\n");
  fm = RF.GetWaveformSampleRate(SS("wave1"), RF_MODULATION_I, RF_TONE_1);
  printf("----- GetWaveformFilterFrequency ----------------------------------\n");
  RF.GetWaveformFilterFrequency(SS("wave1"), RF_MODULATION_I, RF_TONE_1);
  printf("----- GetWaveformMaxVoltage ---------------------------------------\n");
  fm = RF.GetWaveformMaxVoltage(SS("wave1"), RF_MODULATION_I, RF_TONE_1);

  printf("----- GetAWGSamplingMode ------------------------------------------\n");
  RFSamplingModeM smm = RF.GetAWGSamplingMode(p1234[0], RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_1));
  RFSamplingModeM1D smm1 = RF.GetAWGSamplingMode(p1234, RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_1));

  printf("----- GetWaveformModulationMode -----------------------------------\n");
  RF.GetWaveformModulationMode(SS("wave1"), RF_TONE_1);

  printf("----- SetAWGUpconversion ------------------------------------------\n");
  RF.SetAWGUpconversion(p1234, FM(1.0, 1.0), DSPQInversionS(DSP_Q_NORMAL), RF_MODULATION_I_Q);

  printf("----- GetAWGCarrier -----------------------------------------------\n");
  fm = RF.GetAWGCarrier(p1234[0], RF_MODULATION_I, RF_TONE_1);
  fm1 = RF.GetAWGCarrier(p1234, RF_MODULATION_Q, RF_TONE_1);

  printf("----- GetAWGQInversion --------------------------------------------\n");
  DSPQInversionM qim = RF.GetAWGQInversion(p1234[0], RF_MODULATION_Q, RF_TONE_1);
  DSPQInversionM1D qim1 = RF.GetAWGQInversion(p1234, RF_MODULATION_I, RF_TONE_1);

  printf("----- GetWaveforms ------------------------------------------------\n");
  ss1 = RF.GetWaveforms(p1234);

  FloatM1D iData(4096);
  FloatM1D qData(4096);
  printf("----- LoadWaveform ------------------------------------------------\n");
  RF.LoadWaveform(SS("wave1"), iData, qData, RF_TONE_1);
  //BOB RF.LoadWaveform(SS("wave1"), FM1D(0.1, 0.2, 0.3, 0.4), FM1D(0.1, 0.2, 0.3, 0.4), RF_TONE_1);
  //BOB RF.LoadWaveform(SS("wave1"), FM1D(0.1, 0.2, 0.3, 0.4), FM1D(0.1, 0.2, 0.3, 0.4), true, RF_TONE_1);

  printf("----- ConnectAWG --------------------------------------------------\n");
  RF.ConnectAWG(p12, RF_MODULATION_I, RF_TONE_1);
  printf("----- DisconnectAWG -----------------------------------------------\n");
  RF.DisconnectAWG(p12);
  printf("----- GetAWGConnectState ------------------------------------------\n");
  csm  = RF.GetAWGConnectState(p12, RF_MODULATION_I, RF_TONE_1);
  csm1 = RF.GetAWGConnectState(PinML(p12), RF_MODULATION_I, RF_TONE_1);
  printf("----- SelectWaveform ----------------------------------------------\n");
  RF.SelectWaveform(SS("wave1"), p12, RF_MODULATION_I, RF_TONE_1);
  RF.SelectWaveform(SS("wave1"), p12, US(0), US(1), RF_MODULATION_I, RF_TONE_1);
  printf("----- Prepare -----------------------------------------------------\n");
  RF.Prepare();
  printf("----- SetAWGStaticDCOnStop ----------------------------------------\n");
  RF.SetAWGStaticDCOnStop(p12, FloatM(0.5), RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_1));
  printf("----- StartAWG ----------------------------------------------------\n");
  RF.StartAWG(p12, RF_MODULATION_I, RF_TONE_1);
  printf("----- StopAWG -----------------------------------------------------\n");
  RF.StopAWG(p12, RF_MODULATION_I, RF_TONE_1);
  RF.StopAWG(p12, BoolM(true), RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_1));
  printf("----- SetWaveformSampleRate ---------------------------------------\n");
  RF.SetWaveformSampleRate(SS("wave1"), FM(10e6, 20e6), RF_MODULATION_I, RF_TONE_1);
  printf("----- SetWaveformFilterFrequency ----------------------------------\n");
  RF.SetWaveformFilterFrequency(SS("wave1"), FM(20e6, 40e6), RF_MODULATION_I, RF_TONE_1);

#if 0 //unsupported
  printf("----- SetAWGCommonModeOffset --------------------------------------\n");
  RF.SetAWGCommonModeOffset(p12, FM(1.0, 1.0), RF_MODULATION_I, RF_TONE_1);
  RF.SetAWGCommonModeOffset(p12, FM1D(0.1, 0.2, 0.3, 0.4), RF_MODULATION_I, RF_TONE_1);
  printf("----- GetAWGCommonModeOffset --------------------------------------\n");
  fm  = RF.GetAWGCommonModeOffset(p12, RF_MODULATION_I, RF_TONE_1);
  fm1 = RF.GetAWGCommonModeOffset(p1234, RF_MODULATION_I, RF_TONE_1);
  printf("----- SetAWGGain --------------------------------------------------\n");
  RF.SetAWGGain(p1234, FM(1.0, 1.0), DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1);
  RF.SetAWGGain(p1234, FM1D(1.0, 1.0, 2.0, 2.0), DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1);
  printf("----- GetAWGGain --------------------------------------------------\n");
  fm = RF.GetAWGGain(p1234[0], DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1);
  fm1 = RF.GetAWGGain(p1234, DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1);
#endif

  printf("----- SetWaveformLoopCount ----------------------------------------\n");
  RF.SetWaveformLoopCount(SS("wave1"), UM(1, 1), RF_MODULATION_I, RF_TONE_1);
  printf("----- GetWaveformLoopCount ----------------------------------------\n");
  um1 = RF.GetWaveformLoopCount(SS("wave1"), RF_MODULATION_I, RF_TONE_1);
  printf("----- EnableAWGMarker ---------------------------------------------\n");
  RF.EnableAWGMarker(p1234, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1);
  printf("----- DisableAWGMarker --------------------------------------------\n");
  RF.DisableAWGMarker(p1234, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1);
	printf("----- GetAWGMarkerState -------------------------------------------\n");
	bm1 = RF.GetAWGMarkerState(p1234, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1);
  printf("----- LoadAWGMarkers ----------------------------------------------\n");
  RF.LoadAWGMarkers(SS("wave1"), p1234, UnsignedM2D(4, 1), RF_MODULATION_I, RF_TONE_1);
	printf("----- ClearAWGMarker ----------------------------------------------\n");
  RF.ClearAWGMarker("wave1", p1234, RF_MODULATION_I, RF_TONE_1);  
	RF.ClearAWGMarker("wave1", p1234, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1);  
  printf("----- GetAWGInterpolationRatio ------------------------------------\n");
  um = RF.GetAWGInterpolationRatio(p1234[0], RF_MODULATION_I, RF_TONE_1);
  um1 = RF.GetAWGInterpolationRatio(p1234, RF_MODULATION_I, RF_TONE_1);
	printf("----- GetAWGUpconversionMode --------------------------------------\n");
	RF.DeleteSequence("sequence1");
	bm = RF.GetAWGUpconversionMode(p1234[0], RF_MODULATION_I, RF_TONE_1);
	bm1 = RF.GetAWGUpconversionMode(p1234, RF_MODULATION_I, RF_TONE_1);
    
  // unsuppported
  //printf("----- SetAWGSequencerJump -----------------------------------------\n");
  //RF.SelectWaveform("sequence1", p12, RF_MODULATION_I);
  //RF.Prepare();
  //RF.SetAWGSequencerJump(p12, "label1", RF_MODULATION_I, RF_TONE_1);

	RF.DeleteWaveform("wave1");
	RF.DeleteWaveform("wave2");
	RF.DeleteWaveform("wave3");
	RF.DeleteWaveform("wave4");
	RF.DeleteSetup("setup");

  // measure
  RF.DefineSetup("setup", p1234, RF_MEASURE);
  RF.ResolveSetup("setup");

  printf("----- SetMeasure --------------------------------------------------\n");
  RF.SetMeasure(p1234, RF_SCALAR, FM(-1.0, -2.0), FloatM(1e9), FloatM(100e3), US(1), RF_AVERAGE_UTP, RF_SYNC_MODE_ASYNCHRONOUS);
  RF.SetMeasure(p1234, RF_SCALAR, FM1D(-1.0, -2.0, -1.0, -2.0), FloatM1D(2, 1e9), FloatM1D(2, 100e3), US(1), RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS);

  printf("----- GetMeasureMode ----------------------------------------------\n");
  RFMeasureModeM mmm = RF.GetMeasureMode(p1234[0]);
  RFMeasureModeM1D mmm1 = RF.GetMeasureMode(p1234);

  printf("----- GetMeasureLevel ---------------------------------------------\n");
  fm = RF.GetMeasureLevel(p1234[0]);
  fm1 = RF.GetMeasureLevel(p1234);

  printf("----- GetMeasureFrequency -----------------------------------------\n");
  fm = RF.GetMeasureFrequency(p1234[0]);
  fm1 = RF.GetMeasureFrequency(p1234);

  printf("----- GetMeasureResolutionBandwidth -------------------------------\n");
  fm = RF.GetMeasureResolutionBandwidth(p1234[0]);
  fm1 = RF.GetMeasureResolutionBandwidth(p1234);

  printf("----- GetMeasureAverages ------------------------------------------\n");
  um = RF.GetMeasureAverages(p1234[0]);
  um1 = RF.GetMeasureAverages(p1234);

  printf("----- GetMeasureAverageMode ---------------------------------------\n");
  RFAverageModeM mamm = RF.GetMeasureAverageMode(p1234[0]);
  RFAverageModeM1D mamm1 = RF.GetMeasureAverageMode(p1234);

  printf("----- ReadPower ---------------------------------------------------\n");
  RF.Prepare();
  RF.StartMeasure(p1234);
  FloatM rp1;
  RF.ReadPower(p1234[0], rp1, UTL_VOID);
  RF.ReadPower(p1234[0], rp1, FloatM(0.0));
  FloatM1D rp2;
  RF.ReadPower(p1234, rp2, UTL_VOID);
  RF.ReadPower(p1234, rp2, UTL_VOID);
  RF.ReadPower(p1234, rp2, FloatM1D(2, 0.0));
  FloatM1D rp3;
  RF.ReadPower(p1234, rp3, FloatM1D(2, 0.0));

  printf("----- SetMeasureUser ----------------------------------------------\n");
  RF.SetMeasureUser(p1234, RFMeasureModeS(RF_SCALAR), FM(-1.0, -2.0),               FloatM(1e9),      FloatM(1e3),      FM(1e3, 1e3),             RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS);
  RF.SetMeasureUser(p1234, RFMeasureModeS(RF_SCALAR), FM1D(-1.0, -2.0, -1.0, -2.0), FloatM1D(2, 1e9), FloatM1D(2, 1e3), FM1D(1e3, 1e3, 1e3, 1e3), RF_PERFORMANCE_HIGH_SNR, RF_SYNC_MODE_SYNCHRONOUS);

  printf("----- GetMeasureLOOffset ------------------------------------------\n");
  fm = RF.GetMeasureLOOffset (p1234[0]);
  fm1 = RF.GetMeasureLOOffset (p1234);

  printf("----- GetMeasureFilterType ----------------------------------------\n");
  RFFilterTypeM ftm = RF.GetMeasureFilterType (p1234[0]);
  RFFilterTypeM1D ftm1 = RF.GetMeasureFilterType (p1234);

  printf("----- GetMeasureFilterFrequency -----------------------------------\n");
  fm = RF.GetMeasureFilterFrequency (p1234[0]);
  fm1 = RF.GetMeasureFilterFrequency (p1234);

  printf("----- GetMeasureDiplexerFrequency ---------------------------------\n");
  fm = RF.GetMeasureDiplexerFrequency (p1234[0]);
  fm1 = RF.GetMeasureDiplexerFrequency (p1234);

  printf("----- GetMeasureOccupiedBandwidth ---------------------------------\n");
  fm = RF.GetMeasureOccupiedBandwidth (p1234[0]);
  fm1 = RF.GetMeasureOccupiedBandwidth (p1234);

  printf("----- SetDigitizer ------------------------------------------------\n");
  RF.SetDigitizer(p1234, FloatS(60e6), UnsignedS(128), FloatS(40e6), RF_HIGH_PRECISION, 128, RF_AVERAGE_UTP, 2, false);
  RF.SetDigitizer(p1234, FloatS(60e6), UnsignedS(2),   UnsignedS(256), FloatS(40e6), RF_HIGH_PRECISION, 128, RF_AVERAGE_UTP, 2, false);

  printf("----- RF.Prepare() ---------------------------------\n");
  RF.Prepare(); 

  printf("----- GetMeasureSampleRate ----------------------------------------\n");
  fm = RF.GetMeasureSampleRate (p1234[0]);
  fm1 = RF.GetMeasureSampleRate (p1234);

  printf("----- GetMeasureSamples -------------------------------------------\n");
  um = RF.GetMeasureSamples (p1234[0]);
  um1 = RF.GetMeasureSamples (p1234);

// unsupported in RFNH  printf("----- GetDigitizerFilterFrequency ---------------------------------\n");
//  fm = RF.GetDigitizerFilterFrequency (p1234[0]);
//  fm1 = RF.GetDigitizerFilterFrequency (p1234);

  printf("----- GetDigitizerPrecision ---------------------------------------\n");
  RFPrecisionM dpm = RF.GetDigitizerPrecision (p1234[0]);
  RFPrecisionM1D dpm1 = RF.GetDigitizerPrecision (p1234);

  printf("----- GetDigitizerCarrier -----------------------------------------\n");
  fm = RF.GetDigitizerCarrier (p1234[0]);
  fm1 = RF.GetDigitizerCarrier (p1234);

  printf("----- GetDigitizerLOFrequency -------------------------------------\n");
  fm = RF.GetDigitizerLOFrequency (p1234[0]);
  fm1 = RF.GetDigitizerLOFrequency (p1234);

  printf("----- GetDigitizerIFFrequency -------------------------------------\n");
  fm = RF.GetDigitizerIFFrequency (p1234[0]);
  fm1 = RF.GetDigitizerIFFrequency (p1234);

  printf("----- GetDigitizerConverterRate -----------------------------------\n");
  fm = RF.GetDigitizerConverterRate (p1234[0]);
  fm1 = RF.GetDigitizerConverterRate (p1234);

  printf("----- GetDigitizerDecimationRatio ---------------------------------\n");
  um = RF.GetDigitizerDecimationRatio (p1234[1]);
  um1 = RF.GetDigitizerDecimationRatio (p1234);

  printf("----- GetDigitizerLoops -------------------------------------------\n");
  um = RF.GetDigitizerLoops (p1234[1]);
  um1 = RF.GetDigitizerLoops (p1234);
	//printf("----- ReadPowerUser -----------------------------------------------\n");
	//printf("----- GetMeasureSequenceMode --------------------------------------\n");
	//printf("----- SetMeasureHarmonic ------------------------------------------\n");
	//printf("----- GetMeasureHarmonic ------------------------------------------\n");
	//printf("----- ReadTimeDomain ----------------------------------------------\n");
	//printf("----- ReadFrequencyDomain -----------------------------------------\n");
	//printf("----- StartMeasure ------------------------------------------------\n");
	//printf("----- Wait --------------------------------------------------------\n");
	//printf("----- GetMeasureIFFrequency ---------------------------------------\n");
	//printf("----- GetMeasureBin -----------------------------------------------\n");
	//printf("----- SetMeasureLOFrequency ---------------------------------------\n");
	//printf("----- GetMeasureLOFrequency ---------------------------------------\n");
	//printf("----- SetMeasureLevelOffset ---------------------------------------\n");
	//printf("----- GetMeasureLevelOffset ---------------------------------------\n");
	//printf("----- SetMeasureGain ----------------------------------------------\n");
	//printf("----- GetMeasureRFGain --------------------------------------------\n");
	//printf("----- GetMeasureIFGain --------------------------------------------\n");
	//printf("----- SetInvalidMeasureValue --------------------------------------\n");
	//printf("----- GetInvalidMeasureValue --------------------------------------\n");
	//printf("----- SetTimeout --------------------------------------------------\n");
	//printf("----- GetTimeout --------------------------------------------------\n");

	printf("----- ReadDigitizerOverrangeFlag ----------------------------------\n");
	RF.ReadDigitizerOverrangeFlag(p1234[0], bm, UTL_VOID);
	RF.ReadDigitizerOverrangeFlag(p1234[0], bm, BM(true, true));
	RF.ReadDigitizerOverrangeFlag(p1234, bm1, UTL_VOID);
	RF.ReadDigitizerOverrangeFlag(p1234, bm1, BM1D(true, true, true, true));

	// miscellaneous
	printf("----- Initialize --------------------------------------------------\n");
	RF.Initialize ();

	printf("----- Terminate ---------------------------------------------------\n");
	RF.Terminate (p1234);

	printf("----- SetQuietMode ------------------------------------------------\n");
	RF.SetQuietMode (false);

	printf("----- GetQuietMode ------------------------------------------------\n");
	bs = RF.GetQuietMode ();

	printf("----- SetPathMode -------------------------------------------------\n");
	RF.SetPathMode (p1234, RF_PATH_LOCKED);
	RF.SetPathMode (p1234, RF_PATH_NORMAL);

	printf("----- GetPathMode -------------------------------------------------\n");
	RFPathModeM pmm = RF.GetPathMode (p1234[0]);
	RFPathModeM1D pmm1 = RF.GetPathMode (p1234);

	printf("----- ConnectTrigger ----------------------------------------------\n");
	RF.ConnectTrigger(p1234, DSP_TRIGGER_START, DSP_TRIGGER_RISING);
    
    // unsupported
	//RF.ConnectTrigger(p1234, "synref_1", DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_BOTH);
	//RF.ConnectTrigger(p1234, "synref_1", DSP_TRIGGER_START, DSP_TRIGGER_RISING, RF_MODULATION_I_Q, RF_TONE_BOTH);
	//RF.ConnectTrigger(p1234, "synref_1", DSP_TRIGGER_START, DSP_TRIGGER_RISING);

	printf("----- DisconnectTrigger -------------------------------------------\n");
	RF.DisconnectTrigger(p1234, DSP_TRIGGER_START);

    // unsupported	printf("----- ConnectIFOutput ---------------------------------------------\n");
    //	RF.ConnectIFOutput (p1234[0], RF_IF_TO_ANALOG_MONITOR);

    // unsupported	printf("----- DisconnectIFOutput ------------------------------------------\n");
    //	RF.DisconnectIFOutput (p1234[0]);

	printf("----- GetIFOutputConnectState -------------------------------------\n");
	csm = RF.GetIFOutputConnectState (p1234[0]);
	csm1 = RF.GetIFOutputConnectState (p1234);

    // AutoLoadBoard unsupported
    // unsupported  printf("----- AutoLoadBoard -----------------------------------------------\n");
    //  RFAutoCalStatusS status1 = RF.OpenAutoCalLoadBoard();
    //  RFAutoCalStatusS status2 = RF.OpenAutoCalLoadBoard(BoolS(true) );
    //  RFAutoCalStatusS status3 = RF.OpenAutoCalLoadBoard(BoolS(false));
    //  RFAutoCalTypeS   type    = RF.GetAutoCalLoadBoardType ();
    //  status1 = RF.CloseAutoCalLoadBoard();


  // OverrangeFlag
  printf("----- ReadDigitizerOverrangeFlag ----------------------------------\n");
  BoolM1D overRangeFlagM1D (p1234.GetNumPins(), false);
  BoolM1D simDataM1D       (p1234.GetNumPins(), true);
  BoolM   overRangeFlagM   (false);
  BoolM   simDataM         (true);


  RF.ReadDigitizerOverrangeFlag(p1234, overRangeFlagM1D, simDataM1D);
  CHECK_EQUAL(simDataM1D, overRangeFlagM1D);
  RF.ReadDigitizerOverrangeFlag(p1234, overRangeFlagM1D);
  CHECK_EQUAL(BoolM1D(p1234.GetNumPins(), false), overRangeFlagM1D);


  RF.ReadDigitizerOverrangeFlag(p1234[0], overRangeFlagM, simDataM);
  CHECK_EQUAL(simDataM, overRangeFlagM);
  RF.ReadDigitizerOverrangeFlag(p1234[0], overRangeFlagM);
  CHECK_EQUAL(BoolM(false), overRangeFlagM);


  RF.ReadDigitizerOverrangeFlag(p1234[1], overRangeFlagM, simDataM);
  CHECK_EQUAL(simDataM, overRangeFlagM);
  RF.ReadDigitizerOverrangeFlag(p1234[1], overRangeFlagM);
  CHECK_EQUAL(BoolM(false), overRangeFlagM);
  
  RF.DeleteSetup("setup");
}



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
  CHECK(RF.GetSetups() == UTL_VOID);

  // add source setup
  printf("----- Add Source --------------------------------------------------\n");
  RF.DefineSetup("src", p12, RF_SOURCE_CW);
  RF.ResolveSetup("src");
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "src");
  CHECK(RF.GetSetups() == S1D("src"));
  CHECK(RF.GetSetupMode(p12) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(p12) == RF_DEFAULT_MODE);
  RF.SelectSetup("src");
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "src");

  // add measure setup
  printf("----- Add Measure -------------------------------------------------\n");
  RF.DefineSetup("msr", p56, RF_MEASURE);
  RF.ResolveSetup("msr");
  RF.SelectSetup("msr");
  CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == "msr");
  CHECK(RF.GetSetups() == S1D("src", "msr"));
  CHECK(RF.GetSetupMode(p56) == RF_MEASURE);

  // remove measure setup
  printf("----- Remove Measure ----------------------------------------------\n");
  RF.DeleteSetup("msr");
  CHECK(RF.GetSetups() == S1D("src"));
  CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);
  RF.SelectSetup("src");
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "src");

  // remove source setup
  printf("----- Remove Source -----------------------------------------------\n");
  RF.DeleteSetup("src");
  CHECK(RF.GetSetups() == UTL_VOID);
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == UTL_VOID);

  // add source/measure setup
  printf("----- Source/Measure Setup ----------------------------------------\n");
  RF.DefineSetup("srcmsr", p1234, RF_SOURCE_CW, RF_GEN_SPLIT);
  RF.DefineSetup("srcmsr", p56, RF_MEASURE);
  RF.ResolveSetup("srcmsr");
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "srcmsr");
  CHECK(RF.GetSetups() == S1D("srcmsr"));
  CHECK(RF.GetSetupMode(p12) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(p12) == RF_GEN_SPLIT);
  CHECK(RF.GetSetupMode(p34) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(p34) == RF_GEN_SPLIT);
  CHECK(RF.GetSetupMode(p1234) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(p1234) == RF_GEN_SPLIT);
  CHECK(RF.GetSetupMode(p56) == RF_MEASURE);
  CHECK(RF.GetResourceMode(p56) == RF_DEFAULT_MODE);

  // remove source/measure setup
  printf("----- Remove Source/Measure ---------------------------------------\n");
  RF.DeleteSetup("srcmsr");
  CHECK(RF.GetSetups() == UTL_VOID);
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == UTL_VOID);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SOURCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Source)
{
  // display test
  printf("##### Source Setup ################################################\n");

  // modulation setup
  printf("----- Source ------------------------------------------------------\n");
  RF.DefineSetup("setup", p12, RF_SOURCE_CW);
  RF.ResolveSetup("setup");
  CHECK(RF.GetSetupMode(p12) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(p12) == RF_DEFAULT_MODE);

  RF.SetSource(p12, -1.2, 1.25e9);
  CHECK_EQUAL( FM(-1.2, -1.2), RF.GetSourceLevel(p12) );
  CHECK_EQUAL( FM(1.25e9, 1.25e9), RF.GetSourceFrequency(p12) );
  
  CHECK(RF.GetSourceConnectState(p12) == EM<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
  CHECK(RF.GetPathMode(p12) == EM<RF_PATH_MODE>(RF_PATH_NORMAL, RF_PATH_NORMAL));
  
  RF.SetSourceLevelOffset(p12, 1.2);
  CHECK(RF.GetSourceLevelOffset(p12) == FM(1.2, 1.2));
  
  RF.SetPathMode(p12, RF_PATH_LOCKED);
  CHECK(RF.GetPathMode(p12) == EM<RF_PATH_MODE>(RF_PATH_LOCKED, RF_PATH_LOCKED));
  RF.DeleteSetup("setup");

	// modulation setup
	printf("----- Modulation --------------------------------------------------\n");
	RF.DefineSetup("setup", p12, RF_SOURCE_MOD);
	RF.ResolveSetup("setup");
	CHECK(RF.GetSetupMode(p12) == RF_SOURCE_MOD);
	RF.SetSource(p12, -1.2, 1.25e9);
	RF.EnableModulation(p12);
	CHECK_EQUAL( BM(true, true), RF.GetModulationState(p12) );
	RF.DisableModulation(p12);
	CHECK(RF.GetModulationState(p12) == BM(false, false));
	RF.ConnectAWG(p12, RF_MODULATION_I);
	CHECK_EQUAL( EM<CONNECT_STATE>(CONNECT_ON, CONNECT_ON), RF.GetAWGConnectState(p12, RF_MODULATION_I) );
	CHECK_EQUAL( EM<CONNECT_STATE>(CONNECT_ON, CONNECT_ON), RF.GetAWGConnectState(p12, RF_MODULATION_Q) );
	RF.DisconnectAWG(p12);
	CHECK(RF.GetAWGConnectState(p12, RF_MODULATION_I) == EM<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
	CHECK(RF.GetAWGConnectState(p12, RF_MODULATION_Q) == EM<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
	//CHECK(RF.GetAWGCarrier(p12, RF_MODULATION_I) == FM(5e9, 5e9));
	//CHECK(RF.GetAWGQInversion(p12, RF_MODULATION_I) == EM<DSP_Q_INVERSION>(DSP_Q_NORMAL, DSP_Q_NORMAL));

	printf("----- Waveforms ---------------------------------------------------\n");
  RF.DefineWaveform("wave", p12, 100e6, 20e6, RF_MODULATION_I_Q);
  CHECK(RF.GetWaveformSampleRate("wave", RF_MODULATION_I) == FM(100e6, 100e6));
  CHECK_CLOSE( FloatM(20e6), RF.GetWaveformFilterFrequency("wave", RF_MODULATION_I), 1e-6 );
	RF.SetWaveformSampleRate("wave", 80e6, RF_MODULATION_I);
	CHECK(RF.GetWaveformSampleRate("wave", RF_MODULATION_I) == FM(80e6, 80e6));
	RF.SetWaveformFilterFrequency("wave", 25e6, RF_MODULATION_I);
	CHECK_CLOSE(FloatM(25e6), RF.GetWaveformFilterFrequency("wave", RF_MODULATION_I), 1e-6);
	CHECK_CLOSE(FloatM(20e6), RF.GetWaveformFilterFrequency("wave", RF_MODULATION_Q), 1e-6);
  CHECK(RF.GetWaveformMaxVoltage("wave", RF_MODULATION_I) == FM(1.0, 1.0));
  CHECK(RF.GetWaveformModulationMode("wave") == RFModulationModeM(RF_MODULATION_I_Q));
  RF.DeleteWaveform("wave");
  RF.DefineComplexWaveform("wave", p12, 100e6, 20e6, RF_MODULATION_I_Q);
  RF.DeleteWaveform("wave");
  RF.DefineSineWaveform("wave", p12, 20e6, 1e3, 0.1, RF_MODULATION_I_Q);
  CHECK_CLOSE(FloatM(1e3), RF.GetWaveformFrequency("wave", RF_MODULATION_I), 1e-6);
  CHECK_CLOSE(FloatM(0.1), RF.GetWaveformPhase    ("wave", RF_MODULATION_I), 1e-6);
	RF.DeleteWaveform("wave");
    
  printf("----- Markers -----------------------------------------------------\n");
	RF.DefineWaveform("wave", p12, 100e6, 20e6, RF_MODULATION_I);
	FloatM1D data(16);
  data = 1;
	RF.LoadWaveform("wave", data, UTL_VOID, RF_TONE_1);
  UnsignedM2D	markerData(2, 2, 0);
  markerData[ SITE_1 ][ 0 ][ 0 ] = 4;
  markerData[ SITE_2 ][ 0 ][ 0 ] = 2;
  RF.LoadAWGMarkers( "wave", p12, markerData, true, RF_MODULATION_I, RF_TONE_1 );  
  RF.ClearAWGMarker( "wave", p12, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1 );  
  RF.DeleteWaveform("wave");
  RF.DeleteSetup("setup");
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MEASURE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Measure)
{
  // display test
  printf("##### Measure #####################################################\n");

  // measure setup
  printf("----- Measure -----------------------------------------------------\n");
  RF.DefineSetup("msr", p56, RF_MEASURE);
  RF.ResolveSetup("msr");
  RF.SetMeasure(p56, RF_SCALAR, -10.0, 1.2e9, 30.0e3, 4, RF_AVERAGE_UTP);
  CHECK(RF.GetMeasureMode(p56) == EM<RF_MEASURE_MODE>(RF_SCALAR, RF_SCALAR));
  CHECK(RF.GetMeasureLevel(p56) == FM(-10.0, -10.0));
  CHECK(RF.GetMeasureFrequency(p56) == FM(1.2e9, 1.2e9));
  CHECK(RF.GetMeasureResolutionBandwidth(p56) == FM(30e3, 30e3));
  CHECK(RF.GetMeasureAverages(p56) == UM(4, 4));
  CHECK(RF.GetMeasureAverageMode(p56) == EM<RF_AVERAGE_MODE>(RF_AVERAGE_UTP, RF_AVERAGE_UTP));
  CHECK(RF.GetMeasureLOOffset(p56) == FM(1.11e6, 1.11e6));
  CHECK(RF.GetMeasureFilterType(p56) == EM<RF_FILTER_TYPE>(RF_FILTER_BAND_PASS, RF_FILTER_BAND_PASS));
  CHECK(RF.GetMeasureFilterFrequency(p56) == FM(1e6, 1e6));
  CHECK(RF.GetMeasureDiplexerFrequency(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureOccupiedBandwidth(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureSampleRate(p56) == FM(3.84e6, 3.84e6));
  CHECK(RF.GetMeasureSamples(p56) == UM(128, 128));
  CHECK(RF.GetDigitizerPrecision(p56) == EM<RF_PRECISION>(RF_HIGH_PRECISION, RF_HIGH_PRECISION));
  CHECK(RF.GetMeasureLOFrequency(p56) == FM(1.2e9+1.11e6, 1.2e9+1.11e6));
  CHECK(RF.GetMeasureIFFrequency(p56) == FM(1.11e6, 1.11e6));
  CHECK(RF.GetMeasureBin(p56) == UM(37, 37));
  RF.Prepare();
  RF.StartMeasure(p56);
  
  // FIX - NEEDS MULTI SITE DSP VERSION
  //FloatM power;
  //RF.ReadPower(p56, power, UTL_VOID);
  //FloatM2D data(1, 128);
  //RF.ReadTimeDomain(p56, data, UTL_VOID);

  // user measure setup
  printf("----- User Measure ------------------------------------------------\n");
  RF.SetMeasureUser(p56, RF_SCALAR, -14, 1.33e9, -20e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  CHECK(RF.GetMeasureMode(p56) == EM<RF_MEASURE_MODE>(RF_SCALAR, RF_SCALAR));
  CHECK(RF.GetMeasureLevel(p56) == FM(-14.0, -14.0));
  CHECK(RF.GetMeasureFrequency(p56) == FM(1.33e9, 1.33e9));
  CHECK(RF.GetMeasureLOOffset(p56) == FM(-20e6, -20e6));
  CHECK(RF.GetMeasureFilterType(p56) == EM<RF_FILTER_TYPE>(RF_FILTER_LOW_PASS, RF_FILTER_LOW_PASS));
  CHECK(RF.GetMeasureFilterFrequency(p56) == FM(44e6, 44e6));
  CHECK(RF.GetMeasureDiplexerFrequency(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureLOFrequency(p56) == FM(1.33e9-20e6, 1.33e9-20e6));
  CHECK(RF.GetMeasureIFFrequency(p56) == FM(-20e6, -20e6));

  // digitizer setup
  printf("----- Digitizer Setup ---------------------------------------------\n");
  RF.SetDigitizer(p56, 81.92e6, 8192, 19e6, RF_HIGH_PRECISION, 2, RF_AVERAGE_UTP, 1, false);
  CHECK(RF.GetMeasureResolutionBandwidth(p56) == FM(10e3, 10e3));
  CHECK(RF.GetMeasureAverages(p56) == UM(2, 2));
  CHECK(RF.GetMeasureAverageMode(p56) == EM<RF_AVERAGE_MODE>(RF_AVERAGE_UTP, RF_AVERAGE_UTP));
  CHECK(RF.GetMeasureOccupiedBandwidth(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureSampleRate(p56) == FM(81.92e6, 81.92e6));
  CHECK(RF.GetMeasureSamples(p56) == UM(8192, 8192));
  // Not supported  CHECK(RF.GetDigitizerFilterFrequency(p56) == FM(19e6, 19e6));
  CHECK(RF.GetDigitizerPrecision(p56) == EM<RF_PRECISION>(RF_HIGH_PRECISION, RF_HIGH_PRECISION));
  CHECK(RF.GetMeasureBin(p56) == UM(2000, 2000));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTRAINTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Constraints)
{
  // display test
  printf("##### Invalid Constraints #########################################\n");
  RF.DefineSetup("setup", p12, RF_SOURCE_2TONE);
  RF.DefineSetup("setup", p56, RF_MEASURE);
  RF.ResolveSetup("setup");

  printf("----- RF.SetSource ------------------------------------------------\n");
  //level is not checked by rfnh driver. Just check tones
  //2 Tone API is not fully implemented. Only the first tone and level are used by driver
  printf("-------- 1 Tone API - Frequency Tone 1 -------------------------------\n");
  RF.SetSource(p12, -20, 34e6);
  RF.SetSource(p12, -20, 8.81e9);
  printf("-------- 2 Tone API - Frequency Tone 1 -------------------------------\n");
  RF.SetSource(p12, -20, 34e6, -20, 1e9);
  RF.SetSource(p12, -20, 8.81e9, -20, 1e9);
  
  printf("----- RF.SetMeasure -----------------------------------------------\n");
  printf("-------- Measure Mode ------------------------------------------------\n");
  RF.SetMeasure(p56, RF_REFLECTED, -20.0, 1.2e9, 30.0e3);
  RF.SetMeasure(p56, RF_INCIDENT, -20.0, 1.2e9, 30.0e3);
  printf("-------- Frequency ---------------------------------------------------\n");
  RF.SetMeasure(p56, RF_SCALAR, -20.0, 9e6, 30.0e3);
  RF.SetMeasure(p56, RF_SCALAR, -20.0, 8.1e9, 30.0e3);
  printf("-------- Resolution Bandwidth ----------------------------------------\n");
  RF.SetMeasure(p56, RF_SCALAR, -20.0, 1.2e9, -1);
  RF.SetMeasure(p56, RF_SCALAR, -20.0, 1.2e9, 101.0e3);
  printf("-------- Averages ----------------------------------------------------\n");
  RF.SetMeasure(p56, RF_SCALAR, -20.0, 1.2e9, 30.0e3, 0, RF_AVERAGE_POWER);
  RF.SetMeasure(p56, RF_SCALAR, -20.0, 1.2e9, 30.0e3, 65537, RF_AVERAGE_POWER);
  printf("-------- Average Mode ------------------------------------------------\n");
  RF.SetMeasure(p56, RF_SCALAR, -20.0, 1.2e9, 30.0e3, 4, (RF_AVERAGE_MODE)100);
  
  
  printf("----- RF.SetMeasureUser -------------------------------------------\n");
  printf("-------- Measure Mode ------------------------------------------------\n");
  RF.SetMeasureUser(p56, RF_REFLECTED, -14, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  RF.SetMeasureUser(p56, RF_INCIDENT, -14, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  printf("-------- Level -------------------------------------------------------\n");
  RF.SetMeasureUser(p56, RF_SCALAR, -175.0, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  RF.SetMeasureUser(p56, RF_SCALAR, 21.0, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  printf("-------- Frequency ---------------------------------------------------\n");
  RF.SetMeasureUser(p56, RF_SCALAR, -14.0, 9e6, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  RF.SetMeasureUser(p56, RF_SCALAR, -14.0, 8.1e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  printf("-------- LO Offset ---------------------------------------------------\n");
  RF.SetMeasureUser(p56, RF_SCALAR, -14.0, 1.33e9, -301e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  RF.SetMeasureUser(p56, RF_SCALAR, -14.0, 1.33e9, 301e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  printf("-------- Filter Type -------------------------------------------------\n");
  RF.SetMeasureUser(p56, RF_SCALAR, -14.0, 1.33e9, -1.2e6, (RF_FILTER_TYPE)100, 44e6, 19e6);
  printf("-------- Filter Frequency --------------------------------------------\n");
  RF.SetMeasureUser(p56, RF_SCALAR, -14.0, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, -1, 19e6);
  RF.SetMeasureUser(p56, RF_SCALAR, -14.0, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 1e15+1, 19e6);
  printf("-------- Diplexer Frequency ------------------------------------------\n");
  RF.SetMeasureUser(p56, RF_SCALAR, -14.0, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, -1);
  RF.SetMeasureUser(p56, RF_SCALAR, -14.0, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 1e15+1);
  printf("-------- Occupied Bandwidth ------------------------------------------\n");
  RF.SetMeasureUser(p56, RF_SCALAR, -14.0, 1.33e9, -1.2e6, -1);
  RF.SetMeasureUser(p56, RF_SCALAR, -14.0, 1.33e9, -1.2e6, 201e6);
  
  
  printf("----- RF.SetDigitizer -------------------------------------------------\n");
  printf("-------- Sample Rate -------------------------------------------------\n");
  RF.SetDigitizer(p56, 762.0, 8192, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  RF.SetDigitizer(p56, 526e6, 8192, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  printf("-------- Samples -----------------------------------------------------\n");
  RF.SetDigitizer(p56, 50e6, 0, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  RF.SetDigitizer(p56, 50e6, 16*1024*1024+1, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  printf("-------- Filter Frequency --------------------------------------------\n");
  RF.SetDigitizer(p56, 50e6, 8192, -1, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  RF.SetDigitizer(p56, 50e6, 8192, 1e15+1, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  printf("-------- Precision ---------------------------------------------------\n");
  RF.SetDigitizer(p56, 50e6, 8192, 19e6, (RF_PRECISION)100, 1, RF_AVERAGE_UTP, 1, false);
}
TEST(SPR137759)
{
    printf("##### SPR137759 ##############################################\n");
    // delete all pre-existing setups
    StringS1D preExistingSetups = RF.GetSetups();
    while  (preExistingSetups != UTL_VOID)
    {
	    RF.DeleteSetup(preExistingSetups[0]);
	    preExistingSetups = RF.GetSetups();
    }

    // uninitialized name should be invalid
    StringS noname;
    RF.DefineSetup  (noname, "pinsrc12", RF_SOURCE_CW);

    StringS1D Setups = RF.GetSetups();

    CHECK_EQUAL( UTL_VOID, Setups );

}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Error Messages
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ErrorMessages)
{
  // display test
  printf("##### Error Messages ##############################################\n");
  RF.DefineSetup("setup", p12, RF_SOURCE_2TONE);
  RF.DefineSetup("setup", p56, RF_MEASURE);
  RF.ResolveSetup("setup");

  printf("----- Frequency ---------------------------------------------------\n");
  RF.SetMeasure(p56, RF_SCALAR, FM1D(-20.0, -30.0), FM1D(1e9, 2e9, 1e9, 2e9), FM1D(30.0e3, 30.0e3));
  printf("----- Resolution Bandwidth ----------------------------------------\n");
  RF.SetMeasure(p56, RF_SCALAR, FM1D(-20.0, -30.0), FM1D(1e9, 1e9, 1e9, 1e9), FM1D(30.0e3, 100.0e3));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UP CONVERSION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Upconversion)
{
  // display test
  printf("##### Upconversion ################################################\n");

  RF.DefineSetup("src", p12, RF_SOURCE_MOD);
  RF.ResolveSetup("src");

  RF.SetSource(p12, -1.2, 1.25e9);

  FloatM1D IData(4096);
  FloatM1D QData(4096);

  RF.DefineWaveform("wave", p12, 100e6, 20e6, RF_MODULATION_I_Q);
  RF.LoadWaveform("wave", IData, QData, RFToneS(RF_TONE_1));

  //This should fault as AWGNH does not support complex waveforms
  RF.DefineComplexWaveform("complexWave", p12, 75e6, 20e6, RF_MODULATION_I_Q);
  RF.LoadWaveform("complexWave", IData, QData, RFToneS(RF_TONE_1));

  RF.ConnectAWG(p12, RF_MODULATION_I);

  BoolM upconversionFlag (true);

  RF.SelectWaveform("wave", p12, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();
  upconversionFlag =  RF.GetAWGUpconversionMode( p12,  RF_MODULATION_I_Q, RF_TONE_1 );
  CHECK_EQUAL ( BoolM(false), upconversionFlag );

  //This should fault as AWGNH does not support complex waveforms
  RF.SelectWaveform("complexWave", p12, RF_MODULATION_I_Q, RF_TONE_1);
  RF.SetAWGUpconversion(p12, 5e9, DSP_Q_NORMAL, RF_MODULATION_I_Q);
  RF.Prepare();

  // Need a valid test case which will result in upconversion true
  upconversionFlag =  RF.GetAWGUpconversionMode( p12,  RF_MODULATION_I_Q, RF_TONE_1 );
  CHECK_EQUAL ( BoolM(true), upconversionFlag );
}

TEST(ConverterRate)
{
  // display test
  printf("##### Converter Rate ##############################################\n");

  RF.DefineSetup("setup", p56, RF_MEASURE);
  RF.ResolveSetup("setup");

  // DecimationRatio * SampleRate ====>   50MHz ~ 105MHz
  //
  //                       effective    
  //                       Decimation      Decimation     
  // SampleRate              ratio           ratio           divider
  //   10MHz                   8               8               1                        80MHz 
  //     1MHz                 64              16               4                         64MHz
  //   500KHz                128              16               8                         64MHz
  //   250KHz                256              16              16                         64MHz

  FloatM converterRate;
  FloatM decimationRatio;

  converterRate = 0.0;
  RF.SetDigitizer(p56, 10e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  RF.Prepare();  
  converterRate = RF.GetDigitizerConverterRate(p56);
  CHECK_CLOSE ( FloatM(80e6), converterRate, 1 ); 

  converterRate = 0.0;
  RF.SetDigitizer(p56, 1e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  RF.Prepare();  
  converterRate = RF.GetDigitizerConverterRate(p56);
  CHECK_CLOSE ( FloatM(64e6), converterRate, 1 ); 

  converterRate = 0.0;
  RF.SetDigitizer(p56, 500e3, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  RF.Prepare();  
  converterRate = RF.GetDigitizerConverterRate(p56);
  CHECK_CLOSE ( FloatM(64e6), converterRate, 1 ); 

  converterRate = 0.0;
  RF.SetDigitizer(p56, 250e3, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  RF.Prepare();  
  converterRate = RF.GetDigitizerConverterRate(p56);
  CHECK_CLOSE ( FloatM(64e6), converterRate, 1 ); 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SAMPLING MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SamplingMode)
{
  // display test
  printf("##### SamplingMode ################################################\n");

  RF.DefineSetup("setup", p12, RF_SOURCE_MOD);
  RF.DefineSetup("setup", p56, RF_MEASURE);
  RF.ResolveSetup("setup");

  RF.SetSource(p12, -1.2, 1.25e9);

  FloatM1D IData(4096);
  FloatM1D QData(4096);

  RF.DefineWaveform("wave_AUTO", p12, 100e6, 10e6, RFSamplingModeS(RF_SAMPLING_AUTO), RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_1));
  RF.LoadWaveform  ("wave_AUTO", IData, QData, RFToneS(RF_TONE_1));

  RF.DefineWaveform("wave_ZOH", p12, 100e6, 10e6, RFSamplingModeS(RF_ZERO_ORDER_HOLD), RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_1));
  RF.LoadWaveform  ("wave_ZOH", IData, QData, RFToneS(RF_TONE_1));

  RF.DefineWaveform("wave_INTP", p12, 100e6, 10e6, RFSamplingModeS(RF_MINIMUM_INTERPOLATION), RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_1));
  RF.LoadWaveform  ("wave_INTP", IData, QData, RFToneS(RF_TONE_1));

  RFSamplingModeM samplingMode;
  
  RF.SelectWaveform("wave_AUTO", p12, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();  

  samplingMode = RF.GetAWGSamplingMode(p12, RF_MODULATION_I, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_SAMPLING_AUTO), samplingMode);

  samplingMode = RF.GetAWGSamplingMode(p12, RF_MODULATION_Q, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_SAMPLING_AUTO), samplingMode);

  RF.SelectWaveform("wave_ZOH", p12, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();  

  samplingMode = RF.GetAWGSamplingMode(p12, RF_MODULATION_I, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_ZERO_ORDER_HOLD), samplingMode);

  samplingMode = RF.GetAWGSamplingMode(p12, RF_MODULATION_Q, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_ZERO_ORDER_HOLD), samplingMode);

  RF.SelectWaveform("wave_INTP", p12, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();  

  samplingMode = RF.GetAWGSamplingMode(p12, RF_MODULATION_I, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_MINIMUM_INTERPOLATION), samplingMode);

  samplingMode = RF.GetAWGSamplingMode(p12, RF_MODULATION_Q, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_MINIMUM_INTERPOLATION), samplingMode);
}

TEST(SwgHsbSequence)
{
  // display test
  printf("##### SwgHsbSequence ##############################################\n");

  // variables
  BoolM bm;
  BoolM1D bm1;
  FloatM fm;
  FloatM1D fm1;
  StringS ss;
  StringS1D ss1;
  StringM sm;
  StringM1D sm1;
  UnsignedS us;
  UnsignedM um;
  UnsignedM1D um1;

  printf("----- DeleteSequence ----------------------------------------------\n");
  RF.DeleteSequence(SS("sequence"));
  printf("----- DeleteWaveform ----------------------------------------------\n");
  RF.DeleteWaveform(SS("wave"));

  // setups
  RF.DefineSetup(SS("seqSetup"), p1234, RFSetupModeS(RF_SOURCE_MOD));
  RF.ResolveSetup(SS("seqSetup"));
  RF.SelectSetup(SS("seqSetup"));

  RF.SetSource(p1234, FM1D(-10.0, -20.0, -10.0, -20.0), FM1D(1e9, 2e9, 1e9, 2e9), FM1D(-30.0, -40.0, -30.0, -40.0), FM1D(3e9, 4e9, 3e9, 4e9));

  printf("----- DefineWaveform ----------------------------------------------\n");
  RF.DefineWaveform(SS("wave"), p1234, FM(1e6, 1e6), FM(10e6, 10e6), RFSamplingModeS(RF_SAMPLING_AUTO), RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_BOTH));

  printf("----- LoadWaveform ------------------------------------------------\n");
//  FloatM1D  iData(p1234.GetNumPins(), 1.0);
//  FloatM1D  qData(p1234.GetNumPins(), 0.5);
  FloatM1D iData(4096);
  FloatM1D qData(4096);
  RF.LoadWaveform(SS("wave"), iData, qData, BS(true), RFToneS(RF_TONE_1));

  printf("----- DefineSequence ----------------------------------------------\n");
  RF.DefineSequence(SS("sequence"), p1234, 100e6, 20e6, RFModulationModeS(RF_MODULATION_I_Q));

  printf("----- AddSequenceWavelet ------------------------------------------\n");
  us = RF.GetSequenceWaveletCount(SS("sequence"));
  CHECK_EQUAL( UnsignedS(0), us );
  DSPSequenceSetupStruct dsss;
  dsss.WaveformName = StringS("wave");
  dsss.WaveletName  = StringS("label_wave");
  RF.AddSequenceWavelet(SS("sequence"), dsss, RFModulationModeS(RF_MODULATION_I_Q));

  printf("----- GetSequenceWaveletCount -------------------------------------\n");
  us = RF.GetSequenceWaveletCount(SS("sequence"));
  CHECK_EQUAL( UnsignedS(1), us );
  us = RF.GetSequenceWaveletCount(SS("sequence"), RFModulationModeS(RF_MODULATION_I));
  CHECK_EQUAL( UnsignedS(1), us );
  us = RF.GetSequenceWaveletCount(SS("sequence"), RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_1));
  CHECK_EQUAL( UnsignedS(1), us );

  printf("----- GetSequenceWaveletSettings ----------------------------------\n");
  dsss = RF.GetSequenceWaveletSettings(SS("sequence"), UnsignedS(0), RF_MODULATION_I, RF_TONE_1);
  CHECK_EQUAL( StringS("wave__I"),    dsss.WaveformName );
  CHECK_EQUAL( StringS("label_wave"), dsss.WaveletName  );

  dsss = RF.GetSequenceWaveletSettings(SS("sequence"), UnsignedS(1), RF_MODULATION_I, RF_TONE_1);  // causes fault

#if 0
  printf("----- SetAWGSequencerJump -----------------------------------------\n");
  RF.SelectWaveform("sequence", p1234, RF_MODULATION_I_Q);
  RF.Prepare();
  RF.SetAWGSequencerJump(p1234, StringM("NonExistingLabel"), RF_MODULATION_I, RF_TONE_1);          // causes fault
  RF.SetAWGSequencerJump(p1234, StringM("label_wave"), RF_MODULATION_I, RF_TONE_1);
#endif
  printf("----- GetSequences ------------------------------------------------\n");
  CHECK_EQUAL( StringS("sequence"), RF.GetSequences(p1234) );

  printf("----- DeleteSequence ----------------------------------------------\n");
  RF.DeleteSequence(SS("sequence"));
  printf("----- DeleteWaveform ----------------------------------------------\n");
  RF.DeleteWaveform(SS("wave"));
  
  RF.DeleteSetup(SS("seqSetup"));
}


// max UTPAverage is  512 for non-DDC mode
// max UTPAverage is 1024 for DDC mode
TEST(UTPAverageConstraints)
{
  // display test
  printf("##### UTPAverageConstraints #######################################\n");

  RF.DefineSetup      ("setup_utpavg", p12, RF_SOURCE_CW);
  RF.DefineSetup      ("setup_utpavg", p56, RF_MEASURE);
  RF.ResolveSetup     ("setup_utpavg");
  RF.SelectSetup      ("setup_utpavg");
  RF.SetSource        (p12,  -76, 2e9);

  RF.SetMeasureUser   (p56, RF_SCALAR, -70, 2e9, 1.101e6, RF_FILTER_BAND_PASS, 1.1e6);

  RF.SetDigitizer     (p56, 8.192e6, 8192, 2e6, RF_HIGH_PRECISION, 512, RF_AVERAGE_UTP, 1, false);
  RF.Prepare();

  RF.SetDigitizer     (p56, 8.192e6, 8192, 2e6, RF_HIGH_PRECISION, 1024, RF_AVERAGE_UTP, 1, false);
  RF.Prepare();    // should cause a fault; utpavg of 1024 with non-DDC mode

  RF.SetDigitizer     (p56, 8.192e6, 8192, 2e6, RF_HIGH_PRECISION, 1024, RF_AVERAGE_UTP, 1, 1.101e6 , RF_IF_FREQUENCY, FloatS(0.0) );    
  RF.Prepare();    

  RF.SetDigitizer     (p56, 8.192e6, 8192, 2e6, RF_HIGH_PRECISION, 2048, RF_AVERAGE_UTP, 1, 1.101e6 , RF_IF_FREQUENCY, FloatS(0.0 ) );    
  RF.Prepare();    // should cause a fault; utpavg of 2048 with DDC mode
  
  RF.DeleteSetup(SS("setup_utpavg"));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Initialize)
{
  // display test
  printf("##### Initialize ##################################################\n");
	// initialize hardware
	RF.Initialize();

	// check source defaults
    printf("----- Source Defaults ---------------------------------------------\n");

    CHECK(RF.GetSourceLevel(p12)						                == FM(0.0, 0.0));
    CHECK(RF.GetSourceFrequency(p12)					                == FM(0.0, 0.0));
    CHECK(RF.GetSourceConnectState(p12)				                    == EM<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
    CHECK(RF.GetModulationState(p12)                                    == BM(false, false));
    CHECK(RF.GetSourceLevelOffset(p12)                                  == FM(0.0, 0.0));
// not supported  CHECK(RF.GetSourceNoiseFrequency(p12)			        == FM(0.0, 0.0));
// not supported  CHECK(RF.GetNoiseSource(p12)                          == EM<RF_NOISE_SOURCE>(RF_NOISE_OFF, RF_NOISE_OFF));
// not supported  CHECK(RF.GetSourceNoiseConnectState(p12)              == EM<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));

	CHECK(RF.GetPhaseNoiseOptimization(p12) 							== EM<RF_PHASE_NOISE_OPTIMIZATION_MODE>(RF_PHASE_NOISE_BEST_WIDE_OFFSET, RF_PHASE_NOISE_BEST_WIDE_OFFSET));
	CHECK(RF.GetPhaseNoiseOptimization(p56) 							== EM<RF_PHASE_NOISE_OPTIMIZATION_MODE>(RF_PHASE_NOISE_BEST_WIDE_OFFSET, RF_PHASE_NOISE_BEST_WIDE_OFFSET));

	// check source modulation defaults (need a setup)
	printf("----- Modulation Defaults -----------------------------------------\n");
	RF.DefineSetup("setup", p12, RF_SOURCE_MOD);
	RF.ResolveSetup("setup");
    
    CHECK(RF.GetAWGCarrier(p12, RF_MODULATION_I) 				        == FM(5e9, 5e9));
	CHECK(RF.GetAWGQInversion(p12, RF_MODULATION_I) 					== EM<DSP_Q_INVERSION>(DSP_Q_NORMAL, DSP_Q_NORMAL));
    CHECK(RF.GetAWGConnectState(p12, RF_MODULATION_I)                   == EM<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
    CHECK(RF.GetAWGCommonModeOffset(p12, RF_MODULATION_I)               == FM(0.0, 0.0));
    CHECK(RF.GetAWGGain(p12, DSP_ANALOG_GAIN, RF_MODULATION_I)          == FM(0.0, 0.0));
    CHECK(RF.GetAWGGain(p12, DSP_DIGITAL_GAIN, RF_MODULATION_I)         == FM(0.0, 0.0));
    CHECK(RF.GetAWGInterpolationRatio(p12, RF_MODULATION_I)             == UM(1, 1));

	CHECK(RF.GetAWGMarkerState(p12, DSP_MARKER_1, RF_MODULATION_I)		== BM(true, true));
	CHECK(RF.GetAWGMarkerState(p12, DSP_MARKER_2, RF_MODULATION_I) 		== BM(true, true));
	CHECK(RF.GetAWGMarkerState(p12, DSP_MARKER_ALL, RF_MODULATION_I)	== BM(true, true));
    CHECK(RF.GetAWGInterpolationRatio(p12, RF_MODULATION_I) 			== UM(1, 1));
	CHECK(RF.GetAWGUpconversionMode(p12, RF_MODULATION_I) 				== BM(false, false));
    RF.DeleteSetup("setup");

  // check measure defaults
  printf("----- Measure Defaults --------------------------------------------\n");
  CHECK(RF.GetMeasureMode(p56) == EM<RF_MEASURE_MODE>(RF_SCALAR, RF_SCALAR));
  CHECK(RF.GetMeasureLevel(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureFrequency(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureResolutionBandwidth(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureAverages(p56) == UM(1, 1));
  CHECK(RF.GetMeasureAverageMode(p56) == EM<RF_AVERAGE_MODE>(RF_AVERAGE_UTP, RF_AVERAGE_UTP));
  CHECK(RF.GetMeasureLOOffset(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureFilterType(p56) == EM<RF_FILTER_TYPE>(RF_FILTER_BAND_PASS, RF_FILTER_BAND_PASS));
  CHECK(RF.GetMeasureFilterFrequency(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureDiplexerFrequency(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureOccupiedBandwidth(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureSampleRate(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureSamples(p56) == UM(1, 1));
  CHECK(RF.GetDigitizerPrecision(p56) == EM<RF_PRECISION>(RF_HIGH_PRECISION, RF_HIGH_PRECISION));
  CHECK(RF.GetDigitizerCarrier(p56) == FM(0.0, 0.0));
  CHECK(RF.GetDigitizerLOFrequency(p56) == FM(0.0, 0.0));
  CHECK(RF.GetDigitizerIFFrequency(p56) == FM(0.0, 0.0));
  CHECK(RF.GetDigitizerLoops(p56) == UM(1, 1));
  //not supported CHECK(RF.GetMeasureNoiseSourceFrequency(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureNoiseDUTGain(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureSequenceMode(p56) == EM<RF_SEQUENCE_MODE>(RF_SEQUENCE_INTERNAL, RF_SEQUENCE_INTERNAL));
  //not supported CHECK(RF.GetMeasureVectorWait(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureHarmonic(p56) == UM(1, 1));
  CHECK(RF.GetMeasureIFFrequency(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureBin(p56) == UM(1, 1));
  CHECK(RF.GetMeasureLOFrequency(p56) 					== FM(0.0, 0.0));
  CHECK(RF.GetMeasureLevelOffset(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureRFGain(p56) == FM(0.0, 0.0));
  CHECK(RF.GetMeasureIFGain(p56) == FM(0.0, 0.0));
  CHECK(RF.GetInvalidMeasureValue(p56) == FM(2e33, 2e33));
  CHECK(RF.GetTimeout() == FS(1.0));
  CHECK(RF.GetQuietMode() == BS(false));
  CHECK(RF.GetPathMode(p56) == EM<RF_PATH_MODE>(RF_PATH_NORMAL, RF_PATH_NORMAL));
  CHECK(RF.GetIFOutputConnectState(p56) == EM<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));

	// check measure digitizer defaults (need setup)
	printf("----- Digitizer Defaults ------------------------------------------\n");
	RF.DefineSetup("setup", p56, RF_MEASURE);
	RF.ResolveSetup("setup");
	CHECK(RF.GetDigitizerConverterRate(p56) == FM(6.5536e+07, 6.5536e+07));
	CHECK(RF.GetDigitizerDecimationRatio(p56) == UM(8, 8));
    //not supported	CHECK(RF.GetDigitizerFilterFrequency(p56) == FM(0.0, 0.0));
    RF.DeleteSetup("setup");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNC REFERENCE is not supported in RFNH
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SPR161359 - Nighthawk Phase Noise Optimization Mode
// 
// RF.SetPhaseNoiseOptimization()
// RF.GetPhaseNoiseOptimization()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

TEST(SPR161359)
{
	// display test
	printf("##### SPR161359 NH Phase Noise Optimization #####################\n");
	// initialize hardware
	printf("----- Initialize ------------------------------------------\n");
	RF.Initialize();
	CHECK(RF.GetPhaseNoiseOptimization(p12) 							== EM<RF_PHASE_NOISE_OPTIMIZATION_MODE>(RF_PHASE_NOISE_BEST_WIDE_OFFSET, RF_PHASE_NOISE_BEST_WIDE_OFFSET));
	CHECK(RF.GetPhaseNoiseOptimization(p56) 							== EM<RF_PHASE_NOISE_OPTIMIZATION_MODE>(RF_PHASE_NOISE_BEST_WIDE_OFFSET, RF_PHASE_NOISE_BEST_WIDE_OFFSET));

	printf("----- EnumS APIs ------------------------------------------\n");
	// Validate EnumS APIs
	RF.SetPhaseNoiseOptimization(p12, (RFPhaseNoiseOptimizationModeS)RF_PHASE_NOISE_BEST_CLOSE_IN);
	CHECK(RF.GetPhaseNoiseOptimization(p12) == EM<RF_PHASE_NOISE_OPTIMIZATION_MODE>(RF_PHASE_NOISE_BEST_CLOSE_IN, RF_PHASE_NOISE_BEST_CLOSE_IN));
	CHECK(RF.GetPhaseNoiseOptimization(p56) == EM<RF_PHASE_NOISE_OPTIMIZATION_MODE>(RF_PHASE_NOISE_BEST_WIDE_OFFSET, RF_PHASE_NOISE_BEST_WIDE_OFFSET));

	RF.SetPhaseNoiseOptimization(p56, (RFPhaseNoiseOptimizationModeS)RF_PHASE_NOISE_BEST_CLOSE_IN);
	CHECK(RF.GetPhaseNoiseOptimization(p56) == EM<RF_PHASE_NOISE_OPTIMIZATION_MODE>(RF_PHASE_NOISE_BEST_CLOSE_IN, RF_PHASE_NOISE_BEST_CLOSE_IN));

	RF.SetPhaseNoiseOptimization(p12, (RFPhaseNoiseOptimizationModeS)RF_PHASE_NOISE_BEST_WIDE_OFFSET);
	CHECK(RF.GetPhaseNoiseOptimization(p12) == EM<RF_PHASE_NOISE_OPTIMIZATION_MODE>(RF_PHASE_NOISE_BEST_WIDE_OFFSET, RF_PHASE_NOISE_BEST_WIDE_OFFSET));
	CHECK(RF.GetPhaseNoiseOptimization(p56) == EM<RF_PHASE_NOISE_OPTIMIZATION_MODE>(RF_PHASE_NOISE_BEST_CLOSE_IN, RF_PHASE_NOISE_BEST_CLOSE_IN));

	RF.SetPhaseNoiseOptimization(p56, (RFPhaseNoiseOptimizationModeS)RF_PHASE_NOISE_BEST_WIDE_OFFSET);
	CHECK(RF.GetPhaseNoiseOptimization(p56) == EM<RF_PHASE_NOISE_OPTIMIZATION_MODE>(RF_PHASE_NOISE_BEST_WIDE_OFFSET, RF_PHASE_NOISE_BEST_WIDE_OFFSET));

	printf("----- EnumM1D APIs ------------------------------------------\n");
	//Validate EnumM1D Set/Get APIs 
	PinML p1256;
	p1256 += p12;
	p1256 += p56;

	RFPhaseNoiseOptimizationModeM1D modeM1D(4, RF_PHASE_NOISE_BEST_CLOSE_IN);
	RF.SetPhaseNoiseOptimization(p1256, modeM1D);
	CHECK(RF.GetPhaseNoiseOptimization(p1256) == EM1D<RF_PHASE_NOISE_OPTIMIZATION_MODE>(RF_PHASE_NOISE_BEST_CLOSE_IN, RF_PHASE_NOISE_BEST_CLOSE_IN, RF_PHASE_NOISE_BEST_CLOSE_IN, RF_PHASE_NOISE_BEST_CLOSE_IN));

	modeM1D[SITE_1][0] = RF_PHASE_NOISE_BEST_WIDE_OFFSET;
	modeM1D[SITE_2][0] = RF_PHASE_NOISE_BEST_WIDE_OFFSET;
	RF.SetPhaseNoiseOptimization(p1256, modeM1D);
	CHECK(RF.GetPhaseNoiseOptimization(p1256) == EM1D<RF_PHASE_NOISE_OPTIMIZATION_MODE>(RF_PHASE_NOISE_BEST_WIDE_OFFSET, RF_PHASE_NOISE_BEST_WIDE_OFFSET, RF_PHASE_NOISE_BEST_CLOSE_IN, RF_PHASE_NOISE_BEST_CLOSE_IN));

	printf("----- Constraints ------------------------------------------\n");
	//Test constraints 
	RF.SetPhaseNoiseOptimization(p12, (RFPhaseNoiseOptimizationModeS)RF_PHASE_NOISE_OPTIMIZATION_TYPE_NUM);

}

TEST(IFConnect)
{
	// display test
	printf("##### IFConnect ##################################################\n");

	RF.ConnectIFOutput(p12, RF_IF_EXTERNAL);
	CHECK(RF.GetIFOutputConnectState(p12) == CONNECT_ON);
	CHECK(RF.GetIFOutputConnectState(p34) == CONNECT_OFF);

	RF.ConnectIFOutput(p12, RF_IF_TO_DIGITIZER);
	CHECK(RF.GetIFOutputConnectState(p12) == CONNECT_OFF);
	CHECK(RF.GetIFOutputConnectState(p34) == CONNECT_OFF);

	RF.ConnectIFOutput(p12, RF_IF_TO_ANALOG_MONITOR);
	CHECK(RF.GetIFOutputConnectState(p12) == CONNECT_ON);
	CHECK(RF.GetIFOutputConnectState(p34) == CONNECT_OFF);

	RF.DisconnectIFOutput(p12);
	CHECK(RF.GetIFOutputConnectState(p12) == CONNECT_OFF);
	CHECK(RF.GetIFOutputConnectState(p34) == CONNECT_OFF);

	RF.ConnectIFOutput(p34, RF_IF_EXTERNAL);
	CHECK(RF.GetIFOutputConnectState(p12) == CONNECT_OFF);
	CHECK(RF.GetIFOutputConnectState(p34) == CONNECT_ON);

	RF.ConnectIFOutput(p34, RF_IF_TO_DIGITIZER);
	CHECK(RF.GetIFOutputConnectState(p12) == CONNECT_OFF);
	CHECK(RF.GetIFOutputConnectState(p34) == CONNECT_OFF);

	RF.ConnectIFOutput(p34, RF_IF_TO_ANALOG_MONITOR);
	CHECK(RF.GetIFOutputConnectState(p12) == CONNECT_OFF);
	CHECK(RF.GetIFOutputConnectState(p34) == CONNECT_ON);

	RF.DisconnectIFOutput(p34);
	CHECK(RF.GetIFOutputConnectState(p12) == CONNECT_OFF);
	CHECK(RF.GetIFOutputConnectState(p34) == CONNECT_OFF);

	RF.ConnectIFOutput(p56, RF_IF_EXTERNAL);
	CHECK(RF.GetIFOutputConnectState(p56) == CONNECT_ON);

	RF.ConnectIFOutput(p56, RF_IF_TO_DIGITIZER);
	CHECK(RF.GetIFOutputConnectState(p56) == CONNECT_OFF);

	RF.ConnectIFOutput(p56, RF_IF_TO_ANALOG_MONITOR);
	CHECK(RF.GetIFOutputConnectState(p56) == CONNECT_ON);

	RF.DisconnectIFOutput(p56);
	CHECK(RF.GetIFOutputConnectState(p56) == CONNECT_OFF);

}
