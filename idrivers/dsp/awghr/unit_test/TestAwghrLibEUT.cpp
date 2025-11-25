
// TestAwghrLib.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-03-03 jfulco
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <float.h>


#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

//---------------------------------------------------------------------------------------------------------------------
//	from DspHrIDriver.h
//---------------------------------------------------------------------------------------------------------------------
//
#define DSPHR_MEM_SIZE                    (512*1024)

//---------------------------------------------------------------------------------------------------------------------
// GENERAL DEFINES  from AwgHrIDriver.h
//---------------------------------------------------------------------------------------------------------------------
//
#define AWGHR_MEM_SIZE                  (DSPHR_MEM_SIZE/2)
#define AWGHR_MAX_FREQUENCY             768000.0
#define AWGHR_CLOCK_FACTOR              32.0
#define AWGHR_OFFSET_DAC_FS             6.25f
#define AWGHR_OFFSET_DAC_LIMIT          6.0f
#define AWGHR_OFFSET_DAC_FACTOR         5242.72f            // (2^(16-1)-1) / AWGHR_OFFSET_DAC_FS
#define AWGHR_SOURCE_DAC_FS             6.276
#define AWGHR_SOURCE_DAC_LIMIT          6.0
#define AWGHR_SOURCE_DAC_FACTOR         1336616.794136393   // (2^(24-1)-1) / AWGHR_SOURCE_DAC_FS
#define AWGHR_GAIN(range)               ((float)AWGHR_SOURCE_DAC_LIMIT/range)
#define AWGHR_MAX_GAIN                  1.8f
#define AWGHR_ADD_FACTOR                83538.559592f       // 1 / (2^4 * (AWGHR_SOURCE_DAC_FS * 2 / 2^24))
#define AWGHR_DEFAULT_TIMEOUT           3.0f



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
//
FloatS    S   (double v1)                                   { FloatS    v;      v = v1;                                                                                 return v; }
StringS   S   (const char* v1)                              { StringS   v;      v = v1;                                                                                 return v; }

template <typename E> EnumS<E>    ES    (E v1)                    { EnumS<E>    v;    v = v1;                                                                     return v; }
template <typename E> EnumM<E>    EM    (E v1, E v2)              { EnumM<E>    v;    v[SITE_1] = v1; v[SITE_2] = v2;                                             return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2)              { EnumM1D<E>  v(1); v[SITE_1][0] = v1; v[SITE_2][0] = v2;                                       return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2, E v3, E v4)  { EnumM1D<E>  v(2); v[SITE_1][0] = v1; v[SITE_2][0] = v2; v[SITE_1][1] = v3; v[SITE_2][1] = v4; return v; }

PinML	pinmh1;
PinML	pinmh2;
PinML	pinmh3;
PinML	pinmh4;
PinML	pinmh12;
PinML	pinmh13;
PinML	pinmh123;

PinML	PosPins;
PinML	NegPins;
PinML	AllPins;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TESTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST( AwgHR_Pins )
{
  // display test
  //
  if (isDumpDebug())
    printf("\n##### Pins ########################################################\n");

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
  pinmh13 = pinmh1 + pinmh3;
  CHECK(pinmh13.Valid());
  pinmh123 = pinmh1 + pinmh2 + pinmh3;
  CHECK(pinmh123.Valid());

  PosPins = "PinsPos";
  CHECK( PosPins.Valid() );
  NegPins = "PinsNeg";
  CHECK( NegPins.Valid() );
  AllPins = PosPins + NegPins;
  CHECK( AllPins.Valid() );

  if (isDumpDebug())
    printf("\n...Done\n" );
}

#if 1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INIT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
TEST ( AwgHR_Init )
{
  // display test
  //
  if (isDumpDebug())
    printf("\n##### Initialization ##############################################\n");

  // initialize pins
  //
  DSP.Initialize( AllPins );

  // configuration
  //
  CHECK_EQUAL( DSP_CONFIG_DIRECT, DSP.GetConfiguration( AllPins ) );

  // connection state
  //
  CHECK_EQUAL( CONNECT_OFF, DSP.GetConnectState(AllPins, DSP_TO_DUT)   );
  CHECK_EQUAL( CONNECT_OFF, DSP.GetConnectState(AllPins, DSP_TO_ABUS)  );
  CHECK_EQUAL( CONNECT_OFF, DSP.GetConnectState(AllPins, DSP_TO_COAX1) );

  // connection mode
  //
  CHECK_EQUAL( DSP_MODE_SE, DSP.GetConnectMode(AllPins, DSP_TO_DUT)   );
  CHECK_EQUAL( DSP_MODE_SE, DSP.GetConnectMode(AllPins, DSP_TO_ABUS)  );
  CHECK_EQUAL( DSP_MODE_SE, DSP.GetConnectMode(AllPins, DSP_TO_COAX1) );

  // connect dz
  //
  CHECK_EQUAL( DSP_DZ_LOCAL, DSP.GetConnectDZMode( AllPins ) );

  // resolution
  //
  CHECK_EQUAL( DSP_RESOLUTION_HR, DSP.GetResolution( AllPins ) );

  // function
  //
  CHECK_EQUAL( DSP_FUNCTION_AC, DSP.GetFunction( AllPins ) );

  // dut impedance
  //
  CHECK_EQUAL( FLT_MAX, DSP.GetDUTImpedance( AllPins ) ); 
  DSP.SetDUTImpedance( AllPins, 10.0e6 );
  CHECK_EQUAL( FLT_MAX, DSP.GetDUTImpedance( AllPins ) );


  // clock source syncref
  //
  CHECK_EQUAL( S(""), DSP.GetClockSourceSyncRef( AllPins ) );

  // clock reference
  //
  CHECK_EQUAL( DSP_CLOCK_REF_AUTO, DSP.GetClockReference( AllPins ) );

  // clock source
  //
  CHECK_EQUAL( DSP_CLOCK_INTERNAL, DSP.GetClockSource(AllPins) );

  // offset mode
  //
  CHECK_EQUAL( DSP_OFFSET_INTERNAL, DSP.GetOffsetMode( AllPins ) );

  // common mode offset
  //
  CHECK_CLOSE( 0.0, DSP.GetCommonModeOffset( AllPins ), 1.0e-6 );

  // gain
  //
  CHECK_CLOSE( 1.0, DSP.GetGain( AllPins, DSP_DIGITAL_GAIN ), 1.0e-6 );

//     This syntax no longer exists.  See CLOCK.Set etc.    
//
//   output clock mode and frequency
//
//   CHECK_EQUAL( DSP_CLOCK_MODE_OFF, DSP.GetOutputClockMode( AllPins ) );
//   CHECK_CLOSE( 1.0e6, DSP.GetOutputClockFrequency( AllPins ), 1.0e-6 );

  // timeout
  //
  CHECK_CLOSE( S(1.0), DSP.GetTimeout(), 1.0e-6 );

  // trigger state
  //
  CHECK_EQUAL( CONNECT_OFF, DSP.GetTriggerConnectState(AllPins, DSP_TRIGGER_START) );
    // Exception:  Property not found  Property: Trigger Status Step, ksahakya
    //CHECK_EQUAL( CONNECT_OFF, DSP.GetTriggerConnectState(AllPins, DSP_TRIGGER_STEP) );

  //	interpolation mode and ratio
  //
  CHECK_EQUAL( false, DSP.GetInterpolationMode( AllPins ) );
  CHECK_EQUAL( 1, DSP.GetInterpolationRatio( AllPins ) );

  //	low sampling mode
  //
  CHECK_EQUAL( false, DSP.GetLowSamplingMode( AllPins ) );

  // markers
  //
  CHECK_EQUAL( false, DSP.GetMarkerState( AllPins, UTL::DSP_MARKER_1 ) );
  CHECK_EQUAL( false, DSP.GetMarkerState( AllPins, UTL::DSP_MARKER_2 ) );

  //	DSP.SetStaticDCOutput(AllPins, FloatM1D(AllPins.GetNumPins(), FloatM( 1.25 )));
  //	DSP.SetStaticDCOutput(AllPins, FloatM1D(AllPins.GetNumPins(), FloatM( 7.25 )));

  // triggers
  //
  CHECK_EQUAL ( S(""), DSP.GetTriggerSyncRef( AllPins, DSP_TRIGGER_START) );
  CHECK_EQUAL( DSP_TRIGGER_RISING, DSP.GetTriggerEvent(PosPins, DSP_TRIGGER_START) );
  CHECK_EQUAL( DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource(PosPins, DSP_TRIGGER_START) );

  if (isDumpDebug())
    printf("\n...Done\n" );
}
#endif


