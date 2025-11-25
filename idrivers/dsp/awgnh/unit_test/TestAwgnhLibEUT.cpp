//-------------------------------------------------------------------------------
// TestDighrLib.cpp
//-------------------------------------------------------------------------------
// 2009-03-03 jfulco
//-------------------------------------------------------------------------------

//-------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "fftw/signalGeneration.h"
#include "fftw/dspFunctions.h"

//-------------------------------------------------------------------------------
// SUPPORT
//-------------------------------------------------------------------------------
namespace {
FloatS    S   (double v1)                                  
    { FloatS    v;      v = v1;                                                                                 return v; }
StringS   S   (const char* v1)                              
    { StringS   v;      v = v1;                                                                                 return v; }

FloatM    M   (double v1, double v2)                        
    { FloatM    v;      v[SITE_1] = v1;       v[SITE_2] = v2;                                                   return v; }

BoolM1D     M1D (bool   v1, bool   v2)                        
    { BoolM1D     v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                               return v; }
BoolM1D     M1D (bool   v1, bool   v2, bool v3, bool v4)                        
    { BoolM1D     v(2);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2; v[SITE_1][1] = v3; v[SITE_2][1] = v4;         return v; }

FloatM1D    M1D (double v1, double v2)                        
    { FloatM1D    v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;   
                                             return v; }
FloatM1D    M1D (double v1, double v2, double v3, double v4)  
    { FloatM1D    v(2);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    v[SITE_1][1] = v3;    v[SITE_2][1] = v4;    return v; }

StringM1D   M1D (const char* v1, const char* v2)              
    { StringM1D   v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }
UnsignedM1D M1D (unsigned v1, unsigned v2, unsigned v3, unsigned v4)                    
    { UnsignedM1D v(2);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;  v[SITE_1][1] = v3;    v[SITE_2][1] = v4;      return v; }

template <typename E> EnumS<E>    ES    (E v1)                    { EnumS<E>    v;    v = v1;                                                                     return v; }
template <typename E> EnumM<E>    EM    (E v1, E v2)              { EnumM<E>    v;    v[SITE_1] = v1; v[SITE_2] = v2;                                             return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2)              { EnumM1D<E>  v(1); v[SITE_1][0] = v1; v[SITE_2][0] = v2;                                       return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2, E v3, E v4)  { EnumM1D<E>  v(2); v[SITE_1][0] = v1; v[SITE_2][0] = v2; v[SITE_1][1] = v3; v[SITE_2][1] = v4; return v; }

  PinML Pins12;
  PinML Pins56;
  PinML allPins;
  PinM  Pins12M;
  PinM  Pins56M;


  // dump helper to debug on tester
  bool isDebug() {
    static bool debug = !!::getenv("AWGNH_EUT_DEBUG");
    return debug;
  }

  void DumpDebug1ML(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " PinML " << padding << std::endl;
    }
  }
}
//Note 1
//BOB Currently not supported need to figure out if needed

//-------------------------------------------------------------------------------
// TESTS
//-------------------------------------------------------------------------------

//-------------------------------------------------------------------------------
// PINS
//-------------------------------------------------------------------------------
TEST(Pins)
{
  printf("******************** Pins ********************\n");

  Pins12 = "awgnhBrick1";
  CHECK(Pins12.Valid());

  Pins56 = "awgnhBrick2";
  CHECK(Pins56.Valid());

  allPins = Pins12 +  Pins56; 
  CHECK(allPins.Valid());

  Pins12M = "awgnhBrick1";
  CHECK(Pins12M.Valid());

  Pins56M = "awgnhBrick2";
  CHECK(Pins56M.Valid());
  printf("    DONE\n");
}


//-------------------------------------------------------------------------------
// NoOp
//-------------------------------------------------------------------------------
TEST(NoOp)
{
  
    printf("******************** NoOp *******************\n");

    // SetConfiguration() is no op
    // and GetConfiguration() always returns DSP_CONFIG_DIRECT
    {
	    DSPConfigM1D expectedM1D (allPins.GetNumPins(), DSP_CONFIG_DIRECT);

	    CHECK(DSP.GetConfiguration(allPins) == expectedM1D);

	    DSP.SetConfiguration(allPins, DSP_CONFIG_DIRECT);
	    CHECK(DSP.GetConfiguration(allPins) == expectedM1D);

	    DSP.SetConfiguration(allPins, DSP_CONFIG_NULL);
	    CHECK(DSP.GetConfiguration(allPins) == expectedM1D);
    }

    // SetResolution() is no op
    // and GetResolution() always returns DSP_RESOLUTION_HS
    {
        DSPResolutionM1D expectedM1D (allPins.GetNumPins(), DSP_RESOLUTION_HS);
	
	    CHECK(DSP.GetResolution(allPins) == expectedM1D);

	    DSP.SetResolution(allPins, DSP_RESOLUTION_HS);
	    CHECK(DSP.GetResolution(allPins) == expectedM1D);

	    DSP.SetResolution(allPins, DSP_RESOLUTION_HR);
        CHECK(DSP.GetResolution(allPins) == expectedM1D);
    }

    // SetFunction() is no op
    // and GetFunction() always returns DSP_RESOLUTION_HS
    {
        DSPFunctionM1D expectedM1D (allPins.GetNumPins(), DSP_FUNCTION_AC);
	
        CHECK(DSP.GetFunction(allPins) == expectedM1D);
	  
	    DSP.SetFunction(allPins, DSP_FUNCTION_AC);
	    CHECK(DSP.GetFunction(allPins) == expectedM1D);

	    DSP.SetFunction(allPins, DSP_FUNCTION_DC);
	    CHECK(DSP.GetFunction(allPins) == expectedM1D);
    }

    // SetClockReference() not supported
    // and GetClockReference() always returns DSP_CLOCK_REF_AUTO
    {
        DSPClockRefM1D expectedM1D (allPins.GetNumPins(), DSP_CLOCK_REF_AUTO);
        
	    CHECK(DSP.GetClockReference(allPins) == expectedM1D);

    }

    //Enable and Disable Marker 
    {
	    DSP.EnableMarker(allPins, DSPMarkerS(UTL::DSP_MARKER_ALL));
	    DSP.DisableMarker(allPins, DSPMarkerS(UTL::DSP_MARKER_ALL));
    }
    printf("    DONE\n");  
}

