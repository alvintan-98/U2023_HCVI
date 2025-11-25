//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestDighrLib.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-03-03 jfulco
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

namespace {
  // dump helper to debug on tester
  bool isDumpDebug() {
    static bool debug = !!::getenv("DUMP_DEBUG");
    return debug;
  }

  bool cmpStringS1Ds(const StringS1D& str1, const StringS1D& str2)
  {
	  int size = str1.GetSize();
	  if (size != str2.GetSize())
		  return false;

	  for (int i = 0; i < size; i++) {
		  if(!str2.AnyEqual(str1[i]))
			  return false;
	  }
	  return true;
  }


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS    S   (double v1)                                   { FloatS    v;      v = v1;                                                                                 return v; }
StringS   S   (const char* v1)                              { StringS   v;      v = v1;                                                                                 return v; }
StringS1D S1D (const char* v1)                              { StringS1D v(1);   v[0] = v1;                                                                              return v; }
StringS1D S1D (const char* v1, const char* v2)              { StringS1D v(2);   v[0] = v1;            v[1] = v2;                                                        return v; }
FloatM    M   (double v1, double v2)                        { FloatM    v;      v[SITE_1] = v1;       v[SITE_2] = v2;                                                   return v; }
BoolM1D   M1D (bool   v1, bool   v2)                        { BoolM1D   v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }
FloatM1D  M1D (double v1, double v2)                        { FloatM1D  v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }
StringM1D M1D (const char* v1, const char* v2)              { StringM1D v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }


template <typename E> EnumS<E>    ES    (E v1)                    { EnumS<E>    v;    v = v1;                                                                     return v; }
template <typename E> EnumM<E>    EM    (E v1, E v2)              { EnumM<E>    v;    v[SITE_1] = v1; v[SITE_2] = v2;                                             return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2)              { EnumM1D<E>  v(1); v[SITE_1][0] = v1; v[SITE_2][0] = v2;                                       return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2, E v3, E v4)  { EnumM1D<E>  v(2); v[SITE_1][0] = v1; v[SITE_2][0] = v2; v[SITE_1][1] = v3; v[SITE_2][1] = v4; return v; }

PinML pinmh1;
PinML pinmh2;
PinML pinmh3;
PinML pinmh4;
PinML pinmh12;
//PinML pinmh13;
//PinML pinmh123;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TESTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Pins)
{
  // display test
  if (isDumpDebug())
    printf("##### Pins ########################################################\n");

  pinmh1 = "pinmh1";
  CHECK(pinmh1.Valid());
  pinmh2 = "pinmh2";
  CHECK(pinmh2.Valid());
  pinmh3 = "pinmh3";
  CHECK(pinmh3.Valid());
  pinmh4 = "pinmh4";
  CHECK(pinmh4.Valid());
  pinmh12 = pinmh1 + pinmh2;
  CHECK(pinmh12.Valid());
//  pinmh13 = pinmh1 + pinmh3;
//  CHECK(pinmh13.Valid());
//  pinmh123 = pinmh1 + pinmh2 + pinmh3;
//  CHECK(pinmh123.Valid());
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INIT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Init)
{
  // display test
  if (isDumpDebug())
    printf("##### Initialization ##############################################\n");

  // initialize pins
  DSP.Initialize(pinmh1);

  // clock reference
  CHECK(DSP.GetClockReference(pinmh1) == EM1D<DSP_CLOCK_REF>(DSP_CLOCK_REF_AUTO, DSP_CLOCK_REF_AUTO));

  // clock source
  CHECK(DSP.GetClockSource(pinmh1) == EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL));

  // clock source syncref
  CHECK(DSP.GetClockSourceSyncRef(pinmh1) == S(""));

  // configuration
  CHECK(DSP.GetConfiguration(pinmh1) == EM1D<DSP_CONFIG>(DSP_CONFIG_DIRECT, DSP_CONFIG_DIRECT));