#if 1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NOT SUPPORTED
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
TEST( AwgHR_NotSupported )
{
  // display test
  //
  if (isDumpDebug())
    printf("\n##### Not Supported ###############################################\n");

  // configuration
  //
  CHECK_EQUAL( DSP_CONFIG_DIRECT, DSP.GetConfiguration( AllPins ) );
  DSP.SetConfiguration( AllPins , DSP_CONFIG_NULL);
  CHECK_EQUAL( DSP_CONFIG_DIRECT, DSP.GetConfiguration( AllPins ) );

  // decimation ratio
  //
  UnsignedM1D ratio = DSP.GetDecimationRatio( AllPins );
  CHECK(ratio == (unsigned)UTL_VOID_VALUE);

  // dut impedance
  //
  CHECK_EQUAL( FLT_MAX, DSP.GetDUTImpedance(  AllPins  ) ); 
  DSP.SetDUTImpedance( AllPins , 50.0);
  CHECK_EQUAL( FLT_MAX, DSP.GetDUTImpedance(  AllPins  ) ); 
  DSP.SetDUTImpedance( AllPins, 10.0e6 );
  CHECK_EQUAL( FLT_MAX, DSP.GetDUTImpedance( AllPins ) );

  // function
  //
  CHECK_EQUAL( DSP_FUNCTION_AC, DSP.GetFunction(  AllPins  ) );
  DSP.SetFunction(  AllPins , DSP_FUNCTION_DC);
  CHECK_EQUAL( DSP_FUNCTION_AC, DSP.GetFunction(  AllPins  ) );

  // low precision mode
  //
  //	CHECK_EQUAL( false, DSP.GetLowPrecisionMode( AllPins ) );
  DSP.EnableLowPrecisionMode( AllPins );
  //	CHECK_EQUAL( false, DSP.GetLowPrecisionMode( AllPins ) );
  DSP.DisableLowPrecisionMode( AllPins );
  //	CHECK_EQUAL( false, DSP.GetLowPrecisionMode( AllPins ) );
  BoolM1D mode = DSP.GetLowPrecisionMode( AllPins );
  CHECK(mode == (int)UTL_VOID_VALUE);

  // trigger delay
  //
  //	CHECK_CLOSE( 0.0, DSP.GetTriggerDelay( AllPins ), 1.0e-6 );
  DSP.SetTriggerDelay( AllPins , 1.0);
  //	CHECK_CLOSE( 0.0, DSP.GetTriggerDelay( AllPins ), 1.0e-6 );
  FloatM1D delay = DSP.GetTriggerDelay( AllPins );
  CHECK(delay == (double)UTL_VOID_VALUE);

  // invalid measure value
  //
  DSP.SetInvalidMeasureValue( AllPins , 1.2);
  // CHECK_CLOSE( 1.2, DSP.GetInvalidMeasureValue( AllPins ), 1.0e-6 );		// removed. Fails only in build EUT directory for some unknown reason. Passes in totalview. .MED.

  // clock reference
  //
  CHECK_EQUAL( DSP_CLOCK_REF_AUTO, DSP.GetClockReference( AllPins ) );
  DSP.SetClockReference( AllPins , DSP_CLOCK_REF_DDS1 );
  CHECK_EQUAL( DSP_CLOCK_REF_AUTO, DSP.GetClockReference(  AllPins  ) );
  DSP.SetClockReference( AllPins , DSP_CLOCK_REF_DDS2 );
  CHECK_EQUAL( DSP_CLOCK_REF_AUTO, DSP.GetClockReference(  AllPins  ) );

  // clock source
  //
  CHECK_EQUAL( DSP_CLOCK_INTERNAL, DSP.GetClockSource( AllPins ) );
  DSP.SetClockSource( AllPins , DSP_CLOCK_DUT );
  CHECK_EQUAL( DSP_CLOCK_INTERNAL, DSP.GetClockSource( AllPins ) );
  DSP.SetClockSource( AllPins , DSP_CLOCK_EXTERNAL );
  CHECK_EQUAL( DSP_CLOCK_INTERNAL, DSP.GetClockSource( AllPins ) );
  DSP.SetClockSource( AllPins , DSP_CLOCK_INTERNAL );
  CHECK_EQUAL( DSP_CLOCK_INTERNAL, DSP.GetClockSource( AllPins ) );
  DSP.SetClockSource( AllPins , DSP_CLOCK_AWG );
  CHECK_EQUAL( DSP_CLOCK_INTERNAL, DSP.GetClockSource( AllPins ) );

  if (isDumpDebug())
    printf("\n...Done\n" );
}
#endif


#if 1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CACHE ONLY
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
TEST( AwgHR_CacheOnly )
{
  // display test
  //
  if (isDumpDebug())
    printf("\n##### Cache Only ##################################################\n");

  // offset mode
  //
  CHECK_EQUAL( DSP_OFFSET_INTERNAL, DSP.GetOffsetMode( AllPins ) );

  // resolution
  //
  CHECK_EQUAL( DSP_RESOLUTION_HR, DSP.GetResolution( AllPins ) );
  DSP.SetResolution( AllPins , DSP_RESOLUTION_HS);
  CHECK_EQUAL( DSP_RESOLUTION_HR, DSP.GetResolution( AllPins ) );

  // low sampling mode
  //
  CHECK_EQUAL( false, DSP.GetLowSamplingMode( AllPins ) );
  DSP.EnableLowSamplingMode( AllPins );
  CHECK_EQUAL( false, DSP.GetLowSamplingMode( AllPins ) );
  DSP.DisableLowSamplingMode( AllPins );
  CHECK_EQUAL( false, DSP.GetLowSamplingMode( AllPins ) );

  // sample clock
  //
  DSP.SetClockSource( AllPins , DSP_CLOCK_SYNCBUS);
  CHECK_EQUAL( DSP_CLOCK_SYNCBUS, DSP.GetClockSource( AllPins ) );
  DSP.SetClockReference( AllPins , DSP_CLOCK_REF_AUTO);
  CHECK_EQUAL( DSP_CLOCK_REF_AUTO, DSP.GetClockReference( AllPins ) );
  DSP.SetClockSource( AllPins , DSP_CLOCK_INTERNAL);
  CHECK_EQUAL( DSP_CLOCK_INTERNAL, DSP.GetClockSource( AllPins ) );

  //	interpolation mode and ratio
  //
  DSP.EnableInterpolationMode( AllPins );
  CHECK_EQUAL( false, DSP.GetInterpolationMode( AllPins ) );

  DSP.DisableInterpolationMode( AllPins );
  CHECK_EQUAL( false, DSP.GetInterpolationMode( AllPins ) );
  // Exception Waveform not found, ksahakya
  //DSP.SetInterpolationRatio( "Waveform", 2 );
  //CHECK_EQUAL( 1, DSP.GetInterpolationRatio( AllPins ) );

  // Exception Waveform not found, ksahakya
  //DSP.SetInterpolationRatio( "Waveform", 1 );
  //CHECK_EQUAL( 1, DSP.GetInterpolationRatio( AllPins ) );

  // timeout
  //
  DSP.SetTimeout( 100e-3 );
  CHECK_CLOSE( S( 100e-3 ), DSP.GetTimeout(), 1.0e-6 );
  DSP.SetTimeout( 2.2 );
  CHECK_CLOSE( S( 2.2 ), DSP.GetTimeout(), 1.0e-6 );
  DSP.SetTimeout( 20.0 );
  CHECK_CLOSE( S(20.0), DSP.GetTimeout(), 1.0e-6 );
  DSP.SetTimeout( 2.0 );
  CHECK_CLOSE( S(2.0), DSP.GetTimeout(), 1.0e-6 );

  if (isDumpDebug())
    printf("\n...Done\n" );
}
#endif