//-------------------------------------------------------------------------------
// INVALID PROPERTIES
//-------------------------------------------------------------------------------
TEST(InvalidProperties)
{
    printf("******************** InvalidProperties ********************\n");
    UnsignedM2D dataM2D, simDataM2D;
    FloatM1D    dataM1D;
    DSP.DefineSineWaveform("Wave", allPins, 0.2, 0.0, 200.0, 0.0, 1000);
    DSP.LoadWaveform("Wave");
    
    DumpDebug1ML("Set Sample Clock Source Sync Ref");
    DSP.SetClockSourceSyncRef(allPins, "sync1");
    DumpDebug1ML("Get Sample Clock Source Sync Ref");
    StringS sref = DSP.GetClockSourceSyncRef(allPins);
    CHECK(sref == "");    
//    DumpDebug1ML("Set Sample Clock Reference Sync Ref");
//    DSP.SetClockReferenceSyncRef(allPins, "sync1");
//    DumpDebug1ML("Get Sample Clock Reference Sync Ref");
//    DSP.GetClockReferenceSyncRef(allPins);

//    DumpDebug1ML("Set Output Clock");
//    FloatM1D clkFreq(allPins.GetNumPins(), FloatM(75e6));
//    DSP.SetOutputClock(allPins, UTL::DSP_CLOCK_MODE_SQUARE, clkFreq);
//    DumpDebug1ML("Get Output Clock Mode");
//    DSP.GetOutputClockMode(allPins);
//    DumpDebug1ML("Get Output Clock Freqency");
//    DSP.GetOutputClockFrequency(allPins);

    DumpDebug1ML("Enable Low Precision Mode");
    DSP.EnableLowPrecisionMode(allPins);
    DumpDebug1ML("Disable Low Precision Mode");
    DSP.DisableLowPrecisionMode(allPins);
    DumpDebug1ML("Get Low Precision Mode");
    BoolM1D lpmod = DSP.GetLowPrecisionMode(allPins);
    CHECK(lpmod == (int)UTL_VOID_VALUE);    
    DumpDebug1ML("Enable Down Conversion Mode");
    FloatM1D carrierFreq(allPins.GetNumPins(), 10e6);
    FloatM1D IF(allPins.GetNumPins(), 10e6);
    DSP.EnableDownconversionMode(allPins, carrierFreq, IF);
    DumpDebug1ML("Disable Down Conversion Mode");
    DSP.DisableDownconversionMode(allPins);
    DumpDebug1ML("Get Down Conversion Mode");
    BoolM1D dcmod = DSP.GetDownconversionMode(allPins);
    CHECK(dcmod == (int)UTL_VOID_VALUE);    
    DumpDebug1ML("Get Decimation Ratio");
    UnsignedM1D drat = DSP.GetDecimationRatio(allPins);
    CHECK(drat == (unsigned)UTL_VOID_VALUE);    
    DumpDebug1ML("Get LOFrequency"); // no LOFrequency for awghsb  LO = carrier - IF and no IF for awghsb
    DSP.GetLOFrequency(allPins);
    DumpDebug1ML("Get IF");
    FloatM1D iffreq = DSP.GetIF(allPins);
    CHECK(iffreq == UTL_VOID_VALUE);    
    DumpDebug1ML("SetInvalidMeasureValue");
    DSP.SetInvalidMeasureValue(allPins, dataM1D);
    DumpDebug1ML("GetInvalidMeasureValue");
    FloatM1D val = DSP.GetInvalidMeasureValue(allPins);
    CHECK(val == UTL_VOID_VALUE);    
    DumpDebug1ML("Generate Triggers");
    DSP.GenerateInternalTriggers(allPins);
    DumpDebug1ML("Read Overrange flags");
    DSP.ReadOverrangeFlag(allPins);
    DumpDebug1ML("Enable Marker");
    DumpDebug1ML("Disable Marker");
    DumpDebug1ML("Set Band Reject Filter");
    DSP.SetBandRejectFilter("Wave", DSP_FILTER_BAND_REJECT);
    DumpDebug1ML("Get Band Reject Filter");
    DSP.GetBandRejectFilter("Wave", allPins);
    DumpDebug1ML("Set Trigger Delay");
    DSP.SetTriggerDelay(allPins, FloatS(1.0));
    DumpDebug1ML("Set Trigger Delay");
    FloatM1D del = DSP.GetTriggerDelay(allPins);
    CHECK(del == UTL_VOID_VALUE);    

    DumpDebug1ML("Get Marker State");
    DSP.GetMarkerState(allPins, DSPMarkerS(UTL::DSP_MARKER_ALL));
    DumpDebug1ML("Read Marker");
    DSP.ReadMarkers("Wave", allPins, DSPMarkerS(UTL::DSP_MARKER_ALL), dataM2D, simDataM2D);

	DSPTriggerEventM1D ev = DSP.GetTriggerEvent(allPins, DSP_TRIGGER_START);
    CHECK(ev == (int)UTL_VOID_VALUE);    
	ev = DSP.GetTriggerEvent(allPins, DSP_TRIGGER_STEP);
    CHECK(ev == (int)UTL_VOID_VALUE);    
	ev = DSP.GetTriggerEvent(allPins, DSP_TRIGGER_STOP);
    CHECK(ev == (int)UTL_VOID_VALUE);    
	ev = DSP.GetTriggerEvent(allPins, DSP_TRIGGER_NEXT);
    CHECK(ev == (int)UTL_VOID_VALUE);    
    ev = DSP.GetTriggerEvent(allPins, DSP_TRIGGER_GATE);
    CHECK(ev == (int)UTL_VOID_VALUE);    

	DSP.ConnectDZ(allPins, UTL::DSP_DZ_LOCAL);
	DSP.ConnectDZ(allPins, UTL::DSP_DZ_REMOTE);
}

//-------------------------------------------------------------------------------
// Init
//-------------------------------------------------------------------------------
TEST(Initialization)
{

    printf("******************** Initialization ********************\n");
    // initialzie pins
    DSP.Initialize(Pins12);
    DSP.Initialize(Pins56);
    
    // disable Extended mode
    CHECK(DSP.GetLowSamplingMode(Pins12) == M1D(false, false));
    CHECK(DSP.GetLowSamplingMode(Pins56) == M1D(false, false));
  
    // clock source
    //CHECK(DSP.GetClockSource(Pins12) == EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL));    
    //CHECK(DSP.GetClockSource(Pins56) == EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL));    
  
    // get trigger connect status
    //Note 1 CHECK(DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_MARKER_1) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
    
    // get upconversion status
    CHECK(DSP.GetUpconversionMode(Pins12) == M1D(false, false));
    CHECK(DSP.GetUpconversionMode(Pins56) == M1D(false, false));

    CHECK(DSP.GetQInversion(Pins12) == EM1D<DSP_Q_INVERSION>(DSP_Q_NORMAL, DSP_Q_NORMAL));
    CHECK(DSP.GetQInversion(Pins56) == EM1D<DSP_Q_INVERSION>(DSP_Q_NORMAL, DSP_Q_NORMAL));
    
    // all sequencer flags are cleared
    //Not supported CHECK(DSP.ReadAllSequencerFlags(awghsb3PML) == M1D((unsigned int)0x0, (unsigned int)0x0));
    
    // connection state

    CHECK(DSP.GetConnectState(allPins, DSP_TO_DUT) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF));
    CHECK(DSP.GetConnectState(allPins, DSP_TO_COAX2) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF));

    // offset mode
    CHECK(DSP.GetOffsetMode(Pins12) == EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_INTERNAL, DSP_OFFSET_INTERNAL));
    CHECK(DSP.GetOffsetMode(Pins56) == EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_INTERNAL, DSP_OFFSET_INTERNAL));
    
    // offset mode
    CHECK(DSP.GetCommonModeOffset(Pins12) == M1D(0.0, 0.0));
    CHECK(DSP.GetCommonModeOffset(Pins56) == M1D(0.0, 0.0));
    
    // sample clock source
    //NOTE 1 CHECK(DSP.GetClockSource(awghsb3PML)== EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL));
    
    // Trigger Connect State
    //NOTE 1 CHECK(DSP.GetTriggerConnectState(awghsb3PML, DSP_TRIGGER_START) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
    //NOTE 1 CHECK(DSP.GetTriggerConnectState(awghsb3PML, DSP_TRIGGER_STEP) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));

    // Gain
    CHECK_CLOSE(FloatM(1.0), DSP.GetGain(allPins, DSP_ANALOG_GAIN),  1e-3);

    // DUTImpedance
    CHECK_CLOSE(FloatM1D(allPins.GetNumPins(), 50.0), DSP.GetDUTImpedance(allPins), 1.0e-6);
    printf("    DONE: Need to look at GetClockSource,GetTriggerConnectState,\n");  

}