  // connection state
  CHECK(DSP.GetConnectState(pinmh1, DSP_TO_DUT) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
  CHECK(DSP.GetConnectState(pinmh1, DSP_TO_ABUS) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
  CHECK(DSP.GetConnectState(pinmh1, DSP_TO_COAX1) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));

  // function
  CHECK(DSP.GetFunction(pinmh1) == DSP_FUNCTION_AC);

  // markers
  CHECK(DSP.GetMarkerState(pinmh1, UTL::DSP_MARKER_1) == M1D(false, false));
  CHECK(DSP.GetMarkerState(pinmh1, UTL::DSP_MARKER_2) == M1D(false, false));

  // offset mode
  CHECK(DSP.GetOffsetMode(pinmh1) == EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_GROUND, DSP_OFFSET_GROUND));

//     This syntax no longer exists.  See CLOCK.Set etc.    
//
//   // output clock frequency
//   CHECK(DSP.GetOutputClockFrequency(pinmh1) == M1D(1e6, 1e6));

//   // output clock mode
//   CHECK(DSP.GetOutputClockMode(pinmh1) == EM1D<DSP_CLOCK_MODE>(DSP_CLOCK_MODE_OFF, DSP_CLOCK_MODE_OFF));

  // timeout
  CHECK(DSP.GetTimeout() == S(1.0));

  // trigger state
  CHECK(DSP.GetTriggerConnectState(pinmh1, DSP_TRIGGER_START) == EM1D<CONNECT_STATE>(CONNECT_OFF,CONNECT_OFF));

  // trigger delay
  CHECK(DSP.GetTriggerDelay(pinmh1) == M1D(0.0, 0.0));

  // trigger sync ref
  CHECK(DSP.GetTriggerSyncRef(pinmh1, DSP_TRIGGER_START) == S(""));

  // trigger source
  CHECK(DSP.GetTriggerSource(pinmh1, DSP_TRIGGER_START) == DSP_TRIGGER_SYNCBUS);