#if 1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTIES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
TEST( AwgHR_Properties )
{
  // display test
  //
  if (isDumpDebug())
    printf("\n##### Properties ##################################################\n");

  // connect path and mode
  //
  DSP.Connect( PosPins, DSP_TO_DUT , DSP_MODE_DIFF);
  CHECK_EQUAL( CONNECT_ON,    DSP.GetConnectState( PosPins, DSP_TO_DUT) );
  CHECK_EQUAL( DSP_MODE_DIFF, DSP.GetConnectMode ( PosPins, DSP_TO_DUT) );
  CHECK_EQUAL( CONNECT_OFF,   DSP.GetConnectState( PosPins, DSP_TO_COAX1) );
  CHECK_EQUAL( DSP_MODE_SE,   DSP.GetConnectMode ( PosPins, DSP_TO_COAX1) );
  CHECK_EQUAL( DSP_DZ_LOCAL, DSP.GetConnectDZMode( PosPins ) );

  ConnectMethodS method( CONNECT_REPLACE );
  DSP.Connect( PosPins, DSP_TO_COAX1 , DSP_MODE_SE, method);
  CHECK_EQUAL( CONNECT_OFF, DSP.GetConnectState( PosPins, DSP_TO_DUT) );
  CHECK_EQUAL( DSP_MODE_SE, DSP.GetConnectMode ( PosPins, DSP_TO_DUT) );
  CHECK_EQUAL( CONNECT_ON,  DSP.GetConnectState( PosPins, DSP_TO_COAX1) );
  CHECK_EQUAL( DSP_MODE_SE, DSP.GetConnectMode ( PosPins, DSP_TO_COAX1) );

  //	check DZ on P pins - can be local or remote
  //
  DSP.ConnectDZ( PosPins, DSP_DZ_REMOTE );
  CHECK_EQUAL( DSP_DZ_REMOTE, DSP.GetConnectDZMode( PosPins ) );
  DSP.ConnectDZ( PosPins, DSP_DZ_LOCAL );
  CHECK_EQUAL( DSP_DZ_LOCAL, DSP.GetConnectDZMode( PosPins ) );

  //	check DZ on N pins - can be local only
  //
  DSP.ConnectDZ( NegPins, DSP_DZ_LOCAL );
  CHECK_EQUAL( DSP_DZ_LOCAL, DSP.GetConnectDZMode( NegPins ) );

#if 0
  DSP.Connect( PosPins, DSP_TO_DUT , DSP_MODE_DIFF, CONNECT_ADD);
  CHECK_EQUAL( CONNECT_ON,    DSP.GetConnectState( PosPins, DSP_TO_DUT) );
  CHECK_EQUAL( DSP_MODE_DIFF, DSP.GetConnectMode ( PosPins, DSP_TO_DUT) );
  CHECK_EQUAL( CONNECT_ON,    DSP.GetConnectState( PosPins, DSP_TO_COAX1) );
  CHECK_EQUAL( DSP_MODE_SE,   DSP.GetConnectMode ( PosPins, DSP_TO_COAX1) );

  // check DZ - not valid on DIFF connection
  CHECK_EQUAL( DSP_DZ_LOCAL, DSP.GetConnectDZMode( PosPins ) );
#endif


  // disconnect path
  //
  DSP.Disconnect( PosPins, DSP_TO_DUT);
  CHECK_EQUAL( CONNECT_OFF, DSP.GetConnectState( PosPins, DSP_TO_DUT) );
  CHECK_EQUAL( DSP_MODE_SE, DSP.GetConnectMode ( PosPins, DSP_TO_DUT) );
  CHECK_EQUAL( CONNECT_OFF, DSP.GetConnectState( PosPins, DSP_TO_COAX1) );
  CHECK_EQUAL( DSP_MODE_SE, DSP.GetConnectMode ( PosPins, DSP_TO_COAX1) );
  CHECK_EQUAL( DSP_DZ_LOCAL, DSP.GetConnectDZMode( PosPins ) );

  method = CONNECT_ADD;
  DSP.Connect( PosPins, DSP_TO_COAX1 , DSP_MODE_DIFF, method);
  CHECK_EQUAL( CONNECT_OFF,   DSP.GetConnectState( PosPins, DSP_TO_DUT) );
  CHECK_EQUAL( DSP_MODE_SE,   DSP.GetConnectMode ( PosPins, DSP_TO_DUT) );
  CHECK_EQUAL( CONNECT_ON,    DSP.GetConnectState( PosPins, DSP_TO_COAX1) );
  CHECK_EQUAL( DSP_MODE_DIFF, DSP.GetConnectMode ( PosPins, DSP_TO_COAX1) );

  DSP.Connect( PosPins, DSP_TO_DUT , DSP_MODE_SE, method);
  CHECK_EQUAL( CONNECT_ON,    DSP.GetConnectState( PosPins, DSP_TO_DUT) );
  CHECK_EQUAL( DSP_MODE_SE,   DSP.GetConnectMode ( PosPins, DSP_TO_DUT) );
  CHECK_EQUAL( CONNECT_ON,    DSP.GetConnectState( PosPins, DSP_TO_COAX1) );
  CHECK_EQUAL( DSP_MODE_DIFF, DSP.GetConnectMode ( PosPins, DSP_TO_COAX1) );

  DSP.Connect( PosPins, DSP_TO_DUT , DSP_MODE_DIFF, method);
  CHECK_EQUAL( CONNECT_ON,    DSP.GetConnectState( PosPins, DSP_TO_DUT) );
  CHECK_EQUAL( DSP_MODE_DIFF, DSP.GetConnectMode ( PosPins, DSP_TO_DUT) );
  CHECK_EQUAL( CONNECT_ON,    DSP.GetConnectState( PosPins, DSP_TO_COAX1) );
  CHECK_EQUAL( DSP_MODE_DIFF, DSP.GetConnectMode ( PosPins, DSP_TO_COAX1) );

  DSP.Disconnect( PosPins, DSP_TO_COAX1);
  CHECK_EQUAL( CONNECT_OFF, DSP.GetConnectState( PosPins, DSP_TO_DUT) );
  CHECK_EQUAL( DSP_MODE_SE, DSP.GetConnectMode ( PosPins, DSP_TO_DUT) );
  CHECK_EQUAL( CONNECT_OFF, DSP.GetConnectState( PosPins, DSP_TO_COAX1) );
  CHECK_EQUAL( DSP_MODE_SE, DSP.GetConnectMode ( PosPins, DSP_TO_COAX1) );

  // configuration
  //
  CHECK_EQUAL( DSP_CONFIG_DIRECT, DSP.GetConfiguration( PosPins ) );
  DSP.SetConfiguration( PosPins, DSP_CONFIG_NULL );
  CHECK_EQUAL( DSP_CONFIG_DIRECT, DSP.GetConfiguration( PosPins ) );
  DSP.SetConfiguration( PosPins, DSP_CONFIG_DIRECT );
  CHECK_EQUAL( DSP_CONFIG_DIRECT, DSP.GetConfiguration( PosPins ) );

  // common mode offset
  //
  CHECK_CLOSE( 0.0, DSP.GetCommonModeOffset( PosPins ), 1.0e-6 );
  DSP.SetCommonModeOffset( PosPins, 1.0 );
  CHECK_CLOSE( 1.0, DSP.GetCommonModeOffset( PosPins ), 1.0e-6 );
  DSP.SetCommonModeOffset( PosPins, -2.25 );
  CHECK_CLOSE( -2.25, DSP.GetCommonModeOffset( PosPins ), 1.0e-6 );

  // gain
  //
  FloatM1D	gain( PosPins.GetNumPins(), 0.5 );

  CHECK_CLOSE( 1.0, DSP.GetGain( PosPins, DSP_DIGITAL_GAIN ), 1.0e-6 );

  DSP.SetGain( PosPins, gain );
  CHECK_CLOSE( 0.5, DSP.GetGain( PosPins, DSP_DIGITAL_GAIN ), 1.0e-6 );

  gain = 0.75;
  DSP.SetGain( PosPins, gain, DSP_DIGITAL_GAIN );
  CHECK_CLOSE( 0.75, DSP.GetGain( PosPins, DSP_DIGITAL_GAIN ), 1.0e-6 );

  gain = AWGHR_MAX_GAIN;
  DSP.SetGain( PosPins, gain, DSP_DIGITAL_GAIN );
  CHECK_CLOSE( AWGHR_MAX_GAIN, DSP.GetGain( PosPins, DSP_DIGITAL_GAIN ), 1.0e-6 );

  // set static DC output
  //
  DSP.SetStaticDCOutput( PosPins, FloatM1D( AllPins.GetNumPins(), FloatM(0.0)));

  // interpolation does nothing and does not hiccup
  //
  DSP.EnableInterpolationMode ( PosPins );
  DSP.DisableInterpolationMode( PosPins );
  DSP.GetInterpolationRatio   ( PosPins );
  DSP.GetInterpolationMode    ( PosPins );


//     This syntax no longer exists.  See CLOCK.Set etc.    
//
//   output clock mode and frequency
//
//   FloatM1D	clkFreq( PosPins.GetNumPins(), 25.0e6 );
//   CHECK_EQUAL( DSP_CLOCK_MODE_OFF, DSP.GetOutputClockMode( PosPins ) );
//   CHECK_CLOSE( 1.0e6, DSP.GetOutputClockFrequency( PosPins ), 1.0e-6 );

//   DSP.SetOutputClock( PosPins, DSP_CLOCK_MODE_SQUARE, clkFreq );
//   CHECK_EQUAL( DSP_CLOCK_MODE_SQUARE, DSP.GetOutputClockMode( PosPins ) );
//   CHECK_CLOSE( clkFreq, DSP.GetOutputClockFrequency( PosPins ), 1.0e-6 );

//   clkFreq = 15.0e6;
//   DSP.SetOutputClock( PosPins, DSP_CLOCK_MODE_SINE, clkFreq );
//   CHECK_EQUAL( DSP_CLOCK_MODE_SINE, DSP.GetOutputClockMode( PosPins ) );
//   CHECK_CLOSE( clkFreq, DSP.GetOutputClockFrequency( PosPins ), 1.0e-6 );

//   FloatM1D	clkFreq2( pinmh12.GetNumPins(), 1.0e6 );

//   DSP.SetOutputClock( pinmh12, DSP_CLOCK_MODE_OFF, clkFreq2 );
//   CHECK_EQUAL( DSP_CLOCK_MODE_OFF, DSP.GetOutputClockMode( pinmh12 ) );
//   CHECK_CLOSE( clkFreq2, DSP.GetOutputClockFrequency( pinmh12 ), 1.0e-6 );

//   DSP.SetOutputClock(pinmh1, DSP_CLOCK_MODE_SINE, M1D(3.0e6, 8.0e6));
//   CHECK_EQUAL( EM1D(DSP_CLOCK_MODE_SINE, DSP_CLOCK_MODE_SINE, DSP_CLOCK_MODE_OFF, DSP_CLOCK_MODE_OFF),  DSP.GetOutputClockMode( pinmh12 ) );
//   CHECK_CLOSE( M1D(3.0e6, 8.0e6, 1.0e6, 1.0e6), DSP.GetOutputClockFrequency(pinmh12), 1.0e-6 );

//   DSP.SetOutputClock(pinmh2, DSP_CLOCK_MODE_SQUARE, M1D(4.0e6, 12.0e6));
//   CHECK_EQUAL( EM1D(DSP_CLOCK_MODE_SINE, DSP_CLOCK_MODE_SINE, DSP_CLOCK_MODE_SQUARE, DSP_CLOCK_MODE_SQUARE), DSP.GetOutputClockMode( pinmh12 ) );
//   CHECK_CLOSE( M1D(3.0e6, 8.0e6, 4.0e6, 12.0e6), DSP.GetOutputClockFrequency(pinmh12), 1.0e-6 );

  // clock source
  //
  CHECK_EQUAL( DSP_CLOCK_INTERNAL, DSP.GetClockSource( PosPins ) );
  DSP.SetClockSource( PosPins , DSP_CLOCK_SYNCBUS );
  CHECK_EQUAL( DSP_CLOCK_SYNCBUS, DSP.GetClockSource( PosPins ) );
  DSP.SetClockSource( PosPins , DSP_CLOCK_INTERNAL );
  CHECK_EQUAL( DSP_CLOCK_INTERNAL, DSP.GetClockSource( PosPins ) );

  // markers
  //
  CHECK_EQUAL( false, DSP.GetMarkerState( PosPins, UTL::DSP_MARKER_1 ) );
  CHECK_EQUAL( false, DSP.GetMarkerState( PosPins, UTL::DSP_MARKER_2 ) );

  DSP.EnableMarker( PosPins, UTL::DSP_MARKER_ALL );
  CHECK_EQUAL( true, DSP.GetMarkerState( PosPins, UTL::DSP_MARKER_1 ) );
  CHECK_EQUAL( true, DSP.GetMarkerState( PosPins, UTL::DSP_MARKER_2 ) );

  DSP.DisableMarker( PosPins, UTL::DSP_MARKER_1 );
  CHECK_EQUAL( false, DSP.GetMarkerState( PosPins, UTL::DSP_MARKER_1 ) );
  CHECK_EQUAL( true, DSP.GetMarkerState( PosPins, UTL::DSP_MARKER_2 ) );

  DSP.DisableMarker( PosPins, UTL::DSP_MARKER_2 );
  CHECK_EQUAL( false, DSP.GetMarkerState( PosPins, UTL::DSP_MARKER_1 ) );
  CHECK_EQUAL( false, DSP.GetMarkerState( PosPins, UTL::DSP_MARKER_2 ) );

  DSP.EnableMarker( PosPins, UTL::DSP_MARKER_1 );
  CHECK_EQUAL( true, DSP.GetMarkerState( PosPins, UTL::DSP_MARKER_1 ) );
  CHECK_EQUAL( false, DSP.GetMarkerState( PosPins, UTL::DSP_MARKER_2 ) );

  DSP.EnableMarker( PosPins, UTL::DSP_MARKER_2 );
  CHECK_EQUAL( true, DSP.GetMarkerState( PosPins, UTL::DSP_MARKER_1 ) );
  CHECK_EQUAL( true, DSP.GetMarkerState( PosPins, UTL::DSP_MARKER_2 ) );

  DSP.DisableMarker( PosPins, UTL::DSP_MARKER_ALL );
  CHECK_EQUAL( false, DSP.GetMarkerState( PosPins, UTL::DSP_MARKER_1 ) );
  CHECK_EQUAL( false, DSP.GetMarkerState( PosPins, UTL::DSP_MARKER_2 ) );

  DSP.EnableMarker(PosPins, UTL::DSP_MARKER_ALL);
  CHECK_EQUAL( true, DSP.GetMarkerState(PosPins, UTL::DSP_MARKER_1) );
  CHECK_EQUAL( true, DSP.GetMarkerState(PosPins, UTL::DSP_MARKER_2) );

  DSP.DisableMarker(PosPins, UTL::DSP_MARKER_1);
  CHECK_EQUAL( false, DSP.GetMarkerState(PosPins, UTL::DSP_MARKER_1) );
  CHECK_EQUAL( true, DSP.GetMarkerState(PosPins, UTL::DSP_MARKER_2) );

  DSP.SetStaticDCOutput(AllPins, FloatM1D(AllPins.GetNumPins(), FloatM( 1.25 )));
  //	DSP.SetStaticDCOutput(AllPins, FloatM1D(AllPins.GetNumPins(), FloatM( 7.25 )));

  // FIX trigger
  //	triggers
  //
  StringS1D	syncref( PosPins.GetNumPins(), "" );

#if 0
  DSP.ConnectTrigger(PosPins, DSP_TRIGGER_START, "FRED", DSP_TRIGGER_RISING);
#endif
  CHECK_EQUAL( CONNECT_OFF, DSP.GetTriggerConnectState(PosPins, DSP_TRIGGER_START) );
  CHECK_EQUAL( DSP_TRIGGER_RISING,  DSP.GetTriggerEvent(PosPins, DSP_TRIGGER_START) );
  CHECK_EQUAL( DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource(PosPins, DSP_TRIGGER_START) );

  // Exception:  Property not found  Property: Trigger Status Step, ksahakya
  // CHECK_EQUAL( CONNECT_OFF, DSP.GetTriggerConnectState(PosPins, DSP_TRIGGER_STEP) );
  // Exception:  Property not found  Property: Trigger Event Step, ksahakya
  // CHECK_EQUAL( DSP_TRIGGER_RISING,  DSP.GetTriggerEvent(PosPins, DSP_TRIGGER_STEP) );
  // Exception:  Property not found  Property: Trigger Source Step, ksahakya
  // CHECK_EQUAL( DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource(PosPins, DSP_TRIGGER_STEP) );

  CHECK_EQUAL( syncref, DSP.GetTriggerSyncRef(PosPins, DSP_TRIGGER_START) );
  // Exception:  Property not found  Property: Trigger SyncRef Step, ksahakya
  //CHECK_EQUAL( syncref, DSP.GetTriggerSyncRef(PosPins, DSP_TRIGGER_STEP) );
    
  DSP.DisconnectTrigger(PosPins, DSP_TRIGGER_START);
  CHECK_EQUAL( CONNECT_OFF, DSP.GetTriggerConnectState(PosPins, DSP_TRIGGER_START) );
  // Exception:  Property not found  Property: Trigger Connect Step, ksahakya
  // CHECK_EQUAL( CONNECT_OFF, DSP.GetTriggerConnectState(PosPins, DSP_TRIGGER_STEP) );

  //	wait
  //
  DSP.Wait( PosPins );

  if (isDumpDebug())
    printf("\n...Done\n" );
}
#endif