//-------------------------------------------------------------------------------
// Properties
//-------------------------------------------------------------------------------
TEST(Properties)
{
    printf("******************** Properties ********************\n");

    // low sampling mode
    DumpDebug1ML("Get\\Enable\\Disable LowSamplingMode");
    CHECK(DSP.GetLowSamplingMode(Pins12) == M1D(false, false));
    DSP.EnableLowSamplingMode(Pins12);
    CHECK(DSP.GetLowSamplingMode(Pins12) == M1D(true, true));
    DSP.DisableLowSamplingMode(Pins12);
    CHECK(DSP.GetLowSamplingMode(Pins12) == M1D(false, false));

    CHECK(DSP.GetLowSamplingMode(Pins56) == M1D(false, false));
    DSP.EnableLowSamplingMode(Pins56);
    CHECK(DSP.GetLowSamplingMode(Pins56) == M1D(true, true));
    DSP.DisableLowSamplingMode(Pins56);
    CHECK(DSP.GetLowSamplingMode(Pins56) == M1D(false, false));

    // dut impedance
    DumpDebug1ML("Set\\Get DUTImpedance");
    DSP.SetDUTImpedance(Pins12, 0.0);
    CHECK_CLOSE(FloatM1D(Pins12.GetNumPins(),  0.0), DSP.GetDUTImpedance(Pins12), 1.0e-6);
    DSP.SetDUTImpedance(Pins12, 50.0);
    CHECK_CLOSE(FloatM1D(Pins12.GetNumPins(), 50.0), DSP.GetDUTImpedance(Pins12), 1.0e-6);

    DSP.SetDUTImpedance(Pins56, 0.0);
    CHECK_CLOSE(FloatM1D(Pins56.GetNumPins(),  0.0), DSP.GetDUTImpedance(Pins56), 1.0e-6);
    DSP.SetDUTImpedance(Pins56, 50.0);
    CHECK_CLOSE(FloatM1D(Pins56.GetNumPins(), 50.0), DSP.GetDUTImpedance(Pins56), 1.0e-6);

    // offset mode
    DumpDebug1ML("Set\\Get OffsetMode");
    CHECK_EQUAL(DSPOffsetModeM1D(Pins12.GetNumPins(), DSP_OFFSET_INTERNAL), DSP.GetOffsetMode(Pins12));
    //    DSP.SetOffsetMode(Pins12, DSP_OFFSET_GROUND);
    //CHECK_EQUAL(DSPOffsetModeM1D(Pins12.GetNumPins(), DSP_OFFSET_GROUND), DSP.GetOffsetMode(Pins12));
    
    // offset
    DumpDebug1ML("Set\\Get Offset");
    DSP.SetDUTImpedance(allPins, 0);
 
    CHECK(DSP.GetCommonModeOffset(Pins12) == M1D(0.0, 0.0));
    CHECK(DSP.GetCommonModeOffset(Pins56) == M1D(0.0, 0.0));


    DSP.SetCommonModeOffset(Pins12, 0.02);
    DSP.SetCommonModeOffset(Pins56, 0.02);
    FloatM1D offset=DSP.GetCommonModeOffset(Pins12);
    //offset.Print();

    /*BOB Need to figure out why we get "Failure in Properties" error message when we execute this
    CHECK(DSP.GetCommonModeOffset(Pins12) == M1D(0.02, 0.02));
    */
    //Do this temporarily
    //CHECK(offset == M1D(0.02, 0.02));

    DSP.SetCommonModeOffset(allPins, 0.0);
    CHECK(DSP.GetCommonModeOffset(Pins12) == M1D(0.0, 0.0));
    CHECK(DSP.GetCommonModeOffset(Pins56) == M1D(0.0, 0.0));

    // timeout
    DumpDebug1ML("Set\\Get Timeout");
    DSP.SetTimeout(2.2);
    CHECK(DSP.GetTimeout() == S(2.2));
    DSP.SetTimeout(1.0);
    CHECK(DSP.GetTimeout() == S(1.0));

    // upconversion - Enable/Disable
    DumpDebug1ML("Enable\\Disable\\Get Upconvert");

    CHECK(DSP.GetUpconversionMode(allPins) == M1D(false, false, false, false));

    CHECK(DSP.GetQInversion(allPins) == EM1D<DSP_Q_INVERSION>(DSP_Q_NORMAL, DSP_Q_NORMAL, DSP_Q_NORMAL, DSP_Q_NORMAL));

    CHECK(DSP.GetCarrier(allPins) == M1D(0.0, 0.0, 0.0, 0.0));

    DSP.EnableUpconversionMode(Pins12, 50e6, DSP_Q_INVERTED);

    CHECK(DSP.GetUpconversionMode(Pins12) == M1D(true, true));
    CHECK(DSP.GetUpconversionMode(Pins56) == M1D(false, false));

    CHECK(DSP.GetCarrier(Pins12) == M1D(50e6, 50e6));
    CHECK(DSP.GetCarrier(Pins56) == M1D(0.0, 0.0));

    CHECK(DSP.GetQInversion(Pins12) == EM1D<DSP_Q_INVERSION>(DSP_Q_INVERTED, DSP_Q_INVERTED));
    CHECK(DSP.GetQInversion(Pins56) == EM1D<DSP_Q_INVERSION>(DSP_Q_NORMAL, DSP_Q_NORMAL));

    DSP.EnableUpconversionMode(Pins56, 55e6,DSP_POS_UPPER_SIDEBAND);
    CHECK(DSP.GetUpconversionMode(allPins) == M1D(true, true, true, true));
    CHECK(DSP.GetCarrier(allPins) == M1D(50e6, 50e6, 55e6, 55e6));
    CHECK(DSP.GetQInversion(allPins) == EM1D<DSP_Q_INVERSION>(DSP_Q_INVERTED, DSP_Q_INVERTED,DSP_POS_UPPER_SIDEBAND, DSP_POS_UPPER_SIDEBAND ));


    DSP.EnableUpconversionMode(allPins, 55e6,DSP_POS_LOWER_SIDEBAND );
    CHECK(DSP.GetQInversion(allPins) == EM1D<DSP_Q_INVERSION>(DSP_POS_LOWER_SIDEBAND,DSP_POS_LOWER_SIDEBAND,DSP_POS_LOWER_SIDEBAND,DSP_POS_LOWER_SIDEBAND));
    DSP.EnableUpconversionMode(allPins, 55e6,DSP_NEG_UPPER_SIDEBAND );
    CHECK(DSP.GetQInversion(allPins) == EM1D<DSP_Q_INVERSION>(DSP_NEG_UPPER_SIDEBAND,DSP_NEG_UPPER_SIDEBAND,DSP_NEG_UPPER_SIDEBAND,DSP_NEG_UPPER_SIDEBAND));
    DSP.EnableUpconversionMode(allPins, 55e6,DSP_NEG_LOWER_SIDEBAND );
    CHECK(DSP.GetQInversion(allPins) == EM1D<DSP_Q_INVERSION>(DSP_NEG_LOWER_SIDEBAND,DSP_NEG_LOWER_SIDEBAND,DSP_NEG_LOWER_SIDEBAND,DSP_NEG_LOWER_SIDEBAND));


    DumpDebug1ML("Enable\\Disable\\Get Interpolation");

    CHECK(DSP.GetInterpolationMode(allPins) == M1D(false, false,false,false));
    CHECK(DSP.GetInterpolationRatio(allPins) == M1D((unsigned int)1, (unsigned int)1, (unsigned int)1, (unsigned int)1));

    DSP.EnableInterpolationMode(Pins12);
    CHECK(DSP.GetInterpolationMode(allPins) == M1D(true, true, false, false));

    DSP.EnableInterpolationMode(Pins56);
    CHECK(DSP.GetInterpolationMode(allPins) == M1D(true, true, true, true));

    DSP.DisableInterpolationMode(allPins);
    CHECK(DSP.GetInterpolationMode(allPins) == M1D(false, false,false,false));

    DumpDebug1ML("Set\\Get Gain");
    CHECK(DSP.GetGain(allPins, DSP_ANALOG_GAIN) == M1D(1.0, 1.0, 1.0, 1.0));
    CHECK(DSP.GetGain(allPins, DSP_DIGITAL_GAIN) == M1D(0.0, 0.0, 0.0, 0.0));

    DSP.SetGain(Pins12, 0.5, DSP_ANALOG_GAIN);
    DSP.SetGain(Pins56, 0.75, DSP_ANALOG_GAIN);
    CHECK(DSP.GetGain(allPins, DSP_ANALOG_GAIN) == M1D(0.5, 0.5, 0.75, 0.75));
  
    DSP.SetGain(Pins12, -0.5, DSP_DIGITAL_GAIN);
    DSP.SetGain(Pins56, -0.75, DSP_DIGITAL_GAIN);
    CHECK(DSP.GetGain(allPins, DSP_DIGITAL_GAIN) == M1D(-0.5, -0.5, -0.75, -0.75));


    //Following assumes 
    //      DUTImpedance = 0 
    //      Range =MAX_AWG_VOLTAGE (660mv) Set during driver initialization
    //      MIN_AWG_VOLTAGE = 180mv
    //
    //Analog_gain = MIN_VOLTAGE/Range
    //IF Gain < Analog_gain
    //   Digital_Gain = Gain/Analog_gain
    DSP.SetGain(Pins12, .1, DSP_AUTO_GAIN);
    CHECK_CLOSE(FloatM1D(Pins12.GetNumPins(),  0.27272727), DSP.GetGain(Pins12,DSP_ANALOG_GAIN), 1.0e-6);
    CHECK_CLOSE(FloatM1D(Pins12.GetNumPins(),  0.36666666), DSP.GetGain(Pins12,DSP_DIGITAL_GAIN), 1.0e-6);

    DSP.SetGain(allPins, 1, DSP_ANALOG_GAIN); //Restore to original value
    DSP.SetGain(allPins, 0, DSP_DIGITAL_GAIN);

    // connect path and mode
    printf("----Connect\\Disconnect\n");
    CHECK(DSP.GetConnectState(allPins, DSP_TO_DUT) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF));

    DSP.Connect(Pins12, DSP_TO_DUT, DSP_MODE_SE);
    CHECK(DSP.GetConnectMode(Pins12, DSP_TO_DUT) == EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE));
    CHECK_EQUAL( EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(allPins, DSP_TO_DUT) );

    DSP.Connect(Pins56, DSP_TO_DUT, DSP_MODE_SE);
    CHECK(DSP.GetConnectMode(Pins56, DSP_TO_DUT) == EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE));
    CHECK_EQUAL( EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(allPins, DSP_TO_DUT) );

    DSP.Disconnect(allPins, DSP_TO_DUT);
    CHECK(DSP.GetConnectState(allPins, DSP_TO_DUT) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF));

    DSP.Connect(Pins12, DSP_TO_COAX2, DSP_MODE_SE); //Connects AWG to Source Modulation
    CHECK(DSP.GetConnectMode(Pins12, DSP_TO_COAX2) == EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE));
    CHECK_EQUAL( EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(allPins, DSP_TO_COAX2) );

    DSP.Connect(Pins56, DSP_TO_COAX2, DSP_MODE_SE);
    CHECK(DSP.GetConnectMode(Pins56, DSP_TO_COAX2) == EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE));
    CHECK_EQUAL( EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON, CONNECT_ON, CONNECT_ON), DSP.GetConnectState(allPins, DSP_TO_COAX2) );

    DSP.Disconnect(allPins, DSP_TO_COAX2);
    CHECK(DSP.GetConnectState(allPins, DSP_TO_COAX2) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF));
    CHECK_EQUAL(EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF, CONNECT_OFF, CONNECT_OFF), DSP.GetConnectState(allPins, DSP_TO_DUT) );

}