  // trigger event
  CHECK(DSP.GetTriggerEvent(pinmh1, DSP_TRIGGER_START) == DSP_TRIGGER_RISING);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NOT SUPPORTED
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(NotSupported)
{
  // display test
  if (isDumpDebug())
    printf("##### Not Supported ###############################################\n");

  // configuration
  CHECK(DSP.GetConfiguration(pinmh1) == EM1D<DSP_CONFIG>(DSP_CONFIG_DIRECT, DSP_CONFIG_DIRECT));
  DSP.SetConfiguration(pinmh1, DSP_CONFIG_NULL);
  CHECK(DSP.GetConfiguration(pinmh1) == EM1D<DSP_CONFIG>(DSP_CONFIG_DIRECT, DSP_CONFIG_DIRECT));

  // decimation ratio
  CHECK(DSP.GetDecimationRatio(pinmh1) == M1D(1.0, 1.0));

  // divider value
  CHECK(DSP.GetPointClockDivider(pinmh1) == M1D(1.0, 1.0));

  // dut impedance
  CHECK(DSP.GetDUTImpedance(pinmh1) == M1D(0.0, 0.0));
  DSP.SetDUTImpedance(pinmh1, 50.0);
  CHECK(DSP.GetDUTImpedance(pinmh1) == M1D(50.0, 50.0));

  // function
  CHECK(DSP.GetFunction(pinmh1) == DSP_FUNCTION_AC);
  DSP.SetFunction(pinmh1, DSP_FUNCTION_DC);
  // FIX CHECK(DSP.GetFunction() == DSP_FUNCTION_AC);

  // low precision mode
  CHECK(DSP.GetLowPrecisionMode(pinmh1) == M1D(false, false));
  DSP.EnableLowPrecisionMode(pinmh1);
  CHECK(DSP.GetLowPrecisionMode(pinmh1) == M1D(false, false));
  DSP.DisableLowPrecisionMode(pinmh1);
  CHECK(DSP.GetLowPrecisionMode(pinmh1) == M1D(false, false));

  // low sampling mode
  CHECK(DSP.GetLowSamplingMode(pinmh1) == M1D(false, false));
  DSP.EnableLowSamplingMode(pinmh1);
  CHECK(DSP.GetLowSamplingMode(pinmh1) == M1D(false, false));
  DSP.DisableLowSamplingMode(pinmh1);
  CHECK(DSP.GetLowSamplingMode(pinmh1) == M1D(false, false));

  // resolution
  CHECK(DSP.GetResolution(pinmh1) == EM1D<DSP_RESOLUTION>(DSP_RESOLUTION_HR, DSP_RESOLUTION_HR));
  DSP.SetResolution(pinmh1, DSP_RESOLUTION_HS);
  CHECK(DSP.GetResolution(pinmh1) == EM1D<DSP_RESOLUTION>(DSP_RESOLUTION_HR, DSP_RESOLUTION_HR));

  // trigger delay
  CHECK(DSP.GetTriggerDelay(pinmh1) == M1D(0.0, 0.0));
  DSP.SetTriggerDelay(pinmh1, 1.0);
  CHECK(DSP.GetTriggerDelay(pinmh1) == M1D(0.0, 0.0));

  // digitizer trigger skew
  UnsignedM SkewData, SimData;
  DSP.ReadDigitizerTriggerSkew("pinmh1", SkewData, SimData);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CACHE ONLY
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(CacheOnly)
{
  // display test
  if (isDumpDebug())
    printf("##### Cache Only ##################################################\n");

  // invalid measure value
  DSP.SetInvalidMeasureValue(pinmh1, 1.2);
  CHECK(DSP.GetInvalidMeasureValue(pinmh1) == M1D(1.2, 1.2));

  // offset mode
  CHECK(DSP.GetOffsetMode(pinmh12) == EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_GROUND, DSP_OFFSET_GROUND, DSP_OFFSET_GROUND, DSP_OFFSET_GROUND));
  DSP.SetOffsetMode(pinmh1, DSP_OFFSET_INTERNAL);
  CHECK(DSP.GetOffsetMode(pinmh12) == EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_INTERNAL, DSP_OFFSET_INTERNAL, DSP_OFFSET_GROUND, DSP_OFFSET_GROUND));
  DSP.SetOffsetMode(pinmh2, DSP_OFFSET_GROUND);
  CHECK(DSP.GetOffsetMode(pinmh12) == EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_INTERNAL, DSP_OFFSET_INTERNAL, DSP_OFFSET_GROUND, DSP_OFFSET_GROUND));

  // sample clock
  DSP.SetClockSource(pinmh1, DSP_CLOCK_SYNCBUS);
  CHECK(DSP.GetClockSource(pinmh1) == EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_SYNCBUS, DSP_CLOCK_SYNCBUS));
  DSP.SetClockSource(pinmh1, DSP_CLOCK_INTERNAL);
  CHECK(DSP.GetClockSource(pinmh1) == EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL));
  DSP.SetClockReference(pinmh1, DSP_CLOCK_REF_AUTO);
  CHECK(DSP.GetClockReference(pinmh1) == EM1D<DSP_CLOCK_REF>(DSP_CLOCK_REF_AUTO, DSP_CLOCK_REF_AUTO));

  // timeout
  CHECK(DSP.GetTimeout() == S(1.0));
  DSP.SetTimeout(2.2);
  CHECK(DSP.GetTimeout() == S(2.2));
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTIES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Properties)
{
  // display test
  if (isDumpDebug())
    printf("##### Properties ##################################################\n");

  // setup syncref
  UnitTestSetupObjects setupObjects("MySyncTable");
  CHECK(setupObjects.Valid());

  // connect path and mode
  DSP.Connect(pinmh1, DSP_TO_DUT , DSP_MODE_DIFF);
  CHECK(DSP.GetConnectState(pinmh1, DSP_TO_DUT) == EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON));
  CHECK(DSP.GetConnectMode(pinmh1, DSP_TO_DUT) == EM1D<DSP_CONNECT_MODE>(DSP_MODE_DIFF, DSP_MODE_DIFF));

  // disconnect path
  DSP.Disconnect(pinmh1, DSP_TO_DUT);
  CHECK(DSP.GetConnectState(pinmh1, DSP_TO_DUT) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));