#if 1

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Waveforms
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
TEST( AwgHR_Waveforms )
{
  // display test
  //
  if (isDumpDebug())
    printf("\n##### Waveforms ###################################################\n" );

  // create waveforms
  //
  DSP.DefineRampWaveform( "Wave1", pinmh1 + pinmh2 + pinmh3, 0.0, 1.75, 32 );
  DSP.SetLoopCount( "Wave1", 25 );
  DSP.SetSampleRate( "Wave1", 400e3 );
  DSP.SetFilter( "Wave1", DSP_FILTER_BYPASS, 0.0 );
  DSP.SetBandRejectFilter( "Wave1", DSP_FILTER_BYPASS );

  CHECK_EQUAL( DSP_WAVEFORM_RAMP, DSP.GetWaveformType( "Wave1" ) );
  CHECK_EQUAL( 32,		DSP.GetPoints( "Wave1" ) );
  CHECK_EQUAL( 25,		DSP.GetLoopCount( "Wave1" ) );

  ////////////////////////////////////////////////////

  DSP.DefineWaveform( "Wave2", pinmh2 + pinmh3 + pinmh4 );
  DSP.SetPoints( "Wave2", 100 );
  DSP.SetLoopCount( "Wave2", 2048 );
  DSP.SetSampleRate( "Wave2", 500e3 );
  DSP.SetFilter( "Wave2", DSP_FILTER_NOISE, 100e3 );
  DSP.SetBandRejectFilter( "Wave2", DSP_FILTER_BAND_REJECT );
  DSP.SetRange( "Wave2", 4.0 );

  CHECK_EQUAL( DSP_WAVEFORM_REAL, DSP.GetWaveformType( "Wave2" ) );
  CHECK_EQUAL( 100,		DSP.GetPoints( "Wave2" ) );
  CHECK_EQUAL( 2048,	DSP.GetLoopCount( "Wave2" ) );

  ////////////////////////////////////////////////////

  DSP.DefineSineWaveform( "Wave3", pinmh2 + pinmh4, 0.125, -0.125, 5.0e3, 0.0, 128 );
  DSP.SetLoopCount( "Wave3", 64 );
  DSP.SetFilter( "Wave3", DSP_FILTER_BANDPASS, 100e3 );
  DSP.SetBandRejectFilter( "Wave3", DSP_FILTER_BYPASS );

  CHECK_EQUAL( DSP_WAVEFORM_SINEWAVE, DSP.GetWaveformType( "Wave3" ) );
  CHECK_EQUAL( 128,		DSP.GetPoints( "Wave3" ) );
  CHECK_EQUAL( 64,		DSP.GetLoopCount( "Wave3" ) );

  ////////////////////////////////////////////////////

  DSP.DefineTriangleWaveform( "Wave4", pinmh1 + pinmh3, -0.25, 0.5, 512 );
  DSP.SetLoopCount( "Wave4", 10 );
  DSP.SetSampleRate( "Wave4", 750e3 );
  DSP.SetFilter( "Wave4", DSP_FILTER_LOW_PASS, 0.0 );
  DSP.SetBandRejectFilter( "Wave4", DSP_FILTER_BYPASS );

  CHECK_EQUAL( DSP_WAVEFORM_TRIANGLE, DSP.GetWaveformType( "Wave4" ) );
  CHECK_EQUAL( 512,		DSP.GetPoints( "Wave4" ) );
  CHECK_EQUAL( 10,		DSP.GetLoopCount( "Wave4" ) );

  ////////////////////////////////////////////////////

  StringS1D	waveName1( 1, "Wave1" );
  StringS1D	waveName2( 1, "Wave2" );
  StringS1D	waveName3( 1, "Wave3" );
  StringS1D	waveNames1( 2 );
  StringS1D	waveNames2( 3 );

  waveNames1[ 0 ] = "Wave1";
  waveNames1[ 1 ] = "Wave4";
  if(!cmpStringS1Ds(waveNames1, DSP.GetWaveformNames( pinmh1[0] ))) 
	CHECK_EQUAL( waveNames1, DSP.GetWaveformNames( pinmh1[0] ) );

  waveNames2[ 0 ] = "Wave1";
  waveNames2[ 1 ] = "Wave2";
  waveNames2[ 2 ] = "Wave4";
  if(!cmpStringS1Ds(waveNames2, DSP.GetWaveformNames( pinmh3[0] ))) 
	CHECK_EQUAL( waveNames2, DSP.GetWaveformNames( pinmh3[0] ) );

  waveNames2[ 0 ] = "Wave1";
  waveNames2[ 1 ] = "Wave2";
  waveNames2[ 2 ] = "Wave3";
  if(!cmpStringS1Ds(waveNames2, DSP.GetWaveformNames( pinmh2[0] ))) 
  	CHECK_EQUAL( waveNames2, DSP.GetWaveformNames( pinmh2[0] ) );

  waveNames1[ 0 ] = "Wave2";
  waveNames1[ 1 ] = "Wave3";
  if(!cmpStringS1Ds(waveNames1, DSP.GetWaveformNames( pinmh4[0] ))) 
  	CHECK_EQUAL( waveNames1, DSP.GetWaveformNames( pinmh4[0] ) );

  ////////////////////////////////////////////////////

  DSP.LoadWaveform( "Wave4" );
  DSP.LoadWaveform( "Wave1" );

  DSP.LoadWaveform( "Wave3" );
  CHECK_EQUAL( 128,			DSP.GetPoints( "Wave3" ) );
  CHECK_EQUAL( UTL_VOID,	DSP.GetSampleRate( "Wave3", pinmh2 + pinmh4 ) );
  CHECK_EQUAL( UTL_VOID,	DSP.GetRange( "Wave3", pinmh2 + pinmh4 ) );

  FloatM1D	myData( 64, 0.0 );
  for( int idx = 0; idx < 64; idx++ )
  {
	  myData[ SITE_1 ][ idx ] = -1.0 + ( idx * 3.1746031e-2 );
	  myData[ SITE_2 ][ idx ] = -1.0 + ( idx * 3.1746031e-2 );
  }
  //	cout << "    myData = " << myData[ 0 ] << " : " << myData[ 63] << std::endl;

  DSP.LoadWaveform( "Wave2", myData );

  // run waveforms
  //
  DSP.Select( "Wave1", pinmh1 );
  DSP.Select( "Wave2", pinmh4 );
  DSP.Select( "Wave3", pinmh2 );
  DSP.Select( "Wave4", pinmh3 );

  CHECK_EQUAL( UTL_VOID, DSP.GetSampleRate( "Wave1", pinmh1 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetRange( "Wave1", pinmh1 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetFilter( "Wave1", pinmh1 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetFilter( "Wave2", pinmh4 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetFilterFrequency( "Wave1", pinmh1 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetBandRejectFilter( "Wave1", pinmh1 ) );

#ifdef	DEBUGGING1
  cout << "    select : Wave1 Sample Rate : " << DSP.GetSampleRate( "Wave1", pinmh1 ) << "\n";
  cout << "    select : Wave1 Range       : " << DSP.GetRange( "Wave1", pinmh1 ) << "\n";
  cout << "    select : Wave1 Filter      : " << DSP.GetFilter( "Wave1", pinmh1 ) << "\n";
  cout << "    select : Wave1 Filter Freq : " << DSP.GetFilterFrequency( "Wave1", pinmh1 ) << "\n";
  cout << "    select : Wave1 BR Filter   : " << DSP.GetBandRejectFilter( "Wave1", pinmh1 ) << "\n\n";
#endif

  DSP.Prepare( );

//////////////////////////////////////////

  CHECK_CLOSE( 400.0e3,	DSP.GetSampleRate( "Wave1", pinmh1 ), 1.0e-6 );
  CHECK_EQUAL( 32,		DSP.GetPoints( "Wave1" ) );
  CHECK_EQUAL( 25,		DSP.GetLoopCount( "Wave1" ) );
  CHECK_CLOSE( 3.0,		DSP.GetRange( "Wave1", pinmh1 ), 1.0e-6 );
  CHECK_EQUAL( DSP_FILTER_BYPASS, DSP.GetFilter( "Wave1", pinmh1 ) );
  CHECK_CLOSE( 1.0e6,		DSP.GetFilterFrequency( "Wave1", pinmh1 ), 1.0e-6 );
  CHECK_EQUAL( DSP_FILTER_BYPASS, DSP.GetBandRejectFilter( "Wave1", pinmh1 ) );

#ifdef	DEBUGGING
  cout << "    prepare : Wave1 Sample Rate : " << DSP.GetSampleRate( "Wave1", pinmh1 ) << "\n";
  cout << "    prepare : Wave1 Points      : " << DSP.GetPoints( "Wave1" ) << "\n";
  cout << "    prepare : Wave1 Loop Count  : " << DSP.GetLoopCount( "Wave1" ) << "\n";
  cout << "    prepare : Wave1 Range       : " << DSP.GetRange( "Wave1", pinmh1 ) << "\n";
  cout << "    prepare : Wave1 Filter      : " << DSP.GetFilter( "Wave1", pinmh1 ) << "\n";
  cout << "    prepare : Wave1 Filter Freq : " << DSP.GetFilterFrequency( "Wave1", pinmh1 ) << "\n";
  cout << "    prepare : Wave1 BR Filter   : " << DSP.GetBandRejectFilter( "Wave1", pinmh1 ) << "\n\n";
#endif

//////////////////////////////////////////

  CHECK_CLOSE( 500.0e3,	DSP.GetSampleRate( "Wave2", pinmh4 ), 1.0e-6 );
  CHECK_EQUAL( 64,		DSP.GetPoints( "Wave2" ) );
  CHECK_EQUAL( 2048,	DSP.GetLoopCount( "Wave2" ) );
  CHECK_CLOSE( 6.0,		DSP.GetRange( "Wave2", pinmh4 ), 1.0e-6 );
  CHECK_EQUAL( DSP_FILTER_NOISE, DSP.GetFilter( "Wave2", pinmh4 ) );
  CHECK_CLOSE( 50.0e3,	DSP.GetFilterFrequency( "Wave2", pinmh4 ), 1.0e-6 );
  CHECK_EQUAL( DSP_FILTER_BYPASS, DSP.GetBandRejectFilter( "Wave2", pinmh4 ) );

#ifdef	DEBUGGING
  cout << "    prepare : Wave2 Sample Rate : " << DSP.GetSampleRate( "Wave2", pinmh4 ) << "\n";
  cout << "    prepare : Wave2 Points      : " << DSP.GetPoints( "Wave2" ) << "\n";
  cout << "    prepare : Wave2 Loop Count  : " << DSP.GetLoopCount( "Wave2" ) << "\n";
  cout << "    prepare : Wave2 Range       : " << DSP.GetRange( "Wave2", pinmh4 ) << "\n";
  cout << "    prepare : Wave2 Filter      : " << DSP.GetFilter( "Wave2", pinmh4 ) << "\n";
  cout << "    prepare : Wave2 Filter Freq : " << DSP.GetFilterFrequency( "Wave2", pinmh4 ) << "\n";
  cout << "    prepare : Wave2 BR Filter   : " << DSP.GetBandRejectFilter( "Wave2", pinmh4 ) << "\n\n";
#endif

//////////////////////////////////////////

  CHECK_CLOSE( 640.0e3,	DSP.GetSampleRate( "Wave3", pinmh2 ), 1.0e-6 );
  CHECK_EQUAL( 128,		DSP.GetPoints( "Wave3" ) );
  CHECK_EQUAL( 64,		DSP.GetLoopCount( "Wave3" ) );
  CHECK_CLOSE( 0.375,	DSP.GetRange( "Wave3", pinmh2 ), 1.0e-6 );
  CHECK_EQUAL( DSP_FILTER_BANDPASS, DSP.GetFilter( "Wave3", pinmh2 ) );
  CHECK_CLOSE( 1.0e3,	DSP.GetFilterFrequency( "Wave3", pinmh2 ), 1.0e-6 );
  CHECK_EQUAL( DSP_FILTER_BYPASS, DSP.GetBandRejectFilter( "Wave3", pinmh2 ) );

#ifdef	DEBUGGING
  cout << "    prepare : Wave3 Sample Rate : " << DSP.GetSampleRate( "Wave3", pinmh2 ) << "\n";
  cout << "    prepare : Wave3 Points      : " << DSP.GetPoints( "Wave3" ) << "\n";
  cout << "    prepare : Wave3 Loop Count  : " << DSP.GetLoopCount( "Wave3" ) << "\n";
  cout << "    prepare : Wave3 Range       : " << DSP.GetRange( "Wave3", pinmh2 ) << "\n";
  cout << "    prepare : Wave3 Filter      : " << DSP.GetFilter( "Wave3", pinmh2 ) << "\n";
  cout << "    prepare : Wave3 Filter Freq : " << DSP.GetFilterFrequency( "Wave3", pinmh2 ) << "\n";
  cout << "    prepare : Wave3 BR Filter   : " << DSP.GetBandRejectFilter( "Wave3", pinmh2 ) << "\n\n";
#endif

//////////////////////////////////////////

  CHECK_CLOSE( 750.0e3,	DSP.GetSampleRate( "Wave4", pinmh3 ), 1.0e-6 );
  CHECK_EQUAL( 512,		DSP.GetPoints( "Wave4" ) );
  CHECK_EQUAL( 10,		DSP.GetLoopCount( "Wave4" ) );
  CHECK_CLOSE( 0.75,	  DSP.GetRange( "Wave4", pinmh3 ), 1.0e-6 );
  CHECK_EQUAL( DSP_FILTER_LOW_PASS, DSP.GetFilter( "Wave4", pinmh3 ) );
  CHECK_CLOSE( 5.0e4,	DSP.GetFilterFrequency( "Wave4", pinmh3 ), 1.0e-6 );
  CHECK_EQUAL( DSP_FILTER_BYPASS, DSP.GetBandRejectFilter( "Wave4", pinmh3 ) );

#ifdef	DEBUGGING
  cout << "    prepare : Wave4 Sample Rate : " << DSP.GetSampleRate( "Wave4", pinmh3 ) << "\n";
  cout << "    prepare : Wave4 Points      : " << DSP.GetPoints( "Wave4" ) << "\n";
  cout << "    prepare : Wave4 Loop Count  : " << DSP.GetLoopCount( "Wave4" ) << "\n";
  cout << "    prepare : Wave4 Range       : " << DSP.GetRange( "Wave4", pinmh3 ) << "\n";
  cout << "    prepare : Wave4 Filter      : " << DSP.GetFilter( "Wave4", pinmh3 ) << "\n";
  cout << "    prepare : Wave4 Filter Freq : " << DSP.GetFilterFrequency( "Wave4", pinmh3 ) << "\n";
  cout << "    prepare : Wave4 BR Filter   : " << DSP.GetBandRejectFilter( "Wave4", pinmh3 ) << "\n\n";
#endif

//////////////////////////////////////////

  CHECK_EQUAL( UTL_VOID, DSP.GetSampleRate( "Wave1", pinmh4 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetRange( "Wave1", pinmh4 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetFilter( "Wave1", pinmh4 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetFilterFrequency( "Wave1", pinmh4 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetBandRejectFilter( "Wave1", pinmh4 ) );

#ifdef	DEBUGGING1
  cout << "    prepare : Wave1 Sample Rate : " << DSP.GetSampleRate( "Wave1", pinmh4 ) << "\n";
  cout << "    prepare : Wave1 Range       : " << DSP.GetRange( "Wave1", pinmh4 ) << "\n";
  cout << "    prepare : Wave1 Filter      : " << DSP.GetFilter( "Wave1", pinmh4 ) << "\n";
  cout << "    prepare : Wave1 Filter Freq : " << DSP.GetFilterFrequency( "Wave1", pinmh4 ) << "\n";
  cout << "    prepare : Wave1 BR Filter   : " << DSP.GetBandRejectFilter( "Wave1", pinmh4 ) << "\n\n";
#endif

//////////////////////////////////////////

  CHECK_EQUAL( UTL_VOID, DSP.GetSampleRate( "Wave2", pinmh1 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetRange( "Wave2", pinmh1 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetFilter( "Wave2", pinmh1 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetFilterFrequency( "Wave2", pinmh1 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetBandRejectFilter( "Wave2", pinmh1 ) );

#ifdef	DEBUGGING1
  cout << "    prepare : Wave2 Sample Rate : " << DSP.GetSampleRate( "Wave2", pinmh1 ) << "\n";
  cout << "    prepare : Wave2 Range       : " << DSP.GetRange( "Wave2", pinmh1 ) << "\n";
  cout << "    prepare : Wave2 Filter      : " << DSP.GetFilter( "Wave2", pinmh1 ) << "\n";
  cout << "    prepare : Wave2 Filter Freq : " << DSP.GetFilterFrequency( "Wave2", pinmh1 ) << "\n";
  cout << "    prepare : Wave2 BR Filter   : " << DSP.GetBandRejectFilter( "Wave2", pinmh1 ) << "\n\n";
#endif

//////////////////////////////////////////

  CHECK_EQUAL( UTL_VOID, DSP.GetSampleRate( "Wave1", pinmh2 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetRange( "Wave1", pinmh2 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetFilter( "Wave1", pinmh2 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetFilterFrequency( "Wave1", pinmh2 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetBandRejectFilter( "Wave1", pinmh2 ) );

#ifdef	DEBUGGING
  cout << "    prepare : Wave1 Sample Rate : " << DSP.GetSampleRate( "Wave1", pinmh2 ) << "\n";
  cout << "    prepare : Wave1 Range       : " << DSP.GetRange( "Wave1", pinmh2 ) << "\n";
  cout << "    prepare : Wave1 Filter      : " << DSP.GetFilter( "Wave1", pinmh2 ) << "\n";
  cout << "    prepare : Wave1 Filter Freq : " << DSP.GetFilterFrequency( "Wave1", pinmh2 ) << "\n";
  cout << "    prepare : Wave1 BR Filter   : " << DSP.GetBandRejectFilter( "Wave1", pinmh2 ) << "\n\n";
#endif

//////////////////////////////////////////

  CHECK_EQUAL( UTL_VOID, DSP.GetSampleRate( "Wave2", pinmh2 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetRange( "Wave2", pinmh2 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetFilter( "Wave2", pinmh2 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetFilterFrequency( "Wave2", pinmh2 ) );
  CHECK_EQUAL( UTL_VOID, DSP.GetBandRejectFilter( "Wave2", pinmh2 ) );

#ifdef	DEBUGGING1
  cout << "    prepare : Wave2 Sample Rate : " << DSP.GetSampleRate( "Wave2", pinmh2 ) << "\n";
  cout << "    prepare : Wave2 Range       : " << DSP.GetRange( "Wave2", pinmh2 ) << "\n";
  cout << "    prepare : Wave2 Filter      : " << DSP.GetFilter( "Wave2", pinmh2 ) << "\n";
  cout << "    prepare : Wave2 Filter Freq : " << DSP.GetFilterFrequency( "Wave2", pinmh2 ) << "\n";
  cout << "    prepare : Wave2 BR Filter   : " << DSP.GetBandRejectFilter( "Wave2", pinmh2 ) << "\n\n";
#endif

//////////////////////////////////////////

#if 0

  DSP.Start( pinmh1 + pinmh2 );
  DSP.Wait( pinmh1 );

#endif

  // delete one waveform
  //
  DSP.DeleteWaveform( "Wave2" );

  // now delete the rest of the waveforms
  //
  DSP.DeleteAllWaveforms();

  if (isDumpDebug())
    printf("\n...Done\n" );
}
#endif


#if 1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTRAINTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
TEST( AwgHR_Constraints )
{
  // display test
  //
  if (isDumpDebug())
    printf("\n##### Constraints #################################################\n");

  // variables
  //
  FloatS1D dmin, dmax;
  UnsignedS1D umin, umax;

  // constraints
  //
  if (isDumpDebug())
    printf("\n----- DUT Impedance -----------------------------------------------\n");
  DSP.GetConstraints( AllPins,  DSP_CONSTR_DUT_IMPEDANCE, dmax, dmin);

  if (isDumpDebug())
    printf("\n----- Filter Frequency --------------------------------------------\n");
  DSP.GetConstraints( AllPins,  DSP_CONSTR_FILTER_FREQUENCY, dmax, dmin);
  CHECK_CLOSE( 0.0, dmin, 1.0e-6 );
  CHECK_CLOSE( AWGHR_MAX_FREQUENCY, dmax, 1.0e-6 );

  if (isDumpDebug())
    printf("\n----- Output Clock Frequency --------------------------------------\n");
  DSP.GetConstraints( AllPins,  DSP_CONSTR_OUTPUT_CLOCK_FREQUENCY, dmax, dmin);
  CHECK_CLOSE( 0.0e6, dmin, 1.0e-6 );
  CHECK_CLOSE( 25.0e6, dmax, 1.0e-6 );

  if (isDumpDebug())
    printf("\n----- Offset ------------------------------------------------------\n");
  DSP.GetConstraints( AllPins,  DSP_CONSTR_OFFSET, dmax, dmin);
  CHECK_CLOSE( -AWGHR_OFFSET_DAC_LIMIT, dmin, 1.0e-6 );
  CHECK_CLOSE(  AWGHR_OFFSET_DAC_LIMIT, dmax, 1.0e-6 );

  if (isDumpDebug())
    printf("\n----- Points ------------------------------------------------------\n");
  DSP.GetConstraints( AllPins,  DSP_CONSTR_POINTS, umax, umin);
  CHECK_EQUAL( 1, umin );
  CHECK_EQUAL( AWGHR_MEM_SIZE, umax );

  if (isDumpDebug())
    printf("\n----- Range -------------------------------------------------------\n");
  DSP.GetConstraints( AllPins,  DSP_CONSTR_RANGE, dmax, dmin);
  CHECK_CLOSE( -AWGHR_OFFSET_DAC_LIMIT, dmin, 1.0e-6 );
  CHECK_CLOSE(  AWGHR_OFFSET_DAC_LIMIT, dmax, 1.0e-6 );

  if (isDumpDebug())
    printf("\n----- Sample Rate -------------------------------------------------\n");
  DSP.GetConstraints( AllPins,  DSP_CONSTR_SAMPLE_RATE, dmax, dmin);
  CHECK_CLOSE( 0.0, dmin, 1.0e-6 );
  CHECK_CLOSE( AWGHR_MAX_FREQUENCY, dmax, 1.0e-6 );

#if 0
  if (isDumpDebug())
    printf("\n----- Timeout -----------------------------------------------------\n");
  DSP.GetConstraints( AllPins,  DSP_CONSTR_TIMEOUT, dmax, dmin);
  // FIX CHECK_EQUAL(dmin == 0.0);
  //CHECK_EQUAL(dmax == 1.0);
#endif

  if (isDumpDebug())
    printf("\n...Done\n" );
}
#endif


#if 1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INVALID CONSTRAINTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
TEST( AwgHR_InvalidConstraints )
{
  // display test
  //
  if (isDumpDebug())
    printf("\n##### Invalid Constraints #########################################\n");

  // connection
  //
  if (isDumpDebug())
    printf("\n----- Connect Path ------------------------------------------------\n");
  DSP.Connect( AllPins, DSP_TO_COAX2 , DSP_MODE_DIFF);
  if (isDumpDebug())
    printf("\n----- Connect Mode ------------------------------------------------\n");
  DSP.Connect( AllPins, DSP_TO_DUT , DSP_MODE_DIFF_AC);

  // sample clock
  //
  if (isDumpDebug())
    printf("\n----- Clock Source ------------------------------------------------\n");
  DSP.SetClockSource( AllPins, DSP_CLOCK_DUT);
  if (isDumpDebug())
    printf("\n----- Clock Source Syncref ----------------------------------------\n");
  DSP.SetClockSourceSyncRef( AllPins, "banana");
  if (isDumpDebug())
    printf("\n----- Clock Reference ---------------------------------------------\n");
  DSP.SetClockReference( AllPins, DSP_CLOCK_REF_DDS1);

  // offset mode
  //
  if (isDumpDebug())
    printf("\n----- Offset Mode -------------------------------------------------\n");
  DSP.SetOffsetMode( AllPins, DSP_OFFSET_DUT);
  DSP.SetOffsetMode(pinmh2, DSP_OFFSET_GROUND);

  // range constraint
  //
  if (isDumpDebug())
    printf("\n----- Waveform Range ----------------------------------------------\n");
  DSP.DefineWaveform("Wave2",  AllPins);
  DSP.SetRange("Wave2", 25.0);
  DSP.Select("Wave2",  AllPins);
  DSP.Prepare();

  //	gain constraint
  //
  FloatM1D	gain( PosPins.GetNumPins(), 2.5 );

  DSP.SetGain( PosPins, gain, DSP_DIGITAL_GAIN );

  gain = -3.0;
  DSP.SetGain( PosPins, gain, DSP_DIGITAL_GAIN );

  // offset constraint
  //
  //if (isDumpDebug())
  //  printf("\n----- Waveform Offset ---------------------------------------------\n");
  //DSP.DeleteWaveform("Wave1");
  //DSP.DefineWaveform("Wave1",  AllPins);
  //DSP.SetOffset("Wave1", 10.4);
  //DSP.Select("Wave1");
  //DSP.Prepare( AllPins);

  if (isDumpDebug())
    printf("\n----- Connect Trigger ---------------------------------------------\n");
  UnitTestSetupObjects setupObjects("MySyncTable");
  CHECK(setupObjects.Valid());
  // Unsupported trigger type
  DSP.ConnectTrigger( PosPins, DSP_TRIGGER_STEP, "syncref1", DSP_TRIGGER_RISING );
  DSP.ConnectTrigger( PosPins, DSP_TRIGGER_STOP, "syncref1", DSP_TRIGGER_RISING );
  DSP.ConnectTrigger( PosPins, DSP_TRIGGER_NEXT, "syncref1", DSP_TRIGGER_RISING );
  DSP.ConnectTrigger( PosPins, DSP_TRIGGER_LOOP, "syncref1", DSP_TRIGGER_RISING );
  // Unsupported trigger event
  DSP.ConnectTrigger( PosPins, DSP_TRIGGER_START, "syncref1", DSP_TRIGGER_HIGH );
  DSP.ConnectTrigger( PosPins, DSP_TRIGGER_START, "syncref1", DSP_TRIGGER_LOW );
  DSP.ConnectTrigger( PosPins, DSP_TRIGGER_START, "syncref1", DSP_TRIGGER_FALLING );
  DSP.ConnectTrigger( PosPins, DSP_TRIGGER_START, "syncref1", DSP_TRIGGER_ANY_EDGE );

  if (isDumpDebug())
    printf("\n...Done\n" );
}
#endif


#if 1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INVALID CONDITIONS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
TEST( AwgHR_InvalidConditions )
{
  // display test
  //
  if (isDumpDebug())
    printf("\n##### Invalid Conditions ##########################################\n");

  if (isDumpDebug())
    printf("\n----- Get Trigger Event -------------------------------------------\n");
  // Failure in AwgHR_InvalidConditions: Expected 2, ksahakya
  //CHECK_EQUAL( DSP_TRIGGER_RISING, DSP.GetTriggerEvent( AllPins, DSP_TRIGGER_STEP) );

  if (isDumpDebug())
    printf("\n...Done\n" );
}
#endif


#if 1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INVALID TASKS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
TEST( AwgHR_InvalidTasks )
{
  // display test
  //
  if (isDumpDebug())
    printf("\n##### Invalid Tasks ###############################################\n");

  if (isDumpDebug())
    printf("\n----- Connect DUT Trigger -----------------------------------------\n");
  DSP.ConnectDUTTrigger( AllPins, DSP_TRIGGER_START, DSP_TRIGGER_RISING);
  //if (isDumpDebug())
  //  printf("\n----- Connect Internal Trigger ------------------------------------\n");
  //	DSP.ConnectInternalTrigger( AllPins, DSP_TRIGGER_START, 0, 0.0);
  if (isDumpDebug())
    printf("\n----- Load Markers ------------------------------------------------\n");
  UnsignedM2D data;
  DSP.LoadMarkers("wave",  AllPins, DSP_MARKER_1, data);
  if (isDumpDebug())
    printf("\n----- Read Digitizer Trigger Skew ---------------------------------\n");
  UnsignedM1D SimData, SkewData;
  SimData = UTL_VOID;
  DSP.ReadDigitizerTriggerSkew( AllPins, SkewData, SimData); 
  if (isDumpDebug())
    printf("\n----- Set Envelope Trigger Level ----------------------------------\n");
  FloatM threshold (0.0);
  FloatS filterParam (0.0);
  DSPTriggerEventS event = DSP_TRIGGER_RISING;
  BoolS filterTypeFreq (false);
  DSP.SetEnvelopeTriggerLevel( AllPins, threshold, filterParam, event, filterTypeFreq); 

  if (isDumpDebug())
    printf("\n...Done\n" );
}
#endif


#if 1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INVALID PROPERTIES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
TEST( AwgHR_InvalidProperties )
{
  // display test
  //
  if (isDumpDebug())
    printf("\n##### Invalid Properties ##########################################\n");

  if (isDumpDebug())
    printf("\n----- Remote DZ Connect on Negative Pins --------------------------\n");
  DSP.ConnectDZ( NegPins, DSP_DZ_REMOTE );
  CHECK_EQUAL(DSP_DZ_LOCAL, DSP.GetConnectDZMode(NegPins));

  if (isDumpDebug())
    printf("\n----- No Remote DZ Connect in Diff mode ---------------------------\n");
  DSP.Connect  ( PosPins, DSP_TO_DUT , DSP_MODE_DIFF, CONNECT_ADD);
  DSP.ConnectDZ( PosPins, DSP_DZ_REMOTE );
  CHECK_EQUAL(DSP_DZ_LOCAL, DSP.GetConnectDZMode(PosPins));

  if (isDumpDebug())
    printf("\n----- Enable Down Conversion Mode ---------------------------------\n");
  DSP.EnableDownconversionMode( AllPins, 0.0, DSP_Q_NORMAL);

  if (isDumpDebug())
    printf("\n----- Enable Up Conversion Mode -----------------------------------\n");
  DSP.EnableUpconversionMode( AllPins, 0.0, DSP_Q_NORMAL);

  if (isDumpDebug())
    printf("\n----- Disable Down Conversion Mode --------------------------------\n");
  DSP.DisableDownconversionMode( AllPins);

  if (isDumpDebug())
    printf("\n----- Disable Up Conversion Mode ----------------------------------\n");
  DSP.DisableUpconversionMode( AllPins);

  if (isDumpDebug())
    printf("\n----- Define Sequence ---------------------------------------------\n");
  DSP.DefineSequence("Sequence1", AllPins);

  //if (isDumpDebug())
  //  printf("\n----- Generate Internal Triggers ----------------------------------\n");
  //	DSP.GenerateInternalTriggers( AllPins);
  if (isDumpDebug())
    printf("\n----- Get Carrier -------------------------------------------------\n");
  FloatM1D carrier = DSP.GetCarrier( AllPins);
  CHECK(carrier == (double)UTL_VOID_VALUE);
  
  if (isDumpDebug())
    printf("\n----- Get Down Conversion Mode ------------------------------------\n");
  BoolM1D downconv = DSP.GetDownconversionMode( AllPins);
  CHECK(downconv == (int)UTL_VOID_VALUE);

  if (isDumpDebug())
    printf("\n----- Get IF ------------------------------------------------------\n");
  FloatM1D ifreq = DSP.GetIF( AllPins);
  CHECK(ifreq == (double)UTL_VOID_VALUE);

  if (isDumpDebug())
    printf("\n----- Get LO Frequency --------------------------------------------\n");
  FloatM1D lofreq = DSP.GetLOFrequency( AllPins);
  CHECK(lofreq == 0);

  if (isDumpDebug())
    printf("\n----- Get Q Inversion ---------------------------------------------\n");
  DSPQInversionM1D inv = DSP.GetQInversion( AllPins);
  CHECK(inv == (int)UTL_VOID_VALUE);

  if (isDumpDebug())
    printf("\n----- Get Up Conversion Mode --------------------------------------\n");
  BoolM1D upconv = DSP.GetUpconversionMode( AllPins);
  CHECK(upconv == (int)UTL_VOID_VALUE);

  if (isDumpDebug())
    printf("\n----- Read Sequencer Flag -----------------------------------------\n");
  DSP.ReadSequencerFlag( AllPins, DSPSequencerFlagM1D( AllPins.GetNumPins(), DSPSequencerFlagM(DSP_SEQUENCER_FLAG_1)));

  if (isDumpDebug())
    printf("\n----- Set Gain ----------------------------------------------------\n");
  DSP.SetGain( AllPins, 1.0, DSP_ANALOG_GAIN );

  if (isDumpDebug())
    printf("\n----- Get Gain ----------------------------------------------------\n");
  FloatM1D gain = DSP.GetGain( AllPins, DSP_ANALOG_GAIN );
  CHECK(gain == (double)UTL_VOID_VALUE);

  if (isDumpDebug())
    printf("\n----- Set Interpolation Ratio -------------------------------------\n");
  DSP.SetSequencerFlag( AllPins, DSP_SEQUENCER_FLAG_1, BoolM1D( AllPins.GetNumPins(), BoolM(true)));

  if (isDumpDebug())
    printf("\n----- Wait for Sequencer Flag -------------------------------------\n");
  DSP.WaitForSequencerFlag( AllPins, DSP_SEQUENCER_FLAG_1, BoolM1D( AllPins.GetNumPins(), BoolM(true)));

  if (isDumpDebug())
    printf("\n...Done\n" );
}
#endif


#if 0
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DUMP
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
TEST( AwgHR_Dump )
{
  // display test
  //
  if (isDumpDebug())
    printf("\n##### Dump Properties #############################################\n");

  // dump properties
  //
  UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("dsp")->GetPropertyManager()->DumpProperty(cout, UTL_PROPERTY_DUMP_ALL,  AllPins);

  if (isDumpDebug())
    printf("\n...Done\n" );
}

#endif

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TRIGGERS TEST
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
TEST (AwgHR_Triggers)
{
  // display test
  //
  if (isDumpDebug())
    printf("\n##### Connect Triggers ############################################\n");

  UnitTestSetupObjects setupObjects("MySyncTable");
  CHECK(setupObjects.Valid());

  DSP.ConnectTrigger(PosPins, DSP_TRIGGER_START, "syncref1", DSP_TRIGGER_RISING);

  CHECK_EQUAL( CONNECT_ON, DSP.GetTriggerConnectState(PosPins, DSP_TRIGGER_START) );
  CHECK_EQUAL( DSP_TRIGGER_RISING, DSP.GetTriggerEvent(PosPins, DSP_TRIGGER_START) );
  CHECK_EQUAL( DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource(PosPins, DSP_TRIGGER_START) );
  CHECK_EQUAL ( "syncref1", DSP.GetTriggerSyncRef( PosPins, DSP_TRIGGER_START) );

  DSP.DisconnectTrigger( PosPins, DSP_TRIGGER_START);

  CHECK_EQUAL( CONNECT_OFF, DSP.GetTriggerConnectState(PosPins, DSP_TRIGGER_START) );
  CHECK_EQUAL( DSP_TRIGGER_RISING, DSP.GetTriggerEvent(PosPins, DSP_TRIGGER_START) );
  CHECK_EQUAL( DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource(PosPins, DSP_TRIGGER_START) );
  CHECK_EQUAL ( S(""), DSP.GetTriggerSyncRef( PosPins, DSP_TRIGGER_START) );

  if (isDumpDebug())
    printf("\n...Done\n" );
}