//-------------------------------------------------------------------------------
// INVALID CONDITIONS
//-------------------------------------------------------------------------------
TEST(InvalidConditions)
{
    printf("******************** InvalidConditions ********************\n");
    printf("--- ConnectTrigger\n");
    DSP.ConnectTrigger(allPins, DSP_TRIGGER_START, "NonExistingSyncRef");

    printf("--- SetSequencerJump\n");
    StringM1D label = M1D("NonExistingLabel", "NonExistingLabel");
    DSP.SetSequencerJump(allPins, label);
}


TEST(Waveforms)
{

  printf("******************** Waveforms ********************\n");
  DSP.Initialize(allPins);
  DSP.SetDUTImpedance(allPins,0);
  DSP.DeleteAllWaveforms();

  printf("   Connect\n");
  DSP.Connect(allPins, DSP_TO_DUT, DSP_MODE_SE);

  FloatM1D dcLevel(allPins.GetNumPins(), 1.0);
  //BOB API not implemented. see spr 149082  DSP.SetStaticDCOutput(allPins, dcLevel);


  printf("   Define\n");

  DSP.DefineWaveform("arb12", Pins12);
  DSP.DefineWaveform("arb56", Pins56);

  printf("   SetSampleRate\n");
  DSP.SetSampleRate("arb12", 100e6);
  DSP.SetSampleRate("arb56", 150e6);

  printf("   SetRange\n");
  DSP.SetRange("arb12", 0.2);
  DSP.SetRange("arb56", 0.25);

  printf("   SetLoopCount\n");
  DSP.SetLoopCount("arb12", 10);
  DSP.SetLoopCount("arb56", 15);

  // create arbitrary waveform
  FloatM1D arbData12(800, 0.2);
  FloatM1D arbData56(800, 0.25);

  printf("   LoadWaveform\n");
  DSP.LoadWaveform("arb12", arbData12);
  DSP.LoadWaveform("arb56", arbData56);

  printf("   Check GetPoints\n");
  CHECK(DSP.GetPoints("arb12") == M(800, 800));
  CHECK(DSP.GetPoints("arb56") == M(800, 800));

  // verify waveform creations
  printf("   GetWaveformType\n");
  CHECK(DSP.GetWaveformType("arb12") == DSP_WAVEFORM_REAL);
  CHECK(DSP.GetWaveformType("arb56") == DSP_WAVEFORM_REAL);

  printf("   GetWaveformNames\n");
  CHECK(DSP.GetWaveformNames(Pins12M) == S("arb12"));
  CHECK(DSP.GetWaveformNames(Pins56M) == S("arb56"));

  printf("   Check GetSampleRate\n");
  CHECK(DSP.GetSampleRate("arb12", Pins12) == UTL_VOID);
  CHECK(DSP.GetSampleRate("arb56", Pins56) == UTL_VOID);

  printf("   Check GetRange\n");
  CHECK(DSP.GetRange("arb12", Pins12) == UTL_VOID);
  CHECK(DSP.GetRange("arb56", Pins56) == UTL_VOID);

  printf("   Check GetFilter\n");
  CHECK(DSP.GetFilter("arb12", Pins12) == UTL_VOID);
  CHECK(DSP.GetFilter("arb56", Pins56) == UTL_VOID);

  printf("   Check GetFilterFrequency\n");
  CHECK(DSP.GetFilterFrequency("arb12", Pins12) == UTL_VOID);
  CHECK(DSP.GetFilterFrequency("arb56", Pins56) == UTL_VOID);

  printf("   SetFilter\n");
  DSP.SetFilter("arb12", DSP_FILTER_BYPASS, 0.0);                

  printf("   Select\n");
  DSP.Select("arb12", Pins12, 100, 200);
  DSP.Select("arb56", Pins56, 150, 250);

  printf("   EnableLowSamplingMode\n");
  DSP.EnableLowSamplingMode(allPins);

  printf("   Prepare\n");
  DSP.Prepare();

  printf("   Check GetSampleRate\n");
  CHECK(DSP.GetSampleRate("arb12", Pins12) == M1D(100e6, 100e6));
  CHECK(DSP.GetSampleRate("arb56", Pins56) == M1D(150e6, 150e6));

  printf("   Check GetRange\n");
  CHECK(DSP.GetRange("awg12", Pins12) == UTL_VOID);
  CHECK_EQUAL( M1D(0.2, 0.2), DSP.GetRange("arb12", Pins12) );
  CHECK(DSP.GetRange("arb56", Pins56) == M1D(0.25, 0.25));

  printf("   DeleteWaveform\n");
  DSP.DeleteWaveform("arb12");
  DSP.DeleteWaveform("arb56");
  DSP.DeleteAllWaveforms();

  // waveforms have been deleted, so 
  //  stmts should log as errors in the log file
  printf("   Select - Should cause warning\n");
  DSP.Select("arb12", allPins, 100, 200);
  printf("   DONE \n");

}