//     This syntax no longer exists.  See CLOCK.Set etc.    
//
// output clock
//   CHECK(DSP.GetOutputClockMode(pinmh12) == EM1D<DSP_CLOCK_MODE>(DSP_CLOCK_MODE_OFF, DSP_CLOCK_MODE_OFF, DSP_CLOCK_MODE_OFF, DSP_CLOCK_MODE_OFF));
//   DSP.SetOutputClock(pinmh1, DSP_CLOCK_MODE_SINE, M1D(3e6, 8e6));
//   CHECK(DSP.GetOutputClockMode(pinmh12) == EM1D<DSP_CLOCK_MODE>(DSP_CLOCK_MODE_SINE, DSP_CLOCK_MODE_SINE, DSP_CLOCK_MODE_OFF, DSP_CLOCK_MODE_OFF));
//   CHECK(DSP.GetOutputClockFrequency(pinmh12) == M1D(3e6, 8e6, 1e6, 1e6));
//   DSP.SetOutputClock(pinmh2, DSP_CLOCK_MODE_SQUARE, M1D(4e6, 12e6));
//   CHECK(DSP.GetOutputClockMode(pinmh12) == EM1D<DSP_CLOCK_MODE>(DSP_CLOCK_MODE_SINE, DSP_CLOCK_MODE_SINE, DSP_CLOCK_MODE_SQUARE, DSP_CLOCK_MODE_SQUARE));
//   CHECK(DSP.GetOutputClockFrequency(pinmh12) == M1D(3e6, 8e6, 4e6, 12e6));

  // marker
  DSP.EnableMarker(pinmh1, UTL::DSP_MARKER_ALL);
  CHECK(DSP.GetMarkerState(pinmh1, UTL::DSP_MARKER_1) == M1D(true, true));
  CHECK(DSP.GetMarkerState(pinmh1, UTL::DSP_MARKER_2) == M1D(true, true));
  DSP.DisableMarker(pinmh1, UTL::DSP_MARKER_1);
  CHECK(DSP.GetMarkerState(pinmh1, UTL::DSP_MARKER_1) == M1D(false, false));
  CHECK(DSP.GetMarkerState(pinmh1, UTL::DSP_MARKER_2) == M1D(true, true));

  // trigger
  DSP.ConnectTrigger(pinmh1, DSP_TRIGGER_START, "syncref1", DSP_TRIGGER_RISING);
  CHECK(DSP.GetTriggerConnectState(pinmh1, DSP_TRIGGER_START) == EM1D<CONNECT_STATE>(CONNECT_ON,CONNECT_ON));
  CHECK(DSP.GetTriggerEvent(pinmh1, DSP_TRIGGER_START) == EM1D<DSP_TRIGGER_EVENT>(DSP_TRIGGER_RISING, DSP_TRIGGER_RISING));
  CHECK(DSP.GetTriggerSource(pinmh1, DSP_TRIGGER_START) == EM1D<DSP_TRIGGER_SOURCE>(DSP_TRIGGER_SYNCBUS, DSP_TRIGGER_SYNCBUS));
  CHECK(DSP.GetTriggerSyncRef(pinmh1, DSP_TRIGGER_START) == M1D("syncref1", "syncref1"));
  DSP.DisconnectTrigger(pinmh1, DSP_TRIGGER_START);
  CHECK(DSP.GetTriggerConnectState(pinmh1, DSP_TRIGGER_START) == EM1D<CONNECT_STATE>(CONNECT_OFF,CONNECT_OFF));
  CHECK(DSP.GetTriggerSyncRef(pinmh1, DSP_TRIGGER_START) == M1D("", ""));
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Waveforms
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Waveforms)
{
  // display test
  if (isDumpDebug())
    printf("##### Waveforms ###################################################\n");

  // create waveforms
  DSP.DefineWaveform("Wave1", pinmh1+pinmh2+pinmh3);
  CHECK(DSP.GetWaveformType("Wave1") == DSP_WAVEFORM_REAL);
  DSP.SetPoints("Wave1", 10);
  CHECK(DSP.GetPoints("Wave1") == M(10, 10));
  DSP.SetUTPAveraging("Wave1", 3);
  CHECK(DSP.GetUTPAveraging("Wave1") == 3);
  DSP.SetSampleRate("Wave1", 400e3);
  DSP.SetRange("Wave1", 2.0);
  DSP.SetFilter("Wave1", DSP_FILTER_BYPASS, 0.0);
  DSP.SetBandRejectFilter("Wave1", DSP_FILTER_BYPASS);
  DSP.DefineWaveform("Wave2", pinmh2+pinmh3+pinmh4);
  DSP.SetPoints("Wave2", 100);
  CHECK(DSP.GetPoints("Wave2") == M(100, 100));
  DSP.SetUTPAveraging("Wave2", 1);
  CHECK(DSP.GetUTPAveraging("Wave2") == 1);
  DSP.SetSampleRate("Wave2", 500e3);
  DSP.SetRange("Wave2", 4.0);
  DSP.SetFilter("Wave2", DSP_FILTER_NOISE, 100e3);
  DSP.SetBandRejectFilter("Wave2", DSP_FILTER_NOISE);
  CHECK(DSP.GetWaveformNames(pinmh1[0]) == S1D("Wave1"));
  StringS1D waveNames2(S1D("Wave1", "Wave2"));
  if(!cmpStringS1Ds(DSP.GetWaveformNames(pinmh2[0]), waveNames2 )) 
	CHECK_EQUAL(DSP.GetWaveformNames(pinmh2[0]), waveNames2);
  if(!cmpStringS1Ds(DSP.GetWaveformNames(pinmh3[0]), waveNames2 )) 
	CHECK_EQUAL(DSP.GetWaveformNames(pinmh3[0]), waveNames2);
  CHECK(DSP.GetWaveformNames(pinmh4[0]) == S1D("Wave2"));
  // run waveforms
  DSP.Select("Wave1", pinmh1+pinmh3);
  DSP.Select("Wave2", pinmh2+pinmh3);
  CHECK(DSP.GetSampleRate("Wave1", pinmh1) == UTL_VOID);
  CHECK(DSP.GetRange("Wave1", pinmh1) == UTL_VOID);
  //FIXME CHECK(DSP.GetFilter("Wave1", pinmh1) == UTL_VOID);
  //FIXME CHECK(DSP.GetFilter("Wave2", pinmh1) == UTL_VOID);
  CHECK(DSP.GetFilterFrequency("Wave1", pinmh1) == UTL_VOID);
  CHECK(DSP.GetBandRejectFilter("Wave1", pinmh1) == UTL_VOID);
  DSP.Prepare();
  CHECK(DSP.GetSampleRate("Wave1", pinmh1) == M1D(400e3, 400e3));
  CHECK(DSP.GetRange("Wave1", pinmh1) == M1D(2.0, 2.0));
  //FIXME CHECK(DSP.GetFilter("Wave1", pinmh1) == EM1D<DSP_FILTER_TYPE>(DSP_FILTER_BYPASS, DSP_FILTER_BYPASS));
  //FIXME CHECK(DSP.GetFilter("Wave2", pinmh2) == EM1D<DSP_FILTER_TYPE>(DSP_FILTER_NOISE, DSP_FILTER_NOISE));
  CHECK(DSP.GetFilterFrequency("Wave1", pinmh1) == M1D(0.0, 0.0));
  CHECK(DSP.GetBandRejectFilter("Wave1", pinmh1) == EM1D<DSP_FILTER_TYPE>(DSP_FILTER_BYPASS, DSP_FILTER_BYPASS));
  DSP.Start(pinmh1+pinmh2);
  DSP.Wait(pinmh1);
  FloatM2D sim_data1(pinmh1.GetNumPins(), 10, 1.23);
  FloatM2D data1;
  DSP.ReadWaveform("Wave1", pinmh1, data1, sim_data1);
  CHECK(data1 == sim_data1);
  DSP.Wait(pinmh2);
  FloatM2D sim_data2(pinmh2.GetNumPins(), 100, 2.34);
  FloatM2D data2;
  DSP.ReadWaveform("Wave2", pinmh2, data2, sim_data2);
  CHECK(data2 == sim_data2);
  DSP.Start(pinmh1);
  DSP.Wait(pinmh1);
  DSP.ReadWaveform("Wave1", pinmh1, data1, sim_data1);
  CHECK(data1 == sim_data1);
  DSP.Select("Wave1", pinmh2);
  DSP.Select("Wave2", pinmh2);
  DSP.Prepare();
  DSP.Start(pinmh2);
  DSP.Wait(pinmh2);
  DSP.ReadWaveform("Wave1", pinmh2, data2, sim_data2);
  CHECK(data2 == sim_data2);
  DSP.Start(pinmh2);
  DSP.Stop(pinmh2);

  // delete waveform
  DSP.DeleteWaveform("Wave2");
  CHECK(DSP.GetWaveformNames(pinmh3[0]) == S1D("Wave1"));

  DSP.DeleteAllWaveforms();
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTRAINTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Constraints)
{
  // display test
  if (isDumpDebug())
    printf("##### Constraints #################################################\n");

  // variables
  FloatS1D dmin, dmax;
  UnsignedS1D umin, umax;

  // constraints
  if (isDumpDebug())
    printf("----- DUT Impedance -----------------------------------------------\n");
  DSP.GetConstraints(pinmh1,  DSP_CONSTR_DUT_IMPEDANCE, dmax, dmin);
  if (isDumpDebug())
    printf("----- Filter Frequency --------------------------------------------\n");
  DSP.GetConstraints(pinmh1,  DSP_CONSTR_FILTER_FREQUENCY, dmax, dmin);
  CHECK(dmin == 0.0);
  CHECK(dmax == 1e6);
  if (isDumpDebug())
    printf("----- Output Clock Frequency --------------------------------------\n");
  DSP.GetConstraints(pinmh1,  DSP_CONSTR_OUTPUT_CLOCK_FREQUENCY, dmax, dmin);
  CHECK(dmin == 0.0);
  CHECK(dmax == 25e6);
  if (isDumpDebug())
    printf("----- Offset ------------------------------------------------------\n");
  DSP.GetConstraints(pinmh1,  DSP_CONSTR_OFFSET, dmax, dmin);
  CHECK(dmin == -6.0);
  CHECK(dmax == 6.0);
  if (isDumpDebug())
    printf("----- Points ------------------------------------------------------\n");
  DSP.GetConstraints(pinmh1,  DSP_CONSTR_POINTS, umax, umin);
  CHECK(umin == 1);
  CHECK(umax == 512*1024);
  if (isDumpDebug())
    printf("----- Range -------------------------------------------------------\n");
  DSP.GetConstraints(pinmh1,  DSP_CONSTR_RANGE, dmax, dmin);
  CHECK(dmin == -6.0);
  CHECK(dmax == 6.0);
  if (isDumpDebug())
    printf("----- Sample Rate -------------------------------------------------\n");
  DSP.GetConstraints(pinmh1,  DSP_CONSTR_SAMPLE_RATE, dmax, dmin);
  CHECK(dmin == 0.0);
  CHECK(dmax == 500e3);
  if (isDumpDebug())
    printf("----- UTP Averages -------------------------------------------------\n");
  DSP.GetConstraints(pinmh1,  DSP_CONSTR_UTP_AVERAGES, umax, umin);
  CHECK(umin == 1);
  CHECK(umax == 512*1024);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INVALID CONSTRAINTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(InvalidConstraints)
{
  // display test
  if (isDumpDebug())
    printf("##### Invalid Constraints #########################################\n");

  // connection
  if (isDumpDebug())
    printf("----- Connect Path ------------------------------------------------\n");
  DSP.Connect(pinmh1, DSP_TO_COAX2 , DSP_MODE_DIFF);
  if (isDumpDebug())
    printf("----- Connect Mode ------------------------------------------------\n");
  DSP.Connect(pinmh1, DSP_TO_DUT , DSP_MODE_DIFF_AC);

  // sample clock
  if (isDumpDebug())
    printf("----- Clock Source ------------------------------------------------\n");
  DSP.SetClockSource(pinmh1, DSP_CLOCK_DUT);
  if (isDumpDebug())
    printf("----- Clock Source Syncref ----------------------------------------\n");
  DSP.SetClockSourceSyncRef(pinmh1, "banana");
  if (isDumpDebug())
    printf("----- Clock Reference ---------------------------------------------\n");
  DSP.SetClockReference(pinmh1, DSP_CLOCK_REF_DDS1);

  // offset mode
  if (isDumpDebug())
    printf("----- Offset Mode -------------------------------------------------\n");
  DSP.SetOffsetMode(pinmh1, DSP_OFFSET_DUT);

  // range constraint
  if (isDumpDebug())
    printf("----- Waveform Range ----------------------------------------------\n");
  DSP.DefineWaveform("Wave2", pinmh1);
  DSP.SetRange("Wave2", 25.0);
  DSP.Select("Wave2", pinmh1);
  DSP.Prepare();


  // offset constraint
  // if (isDumpDebug())
  //  printf("----- Waveform Offset ---------------------------------------------\n");
  //DSP.DeleteWaveform("Wave1");
  //DSP.DefineWaveform("Wave1", pinmh1);
  //DSP.SetOffset("Wave1", 10.4);
  //DSP.Select("Wave1");
  //DSP.Prepare(pinmh1);
  
  // connect trigger
  if (isDumpDebug())
    printf("----- Connect Trigger ---------------------------------------------\n");
  UnitTestSetupObjects setupObjects("MySyncTable");
  CHECK(setupObjects.Valid());
  // Unsupported trigger type
  DSP.ConnectTrigger( pinmh1, DSP_TRIGGER_STEP, "syncref1", DSP_TRIGGER_RISING ); 
  DSP.ConnectTrigger( pinmh1, DSP_TRIGGER_STOP, "syncref1", DSP_TRIGGER_RISING ); 
  DSP.ConnectTrigger( pinmh1, DSP_TRIGGER_NEXT, "syncref1", DSP_TRIGGER_RISING ); 
  DSP.ConnectTrigger( pinmh1, DSP_TRIGGER_MARKER_1, "syncref1", DSP_TRIGGER_RISING ); 
  DSP.ConnectTrigger( pinmh1, DSP_TRIGGER_MARKER_2, "syncref1", DSP_TRIGGER_RISING ); 
  DSP.ConnectTrigger( pinmh1, DSP_TRIGGER_LOOP, "syncref1", DSP_TRIGGER_RISING ); 
  // Unuspported trigger event
  DSP.ConnectTrigger( pinmh1, DSP_TRIGGER_START, "syncref1", DSP_TRIGGER_HIGH );
  DSP.ConnectTrigger( pinmh1, DSP_TRIGGER_START, "syncref1", DSP_TRIGGER_LOW );
  DSP.ConnectTrigger( pinmh1, DSP_TRIGGER_START, "syncref1", DSP_TRIGGER_FALLING );
  DSP.ConnectTrigger( pinmh1, DSP_TRIGGER_START, "syncref1", DSP_TRIGGER_ANY_EDGE );

}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INVALID CONDITIONS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(InvalidConditions)
{
  // display test
  if (isDumpDebug())
    printf("##### Invalid Conditions ##########################################\n");

  if (isDumpDebug())
    printf("----- Get Trigger Event -------------------------------------------\n");
  DSP.GetTriggerEvent(pinmh1, DSP_TRIGGER_START);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INVALID TASKS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(InvalidTasks)
{
  // display test
  if (isDumpDebug())
    printf("##### Invalid Tasks ###############################################\n");
  if (isDumpDebug())
    printf("----- Connect DUT Trigger -----------------------------------------\n");
  DSP.ConnectDUTTrigger(pinmh1, DSP_TRIGGER_START, DSP_TRIGGER_RISING);
  if (isDumpDebug())
    printf("----- Connect Internal Trigger ------------------------------------\n");
  DSP.ConnectTrigger(pinmh1, DSP_TRIGGER_START, 0, 0.0);
  if (isDumpDebug())
    printf("----- Load Markers ------------------------------------------------\n");
  UnsignedM2D data;
  DSP.LoadMarkers("wave", pinmh1, DSP_MARKER_1, data);
  if (isDumpDebug())
    printf("----- ReadWaveform for Sequence -----------------------------------\n");
  DSP.DefineSequence("seq2", pinmh1);
  FloatM2D data2(pinmh1.GetNumPins(), 100, 1.23);
  FloatM2D sim_data2(pinmh1.GetNumPins(), 100, 1.23);
  DSP.ReadWaveform("seq2", pinmh1, data2, sim_data2);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INVALID PROPERTIES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(InvalidProperties)
{
  // display test
  if (isDumpDebug())
    printf("##### Invalid Properties ##########################################\n");
  if (isDumpDebug())
    printf("----- Enable Down Conversion Mode ---------------------------------\n");
  DSP.EnableDownconversionMode(pinmh1, 0.0, DSP_Q_NORMAL);
  if (isDumpDebug())
    printf("----- Enable Interpolation Mode -----------------------------------\n");
  DSP.EnableInterpolationMode(pinmh1);
  if (isDumpDebug())
    printf("----- Enable Up Conversion Mode -----------------------------------\n");
  DSP.EnableUpconversionMode(pinmh1, 0.0, DSP_Q_NORMAL);
  if (isDumpDebug())
    printf("----- Disable Down Conversion Mode --------------------------------\n");
  DSP.DisableDownconversionMode(pinmh1);
  if (isDumpDebug())
    printf("----- Disable Interpolation Mode ----------------------------------\n");
  DSP.DisableInterpolationMode(pinmh1);
  if (isDumpDebug())
    printf("----- Disable Up Conversion Mode ----------------------------------\n");
  DSP.DisableUpconversionMode(pinmh1);
  if (isDumpDebug())
    printf("----- Define Sequence ---------------------------------------------\n");
  DSP.DefineSequence("Sequence1", pinmh1);
  if (isDumpDebug())
    printf("----- Generate Internal Triggers ----------------------------------\n");
  //DSP.GenerateInternalTriggers(pinmh1);
  if (isDumpDebug())
    printf("----- Get Carrier -------------------------------------------------\n");
  FloatM1D fv = DSP.GetCarrier(pinmh1);
  CHECK(fv == UTL_VOID_VALUE);
  if (isDumpDebug())
    printf("----- Get Down Conversion Mode ------------------------------------\n");
  BoolM1D bv = DSP.GetDownconversionMode(pinmh1);
  CHECK(bv == (int)UTL_VOID_VALUE);
  if (isDumpDebug())
    printf("----- Get Gain ----------------------------------------------------\n");
  fv = DSP.GetGain(pinmh1, DSP_ANALOG_GAIN);
  CHECK(fv == UTL_VOID_VALUE);
  if (isDumpDebug())
    printf("----- Get IF ------------------------------------------------------\n");
  fv = DSP.GetIF(pinmh1);
  CHECK(fv == UTL_VOID_VALUE);
  if (isDumpDebug())
    printf("----- Get Interpolation Ratio -------------------------------------\n");
  UnsignedM1D uv = DSP.GetInterpolationRatio(pinmh1);
  CHECK(uv == UTL_VOID_VALUE);
  if (isDumpDebug())
    printf("----- Get Interpolation Mode --------------------------------------\n");
  bv = DSP.GetInterpolationMode(pinmh1);
  CHECK(bv == (int)UTL_VOID_VALUE);
  if (isDumpDebug())
    printf("----- Get LO Frequency --------------------------------------------\n");
  fv = DSP.GetLOFrequency(pinmh1);
  CHECK(fv == 0);
  if (isDumpDebug())
    printf("----- Get Q Inversion ---------------------------------------------\n");
  DSPQInversionM1D qinv = DSP.GetQInversion(pinmh1);
  CHECK(qinv == (int)UTL_VOID_VALUE);
  if (isDumpDebug())
    printf("----- Get Up Conversion Mode --------------------------------------\n");
  bv = DSP.GetUpconversionMode(pinmh1);
  CHECK(bv == (int)UTL_VOID_VALUE);
  if (isDumpDebug())
    printf("----- Read Sequencer Flag -----------------------------------------\n");
  DSP.ReadSequencerFlag(pinmh1, DSPSequencerFlagM1D(pinmh1.GetNumPins(), DSPSequencerFlagM(DSP_SEQUENCER_FLAG_1)));
  if (isDumpDebug())
    printf("----- Set Gain ----------------------------------------------------\n");
  DSP.SetGain(pinmh1, 0.0);
  if (isDumpDebug())
    printf("----- Set Interpolation Ratio -------------------------------------\n");
  DSP.SetInterpolationRatio("Waveform", 0);
  if (isDumpDebug())
    printf("----- Set Sequencer Flag ------------------------------------------\n");
  DSP.SetSequencerFlag(pinmh1, DSP_SEQUENCER_FLAG_1, BoolM1D(pinmh1.GetNumPins(), BoolM(true)));
  if (isDumpDebug())
    printf("----- Set Static DC Output ----------------------------------------\n");
  DSP.SetStaticDCOutput(pinmh1, FloatM1D(pinmh1.GetNumPins(), FloatM(0.0)));
  if (isDumpDebug())
    printf("----- Wait for Sequencer Flag -------------------------------------\n");
  DSP.WaitForSequencerFlag(pinmh1, DSP_SEQUENCER_FLAG_1, BoolM1D(pinmh1.GetNumPins(), BoolM(true)));
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DUMP
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Dump)
{
  // display test
  if (isDumpDebug())
    printf("##### Dump Properties #############################################\n");

  // dump properties
  //UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("dsp")->GetPropertyManager()->DumpProperty(cout, UTL_PROPERTY_DUMP_ALL, pinmh1);
}