TEST(SampleRates_And_Interpolation_Ratio_And_LowSampling_Mode)
{
    printf("****** SampleRates_And_Interpolation_Ratio_And_LowSampling_Mode ******\n");
    PinML awgPinML = Pins12;

    DSP.Initialize(awgPinML);

    // test data structure
    struct TEST
    {
        double            start;
        double            stop;
        signed int              numPoints;
        double            sampleRate;
	    bool              interpolationMode;
	    bool              lowSamplingMode;
	    signed int              expectedVal;
        const char*       description;
    }

    //            start   stop                          Interpolation     Low          expected
    //            level   level  Points   sampleRate       mode       Sampling Mode      value   description
    //			                                       
    test[] = {
	       {   -0.1,   0.1,   1000,     200e6,         true,           true,           1,   "Extended Interpolation Sine -0.1V to 0.1V     200e6"   },  
	       {   -0.1,   0.1,   1000,     100e6,         true,           true,           1,   "Extended Interpolation Sine -0.1V to 0.1V     100e6"   },  
	       {   -0.1,   0.1,   1000,      10e6,         true,           true,          10,   "Extended Interpolation Sine -0.1V to 0.1V      10e6"   },  
	       {   -0.1,   0.1,   1000,       1e6,         true,           true,         100,   "Extended Interpolation Sine -0.1V to 0.1V       1e6"   },  
	       {   -0.1,   0.1,   1000,       1e5,         true,           true,        1000,   "Extended Interpolation Sine -0.1V to 0.1V       1e5"   },  
//	       {   -0.1,   0.1,   1000,       1e4,         true,           true,        1000,   "Extended Interpolation Sine -0.1V to 0.1V 1e4 -> error expected"   },  // Error condition
	       {   -0.1,   0.1,   1000,     200.000e6,     false,         false,           1,   "Regular Interpolation Sine -0.1V to 0.1V  200.000e6"   },   
	       {   -0.1,   0.1,   1000,     125.000e6,     false,         false,           1,   "Regular Interpolation Sine -0.1V to 0.1V  125.000e6"   },   
	       {   -0.1,   0.1,   1000,      62.500e6,     false,         false,           2,   "Regular Interpolation Sine -0.1V to 0.1V   62.500e6"   },   
	       {   -0.1,   0.1,   1000,      31.250e6,     false,         false,           4,   "Regular Interpolation Sine -0.1V to 0.1V   31.250e6"   },   
	       {   -0.1,   0.1,   1000,      15.259e3,     false,         false,        8192,   "Regular Interpolation Sine -0.1V to 0.1V   15.259e6"   },   
	       {   -0.1,   0.1,   1000,     200.000e6,      true,         false,           1,   "Extended Interpolation Sine -0.1V to 0.1V 200.000e6"   },   
	       {   -0.1,   0.1,   1000,     125.000e6,      true,         false,           1,   "Extended Interpolation Sine -0.1V to 0.1V 125.000e6"   },   
	       {   -0.1,   0.1,   1000,      62.500e6,      true,         false,           2,   "Extended Interpolation Sine -0.1V to 0.1V  62.500e6"   },   
	       {   -0.1,   0.1,   1000,       5.000e6,      true,         false,          32,   "Extended Interpolation Sine -0.1V to 0.1V   5.000e6"   },   
	       {   -0.1,   0.1,   1000,       2.441e5,      true,         false,         512,   "Extended Interpolation Sine -0.1V to 0.1V   2.441e5"   },   
	       {   -0.1,   0.1,   1000,         200e6,     false,          true,           1,   "Low Sampling Mode      Sine -0.1V to 0.1V     200e6"   },   
	       {   -0.1,   0.1,   1000,         100e6,     false,          true,           1,   "Low Sampling Mode      Sine -0.1V to 0.1V     100e6"   },   
	       {   -0.1,   0.1,   1000,          10e6,     false,          true,          10,   "Low Sampling Mode      Sine -0.1V to 0.1V      10e6"   },   
	       {   -0.1,   0.1,   1000,           1e6,     false,          true,         100,   "Low Sampling Mode      Sine -0.1V to 0.1V       1e6"   },   
	       {   -0.1,   0.1,   1000,           1e5,     false,          true,        1000,   "Low Sampling Mode      Sine -0.1V to 0.1V       1e5"   },   
//	       {   -0.1,   0.1,   1000,           1e4,     false,          true,        1000,   "Low Sampling Mode      Sine -0.1V to 0.1V 1e4 -> error expected"   },   
             };

    short tests = sizeof(test) / sizeof(TEST);
    FloatM1D WaveData = MATH.SineBin(8192, 0.25, 1);

	cout << "============== Dymanic Interpolation Ratios ====================" << endl;
    // loop tests
    for (short i = 0; i < tests ; i++)
    {
	    cout << "================================================================" << endl;
	    cout << "===  " << test[i].description << " ======="  << endl;
	    test[i].lowSamplingMode   ? DSP.EnableLowSamplingMode(awgPinML)   : DSP.DisableLowSamplingMode(awgPinML);
	    test[i].interpolationMode ? DSP.EnableInterpolationMode(awgPinML) : DSP.DisableInterpolationMode(awgPinML);

        DSP.DefineWaveform  ("MyWaveform", awgPinML);
        DSP.SetLoopCount    ("MyWaveform", 0);
        DSP.SetRange        ("MyWaveform", 0.25);
        DSP.SetFilter       ("MyWaveform", DSP_FILTER_BYPASS, 0.0);
	    DSP.SetSampleRate   ("MyWaveform", test[i].sampleRate);
        DSP.LoadWaveform    ("MyWaveform", WaveData, true);
	    DSP.SetOffsetMode   (awgPinML, DSP_OFFSET_INTERNAL);
        DSP.Connect         (awgPinML, DSP_TO_DUT, DSP_MODE_SE);
        DSP.Select          ("MyWaveform", awgPinML);
        DSP.Prepare         ();

	    CHECK_EQUAL( UnsignedM1D(awgPinML.GetNumPins(), test[i].expectedVal), DSP.GetInterpolationRatio(awgPinML) );

	    DSP.DeleteAllWaveforms();
    }

#ifdef TEST_FIXED_INTERPOLATION_RATIOS
    // loop tests
	cout << "============== Fixed Interpolation Ratios ======================" << endl;
    for (short i = 0; i < tests ; i++)
    {
	    // if lowSamplingMode enabled, skip this test where SetInterpolationRatio() is used to explicitly set the ratio
	    if ((test[i].lowSamplingMode) && (! test[i].interpolationMode)) continue;

	    cout << "================================================================" << endl;
	    cout << "===  " << test[i].description << " ======="  << endl;
	    test[i].lowSamplingMode   ? DSP.EnableLowSamplingMode(awgPinML)   : DSP.DisableLowSamplingMode(awgPinML);
	    test[i].interpolationMode ? DSP.EnableInterpolationMode(awgPinML) : DSP.DisableInterpolationMode(awgPinML);

        DSP.DefineWaveform          ("MyWaveform", awgPinML);
	    DSP.SetInterpolationRatio   ("MyWaveform", 2);
        DSP.SetLoopCount            ("MyWaveform", 0);
        DSP.SetRange                ("MyWaveform", 0.25);
        DSP.SetFilter               ("MyWaveform", DSP_FILTER_BYPASS, 0.0);
	    DSP.SetSampleRate           ("MyWaveform", test[i].sampleRate);
        DSP.LoadWaveform            ("MyWaveform", WaveData, true);
	    DSP.SetOffsetMode           (awgPinML, DSP_OFFSET_INTERNAL);
        DSP.Connect                 (awgPinML, DSP_TO_DUT, DSP_MODE_SE);
        DSP.Select   ("MyWaveform", awgPinML);
        DSP.Prepare  ();

	    CHECK_EQUAL( UnsignedM1D(awgPinML.GetNumPins(), 2), DSP.GetInterpolationRatio(awgPinML) );

	    DSP.DeleteAllWaveforms();
    }
#endif
}


TEST(LoadWaveform)
{
  printf("******************** LoadWaveform ********************\n");
  DSP.Initialize(Pins12);
  DSP.DefineWaveform("Wave1", Pins12);
  DSP.SetPoints("Wave1", 800);
  DSP.SetSampleRate("Wave1", 400e6);
  FloatM1D arbData( 800, FloatM(0.5) );
  
  printf(" --- LoadWaveform()  ---\n");
  DSP.LoadWaveform("Wave1", arbData);
  
  printf(" --- LoadNormalizedWaveform()  ---\n");
  DSP.LoadNormalizedWaveform("Wave1", arbData, false);
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTRAINTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Constraints)
{
  printf("******************** Constraints ********************\n");
  // variables
  FloatS1D dmin, dmax;
  UnsignedS1D umin, umax;

  printf("  Range : Single Ended 50 ohms\n");
  DSP.Connect(Pins12, DSP_TO_DUT, DSP_MODE_SE);
  DSP.GetConstraints(Pins12,  DSP_CONSTR_RANGE, dmax, dmin);
  CHECK_CLOSE(0.09, dmin, 1.0e-6);
  CHECK_CLOSE(0.33, dmax, 1.0e-6);
  
  printf("  Range : Single Ended 0 ohms\n");
  DSP.SetDUTImpedance(Pins12, 0.0);
  DSP.GetConstraints(Pins12,  DSP_CONSTR_RANGE, dmax, dmin);
  CHECK_CLOSE(0.18,  dmin, 1.0e-6);
  CHECK_CLOSE(0.66,  dmax, 1.0e-6);

  printf("  Offset 0 ohms\n");
  DSP.SetDUTImpedance(Pins12, 0.0);
  DSP.GetConstraints(Pins12,  DSP_CONSTR_OFFSET, dmax, dmin);
  CHECK(dmin == -0.126);
  CHECK(dmax ==  0.126);
  
  printf("  Offset 50 ohms\n");
  DSP.SetDUTImpedance(Pins12, 50);
  DSP.GetConstraints(Pins12,  DSP_CONSTR_OFFSET, dmax, dmin);
  CHECK(dmin == -0.063);
  CHECK(dmax ==  0.063);

  printf("  Points \n");
  DSP.GetConstraints(Pins12,  DSP_CONSTR_POINTS, umax, umin);
  CHECK(umin == 1);
  CHECK(umax == 32768000);

  printf("  Sample Rate \n");
  DSP.GetConstraints(Pins12,  DSP_CONSTR_SAMPLE_RATE, dmax, dmin);
  CHECK_CLOSE(762.939, dmin, 1.0e-3);
  CHECK(dmax == 200e6);
}

//-------------------------------------------------------------------------------
// INVALID CONSTRAINTS
//-------------------------------------------------------------------------------
TEST(InvalidConstraints)
{
  printf("******************** InvalidConstraints ********************\n");
  // connection
  printf(" --- Connect Path DSP_TO_COAX1 ---\n");
  DSP.Connect(Pins12, DSP_TO_COAX1 , DSP_MODE_SE);

  printf(" --- Connect Path DSP_TO_COAX3 ---\n");
  DSP.Connect(Pins12, DSP_TO_COAX3 , DSP_MODE_SE);

  printf(" --- Connect Mode DSP_MODE_DIFF_AC ---\n");
  DSP.Connect(Pins12, DSP_TO_DUT , DSP_MODE_DIFF_AC);

  printf(" --- Connect Mode DSP_MODE_DIFF ---\n");
  DSP.Connect(Pins12, DSP_TO_DUT , DSP_MODE_DIFF);

  // sample clock
  printf(" --- Clock Source DSP_CLOCK_DUT ---\n");
  DSP.SetClockSource(Pins12, DSP_CLOCK_DUT);
  
  printf(" --- Clock Source Syncref ---\n");
  DSP.SetClockSourceSyncRef(Pins12, "banana");

  // offset mode
  printf(" --- Offset Mode DSP_OFFSET_DUT ---\n");
  DSP.SetOffsetMode(Pins12, DSP_OFFSET_DUT);

  // range constraint
  printf(" --- Waveform Range ---\n");
  DSP.DefineWaveform("Wave2", Pins12);
  DSP.SetRange("Wave2", 25.0);
  DSP.Select("Wave2", Pins12);
  DSP.Prepare();

  // offset constraint
  printf(" --- Waveform Offset ---\n");
  DSP.SetOffsetMode(Pins12, DSP_OFFSET_INTERNAL);
  DSP.SetCommonModeOffset(Pins12, 10.4);
  DSP.Select("Wave2", Pins12);
  DSP.Prepare();

  DSP.SetDUTImpedance(Pins12, 0);
  DSP.SetCommonModeOffset(Pins12, 10.4);
  DSP.SetDUTImpedance(Pins12, 50);
  
  printf(" --- Static Output ---\n");
  DSP.Connect(Pins12, DSP_TO_DUT, DSP_MODE_SE);
  DSP.SetCommonModeOffset(Pins12, 0);
  DSP.SetDUTImpedance(Pins12, 0);
  DSP.SetStaticDCOutput(Pins12, 10.1);

  DSP.SetDUTImpedance(Pins12, 50);
  DSP.SetStaticDCOutput(Pins12, 5.1);

  DSP.Connect(Pins12, DSP_TO_DUT, DSP_MODE_SE);
  DSP.SetStaticDCOutput(Pins12, 2.6);

  DSP.SetDUTImpedance(Pins12, 0);
  DSP.SetStaticDCOutput(Pins12, 5.1);

  DSP.SetDUTImpedance(Pins12, 50);
  DSP.Disconnect(Pins12, DSP_TO_DUT);  

  printf(" --- Gain ---\n");
  DSP.Connect(Pins12, DSP_TO_DUT, DSP_MODE_SE);
  DSP.SetDUTImpedance(Pins12, 0);
  DSP.SetGain(Pins12, 1.1, DSP_ANALOG_GAIN);

  DSP.SetDUTImpedance(Pins12, 50);
  DSP.SetGain(Pins12, 1.1, DSP_ANALOG_GAIN);

  DSP.Connect(Pins12, DSP_TO_DUT, DSP_MODE_SE);
  DSP.SetGain(Pins12, 1.1, DSP_ANALOG_GAIN);

  DSP.SetDUTImpedance(Pins12, 0);
  DSP.SetGain(Pins12, 1.1, DSP_ANALOG_GAIN);

  DSP.SetGain(Pins12, 1.1, DSP_DIGITAL_GAIN);
  DSP.SetGain(Pins12, 1.1);
  DSP.Disconnect(Pins12, DSP_TO_DUT);  
}



//-------------------------------------------------------------------------------
// INVALID TASKS
//-------------------------------------------------------------------------------
TEST(InvalidTasks)
{
  printf("******************** Invalid Tasks ********************\n");

  printf("  SetSequencerFlag \n");
  DSP.SetSequencerFlag(Pins12, DSP_SEQUENCER_FLAG_1, BoolM1D(Pins12.GetNumPins(), BoolM(true)));
  DSP.SetSequencerFlag(Pins12, DSP_SEQUENCER_FLAG_2, BoolM1D(Pins12.GetNumPins(), BoolM(true)));

  printf("  Read Sequencer Flag \n");
  DSP.ReadSequencerFlag(Pins12, DSPSequencerFlagM1D(Pins12.GetNumPins(), DSPSequencerFlagM(DSP_SEQUENCER_FLAG_1)));

  printf("  Read Sequencer Flag \n");
  DSP.ReadAllSequencerFlags(Pins12);

  printf("  Wait for Sequencer Flag \n");
  DSP.WaitForSequencerFlag(Pins12, DSP_SEQUENCER_FLAG_1, BoolM1D(Pins12.GetNumPins(), BoolM(true)));

  printf("  SetSequencerFlag \n");
  DSPSequencerFlagS dspFlag(DSP_SEQUENCER_FLAG_1);
  BoolM1D           dspFlagVal(true);
  DSP.SetSequencerFlag(Pins12, dspFlag, dspFlagVal);


  printf("  Connect DUT Trigger \n");
  DSP.ConnectDUTTrigger(Pins12, DSP_TRIGGER_START, DSP_TRIGGER_RISING);

  printf("  Connect Internal Trigger \n");
  DSP.ConnectTrigger(Pins12, DSP_TRIGGER_START, 0, 0.0);

  printf("  Load Markers \n");
  UnsignedM2D data;
  DSP.LoadMarkers("wave", Pins12, DSP_MARKER_1, data);

  printf("  Clock Reference \n");
  DSP.SetClockReference(Pins12, DSP_CLOCK_REF_DDS1);

  printf("  Connect DSP_TO_COAX1\n");
  DSP.Connect(Pins12, DSP_TO_COAX1, DSP_MODE_SE);
  CHECK(DSP.GetConnectState(Pins12, DSP_TO_COAX1) == (int)UTL_VOID_VALUE);
  CHECK(DSP.GetConnectMode(Pins12, DSP_TO_COAX1) == (int)UTL_VOID_VALUE);
  
  printf("  Disconnect \n");
  DSP.Disconnect(Pins12, DSP_TO_COAX1);
  CHECK(DSP.GetConnectState(Pins12, DSP_TO_COAX1) == (int)UTL_VOID_VALUE);
  
//  printf("  Connect DSP_TO_COAX2\n");
//  DSP.Connect(Pins12, DSP_TO_COAX2, DSP_MODE_SE);
//  CHECK(DSP.GetConnectState(Pins12, DSP_TO_COAX2) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
//  CHECK(DSP.GetConnectMode(Pins12, DSP_TO_COAX2) == EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE));
  
//  printf("  Disconnect \n");
//  DSP.Disconnect(Pins12, DSP_TO_COAX2);
//  CHECK(DSP.GetConnectState(Pins12, DSP_TO_COAX2) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
  
  printf("  Connect DSP_TO_COAX3\n");
  DSP.Connect(Pins12, DSP_TO_COAX3, DSP_MODE_SE);
  CHECK(DSP.GetConnectState(Pins12, DSP_TO_COAX3) == (int)UTL_VOID_VALUE);
  CHECK(DSP.GetConnectMode(Pins12, DSP_TO_COAX3) == (int)UTL_VOID_VALUE);
  
  printf("  Disconnect \n");
  DSP.Disconnect(Pins12, DSP_TO_COAX3);
  CHECK(DSP.GetConnectState(Pins12, DSP_TO_COAX3) == (int)UTL_VOID_VALUE);
}

TEST (Markers)
{
    printf("******************** Markers ********************\n");

    DSP.Initialize(allPins);  
    DSP.SetDUTImpedance(allPins,0); //Sets impedance to infinite
    // awgnh waveform
    DSP.DefineWaveform("SourceWave", allPins);
    DSP.Connect(allPins, DSP_TO_DUT, DSP_MODE_SE);
    DSP.SetSampleRate("SourceWave", 100e6);
    FloatM1D arbData(800);
    DSP.LoadWaveform("SourceWave",arbData);
    DSP.SetRange("SourceWave", .66);
    DSP.SetLoopCount("SourceWave", 0);
    DSP.SetOffsetMode(allPins, DSP_OFFSET_INTERNAL);
    
    UnsignedM2D markerData(allPins.GetNumPins(), 10);
    
    DSP.LoadMarkers("SourceWave", allPins, DSP_MARKER_1, markerData);  

    DumpDebug1ML("Get Marker State");
    //Test MARKER_1
    CHECK(DSP.GetMarkerState(allPins, DSP_MARKER_1) == M1D(true, true, true, true));
    CHECK(DSP.GetMarkerState(allPins, DSP_MARKER_2) == M1D(false, false, false, false));

    DSP.DisableMarker(Pins12,DSP_MARKER_1);
    CHECK(DSP.GetMarkerState(allPins, DSP_MARKER_1) == M1D(false, false, true, true));
    DSP.DisableMarker(Pins56,DSP_MARKER_1);
    CHECK(DSP.GetMarkerState(allPins, DSP_MARKER_1) == M1D(false, false, false, false));

    DSP.EnableMarker(allPins,DSP_MARKER_1);
    CHECK(DSP.GetMarkerState(allPins, DSP_MARKER_1) == M1D(true, true, true, true));

    CHECK(DSP.GetMarkerState(allPins, DSP_MARKER_2) == M1D(false, false, false, false));

    //Test MARKER_2
    DSP.LoadMarkers("SourceWave", allPins, DSP_MARKER_2, markerData); 
    CHECK(DSP.GetMarkerState(allPins, DSP_MARKER_2) == M1D(true, true, true, true));

    DSP.DisableMarker(Pins12,DSP_MARKER_2);
    CHECK(DSP.GetMarkerState(allPins, DSP_MARKER_2) == M1D(false, false, true, true));
    DSP.DisableMarker(Pins56,DSP_MARKER_2);
    CHECK(DSP.GetMarkerState(allPins, DSP_MARKER_2) == M1D(false, false, false, false));

    DSP.EnableMarker(allPins,DSP_MARKER_2);
    CHECK(DSP.GetMarkerState(allPins, DSP_MARKER_2) == M1D(true, true, true, true));

    DSP.DisableMarker(allPins,DSP_MARKER_ALL);
    CHECK(DSP.GetMarkerState(allPins, DSP_MARKER_1) == M1D(false, false, false, false));
    CHECK(DSP.GetMarkerState(allPins, DSP_MARKER_2) == M1D(false, false, false, false));

    DSP.LoadMarkers("SourceWave", allPins, DSP_MARKER_ALL, markerData);  
    CHECK(DSP.GetMarkerState(allPins, DSP_MARKER_1) == M1D(true, true, true, true));
    CHECK(DSP.GetMarkerState(allPins, DSP_MARKER_2) == M1D(true, true, true, true));

    DSP.Select("SourceWave", allPins);
    DSP.Prepare();

    //    StringM1D names = DSP.GetSelectedPatternNames(allAwghsbPML);
    //    names.Print();

    DSP.Start(allPins);

    DSP.DeleteAllWaveforms();

}

//-------------------------------------------------------------------------------
// ExtendedValidation - Does this apply to Nighthawk?
//-------------------------------------------------------------------------------
TEST (ExtendedValidation)
{
#if 0
  printf("******************** ExtendedValidation ********************\n");
  int hwType;

  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("AWGNH");
  UTL_AddValidationTypes("awgnhPin", &hwType, 1);

  UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("awgnh")->GetPropertyManager()->SetExtendedValidation(true);

  printf(" --- Enable upconvert on all awgnh channels --- \n");
  DSP.EnableUpconversionMode(Pins12, 10e6, DSP_Q_INVERTED);

  DSP.DefineWaveform("Ramp1", Pins12);
  DSP.DefineWaveform("Ramp2", Pins12);

  FloatM1D arbData(800, 0.25);
  DSP.LoadWaveform("Ramp1",arbData);
  DSP.LoadWaveform("Ramp2",arbData);
  
  struct DSPSequenceSetupStruct waveSetup;
  
  printf(" --- DefineSequence --- \n");
  DSP.DefineSequence("Seq1", Pins12);
  
  waveSetup.WaveformName      = "Ramp1";   	    
  waveSetup.WaveletName       = "MyRamp1";              // ... as <JumpToWave>			       
  waveSetup.RepeatCount       = 0;                      // ... repeat <NumberOfRepeat> plus <StopOffset>   
  waveSetup.ExtraSamples      = 0;                      // ... repeat <NumberOfRepeat> plus <StopOffset>   
  waveSetup.LoopCount         = 0;                      // ... loop to <LoopToWave> for <NumberOfLoops>    
  waveSetup.LoopToWavelet     = NULL;                   // ... loop to <LoopToWave> for <NumberOfLoops>    
  waveSetup.EnableMarkers     = false;                  // ... enable marker single shot		       
  waveSetup.SingleShotMarkers = false;                  // ... enable marker single shot		       
  waveSetup.NotInPhase        = true;                   // ... start <not> in phase
  waveSetup.EndTriggerType    = DSP_TRIGGER_NONE;       // ... end on trigger <JumpMode>		       
  waveSetup.JumpMode          = DSP_JUMP_SEAMLESS;      // ... end on trigger <JumpMode>		       
  waveSetup.EnableJump        = true;                   // ... sequencer jump			       
  waveSetup.Flag              = DSP_SEQUENCER_FLAG_ALL; // ... set flags to <AllFlagsValue>		       
  waveSetup.AllFlagsValue     = 0x000000FF;             // ... set flags to <AllFlagsValue>                 

  printf(" --- AddWavelet 1 --- \n");
  DSP.AddWavelet("Seq1", waveSetup);
  CHECK(DSP.GetWaveletCount("Seq1") == S(1));
  
  // load awgnh seq with pattern "Ramp" repeat infinite set flag to 0 as "MyRamp2" end on trigger immediate set flag 2 to 1
  waveSetup.WaveformName      = "Ramp2";   	    
  waveSetup.WaveletName       = "MyRamp2";
  waveSetup.RepeatCount       = 0;
  waveSetup.ExtraSamples      = 10;
  waveSetup.LoopCount         = 0;                   
  waveSetup.LoopToWavelet     = NULL;                  
  waveSetup.EnableMarkers     = false;                 
  waveSetup.SingleShotMarkers = false;                  
  waveSetup.EndTriggerType    = DSP_TRIGGER_NEXT;
  waveSetup.JumpMode          = DSP_JUMP_IMMEDIATE;
  waveSetup.EnableJump        = false;
  waveSetup.Flag              = DSP_SEQUENCER_FLAG_2;
  waveSetup.FlagValue         = true;

  printf(" --- AddWavelet 2 --- \n");
  DSP.AddWavelet("Seq1", waveSetup);
  CHECK(DSP.GetWaveletCount("Seq1") == S(2));

  
  printf(" --- SetFilter --- \n");
  DSP.SetFilter("Seq1", DSP_FILTER_LOW_PASS, 5e6);

//  printf(" --- ConnectTrigger START --- \n");
//  DSP.ConnectTrigger(Pins12, DSP_TRIGGER_START);

//  printf(" --- ConnectTrigger NEXT --- \n");
//  DSP.ConnectTrigger(Pins12, DSP_TRIGGER_NEXT);

  printf(" --- LoadMarkers --- \n");
  UnsignedM2D markerDataM2D(Pins12.GetNumPins(), 0);
  DSP.LoadMarkers("Ramp1", Pins12, markerDataM2D);

  DSP.Connect(Pins12, DSP_TO_DUT, DSP_MODE_SE);
  DSP.DisableLowSamplingMode(Pins12);
  DSP.SetSampleRate("Seq1", 100e6);
  DSP.SetCommonModeOffset(Pins12, 0.0);
  DSP.SetRange("Seq1", 0.25);
  DSP.SetGain(Pins12, 1.0, DSP_ANALOG_GAIN);
  DSP.Select("Seq1", Pins12);
  
  printf(" --- Prepare --- \n");
  DSP.Prepare();

  //  printf(" --- SetSequencerJump --- \n");  FIXME
  //  StringM1D labelM1D = M1D("MyRamp1", "MyRamp2");
  //  DSP.SetSequencerJump(Pins12, labelM1D);    

  //printf(" --- GetFilter --- \n");
  //  CHECK(DSP.GetFilter("Seq1", Pins12) == EM1D<DSP_FILTER_TYPE>(DSP_FILTER_LOW_PASS, DSP_FILTER_LOW_PASS));
  //  CHECK(DSP.GetFilterFrequency("Seq1", Pins12) == M1D(5000000.0, 5000000.0));

  printf(" --- Start --- \n");
  DSP.Start(Pins12);
  
  printf(" --- DisconnectTrigger START --- \n");
  DSP.DisconnectTrigger(Pins12, DSP_TRIGGER_START);

  printf(" --- DisconnectTrigger NEXT --- \n");
  DSP.DisconnectTrigger(Pins12, DSP_TRIGGER_NEXT);

  printf(" --- ClearMarkers (ALL) --- \n");
  DSP.ClearMarker("Ramp1", Pins12);  

  printf(" --- ClearMarkers (single) --- \n");
  DSP.ClearMarker("Ramp1", Pins12, DSPMarkerS(DSP_MARKER_1));    // identical to ClearMarkers ALL


  printf(" --- Disable upconvert on all awgnh channels --- \n");
  DSP.DisableUpconversionMode(Pins12);

  // some house cleaning
  DSP.DeleteAllWaveforms();
  DSP.DeleteAllSequences();
#endif
}


TEST (SPR134467)
{
    printf("******************** SPR134467 Default Gain and Range should not cause errors ********************\n");
    FloatM1D SinewaveData;
    SinewaveData = MATH.SineBin(IntS(1024), FloatM(0.25), FloatM(11.0));

    DSP.Initialize(Pins12);  
    DSP.Connect(Pins12, DSP_TO_DUT, DSP_MODE_SE);

    // awgnh waveform
    DSP.DefineWaveform("SourceWave", Pins12);
    DSP.SetLoopCount  ("SourceWave", 0);
    DSP.SetSampleRate ("SourceWave", 100e6);

    DSP.LoadWaveform  ("SourceWave", SinewaveData);

    DSP.SetOffsetMode(Pins12, DSP_OFFSET_INTERNAL);

    //DSP.SetRange("SourceWave", 1.0);
    DSP.SetGain(Pins12, 1.0, DSP_DIGITAL_GAIN);
    DSP.SetGain(Pins12, 1.0, DSP_ANALOG_GAIN);

    DSP.Select("SourceWave", Pins12);
    DSP.Prepare();
    DSP.DeleteWaveform("SourceWave");
}


TEST (SPR141027)
{
    printf("******************** SPR141027 Loop counts cannot exceed 65534 ********************\n");
    FloatM1D SinewaveData;
    SinewaveData = MATH.SineBin(IntS(1024), FloatM(0.25), FloatM(11.0));

    DSP.Initialize(Pins12);  
    DSP.Connect(Pins12, DSP_TO_DUT, DSP_MODE_SE);

    DSP.DefineWaveform    ("SPR141027Wave", Pins12);
    DSP.SetLoopCount      ("SPR141027Wave", 0);
    DSP.SetSampleRate     ("SPR141027Wave", 100e6);
    DSP.LoadWaveform      ("SPR141027Wave", SinewaveData);

    printf(" --- Loop count 65535 ---\n");
    DSP.SetLoopCount      ("SPR141027Wave", 65535);
    DSP.Select("SPR141027Wave", Pins12);
    DSP.Prepare();

    printf(" --- Loop count 65534 ---\n");
    DSP.SetLoopCount      ("SPR141027Wave", 65534);
    DSP.Select("SPR141027Wave", Pins12);
    DSP.Prepare();

    DSP.DeleteWaveform("SPR141027Wave");
}

// 


#ifdef DUMP_PROPERTIES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DUMP
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Dump)
{
  printf("******************** Dump ********************\n");
  // dump properties
  UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("dsp")->GetPropertyManager()->DumpProperty(cout, UTL_PROPERTY_DUMP_ALL, allPins);
}
#endif


