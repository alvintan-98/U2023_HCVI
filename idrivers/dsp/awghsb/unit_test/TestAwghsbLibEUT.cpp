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

//
#include "AwgHsb/AwgHsbIDriver.h"
//#include "IDrivers/Core/MathLib/MathLib.h"
#include "fftw/signalGeneration.h"
#include "fftw/dspFunctions.h"

// StepTech Legacy IDrivers


using namespace std;

namespace {

    bool PrepSyncTable(const char *Name)
    {
        bool ret = false;
        BaseSymbol *symb = TR_FindSymbol(Name);
	if (symb != NULL) 
	{
            ret = ((EVO_SyncReference *) symb) -> Execute();
	}
	return ret;
    }
}


//-------------------------------------------------------------------------------
// SUPPORT
//-------------------------------------------------------------------------------
namespace {
FloatS    S   (double v1)                                  
    { FloatS    v;      v = v1;                                                                                 return v; }
UnsignedS S   (int v1)                                      
    { UnsignedS v;      v = v1;                                                                                 return v; }
StringS1D S1D (const char* v1)                              
    { StringS1D v(1);   v[0] = v1;                                                                              return v; }
StringS1D S1D (const char* v1, const char* v2)              
    { StringS1D v(2);   v[0] = v1;            v[1] = v2;                                                        return v; }

FloatM    M   (double v1, double v2)                        
    { FloatM    v;      v[SITE_1] = v1;       v[SITE_2] = v2;                                                   return v; }

BoolM1D     M1D (bool   v1, bool   v2)                        
    { BoolM1D     v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }
FloatM1D    M1D (double v1, double v2)                        
    { FloatM1D    v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }
StringM1D   M1D (const char* v1, const char* v2)              
    { StringM1D   v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }
UnsignedM1D M1D (unsigned v1, unsigned v2)                    
    { UnsignedM1D v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }


template <typename E> EnumS<E>    ES    (E v1)                    { EnumS<E>    v;    v = v1;                                                                     return v; }
template <typename E> EnumM<E>    EM    (E v1, E v2)              { EnumM<E>    v;    v[SITE_1] = v1; v[SITE_2] = v2;                                             return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2)              { EnumM1D<E>  v(1); v[SITE_1][0] = v1; v[SITE_2][0] = v2;                                       return v; }
template <typename E> EnumM1D<E>  EM1D  (E v1, E v2, E v3, E v4)  { EnumM1D<E>  v(2); v[SITE_1][0] = v1; v[SITE_2][0] = v2; v[SITE_1][1] = v3; v[SITE_2][1] = v4; return v; }

PinML awghsb0PML;
PinML awghsb2PML;
PinML awghsb3PML;
PinML swghsbPML;
PinML awghsb023PML;
PinML awghsb02PML;
PinML allAwghsbPML;

  // dump helper to debug on tester
  bool isDebug() {
    static bool debug = !!::getenv("AWGHSB_DEBUG");
    return debug;
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      // : "----------");
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
  }
  void DumpDebug1ML(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " PinML " << padding << std::endl;
    }
  }
}

//-------------------------------------------------------------------------------
// TESTS
//-------------------------------------------------------------------------------
TEST(PrepSyncTable)
{
  // display test
  DumpDebug0("PrepSyncTable");

  CHECK(PrepSyncTable("MySyncTable")); 
}

//-------------------------------------------------------------------------------
// PINS
//-------------------------------------------------------------------------------
TEST(Pins)
{
  DumpDebug0("Pins");

  awghsb0PML = "awghsb0Pin";
  CHECK(awghsb0PML.Valid());
  awghsb2PML = "awghsb2Pin";
  CHECK(awghsb2PML.Valid());
  awghsb3PML = "awghsb3Pin";
  CHECK(awghsb3PML.Valid());
  swghsbPML = "swghsbPin";
  CHECK(swghsbPML.Valid());

  allAwghsbPML = awghsb0PML + awghsb2PML + awghsb3PML + swghsbPML;
  CHECK(allAwghsbPML.Valid());
  awghsb023PML = awghsb0PML + awghsb2PML + awghsb3PML;
  CHECK(awghsb023PML.Valid());
  awghsb02PML = awghsb0PML + awghsb2PML;
  CHECK(awghsb02PML.Valid());
}


//-------------------------------------------------------------------------------
// NoOp
//-------------------------------------------------------------------------------
TEST(NoOp)
{
  DumpDebug0("NoOp");
     
    // SetConfiguration() is no op
    // and GetConfiguration() always returns DSP_CONFIG_DIRECT
    {
	DSPConfigM1D expectedM1D (allAwghsbPML.GetNumPins(), DSP_CONFIG_DIRECT);

	CHECK(DSP.GetConfiguration(allAwghsbPML) == expectedM1D);

	DSP.SetConfiguration(allAwghsbPML, DSP_CONFIG_DIRECT);
	CHECK(DSP.GetConfiguration(allAwghsbPML) == expectedM1D);

	DSP.SetConfiguration(allAwghsbPML, DSP_CONFIG_NULL);
	CHECK(DSP.GetConfiguration(allAwghsbPML) == expectedM1D);
    }

    // SetResolution() is no op
    // and GetResolution() always returns DSP_RESOLUTION_HS
    {
        DSPResolutionM1D expectedM1D (allAwghsbPML.GetNumPins(), DSP_RESOLUTION_HS);
	
	CHECK(DSP.GetResolution(allAwghsbPML) == expectedM1D);
	  
	DSP.SetResolution(allAwghsbPML, DSP_RESOLUTION_HS);
	CHECK(DSP.GetResolution(allAwghsbPML) == expectedM1D);

	DSP.SetResolution(allAwghsbPML, DSP_RESOLUTION_HR);
        CHECK(DSP.GetResolution(allAwghsbPML) == expectedM1D);
    }

    // SetFunction() is no op
    // and GetFunction() always returns DSP_RESOLUTION_HS
    {
        DSPFunctionM1D expectedM1D (allAwghsbPML.GetNumPins(), DSP_FUNCTION_AC);
	
        CHECK(DSP.GetFunction(allAwghsbPML) == expectedM1D);
	  
	DSP.SetFunction(allAwghsbPML, DSP_FUNCTION_AC);
	CHECK(DSP.GetFunction(allAwghsbPML) == expectedM1D);

	DSP.SetFunction(allAwghsbPML, DSP_FUNCTION_DC);
	CHECK(DSP.GetFunction(allAwghsbPML) == expectedM1D);
    }

    // SetClockReference() is no op
    // and GetClockReference() always returns DSP_CLOCK_REF_AUTO
    {
        DSPClockRefM1D expectedM1D (allAwghsbPML.GetNumPins(), DSP_CLOCK_REF_AUTO);
        
	CHECK(DSP.GetClockReference(allAwghsbPML) == expectedM1D);

	DSP.SetClockReference(allAwghsbPML, DSP_CLOCK_REF_AUTO);
	CHECK(DSP.GetClockReference(allAwghsbPML) == expectedM1D);

	DSP.SetClockReference(allAwghsbPML, DSP_CLOCK_REF_DDS1);
	CHECK(DSP.GetClockReference(allAwghsbPML) == expectedM1D);

	DSP.SetClockReference(allAwghsbPML, DSP_CLOCK_REF_DDS2);
	CHECK(DSP.GetClockReference(allAwghsbPML) == expectedM1D);
    }

    // GetTriggerEvent always returns DSP_TRIGGER_RISING
    {
	DSPTriggerEventM1D expectedM1D (allAwghsbPML.GetNumPins(), DSP_TRIGGER_RISING);

	CHECK (DSP.GetTriggerEvent(allAwghsbPML, DSP_TRIGGER_START) == expectedM1D);
	CHECK (DSP.GetTriggerEvent(allAwghsbPML, DSP_TRIGGER_STEP)  == expectedM1D);
	CHECK (DSP.GetTriggerEvent(allAwghsbPML, DSP_TRIGGER_STOP)  == expectedM1D);
	CHECK (DSP.GetTriggerEvent(allAwghsbPML, DSP_TRIGGER_NEXT)  == expectedM1D);
        CHECK (DSP.GetTriggerEvent(allAwghsbPML, DSP_TRIGGER_GATE)  == expectedM1D);
    }

    // ConnectDZ is not applicable to awghsb but should not fault
    {
	DSP.ConnectDZ(allAwghsbPML, UTL::DSP_DZ_LOCAL);
	CHECK (DSP.GetConnectDZMode(allAwghsbPML) == DSPConnectDZModeM1D(allAwghsbPML.GetNumPins(), DSP_DZ_LOCAL));

	DSP.ConnectDZ(allAwghsbPML, UTL::DSP_DZ_REMOTE);
	CHECK (DSP.GetConnectDZMode(allAwghsbPML) == DSPConnectDZModeM1D(allAwghsbPML.GetNumPins(), DSP_DZ_REMOTE));
    }

    //Enable and Disable Marker are not applicable to awghsb but should not fault
    {
	DSP.EnableMarker(awghsb0PML, DSPMarkerS(UTL::DSP_MARKER_ALL));
	DSP.DisableMarker(awghsb0PML, DSPMarkerS(UTL::DSP_MARKER_ALL));
    }

}

//-------------------------------------------------------------------------------
// INVALID PROPERTIES
//-------------------------------------------------------------------------------
TEST(InvalidProperties)
{
    DumpDebug0("InvalidProperties");
    
    UnsignedM2D dataM2D, simDataM2D;
    FloatM1D    dataM1D;
    DSP.DefineSineWaveform("Wave", awghsb0PML, 0.2, 0.0, 200.0, 0.0, 1000);
    DSP.LoadWaveform("Wave");
    
    DumpDebug1ML("Set Sample Clock Source Sync Ref");
    DSP.SetClockSourceSyncRef(awghsb0PML, "sync1");
    DumpDebug1ML("Get Sample Clock Source Sync Ref");
    StringS cref = DSP.GetClockSourceSyncRef(awghsb0PML);
    CHECK(cref == "");
    DumpDebug1ML("Set Output Clock");

//     This syntax no longer exists.  See CLOCK.Set etc.    
//
//     FloatM1D clkFreq(awghsb0PML.GetNumPins(), FloatM(75e6));
//     DSP.SetOutputClock(awghsb0PML, UTL::DSP_CLOCK_MODE_SQUARE, clkFreq);
//     DumpDebug1ML("Get Output Clock Mode");
//     DSP.GetOutputClockMode(awghsb0PML);
//     DumpDebug1ML("Get Output Clock Freqency");
//     DSP.GetOutputClockFrequency(awghsb0PML);

    DumpDebug1ML("Enable Low Precision Mode");
    DSP.EnableLowPrecisionMode(awghsb0PML);
    DumpDebug1ML("Disable Low Precision Mode");
    DSP.DisableLowPrecisionMode(awghsb0PML);
    DumpDebug1ML("Get Low Precision Mode");
    BoolM1D lpmod = DSP.GetLowPrecisionMode(awghsb0PML);
    CHECK(lpmod == (int)UTL_VOID_VALUE);
    DumpDebug1ML("Enable Down Conversion Mode");
    FloatM1D carrierFreq(awghsb0PML.GetNumPins(), 10e6);
    FloatM1D IF(awghsb0PML.GetNumPins(), 10e6);
    DSP.EnableDownconversionMode(awghsb0PML, carrierFreq, IF);
    DumpDebug1ML("Disable Down Conversion Mode");
    DSP.DisableDownconversionMode(awghsb0PML);
    DumpDebug1ML("Get Down Conversion Mode");
    BoolM1D dcmod = DSP.GetDownconversionMode(awghsb0PML);
    CHECK(dcmod == (int)UTL_VOID_VALUE);
    DumpDebug1ML("Get Decimation Ratio");
    UnsignedM1D dec = DSP.GetDecimationRatio(awghsb0PML);
    CHECK(dec == (unsigned)UTL_VOID_VALUE);
    DumpDebug1ML("Get LOFrequency"); // no LOFrequency for awghsb  LO = carrier - IF and no IF for awghsb
    DSP.GetLOFrequency(awghsb0PML);
    DumpDebug1ML("Get IF");
    FloatM1D iffreq = DSP.GetIF(awghsb0PML);
    CHECK(iffreq == UTL_VOID_VALUE);
    DumpDebug1ML("SetInvalidMeasureValue");
    DSP.SetInvalidMeasureValue(awghsb0PML, dataM1D);
    DumpDebug1ML("GetInvalidMeasureValue");
    FloatM1D inv = DSP.GetInvalidMeasureValue(awghsb0PML);
    CHECK(inv == UTL_VOID_VALUE);
    DumpDebug1ML("Generate Triggers");
    DSP.GenerateInternalTriggers(awghsb0PML);
    DumpDebug1ML("Read Overrange flags");
    DSP.ReadOverrangeFlag(awghsb0PML);
    DumpDebug1ML("Enable Marker");
    DumpDebug1ML("Disable Marker");
    DumpDebug1ML("Set Band Reject Filter");
    DSP.SetBandRejectFilter("Wave", DSP_FILTER_BAND_REJECT);
    DumpDebug1ML("Get Band Reject Filter");
    DSP.GetBandRejectFilter("Wave", awghsb0PML);
    DumpDebug1ML("Set Trigger Delay");
    DSP.SetTriggerDelay(awghsb0PML, FloatS(1.0));
    DumpDebug1ML("Set Trigger Delay");
    FloatM1D del = DSP.GetTriggerDelay(awghsb0PML);
    CHECK(del == UTL_VOID_VALUE);

    DumpDebug1ML("Get Marker State");
    DSP.GetMarkerState(awghsb0PML, DSPMarkerS(UTL::DSP_MARKER_ALL));
    DumpDebug1ML("Read Marker");
    DSP.ReadMarkers("Wave", awghsb0PML, DSPMarkerS(UTL::DSP_MARKER_ALL), dataM2D, simDataM2D);
}

//-------------------------------------------------------------------------------
// Init
//-------------------------------------------------------------------------------
TEST(Initialization)
{
    DumpDebug0("Initialization");
    
    // initialzie pins
    DSP.Initialize(awghsb3PML);
    
    // disable Extended mode
    CHECK(DSP.GetLowSamplingMode(awghsb3PML) == M1D(false, false));
    
    // clock source
    CHECK(DSP.GetClockSource(awghsb3PML) == EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL));
    
    
    // Sample Rate - is tested when a waveform is defined later
    //  CHECK(DSP.GetSampleRate(awghsb3PML) == EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL));
    
    
    // get trigger connect status
    CHECK(DSP.GetTriggerConnectState(awghsb3PML, DSP_TRIGGER_MARKER_1) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
    
    // get upconversion status
    CHECK(DSP.GetUpconversionMode(awghsb3PML) == M1D(false, false));
    CHECK(DSP.GetQInversion(awghsb3PML) == EM1D<DSP_Q_INVERSION>(DSP_Q_NORMAL, DSP_Q_NORMAL));
    
    // all sequencer flags are cleared
    CHECK(DSP.ReadAllSequencerFlags(awghsb3PML) == M1D((unsigned int)0x0, (unsigned int)0x0));
    
    // connection state
    CHECK(DSP.GetConnectState(awghsb3PML, DSP_TO_DUT) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
    CHECK(DSP.GetConnectState(awghsb3PML, DSP_TO_ABUS) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
    CHECK(DSP.GetConnectState(awghsb3PML, DSP_TO_COAX1) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
    CHECK(DSP.GetConnectState(awghsb3PML, DSP_TO_COAX1) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
    CHECK(DSP.GetConnectState(awghsb3PML, DSP_TO_COAX1) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
    
    // offset mode
    CHECK(DSP.GetOffsetMode(awghsb3PML) == EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_GROUND, DSP_OFFSET_GROUND));
    
    // offset mode
    CHECK(DSP.GetCommonModeOffset(awghsb3PML) == M1D(0.0, 0.0));
    
    // sample clock source
    CHECK(DSP.GetClockSource(awghsb3PML)== EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL));
    
    // Trigger Connect State
    CHECK(DSP.GetTriggerConnectState(awghsb3PML, DSP_TRIGGER_START) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
    CHECK(DSP.GetTriggerConnectState(awghsb3PML, DSP_TRIGGER_STEP) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));

    // Gain
    CHECK_CLOSE(FloatM(1.0), DSP.GetGain(awghsb3PML, DSP_ANALOG_GAIN),  1e-3);
    CHECK_CLOSE(FloatM(1.0), DSP.GetGain(awghsb3PML, DSP_DIGITAL_GAIN), 1e-3);
    CHECK_CLOSE(FloatM(1.0), DSP.GetGain(awghsb3PML, DSP_AUTO_GAIN),    1e-3);

    // DUTImpedance
    CHECK_CLOSE(FloatM1D(awghsb3PML.GetNumPins(), 50.0), DSP.GetDUTImpedance(awghsb3PML), 1.0e-6);

}


//-------------------------------------------------------------------------------
// Properties
//-------------------------------------------------------------------------------
TEST(Properties)
{
    DumpDebug0("Properties");

    PinML pinAP("swghsbAP");
    PinML pinAN("swghsbAN");
    PinML pinBP("swghsbAP");
    PinML pinBN("swghsbAN");

    DumpDebug1ML("Set\\Get ClockSource");
    DSP.SetClockSource(pinAP, DSP_CLOCK_INTERNAL);
    CHECK(DSP.GetClockSource(pinAP) == EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL));
    CHECK(DSP.GetClockSource(pinAN) == EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL));
    CHECK(DSP.GetClockSource(pinBP) == EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL));
    CHECK(DSP.GetClockSource(pinBN) == EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL));

    // low sampling mode
    DumpDebug1ML("Get\\Enable\\Disable LowSamplingMode");
    CHECK(DSP.GetLowSamplingMode(pinAP) == M1D(false, false));
    DSP.EnableLowSamplingMode(pinAP);
    CHECK(DSP.GetLowSamplingMode(pinAP) == M1D(true, true));
    DSP.DisableLowSamplingMode(pinAP);
    CHECK(DSP.GetLowSamplingMode(pinAP) == M1D(false, false));
    
    // dut impedance
    DumpDebug1ML("Set\\Get DUTImpedance");
    DSP.SetDUTImpedance(pinAN, 0.0);
    CHECK_CLOSE(FloatM1D(pinAN.GetNumPins(),  0.0), DSP.GetDUTImpedance(pinAN), 1.0e-6);
    DSP.SetDUTImpedance(pinAN, 50.0);
    CHECK_CLOSE(FloatM1D(pinAN.GetNumPins(), 50.0), DSP.GetDUTImpedance(pinAN), 1.0e-6);
    
    // offset mode
    DumpDebug1ML("Set\\Get OffsetMode");
    //    CHECK_EQUAL(DSPOffsetModeM1D(pinAP.GetNumPins(), DSP_OFFSET_GROUND),   DSP.GetOffsetMode(pinAP));
    //    CHECK_EQUAL(DSPOffsetModeM1D(pinAN.GetNumPins(), DSP_OFFSET_GROUND),   DSP.GetOffsetMode(pinAN));
    CHECK_EQUAL(DSPOffsetModeM1D(pinBP.GetNumPins(), DSP_OFFSET_GROUND),   DSP.GetOffsetMode(pinBP));
    //    CHECK_EQUAL(DSPOffsetModeM1D(pinBN.GetNumPins(), DSP_OFFSET_GROUND),   DSP.GetOffsetMode(pinBN));
    DSP.SetOffsetMode(pinBP, DSP_OFFSET_INTERNAL);
    //    CHECK_EQUAL(DSPOffsetModeM1D(pinAP.GetNumPins(), DSP_OFFSET_INTERNAL), DSP.GetOffsetMode(pinAP));
    //    CHECK_EQUAL(DSPOffsetModeM1D(pinAN.GetNumPins(), DSP_OFFSET_INTERNAL), DSP.GetOffsetMode(pinAN));
    CHECK_EQUAL(DSPOffsetModeM1D(pinBP.GetNumPins(), DSP_OFFSET_INTERNAL), DSP.GetOffsetMode(pinBP));
    //    CHECK_EQUAL(DSPOffsetModeM1D(pinBN.GetNumPins(), DSP_OFFSET_INTERNAL), DSP.GetOffsetMode(pinBN));
    DSP.SetOffsetMode(pinBP, DSP_OFFSET_GROUND);
    //    CHECK_EQUAL(DSPOffsetModeM1D(pinAP.GetNumPins(), DSP_OFFSET_GROUND), DSP.GetOffsetMode(pinAP));
    //    CHECK_EQUAL(DSPOffsetModeM1D(pinAN.GetNumPins(), DSP_OFFSET_GROUND), DSP.GetOffsetMode(pinAN));
    CHECK_EQUAL(DSPOffsetModeM1D(pinBP.GetNumPins(), DSP_OFFSET_GROUND), DSP.GetOffsetMode(pinBP));
    //    CHECK_EQUAL(DSPOffsetModeM1D(pinBN.GetNumPins(), DSP_OFFSET_GROUND), DSP.GetOffsetMode(pinBN));
    
    // offset
    DumpDebug1ML("Set\\Get Offset");
    CHECK(DSP.GetCommonModeOffset(pinAP) == M1D(0.0, 0.0));
    CHECK(DSP.GetCommonModeOffset(pinAN) == M1D(0.0, 0.0));
    CHECK(DSP.GetCommonModeOffset(pinBP) == M1D(0.0, 0.0));
    CHECK(DSP.GetCommonModeOffset(pinBN) == M1D(0.0, 0.0));
    DSP.SetCommonModeOffset(pinAP, 1.0);
    CHECK(DSP.GetCommonModeOffset(pinAP) == M1D(1.0, 1.0));
    CHECK(DSP.GetCommonModeOffset(pinAN) == M1D(1.0, 1.0));
    CHECK(DSP.GetCommonModeOffset(pinBP) == M1D(1.0, 1.0));
    CHECK(DSP.GetCommonModeOffset(pinBN) == M1D(1.0, 1.0));
    DSP.SetCommonModeOffset(pinAN, 0.0);
    CHECK(DSP.GetCommonModeOffset(pinAP) == M1D(0.0, 0.0));
    CHECK(DSP.GetCommonModeOffset(pinAN) == M1D(0.0, 0.0));
    CHECK(DSP.GetCommonModeOffset(pinBP) == M1D(0.0, 0.0));
    CHECK(DSP.GetCommonModeOffset(pinBN) == M1D(0.0, 0.0));
    
    // timeout
    DumpDebug1ML("Set\\Get Timeout");
    DSP.SetTimeout(2.2);
    CHECK(DSP.GetTimeout() == S(2.2));
    DSP.SetTimeout(1.0);
    CHECK(DSP.GetTimeout() == S(1.0));
    
    // upconversion - Enable/Disable
    DumpDebug1ML("Enable\\Disable\\Get Upconvert");
    DSP.EnableUpconversionMode(pinAP, 30e6, DSP_Q_NORMAL);
    CHECK(DSP.GetUpconversionMode(pinAP) == M1D(true, true));
    CHECK(DSP.GetUpconversionMode(pinAN) == M1D(true, true));
    CHECK(DSP.GetUpconversionMode(pinBP) == M1D(true, true));
    CHECK(DSP.GetUpconversionMode(pinBN) == M1D(true, true));
    CHECK(DSP.GetQInversion(pinAP) == EM1D<DSP_Q_INVERSION>(DSP_Q_NORMAL, DSP_Q_NORMAL));
    CHECK(DSP.GetQInversion(pinAN) == EM1D<DSP_Q_INVERSION>(DSP_Q_NORMAL, DSP_Q_NORMAL));
    CHECK(DSP.GetQInversion(pinBP) == EM1D<DSP_Q_INVERSION>(DSP_Q_NORMAL, DSP_Q_NORMAL));
    CHECK(DSP.GetQInversion(pinBN) == EM1D<DSP_Q_INVERSION>(DSP_Q_NORMAL, DSP_Q_NORMAL));
    CHECK(DSP.GetCarrier(pinAP) == M1D(30e6, 30e6));
    CHECK(DSP.GetCarrier(pinAN) == M1D(30e6, 30e6));
    CHECK(DSP.GetCarrier(pinBP) == M1D(30e6, 30e6));
    CHECK(DSP.GetCarrier(pinBN) == M1D(30e6, 30e6));
    DSP.EnableUpconversionMode(pinAN, 50e6, DSP_Q_INVERTED);
    CHECK(DSP.GetCarrier(pinAP) == M1D(50e6, 50e6));
    CHECK(DSP.GetCarrier(pinAN) == M1D(50e6, 50e6));
    CHECK(DSP.GetCarrier(pinBP) == M1D(50e6, 50e6));
    CHECK(DSP.GetCarrier(pinBN) == M1D(50e6, 50e6));
    CHECK(DSP.GetUpconversionMode(pinAP) == M1D(true, true));
    CHECK(DSP.GetUpconversionMode(pinAN) == M1D(true, true));
    CHECK(DSP.GetUpconversionMode(pinBP) == M1D(true, true));
    CHECK(DSP.GetUpconversionMode(pinBN) == M1D(true, true));
    CHECK(DSP.GetQInversion(pinAP) == EM1D<DSP_Q_INVERSION>(DSP_Q_INVERTED, DSP_Q_INVERTED));
    CHECK(DSP.GetQInversion(pinAN) == EM1D<DSP_Q_INVERSION>(DSP_Q_INVERTED, DSP_Q_INVERTED));
    CHECK(DSP.GetQInversion(pinBP) == EM1D<DSP_Q_INVERSION>(DSP_Q_INVERTED, DSP_Q_INVERTED));
    CHECK(DSP.GetQInversion(pinBN) == EM1D<DSP_Q_INVERSION>(DSP_Q_INVERTED, DSP_Q_INVERTED));
    DSP.DisableUpconversionMode(pinBP);
    CHECK(DSP.GetUpconversionMode(pinAP) == M1D(false, false));
    CHECK(DSP.GetUpconversionMode(pinAN) == M1D(false, false));
    CHECK(DSP.GetUpconversionMode(pinBP) == M1D(false, false));
    CHECK(DSP.GetUpconversionMode(pinBN) == M1D(false, false));

    // upconversion - interpolation mode/ratio
    DumpDebug1ML("Enable\\Disable\\Get Interpolation");
    DSP.EnableInterpolationMode(pinBN);
    CHECK(DSP.GetInterpolationMode(pinAP) == M1D(true, true));
    CHECK(DSP.GetInterpolationMode(pinAN) == M1D(true, true));
    CHECK(DSP.GetInterpolationMode(pinBP) == M1D(true, true));
    CHECK(DSP.GetInterpolationMode(pinBN) == M1D(true, true));
    DSP.DisableInterpolationMode(pinBN);
    CHECK(DSP.GetInterpolationMode(pinAP) == M1D(false, false));
    CHECK(DSP.GetInterpolationMode(pinAN) == M1D(false, false));
    CHECK(DSP.GetInterpolationMode(pinBP) == M1D(false, false));
    CHECK(DSP.GetInterpolationMode(pinBN) == M1D(false, false));
#if 0
    DSP.SetInterpolationRatio(pinAN, 4);
    CHECK_EQUAL(M1D((unsigned int)4, (unsigned int)4), DSP.GetInterpolationRatio(pinAP));
    CHECK_EQUAL(M1D((unsigned int)4, (unsigned int)4), DSP.GetInterpolationRatio(pinAN));
    CHECK_EQUAL(M1D((unsigned int)4, (unsigned int)4), DSP.GetInterpolationRatio(pinBP));
    CHECK_EQUAL(M1D((unsigned int)4, (unsigned int)4), DSP.GetInterpolationRatio(pinBN));
    DSP.SetInterpolationRatio(pinAP, 1);
    CHECK(DSP.GetInterpolationRatio(pinAP) == M1D((unsigned int)1, (unsigned int)1));
    CHECK(DSP.GetInterpolationRatio(pinAN) == M1D((unsigned int)1, (unsigned int)1));
    CHECK(DSP.GetInterpolationRatio(pinBP) == M1D((unsigned int)1, (unsigned int)1));
    CHECK(DSP.GetInterpolationRatio(pinBN) == M1D((unsigned int)1, (unsigned int)1));
#endif
    
    DumpDebug1ML("Set\\Get Gain");
    DSP.SetGain(pinBP, 0.5, DSP_ANALOG_GAIN);
    CHECK(DSP.GetGain(pinAP, DSP_ANALOG_GAIN) == M1D(0.5, 0.5));
    CHECK(DSP.GetGain(pinAN, DSP_ANALOG_GAIN) == M1D(0.5, 0.5));
    CHECK(DSP.GetGain(pinBP, DSP_ANALOG_GAIN) == M1D(0.5, 0.5));
    CHECK(DSP.GetGain(pinBN, DSP_ANALOG_GAIN) == M1D(0.5, 0.5));
    DSP.SetGain(pinBN, 1.0, DSP_ANALOG_GAIN);  
    CHECK(DSP.GetGain(pinAP, DSP_ANALOG_GAIN) == M1D(1.0, 1.0));
    CHECK(DSP.GetGain(pinAN, DSP_ANALOG_GAIN) == M1D(1.0, 1.0));
    CHECK(DSP.GetGain(pinBP, DSP_ANALOG_GAIN) == M1D(1.0, 1.0));
    CHECK(DSP.GetGain(pinBN, DSP_ANALOG_GAIN) == M1D(1.0, 1.0));

    DSP.SetGain(pinBP, 0.5, DSP_AUTO_GAIN);
    CHECK(DSP.GetGain(pinBP, DSP_AUTO_GAIN)    == M1D(0.5,  0.5));
    CHECK(DSP.GetGain(pinBP, DSP_ANALOG_GAIN)  == M1D(0.5,  0.5));
    CHECK(DSP.GetGain(pinBP, DSP_DIGITAL_GAIN) == M1D(1.0,  1.0));

    DSP.SetGain(pinBP, -0.5, DSP_AUTO_GAIN);
    CHECK(DSP.GetGain(pinBP, DSP_AUTO_GAIN)    == M1D(-0.5, -0.5));
    CHECK(DSP.GetGain(pinBP, DSP_ANALOG_GAIN)  == M1D( 0.5,  0.5));
    CHECK(DSP.GetGain(pinBP, DSP_DIGITAL_GAIN) == M1D(-1.0,  -1.0));

    DSP.SetGain(pinBP, 0.125, DSP_AUTO_GAIN);
    CHECK(DSP.GetGain(pinBP, DSP_AUTO_GAIN)    == M1D(0.125,  0.125));
    CHECK(DSP.GetGain(pinBP, DSP_ANALOG_GAIN)  == M1D(0.15625,  0.15625));
    CHECK_CLOSE(DSP.GetGain(pinBP, DSP_DIGITAL_GAIN), M1D( 0.80,  0.80), 0.01);

    DSP.SetGain(pinBP, -0.125, DSP_AUTO_GAIN);
    CHECK(DSP.GetGain(pinBP, DSP_AUTO_GAIN)    == M1D(-0.125, -0.125));
    CHECK(DSP.GetGain(pinBP, DSP_ANALOG_GAIN)  == M1D( 0.15625,  0.15625));
    CHECK_CLOSE(DSP.GetGain(pinBP, DSP_DIGITAL_GAIN),M1D( -0.80,  -0.80), 0.01);

    DSP.SetGain(pinBP, 1.0, DSP_AUTO_GAIN);  
    CHECK(DSP.GetGain(pinBP, DSP_AUTO_GAIN)    == M1D(1.0, 1.0));
    CHECK(DSP.GetGain(pinBP, DSP_ANALOG_GAIN)  == M1D(1.0, 1.0));
    CHECK(DSP.GetGain(pinBP, DSP_DIGITAL_GAIN) == M1D(1.0, 1.0));

    // connect path and mode
    DumpDebug1ML("Connect\\Disconnect");
    DSP.Connect(swghsbPML, DSP_TO_DUT, DSP_MODE_DIFF);
    CHECK(DSP.GetConnectState(swghsbPML, DSP_TO_DUT) == EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON));
    CHECK(DSP.GetConnectMode(swghsbPML, DSP_TO_DUT) == EM1D<DSP_CONNECT_MODE>(DSP_MODE_DIFF, DSP_MODE_DIFF));
    DSP.Disconnect(swghsbPML, DSP_TO_DUT);
    CHECK(DSP.GetConnectState(swghsbPML, DSP_TO_DUT) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));

    DSP.Connect(swghsbPML, DSP_ABUS_TO_DUT, DSP_MODE_DIFF);
    CHECK(DSP.GetConnectState(swghsbPML, DSP_ABUS_TO_DUT) == EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON));
    CHECK(DSP.GetConnectMode(swghsbPML, DSP_ABUS_TO_DUT) == EM1D<DSP_CONNECT_MODE>(DSP_MODE_DIFF, DSP_MODE_DIFF));
    DSP.Disconnect(swghsbPML, DSP_ABUS_TO_DUT);
    CHECK(DSP.GetConnectState(swghsbPML, DSP_ABUS_TO_DUT) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));

    DumpDebug1ML("ConnectTrigger\\DisconnectTrigger");
    DSP.ConnectTrigger(swghsbPML, DSP_TRIGGER_START, "syncref1");
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_START)    );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STEP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STOP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_NEXT)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_1) );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_2) );
    CHECK_EQUAL(StringM1D(swghsbPML.GetNumPins(), "syncref1"),        DSP.GetTriggerSyncRef     (swghsbPML, DSP_TRIGGER_START)    );

    DSP.ConnectTrigger(swghsbPML, DSP_TRIGGER_STEP, "syncref1");
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_START)    );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STEP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STOP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_NEXT)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_1) );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_2) );
    CHECK_EQUAL(StringM1D(swghsbPML.GetNumPins(), "syncref1"),        DSP.GetTriggerSyncRef     (swghsbPML, DSP_TRIGGER_STEP)     );

    DSP.ConnectTrigger(swghsbPML, DSP_TRIGGER_STOP, "syncref1");
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_START)    );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STEP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STOP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_NEXT)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_1) );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_2) );
    CHECK_EQUAL(StringM1D(swghsbPML.GetNumPins(), "syncref1"),        DSP.GetTriggerSyncRef     (swghsbPML, DSP_TRIGGER_STOP)     );

    DSP.ConnectTrigger(swghsbPML, DSP_TRIGGER_NEXT, "syncref1");
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_START)    );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STEP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STOP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_NEXT)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_1) );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_2) );
    CHECK_EQUAL(StringM1D(swghsbPML.GetNumPins(), "syncref1"),        DSP.GetTriggerSyncRef     (swghsbPML, DSP_TRIGGER_NEXT)     );

    DSP.ConnectTrigger(swghsbPML, DSP_TRIGGER_MARKER_1, "syncref2");
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_START)    );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STEP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STOP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_NEXT)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_1) );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_2) );
    CHECK_EQUAL(StringM1D(swghsbPML.GetNumPins(), "syncref2"),        DSP.GetTriggerSyncRef     (swghsbPML, DSP_TRIGGER_MARKER_1) );

    DSP.ConnectTrigger(swghsbPML, DSP_TRIGGER_MARKER_2, "syncref2");
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_START)    );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STEP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STOP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_NEXT)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_1) );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_2) );
    CHECK_EQUAL(StringM1D(swghsbPML.GetNumPins(), "syncref2"),        DSP.GetTriggerSyncRef     (swghsbPML, DSP_TRIGGER_MARKER_2) );

    DSP.DisconnectTrigger(swghsbPML, DSP_TRIGGER_START);
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_START)    );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STEP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STOP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_NEXT)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_1) );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_2) );
    CHECK_EQUAL(StringM1D(swghsbPML.GetNumPins(), ""),                DSP.GetTriggerSyncRef     (swghsbPML, DSP_TRIGGER_START)    );

    DSP.DisconnectTrigger(swghsbPML, DSP_TRIGGER_STEP);
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_START)    );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STEP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STOP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_NEXT)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_1) );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_2) );
    CHECK_EQUAL(StringM1D(swghsbPML.GetNumPins(), ""),                DSP.GetTriggerSyncRef     (swghsbPML, DSP_TRIGGER_STEP)     );

    DSP.DisconnectTrigger(swghsbPML, DSP_TRIGGER_STOP);
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_START)    );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STEP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STOP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_NEXT)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_1) );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_2) );
    CHECK_EQUAL(StringM1D(swghsbPML.GetNumPins(), ""),                DSP.GetTriggerSyncRef     (swghsbPML, DSP_TRIGGER_STOP)     );

    DSP.DisconnectTrigger(swghsbPML, DSP_TRIGGER_NEXT);
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_START)    );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STEP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STOP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_NEXT)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_1) );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_ON ), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_2) );
    CHECK_EQUAL(StringM1D(swghsbPML.GetNumPins(), ""),                DSP.GetTriggerSyncRef     (swghsbPML, DSP_TRIGGER_NEXT)     );

    DSP.DisconnectTrigger(swghsbPML, DSP_TRIGGER_MARKER_1);
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_START)    );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STEP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STOP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_NEXT)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_1) );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_2) );
    CHECK_EQUAL(StringM1D(swghsbPML.GetNumPins(), ""),                DSP.GetTriggerSyncRef     (swghsbPML, DSP_TRIGGER_MARKER_1) );

    DSP.DisconnectTrigger(swghsbPML, DSP_TRIGGER_MARKER_2);
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_START)    );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STEP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_STOP)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_NEXT)     );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_1) );
    CHECK_EQUAL(ConnectStateM1D(swghsbPML.GetNumPins(), CONNECT_OFF), DSP.GetTriggerConnectState(swghsbPML, DSP_TRIGGER_MARKER_2) );
    CHECK_EQUAL(StringM1D(swghsbPML.GetNumPins(), ""),                DSP.GetTriggerSyncRef     (swghsbPML, DSP_TRIGGER_MARKER_2) );
}


//-------------------------------------------------------------------------------
// INVALID CONDITIONS
//-------------------------------------------------------------------------------
TEST(InvalidConditions)
{
    DumpDebug0("InvalidConditions");

    DumpDebug1ML("ConnectTrigger");
    DSP.ConnectTrigger(awghsb0PML, DSP_TRIGGER_START, "NonExistingSyncRef");

    DumpDebug1ML("SetSequencerJump");
    StringM1D label = M1D("NonExistingLabel", "NonExistingLabel");
    DSP.SetSequencerJump(awghsb0PML, label);
}




TEST(Waveforms)
{
  DumpDebug0("Waveforms");
//  DSP.Initialize(awghsb023PML);
  DSP.Initialize(allAwghsbPML);
  DSP.DeleteAllWaveforms();

  DSP.Connect(allAwghsbPML, DSP_TO_DUT, DSP_MODE_DIFF);

  FloatM1D dcLevel(awghsb0PML.GetNumPins(), 1.0);
  DSP.SetStaticDCOutput(awghsb0PML, dcLevel);


  // create a sine wave
  FloatM amp(1.0);
  FloatM offset(0.0);
  FloatM freq(15e6);
  FloatM phase(0.0);
  UnsignedM pts(1200);
  DSP.DefineSineWaveform("sine1", awghsb023PML, amp, offset, freq, phase, pts);
  DSP.SetSampleRate("sine1", 100e6);
  DSP.SetRange("sine1", 1.0);
  DSP.SetLoopCount("sine1", 10);
  CHECK(DSP.GetPoints("sine1") == M(1200, 1200));
  DSP.LoadWaveform("sine1");

  // create a ramp
  DSP.DefineRampWaveform("ramp1", awghsb2PML+awghsb3PML+swghsbPML, -1.0, 1.0, 400);
  CHECK(DSP.GetPoints("ramp1") == M(400, 400));
  //DSP.SetSampleRate("ramp1", 500e3); AwgHsbSetupSource() faults expects 12.5MHz-400MHz
  //DSP.SetSampleRate("ramp1", 12.5e6); AwgHsbSetupSource() faults expects 75MHz-400MHz
  DSP.SetSampleRate("ramp1", 75e6); 
  DSP.SetRange("ramp1", 2.0);
  DSP.LoadWaveform("ramp1");

  // verify waveform creations
  CHECK(DSP.GetWaveformType("sine1") == DSP_WAVEFORM_SINEWAVE);
  CHECK(DSP.GetWaveformType("ramp1") == DSP_WAVEFORM_RAMP);

  CHECK(DSP.GetWaveformNames(awghsb0PML[0]) == S1D("sine1"));
  CHECK(DSP.GetWaveformNames(awghsb2PML[0]) == S1D("ramp1", "sine1"));
  CHECK(DSP.GetWaveformNames(awghsb3PML[0]) == S1D("ramp1", "sine1"));
  CHECK(DSP.GetWaveformNames(swghsbPML[0]) == S1D("ramp1"));

  DSP.DefineSequence("Seq1", swghsbPML);
  StringS1D seqName(1);
  seqName[0] = "Seq1";
  CHECK_EQUAL(seqName,        DSP.GetSequenceNames(swghsbPML[0]));

  DSP.DefineSequence("Seq2", swghsbPML);
  StringS1D pinSeqName(DSP.GetSequenceNames(swghsbPML[0]));
  CHECK( pinSeqName.GetSize() == 2);
  CHECK( pinSeqName.AnyEqual("Seq1"));
  CHECK( pinSeqName.AnyEqual("Seq2"));

  //  CHECK(DSP.GetSequenceNames(swghsbPML[0]) == S1D("Seq1", "Seq2"));

  CHECK(DSP.GetSampleRate("sine1", awghsb0PML) == UTL_VOID);
  CHECK(DSP.GetRange("sine1", awghsb2PML) == UTL_VOID);
  CHECK(DSP.GetFilter("sine1", awghsb3PML) == UTL_VOID);
  CHECK(DSP.GetFilter("ramp1", swghsbPML) == UTL_VOID);
  CHECK(DSP.GetFilterFrequency("sine1", awghsb3PML) == UTL_VOID);

  DSP.SetFilter("sine1", DSP_FILTER_BYPASS, 0.0);                
  DSP.SetFilter("ramp1", DSP_FILTER_LOW_PASS, 100e3);            

  DSP.Select("sine1", awghsb0PML, 100, 200);
  DSP.Select("ramp1", awghsb2PML);

  DSP.EnableLowSamplingMode(allAwghsbPML);
  DSP.Prepare();

  //  CHECK_CLOSE(1.0, DSP.GetRange("sine1", awghsb0PML), 0.0001);
  //  CHECK_CLOSE(200e6, DSP.GetFilterFrequency("sine1", awghsb0PML), 0.0001);
  //  CHECK(DSP.GetFilter("sine1", awghsb0PML) == EM1D<DSP_FILTER_TYPE>(DSP_FILTER_BYPASS, DSP_FILTER_BYPASS));


  //  CHECK_CLOSE(2.0, DSP.GetRange("ramp1", awghsb2PML), 0.0001);
  //  CHECK_CLOSE(100e3, DSP.GetFilterFrequency("ramp1", awghsb2PML), 0.0001);
  //  CHECK(DSP.GetFilter("ramp1", awghsb2PML) == EM1D<DSP_FILTER_TYPE>(DSP_FILTER_LOW_PASS, DSP_FILTER_LOW_PASS));

//  CHECK(DSP.GetSampleRate("sine1", awghsb0PML) == M1D(100e6, 100e6));
//  CHECK(DSP.GetFilter("ramp1", awghsb2PML) == EM1D<DSP_FILTER_TYPE>(DSP_FILTER_LOW_PASS, DSP_FILTER_LOW_PASS));

  DSP.DeleteWaveform("ramp1");
  DSP.DeleteAllWaveforms();

  // waveforms have been deleted, so 
  //  stmts should log as errors in the log file
  DSP.Select("sine1", awghsb0PML, 100, 200);
  DSP.Select("ramp1", awghsb2PML);

}



TEST(SampleRates_And_Interpolation_Ratio_And_LowSampling_Mode)
{
    DumpDebug0("Waveforms");
  
    PinML awghsbPinML = swghsbPML;

    DSP.Initialize(awghsbPinML);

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
//	       {   -0.1,   0.1,   1000,     200e6,         true,           true,           1,   "Extended Interpolation Ramp -0.1V to 0.1V     200e6"   },  // 1
//	       {   -0.1,   0.1,   1000,     100e6,         true,           true,           2,   "Extended Interpolation Ramp -0.1V to 0.1V     100e6"   },  // 2
	       {   -0.1,   0.1,   1000,      10e6,         true,           true,           4,   "Extended Interpolation Ramp -0.1V to 0.1V      10e6"   },  // 4
	       {   -0.1,   0.1,   1000,       1e6,         true,           true,           4,   "Extended Interpolation Ramp -0.1V to 0.1V       1e6"   },  // 4
	       {   -0.1,   0.1,   1000,       1e5,         true,           true,           4,   "Extended Interpolation Ramp -0.1V to 0.1V       1e5"   },  // 4
	       {   -0.1,   0.1,   100,        1e4,         true,           true,           4,   "Extended Interpolation Ramp -0.1V to 0.1V       1e4"   },  // 4
	       {   -0.1,   0.1,   1000,     250.000e6,     false,         false,           1,   "Regular  Interpolation Ramp -0.1V to 0.1V 250.000e6"   },   // Interpolation 1
	       {   -0.1,   0.1,   1000,     125.000e6,     false,         false,           1,   "Regular  Interpolation Ramp -0.1V to 0.1V 125.000e6"   },   // Interpolation 1
	       {   -0.1,   0.1,   1000,      62.500e6,     false,         false,           2,   "Regular  Interpolation Ramp -0.1V to 0.1V  62.500e6"   },   // Interpolation 2
	       {   -0.1,   0.1,   1000,      31.250e6,     false,         false,           4,   "Regular  Interpolation Ramp -0.1V to 0.1V  31.250e6"   },   // Interpolation 4
	       {   -0.1,   0.1,   100,       15.259e3,     false,         false,           4,   "Regular  Interpolation Ramp -0.1V to 0.1V  15.259e6"   },   // Interpolation 4
	       {   -0.1,   0.1,   1000,     250.000e6,      true,         false,           1,   "Extended Interpolation Ramp -0.1V to 0.1V 250.000e6"   },   // Interpolation 1
	       {   -0.1,   0.1,   1000,     125.000e6,      true,         false,           1,   "Extended Interpolation Ramp -0.1V to 0.1V 125.000e6"   },   // Interpolation 1
	       {   -0.1,   0.1,   1000,      62.500e6,      true,         false,           2,   "Extended Interpolation Ramp -0.1V to 0.1V  62.500e6"   },   // Interpolation 2
	       {   -0.1,   0.1,   1000,       5.000e6,      true,         false,           4,   "Extended Interpolation Ramp -0.1V to 0.1V   5.000e6"   },   // Interpolation 4
	       {   -0.1,   0.1,   100,        2.441e3,      true,         false,           4,   "Extended Interpolation Ramp -0.1V to 0.1V   2.441e3"   },   // Interpolation 4
	       {   -0.1,   0.1,   1000,         200e6,     false,          true,           1,   "Low Sampling Mode      Ramp -0.1V to 0.1V     200e6"   },   // Divider = 1
	       {   -0.1,   0.1,   1000,         100e6,     false,          true,           1,   "Low Sampling Mode      Ramp -0.1V to 0.1V     100e6"   },   // Divider = 1
	       {   -0.1,   0.1,   1000,          10e6,     false,          true,           8,   "Low Sampling Mode      Ramp -0.1V to 0.1V      10e6"   },   // Divider = 8
	       {   -0.1,   0.1,   1000,           1e6,     false,          true,         128,   "Low Sampling Mode      Ramp -0.1V to 0.1V       1e6"   },   // Divider = 128
	       {   -0.1,   0.1,   1000,           1e5,     false,          true,        1024,   "Low Sampling Mode      Ramp -0.1V to 0.1V       1e5"   },   // Divider = 1024
	       {   -0.1,   0.1,   100,            1e4,     false,          true,        8192,   "Low Sampling Mode      Ramp -0.1V to 0.1V       1e4"   },   // Divider = 8192
             };

    short tests = sizeof(test) / sizeof(TEST);

    // loop tests
	for (short testType = 0; testType<2; testType++)
	{
    for (short i = 0; i < tests ; i++)
    {
	// if lowSamplingMode enabled, skip this test where SetInterpolationRatio() is used to explicitly set the ratio
			if (testType >0 && (test[i].lowSamplingMode) && (! test[i].interpolationMode)) continue;
			cout << test[i].description << endl;

			cout << "lowSamplingMode ..." ;
			test[i].lowSamplingMode   ? DSP.EnableLowSamplingMode(awghsbPinML)   : DSP.DisableLowSamplingMode(awghsbPinML);
			cout << "done." << endl;

			cout << "interpolationMode ..." ;
			test[i].interpolationMode ? DSP.EnableInterpolationMode(awghsbPinML) : DSP.DisableInterpolationMode(awghsbPinML);
			cout << "done." << endl;

			cout << "DSP.DefineRampWaveform ..." ;
			DSP.DefineRampWaveform ("Ramp", awghsbPinML, test[i].start, test[i].stop, test[i].numPoints);
			cout << "done." << endl;

			if(testType > 0) 
			{
				cout << "DSP.SetInterpolationRatio ..." ;
	DSP.SetInterpolationRatio ("Ramp", 2);
				cout << "done." << endl;
			}

			cout << "DSP.SetLoopCount ..." ;
			DSP.SetLoopCount       ("Ramp", 0);
			cout << "done." << endl;

			cout << "DSP.SetRange ..." ;
			DSP.SetRange           ("Ramp", 1.0);
			cout << "done." << endl;

			cout << "DSP.SetFilter ..." ;
			DSP.SetFilter          ("Ramp", DSP_FILTER_BYPASS, 0.0);
			cout << "done." << endl;

			cout << "DSP.SetSampleRate ..." ;
			DSP.SetSampleRate      ("Ramp", test[i].sampleRate);
			cout << "done." << endl;

			cout << "DSP.LoadWaveform ..." ;
			DSP.LoadWaveform       ("Ramp");
			cout << "done." << endl;
		
			cout << "DSP.SetOffsetMode ..." ;
			DSP.SetOffsetMode      (awghsbPinML, DSP_OFFSET_GROUND);
			cout << "done." << endl;
			
			cout << "DSP.Connect ..." ;
			DSP.Connect  (awghsbPinML, DSP_TO_DUT, DSP_MODE_SE);
			cout << "done." << endl;

			cout << "DSP.Select ..." ;
			DSP.Select   ("Ramp", awghsbPinML);
			cout << "done." << endl;

			cout << "DSP.Prepare ..." ;
			DSP.Prepare  ();
			cout << "done." << endl;

			cout << "DSP.GetInterpolationRatio ...";
			UnsignedM1D Ratio = DSP.GetInterpolationRatio(awghsbPinML);
			cout << "done." << endl;

			//	cout << "===  " << test[i].description << endl;
			Ratio.Print();

			cout << "Check ...";
		//	CHECK_EQUAL( UnsignedM1D(awghsbPinML.GetNumPins(), 2), DSP.GetInterpolationRatio(awghsbPinML) );
			if (testType == 0)
			{
				CHECK_EQUAL( UnsignedM1D(awghsbPinML.GetNumPins(), test[i].expectedVal), Ratio );
			}
			else
			{
				CHECK_EQUAL( UnsignedM1D(awghsbPinML.GetNumPins(), 2), Ratio );
			}
			cout << "done." << endl;

			cout << "DeleteAllWaveforms ...";
			DSP.DeleteAllWaveforms();
			cout << "done." << endl;

		}
    }
}


//-------------------------------------------------------------------------------
// Sequencer
//-------------------------------------------------------------------------------
TEST(Sequencer)
{
  DumpDebug0("Sequencer on swghsb");

  DSP.DefineSineWaveform("Wave", swghsbPML, 0.2, 0.0, 200.0, 0.0, 1000);
  DSP.DefineRampWaveform("Ramp1", swghsbPML, -1.0, 1.0, 1000);
  DSP.DefineRampWaveform("Ramp2", swghsbPML, 0.0, 1.0, 1000);
  DSP.DefineTriangleWaveform("Tri", swghsbPML, -1.0, 1.0, 1000);
  DSP.LoadWaveform("Tri");
  DSP.LoadWaveform("Ramp2");
  DSP.LoadWaveform("Ramp1");
  DSP.LoadWaveform("Wave");
  
  struct DSPSequenceSetupStruct waveSetup, rampSetup, triSetup;
  
  DSP.DefineSequence("Seq1", swghsbPML);
  
  // load awghsb seq with pattern "Ramp" as "MyRamp1" start in phase repeat infinite jump set flags to 0xFF
  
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
  DSP.AddWavelet("Seq1", waveSetup);
 CHECK(DSP.GetWaveletCount("Seq1") == S(1));
  
  // load awghsb seq with pattern "Tri" as "MyTri" start not in phase repeat 8 as loop 10 to "MyRamp" enable markers single shot  set flags to 0x00
  waveSetup.WaveformName      = "Tri";   	    
  waveSetup.WaveletName       = "MyTri";
  waveSetup.RepeatCount       = 8;
  waveSetup.ExtraSamples      = 0;                   
  waveSetup.LoopCount         = 10;
  waveSetup.LoopToWavelet     = "MyRamp1";
  waveSetup.EnableMarkers     = true;
  waveSetup.SingleShotMarkers = true;
  waveSetup.NotInPhase        = false;
  waveSetup.EndTriggerType    = DSP_TRIGGER_NEXT;
  waveSetup.JumpMode          = DSP_JUMP_IMMEDIATE;
  waveSetup.EnableJump        = false;
  waveSetup.Flag              = DSP_SEQUENCER_FLAG_ALL;
  waveSetup.AllFlagsValue     = 0x00000000;            
  DSP.AddWavelet("Seq1", waveSetup);
  CHECK(DSP.GetWaveletCount("Seq1") == S(2));
  
  // load awghsb seq with pattern "Ramp" repeat infinite set flag to 0 as "MyRamp2" end on trigger immediate set flag 2 to 1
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
  DSP.AddWavelet("Seq1", waveSetup);
  CHECK(DSP.GetWaveletCount("Seq1") == S(3));
  
  DSP.Connect(swghsbPML, DSP_TO_COAX1, DSP_MODE_SE);
  DSP.DisableLowSamplingMode(swghsbPML);
  DSP.SetSampleRate("Seq1", 100e6);
  DSP.SetCommonModeOffset(swghsbPML, 0.0);
  DSP.SetRange("Seq1", 1.0);
  DSP.SetGain(swghsbPML, 1.0, DSP_ANALOG_GAIN);
  DSP.SetGain(swghsbPML, 1.0, DSP_DIGITAL_GAIN);
  DSP.Select("Seq1", swghsbPML);
  
  DSPTriggerTypeS startTrigger(DSP_TRIGGER_START);
  DSPTriggerTypeS stepTrigger(DSP_TRIGGER_STEP);
  DSP.Prepare();
  
  struct DSPSequenceSetupStruct waveletSetup;
  waveletSetup = DSP.GetWaveletSettings("Seq1", 0);
  CHECK_EQUAL( StringS("Ramp1"),   waveletSetup.WaveformName );
  CHECK_EQUAL( StringS("MyRamp1"), waveletSetup.WaveletName  );
  CHECK_EQUAL( UnsignedS(0),       waveletSetup.RepeatCount  );
  CHECK_EQUAL( UnsignedS(0),       waveletSetup.LoopCount    );

  waveletSetup = DSP.GetWaveletSettings("Seq1", 1);
  CHECK_EQUAL( StringS("Tri"),     waveletSetup.WaveformName );
  CHECK_EQUAL( StringS("MyTri"),   waveletSetup.WaveletName  );
  CHECK_EQUAL( UnsignedS(8),       waveletSetup.RepeatCount  );
  CHECK_EQUAL( UnsignedS(10),      waveletSetup.LoopCount    );

  waveletSetup = DSP.GetWaveletSettings("Seq1", 2);
  CHECK_EQUAL( StringS("Ramp2"),   waveletSetup.WaveformName );
  CHECK_EQUAL( StringS("MyRamp2"), waveletSetup.WaveletName  );
  CHECK_EQUAL( UnsignedS(0),       waveletSetup.RepeatCount  );
  CHECK_EQUAL( UnsignedS(0),       waveletSetup.LoopCount    );

  // invalid wavelet index number; will cause fault
  // valid index is 0..2 for a sequence containing 3 wavelets
  waveletSetup = DSP.GetWaveletSettings("Seq1", 3);

  DSP.Start(swghsbPML);
  
  
  DSP.DeleteAllWaveforms();
  DSP.DeleteAllSequences();
  
  DSP.DisconnectTrigger(swghsbPML, startTrigger);
  DSP.DisconnectTrigger(swghsbPML, stepTrigger);
}



TEST(LoadWaveform)
{
  DumpDebug0("LoadWaveform");
  DSP.Initialize(awghsb0PML+awghsb2PML+awghsb3PML+swghsbPML);
  
  FloatM amp(2.0);
  FloatM offset(0.0);
  FloatM freq(15e6);
  FloatM phase(0.0);
  UnsignedM pts(1200);
  DSP.DefineSineWaveform("sine", swghsbPML, amp, offset, freq, phase, pts);
  DSP.SetSampleRate("sine", freq);
  //  DSP.LoadWaveform("sine");
  DumpDebug1ML("LoadWaveform() with SineWaveform  Amp:2.0  Range 2.0");
  DSP.LoadWaveform("sine", true);
  //  printf("---LoadNormalizedWaveform() with SineWaveform  Amp:2.0  Range 2.0 ---\n");
  //  DSP.LoadNormalizedWaveform("sine", true);

  DSP.Initialize(awghsb0PML+awghsb2PML+awghsb3PML+swghsbPML);

  DSP.DefineWaveform("Wave1", awghsb0PML);
  DSP.SetPoints("Wave1", 800);
  DSP.SetSampleRate("Wave1", 400e3);
  FloatM1D arbData( awghsb0PML.GetNumPins(), FloatM(2.0) );
  DumpDebug1ML("LoadWaveform() with ArbWaveform  Amp:2.0  Range 2.0");
  DSP.LoadWaveform("Wave1", arbData);
  DumpDebug1ML("LoadNormalizedWaveform() with ArbWaveform  Amp:2.0  Range 2.0");
  DSP.LoadNormalizedWaveform("Wave1", arbData, false);
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTRAINTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Constraints)
{
  DumpDebug0("Constraints");

  // variables
  FloatS1D dmin, dmax;
  UnsignedS1D umin, umax;

  DumpDebug1ML("Range : Single Ended ------REVISIT---------------------------");
  DSP.Connect(awghsb2PML, DSP_TO_DUT, DSP_MODE_SE);
  DSP.GetConstraints(awghsb2PML,  DSP_CONSTR_RANGE, dmax, dmin);
  CHECK_CLOSE(156.25e-3, dmin, 1.0e-6);
  CHECK_CLOSE(2.5,       dmax, 1.0e-6);
  DSP.SetDUTImpedance(awghsb2PML, 0.0);
  DSP.GetConstraints(awghsb2PML,  DSP_CONSTR_RANGE, dmax, dmin);
  CHECK_CLOSE(312.5e-3,  dmin, 1.0e-6);
  CHECK_CLOSE(5.0,       dmax, 1.0e-6);

  DumpDebug1ML("Range : Differential ------REVISIT---------------------------");
  DSP.SetDUTImpedance(awghsb2PML, 50);
  DSP.Connect(awghsb2PML, DSP_TO_DUT, DSP_MODE_DIFF);
  DSP.GetConstraints(awghsb2PML,  DSP_CONSTR_RANGE, dmax, dmin);
  CHECK_CLOSE(312.5e-3,  dmin, 1.0e-6);
  CHECK_CLOSE(5.0,       dmax, 1.0e-6);
  DSP.SetDUTImpedance(awghsb2PML, 0.0);
  DSP.GetConstraints(awghsb2PML,  DSP_CONSTR_RANGE, dmax, dmin);
  CHECK_CLOSE(625.0e-3,  dmin, 1.0e-6);
  CHECK_CLOSE(10.0,      dmax, 1.0e-6);


  DumpDebug1ML("Offset");
  DSP.SetDUTImpedance(awghsb2PML, 0.0);
  DSP.GetConstraints(awghsb2PML,  DSP_CONSTR_OFFSET, dmax, dmin);
  CHECK(dmin == -5);
  CHECK(dmax == 5);
  DSP.SetDUTImpedance(awghsb2PML, 50);
  DSP.GetConstraints(awghsb2PML,  DSP_CONSTR_OFFSET, dmax, dmin);
  CHECK(dmin == -2.5);
  CHECK(dmax == 2.5);

  DumpDebug1ML("Points");
  DSP.GetConstraints(awghsb2PML,  DSP_CONSTR_POINTS, umax, umin);
  CHECK(umin == 1);
  CHECK(umax == 16777216);

  DumpDebug1ML("Sample Rate");
  DSP.GetConstraints(awghsb2PML,  DSP_CONSTR_SAMPLE_RATE, dmax, dmin);
  CHECK(dmin == 1144.41);
  CHECK(dmax == 250e6);
}



TEST(SequencerFlags)
{
  DumpDebug0("SetSequencerFlags");
  DumpDebug1ML("Set  Sequencer Flag");
  DSP.SetSequencerFlag(awghsb3PML, DSP_SEQUENCER_FLAG_1, BoolM1D(awghsb3PML.GetNumPins(), BoolM(true)));
  DSP.SetSequencerFlag(awghsb3PML, DSP_SEQUENCER_FLAG_2, BoolM1D(awghsb3PML.GetNumPins(), BoolM(true)));

  DumpDebug1ML("Read Sequencer Flag");
  DSP.ReadSequencerFlag(awghsb3PML, DSPSequencerFlagM1D(awghsb3PML.GetNumPins(), DSPSequencerFlagM(DSP_SEQUENCER_FLAG_1)));
  // DSP.ReadSequencerFlag(PinM, DSPSequencerFlagM(DSP_SEQUENCER_FLAG_1));

  DumpDebug1ML("Read Sequencer Flag");
  DSP.ReadAllSequencerFlags(awghsb3PML);

  DumpDebug1ML("Wait for Sequencer Flag");
  DSP.WaitForSequencerFlag(awghsb3PML, DSP_SEQUENCER_FLAG_1, BoolM1D(awghsb3PML.GetNumPins(), BoolM(true)));

  DSPSequencerFlagS dspFlag(DSP_SEQUENCER_FLAG_1);
  BoolM1D           dspFlagVal(true);
  DSP.SetSequencerFlag(awghsb0PML, dspFlag, dspFlagVal);

}


//-------------------------------------------------------------------------------
// INVALID CONSTRAINTS
//-------------------------------------------------------------------------------
TEST(InvalidConstraints)
{
  DumpDebug0("InvalidConstraints");

  // connection
  DumpDebug1ML("Connect Path");
  DSP.Connect(swghsbPML, DSP_TO_COAX2 , DSP_MODE_DIFF);
  DumpDebug1ML("Connect Mode");
  DSP.Connect(swghsbPML, DSP_TO_DUT , DSP_MODE_DIFF_AC);

  // sample clock
  DumpDebug1ML("Clock Source");
  DSP.SetClockSource(swghsbPML, DSP_CLOCK_DUT);
  DSP.SetClockSource(swghsbPML, DSP_CLOCK_EXTERNAL);
  DSP.SetClockSource(swghsbPML, DSP_CLOCK_SYNCBUS);
  DumpDebug1ML("Clock Source Syncref");
  DSP.SetClockSourceSyncRef(swghsbPML, "banana");

  // offset mode
  DumpDebug1ML("Offset Mode");
  DSP.SetOffsetMode(swghsbPML, DSP_OFFSET_DUT);

  // range constraint
  DumpDebug1ML("Waveform Range");
  DSP.DefineWaveform("Wave2", swghsbPML);
  DSP.SetRange("Wave2", 25.0);
  DSP.Select("Wave2", swghsbPML);
#if 0
  DSP.SetDUTImpedance(swghsbPML, 0.0);
#endif
  DSP.Prepare();

  // offset constraint
  DumpDebug1ML("Waveform Offset");
  DSP.DefineRampWaveform("ramp1", swghsbPML, -1.0, 1.0, 400);
  DSP.LoadWaveform("ramp1", true);
  DSP.SetOffsetMode(swghsbPML, DSP_OFFSET_INTERNAL);
  DSP.SetCommonModeOffset(swghsbPML, 10.4);
  DSP.Select("ramp1", swghsbPML);
  DSP.Prepare();

  DSP.SetDUTImpedance(swghsbPML, 0);
  DSP.SetCommonModeOffset(swghsbPML, 10.4);
  DSP.SetDUTImpedance(swghsbPML, 50);
  
  DumpDebug1ML("Static Output");
  DSP.Connect(swghsbPML, DSP_TO_DUT, DSP_MODE_DIFF);
  DSP.SetCommonModeOffset(swghsbPML, 0);
  DSP.SetDUTImpedance(swghsbPML, 0);
  DSP.SetStaticDCOutput(swghsbPML, 10.1);

  DSP.SetDUTImpedance(swghsbPML, 50);
  DSP.SetStaticDCOutput(swghsbPML, 5.1);

  DSP.Connect(swghsbPML, DSP_TO_DUT, DSP_MODE_SE);
  DSP.SetStaticDCOutput(swghsbPML, 2.6);

  DSP.SetDUTImpedance(swghsbPML, 0);
  DSP.SetStaticDCOutput(swghsbPML, 5.1);

  DSP.SetDUTImpedance(swghsbPML, 50);
  DSP.Disconnect(swghsbPML, DSP_TO_DUT);  

  DumpDebug1ML("Gain");
  DSP.Connect(swghsbPML, DSP_TO_DUT, DSP_MODE_DIFF);
  DSP.SetDUTImpedance(swghsbPML, 0);
  DSP.SetGain(swghsbPML, 1.1, DSP_ANALOG_GAIN);

  DSP.SetDUTImpedance(swghsbPML, 50);
  DSP.SetGain(swghsbPML, 1.1, DSP_ANALOG_GAIN);

  DSP.Connect(swghsbPML, DSP_TO_DUT, DSP_MODE_SE);
  DSP.SetGain(swghsbPML, 1.1, DSP_ANALOG_GAIN);

  DSP.SetDUTImpedance(swghsbPML, 0);
  DSP.SetGain(swghsbPML, 1.1, DSP_ANALOG_GAIN);

  DSP.SetGain(swghsbPML, 1.1, DSP_DIGITAL_GAIN);
  DSP.SetGain(swghsbPML, 1.1);
  DSP.Disconnect(swghsbPML, DSP_TO_DUT);  
}



//-------------------------------------------------------------------------------
// INVALID TASKS
//-------------------------------------------------------------------------------
TEST(InvalidTasks)
{
  DumpDebug0("Invalid Tasks");

  DumpDebug1ML("Connect DUT Trigger");
  DSP.ConnectDUTTrigger(allAwghsbPML, DSP_TRIGGER_START, DSP_TRIGGER_RISING);
  DumpDebug1ML("Connect Internal Trigger");
  DSP.ConnectTrigger(allAwghsbPML, DSP_TRIGGER_START, 0, 0.0);
  DumpDebug1ML("Load Markers");
  UnsignedM2D data;
  DSP.LoadMarkers("wave", allAwghsbPML, DSP_MARKER_1, data);
  DumpDebug1ML("Clock Reference");
  DSP.SetClockReference(allAwghsbPML, DSP_CLOCK_REF_DDS1);

  //  DSP.Connect(swghsbPML, DSP_TO_COAX1, DSP_MODE_SE);
  //  CHECK(DSP.GetConnectState(swghsbPML, DSP_TO_COAX1) == EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON));
  //  CHECK(DSP.GetConnectMode(swghsbPML, DSP_TO_COAX1) == EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE));
  //  DSP.Disconnect(swghsbPML, DSP_TO_COAX1);
  //  CHECK(DSP.GetConnectState(swghsbPML, DSP_TO_COAX1) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
  //  DSP.Connect(swghsbPML, DSP_TO_COAX2, DSP_MODE_SE);
  //  CHECK(DSP.GetConnectState(swghsbPML, DSP_TO_COAX2) == EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON));
  //  CHECK(DSP.GetConnectMode(swghsbPML, DSP_TO_COAX2) == EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE));
  //  DSP.Disconnect(swghsbPML, DSP_TO_COAX2);
  //  CHECK(DSP.GetConnectState(swghsbPML, DSP_TO_COAX2) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
  //  DSP.Connect(swghsbPML, DSP_TO_COAX3, DSP_MODE_SE);
  //  CHECK(DSP.GetConnectState(swghsbPML, DSP_TO_COAX3) == EM1D<CONNECT_STATE>(CONNECT_ON, CONNECT_ON));
  //  CHECK(DSP.GetConnectMode(swghsbPML, DSP_TO_COAX3) == EM1D<DSP_CONNECT_MODE>(DSP_MODE_SE, DSP_MODE_SE));
  //  DSP.Disconnect(swghsbPML, DSP_TO_COAX3);
  //  CHECK(DSP.GetConnectState(swghsbPML, DSP_TO_COAX3) == EM1D<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));


}

TEST (Markers)
{
    DumpDebug0("Markers");

    DSP.Initialize(allAwghsbPML);  

    // awghsb waveform
    DSP.DefineSineWaveform("SourceWave", allAwghsbPML, 1.0, 0.0, 10e6, 0.0, 10000);
    DSP.Connect(allAwghsbPML, DSP_TO_DUT, DSP_MODE_SE);
    DSP.SetSampleRate("SourceWave", 10e6);
    DSP.LoadWaveform("SourceWave");
    DSP.SetRange("SourceWave", 1.0);
    DSP.SetLoopCount("SourceWave", 0);
    DSP.SetOffsetMode(allAwghsbPML, DSP_OFFSET_GROUND);
    
    UnsignedM2D markerData(allAwghsbPML.GetNumPins(), 10);
    
    DSP.LoadMarkers("SourceWave", allAwghsbPML, markerData);  

    DumpDebug1ML("Get Marker State");
    DSP.GetMarkerState(allAwghsbPML, DSP_MARKER_ALL);

    DSP.Select("SourceWave", allAwghsbPML);
    DSP.Prepare();

    //    StringM1D names = DSP.GetSelectedPatternNames(allAwghsbPML);
    //    names.Print();

    DSP.Start(allAwghsbPML);

    DSP.DeleteAllWaveforms();
    DSP.DeleteAllSequences();
}



TEST (Sine)
{
    DumpDebug0("Define Sine Waveform");

    FloatM    amp(1.0);
    FloatM    offset(0.0);
    FloatM    freq(15e6);
    FloatM    phase(0.0);

    DSP.DefineSineWaveform("sine1", awghsb023PML, amp, offset, freq, phase, 1000);

    CHECK_CLOSE (amp, DSP.GetSineAmplitude("sine1"), 0.001); 
    CHECK_CLOSE (offset, DSP.GetSineOffset("sine1"), 0.001); 
    CHECK_CLOSE (freq, DSP.GetSineFrequency("sine1"), 0.001); 
    CHECK_CLOSE (phase, DSP.GetSinePhase("sine1"), 0.001);
}

TEST (Ramp)
{
    DumpDebug0("Define Ramp Waveform");

    FloatM    startLevel(1.0);
    FloatM    stopLevel(0.0);

    DSP.DefineRampWaveform("ramp1", allAwghsbPML, startLevel, stopLevel, 1000);

    CHECK_CLOSE (startLevel, DSP.GetRampStartLevel("ramp1"), 0.001); 
    CHECK_CLOSE (stopLevel,  DSP.GetRampStopLevel ("ramp1"), 0.001); 
}


TEST (Triangle)
{
    DumpDebug0("Define Triangle Waveform");

    FloatM    startLevel(-1.0);
    FloatM    peakLevel(1.0);

    DSP.DefineTriangleWaveform("tri", swghsbPML, startLevel, peakLevel, 1000);

    CHECK_CLOSE (startLevel, DSP.GetTriangleStartLevel("tri"), 0.001); 
    CHECK_CLOSE (peakLevel,  DSP.GetTrianglePeakLevel ("tri"), 0.001); 
}

//-------------------------------------------------------------------------------
// ExtendedValidation
//-------------------------------------------------------------------------------
TEST (ExtendedValidation)
{
  DumpDebug0("ExtendedValidation");

  int hwType;

  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SWGHSB");
  UTL_AddValidationTypes("swghsbPin", &hwType, 1);

  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("AWGHSB");
  UTL_AddValidationTypes("awghsb0Pin", &hwType, 1);

  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("AWGHSB_BASELINE_2");
  UTL_AddValidationTypes("awghsb2Pin", &hwType, 1);

  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("AWGHSB_BASELINE_3");
  UTL_AddValidationTypes("awghsb3Pin", &hwType, 1);

  UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("awghsb")->GetPropertyManager()->SetExtendedValidation(true);

  DumpDebug1ML("enable upconvert on all  all awghsb channels");
  DSP.EnableUpconversionMode(allAwghsbPML, 10e6, DSP_Q_INVERTED);

  DSP.DefineRampWaveform("Ramp1", allAwghsbPML, -1.0, 1.0, 1000);
  DSP.DefineRampWaveform("Ramp2", allAwghsbPML, 0.0, 1.0, 1000);
  DSP.LoadWaveform("Ramp1");
  DSP.LoadWaveform("Ramp2");
  
  struct DSPSequenceSetupStruct waveSetup;
  
  DSP.DefineSequence("Seq1", allAwghsbPML);
  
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
  DSP.AddWavelet("Seq1", waveSetup);
  //  CHECK(DSP.GetWaveletCount("Seq1") == S(1));
  
  // load awghsb seq with pattern "Ramp" repeat infinite set flag to 0 as "MyRamp2" end on trigger immediate set flag 2 to 1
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
  DSP.AddWavelet("Seq1", waveSetup);
  //  CHECK(DSP.GetWaveletCount("Seq1") == S(2));

  
  DumpDebug1ML("SetFilter (should select AWGHSB_FILTER_10MHZ)");
  DSP.SetFilter("Seq1", DSP_FILTER_LOW_PASS, 5e6);

  DSPTriggerTypeS startTrigger(DSP_TRIGGER_START);
  DSPTriggerTypeS nextTrigger(DSP_TRIGGER_NEXT);
  DumpDebug1ML("ConnectTrigger START");
  DSP.ConnectTrigger(allAwghsbPML, startTrigger, "startSyncRef");
  DumpDebug1ML("ConnectTrigger NEXT");
  DSP.ConnectTrigger(allAwghsbPML, nextTrigger,  "nextSyncRef");

  DumpDebug1ML("LoadMarkers");
  UnsignedM2D markerDataM2D(allAwghsbPML.GetNumPins(), 0);
  DSP.LoadMarkers("Ramp1", allAwghsbPML, markerDataM2D);

  DSP.Connect(allAwghsbPML, DSP_TO_DUT, DSP_MODE_SE);
  DSP.DisableLowSamplingMode(allAwghsbPML);
  DSP.SetSampleRate("Seq1", 100e6);
  DSP.SetCommonModeOffset(allAwghsbPML, 0.0);
  DSP.SetRange("Seq1", 1.0);
  DSP.SetGain(allAwghsbPML, 1.0, DSP_ANALOG_GAIN);
  DSP.Select("Seq1", allAwghsbPML);
  
  DumpDebug1ML("Prepare");
  DSP.Prepare();

  //  DumpDebug1ML("SetSequencerJump");  FIXME
  //  StringM1D labelM1D = M1D("MyRamp1", "MyRamp2");
  //  DSP.SetSequencerJump(awghsb0PML, labelM1D);    

  DumpDebug1ML("GetFilter");
  //  CHECK(DSP.GetFilter("Seq1", swghsbPML) == EM1D<DSP_FILTER_TYPE>(DSP_FILTER_LOW_PASS, DSP_FILTER_LOW_PASS));
  //  CHECK(DSP.GetFilterFrequency("Seq1", swghsbPML) == M1D(5000000.0, 5000000.0));

  DumpDebug1ML("Start");
  DSP.Start(allAwghsbPML);
  
  DumpDebug1ML("DisconnectTrigger START");
  DSP.DisconnectTrigger(allAwghsbPML, startTrigger);
  DumpDebug1ML("DisconnectTrigger NEXT");
  DSP.DisconnectTrigger(allAwghsbPML, nextTrigger);
  DumpDebug1ML("ClearMarkers (ALL)");
  DSP.ClearMarker("Ramp1", allAwghsbPML);  
  DumpDebug1ML("ClearMarkers (single)");
  DSP.ClearMarker("Ramp1", allAwghsbPML, DSPMarkerS(DSP_MARKER_1));    // identical to ClearMarkers ALL


  DumpDebug1ML("disable upconvert on all awghsb channels");
  DSP.DisableUpconversionMode(allAwghsbPML);

  // some house cleaning
  DSP.DeleteAllWaveforms();
  DSP.DeleteAllSequences();
 
}

TEST (SPR138952)
{
    DumpDebug0("SPR138952 Loop counts cannot be set for sinewaves on SWGHSB");
    
    FloatM amp(1.0);
    FloatM offset(0.0);
    FloatM freq(15e6);
    FloatM phase(0.0);
    UnsignedM pts(1200);
    DSP.DefineSineWaveform("sine1", swghsbPML, amp, offset, freq, phase, pts);
    DSP.SetSampleRate("sine1", 100e6);
    DSP.SetRange("sine1", 1.0);
    DSP.SetLoopCount("sine1", 10);
    DSP.LoadWaveform("sine1");

    DSP.Select("sine1", swghsbPML);
    DSP.Prepare();
}


TEST (SPR134467)
{
    DumpDebug0("SPR134467 Default Gain and Range should not cause errors");

    FloatM1D SinewaveData;
    SinewaveData = MATH.SineBin(IntS(1024), FloatM(1.0), FloatM(11.0));

    //    DSP.Initialize(allAwghsbPML);  
    DSP.Connect(allAwghsbPML, DSP_TO_DUT, DSP_MODE_SE);

    // awghsb waveform
    DSP.DefineWaveform("SourceWave", allAwghsbPML);
    DSP.SetLoopCount  ("SourceWave", 0);
    DSP.SetSampleRate ("SourceWave", 500 kHz);

    DSP.LoadWaveform  ("SourceWave", SinewaveData);

    //    DSP.SetOffsetMode(allAwghsbPML, DSP_OFFSET_GROUND);

    //DSP.SetRange("SourceWave", 1.0);
    //DSP.SetGain(allAwghsbPML, DSP_DIGITAL_GAIN, 1.0);
    //DSP.SetGain(allAwghsbPML, DSP_ANALOG_GAIN,  1.0);

    DSP.Select("SourceWave", allAwghsbPML);
    DSP.Prepare();
}





//------------------------------------------------------------------------------
// Sequence
//------------------------------------------------------------------------------
TEST(SPR134839)
{
    DumpDebug0("SPR134839 ~UTL_SEQUENCE should delete its wavelets");

    struct DSPSequenceSetupStruct WaveletSetup;

    DSP.Initialize(swghsbPML);
    DSP.DeleteAllWaveforms();
    DSP.DeleteAllSequences();
    
    // sequencer flags are not set
    UnsignedM1D seqFlags = DSP.ReadAllSequencerFlags(swghsbPML);
    CHECK(seqFlags == UnsignedM1D(swghsbPML.GetNumPins(),0x00000000));

    // define sequence
    DSP.DefineSequence("Seq1", swghsbPML);
    DSP.DefineSineWaveform("Wave", swghsbPML, 0.2, 0.0, 200.0E6, 0.0, 1000);
    DSP.DefineRampWaveform("Ramp1", swghsbPML, -1.0, -1.0, 1000);
    DSP.DefineRampWaveform("Ramp2", swghsbPML, 1.0, 1.0, 1000);
    DSP.DefineTriangleWaveform("Tri", swghsbPML, -1.0, 1.0, 1000);
    DSP.LoadWaveform("Tri");
    DSP.LoadWaveform("Ramp2");
    DSP.LoadWaveform("Ramp1");
    DSP.LoadWaveform("Wave");
    
    // load awghsb seq with pattern "Ramp1" as "Label_Ramp1" repeat 1 set flags to 0xFF
    WaveletSetup.WaveformName      = "Ramp1";   	    
    WaveletSetup.WaveletName       = "Label_Ramp1";          // ... as <JumpToWave>			       
    WaveletSetup.RepeatCount       = 1;                      // ... repeat <RepeatCount> plus <ExtraSamples>   
    WaveletSetup.ExtraSamples      = 0;                      // ... repeat <RepeatCount> plus <ExtraSamples>   
    WaveletSetup.LoopToWavelet     = NULL;                   // ... loop to <LoopToWavelet> 
    WaveletSetup.LoopCount         = 0;                      // ........for <LoopCount>    
    WaveletSetup.EnableMarkers     = true;                   // ... enable marker 
    WaveletSetup.SingleShotMarkers = false;                  // ......... single shot		       
    WaveletSetup.NotInPhase        = true;                   // ... start <not> in phase
    WaveletSetup.EndTriggerType    = DSP_TRIGGER_NEXT;       // ... end on trigger <JumpMode>		       
    WaveletSetup.JumpMode          = DSP_JUMP_IMMEDIATE;     // ......... <JumpMode>		       
    WaveletSetup.EnableJump        = false;                  // ... sequencer jump			       
    WaveletSetup.Flag              = DSP_SEQUENCER_FLAG_ALL; // ... set flags to <AllFlagsValue>		       
    WaveletSetup.AllFlagsValue     = 0x000000FF;             // ... set flags to <AllFlagsValue>                 
    DSP.AddWavelet("Seq1", WaveletSetup);
    CHECK(DSP.GetWaveletCount("Seq1") == S(1));
    
    // load awghsb seq with pattern "Ramp2" repeat forever as "MyRamp2"
    WaveletSetup.WaveformName      = "Ramp2";   	    
    WaveletSetup.WaveletName       = "MyRamp2";
    WaveletSetup.RepeatCount       = 1;
    WaveletSetup.ExtraSamples      = 0;                   
    WaveletSetup.LoopCount         = 0; 
    WaveletSetup.LoopToWavelet     = NULL;                  
    WaveletSetup.EnableMarkers     = false;                 
    WaveletSetup.SingleShotMarkers = false;
    WaveletSetup.NotInPhase        = false;
    WaveletSetup.EndTriggerType    = DSP_TRIGGER_NONE;
    WaveletSetup.JumpMode          = DSP_JUMP_SEAMLESS;
    WaveletSetup.EnableJump        = false;                  
    WaveletSetup.Flag              = DSP_SEQUENCER_FLAG_ALL;
    WaveletSetup.AllFlagsValue     = 0x00000011;            
    DSP.AddWavelet("Seq1", WaveletSetup);
    CHECK(DSP.GetWaveletCount("Seq1") == S(2));
    
    // load awghsb seq with pattern "Tri" repeat 4 set flag to 0 as "MyTri"
    WaveletSetup.WaveformName      = "Tri";   	    
    WaveletSetup.WaveletName       = "MyTri";
    WaveletSetup.RepeatCount       = 0;
    WaveletSetup.ExtraSamples      = 0;                   
    WaveletSetup.LoopCount         = 0;                   
    WaveletSetup.LoopToWavelet     = NULL;                  
    WaveletSetup.EnableMarkers     = true;
    WaveletSetup.SingleShotMarkers = false;                  
    WaveletSetup.NotInPhase        = true;
    WaveletSetup.EndTriggerType    = DSP_TRIGGER_NONE;
    WaveletSetup.JumpMode          = DSP_JUMP_IMMEDIATE;
    WaveletSetup.EnableJump        = false;
    WaveletSetup.Flag              = DSP_SEQUENCER_FLAG_1;
    WaveletSetup.FlagValue         = true;
    DSP.AddWavelet("Seq1", WaveletSetup);
    CHECK(DSP.GetWaveletCount("Seq1") == S(3));
    
    DSP.Connect(swghsbPML, DSP_TO_DUT, DSP_MODE_SE);
    DSP.Connect(swghsbPML, DSP_TO_COAX1, DSP_MODE_SE);
    DSP.DisableLowSamplingMode(swghsbPML);
    DSP.SetSampleRate("Seq1", 100e6);
    DSP.SetOffsetMode      (swghsbPML, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset(swghsbPML, 0.0);              
    DSP.SetRange("Seq1", 1.0);
    FloatM1D gain(swghsbPML.GetNumPins(), 1.0);
    DSP.SetGain(swghsbPML, gain, DSP_ANALOG_GAIN);
    DSP.SetGain(swghsbPML, gain, DSP_DIGITAL_GAIN);
    DSP.Select("Seq1", swghsbPML);
    DSP.Prepare(); 

    DSP.Start(swghsbPML);
    
    // test done !!!    disconnect and clear all waveforms
    DSP.Disconnect(swghsbPML, DSP_TO_COAX1);

    DSP.DeleteAllSequences();
}

TEST (SPR141027)
{
    DumpDebug0("SPR141027 Loop counts cannot exceed 65534");
    
    DSP.DefineRampWaveform("spr141027_ramp", swghsbPML, -1.0, 1.0, 4);
    DSP.SetSampleRate     ("spr141027_ramp", 100e6);
    DSP.SetRange          ("spr141027_ramp", 1.0);
    DSP.LoadWaveform      ("spr141027_ramp");

    DSP.SetLoopCount      ("spr141027_ramp", 65535);
    DSP.Select("spr141027_ramp", swghsbPML);
    DSP.Prepare();

    DSP.SetLoopCount      ("spr141027_ramp", 65534);
    DSP.Select("spr141027_ramp", swghsbPML);
    DSP.Prepare();

    DSP.DeleteWaveform("spr141027_ramp");
    
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SPR 147273 - 10 us delay for sine waveforms in swghsb
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SPR147273)
{
	DumpDebug0("SPR147273 10 us delay");
	DSP.DefineSineWaveform("sinewave_1", swghsbPML, 0.5, 0.0, 10e3, 0.0, 1024);
	DSP.LoadWaveform("sinewave_1");
	DSP.Select("sinewave_1", swghsbPML);
	DSP.Prepare();
	TIME.StopTimer();
    // Delay will be 20ms from the clock setup in simulation.  
    // Prior to RFTTR speed up this was hidden by a following AWGHSB Dac setting that set a small value for the delay.
	// BADCHECK:: CHECK_CLOSE(0.01 msec, UTL_DELAY_MANAGER::GetDelayManager()->GetLastQueuedDelay(), 1 usec);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SPR 160518 - SE/DIFF PREPARE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SPR160518)
{
	DumpDebug0("SPR160518 SE/DIFF PREPARE");
	DSP.Connect(awghsb2PML, DSP_TO_DUT, DSP_MODE_SE);
	DSP.DefineWaveform("wave1", awghsb2PML);
	DSP.SetRange("wave1", 2.5);
	DSP.SetSampleRate("wave1", 100e6);
	FloatM1D data1(128, 1.0);
	DSP.LoadNormalizedWaveform("wave1", data1);
	DSP.Select("wave1", awghsb2PML);
	DSP.Connect(awghsb0PML, DSP_TO_DUT, DSP_MODE_DIFF);
	DSP.DefineWaveform("wave2", awghsb0PML);
	DSP.SetRange("wave2", 5.0);
	DSP.SetSampleRate("wave2", 100e6);
	FloatM1D data2(128, 1.0);
	DSP.LoadNormalizedWaveform("wave2", data2);
  DSP.Select("wave2", awghsb0PML);
  DSP.Prepare();
}

//------------------------------------------------------------------------------
// SPR 145778 - SWG sequencing repeat count and loop count need bounds checking
//------------------------------------------------------------------------------
TEST(SPR145778)
{
    DumpDebug0("SPR145778 SWG sequencing repeat count and loop count need bounds checking");

    struct DSPSequenceSetupStruct WaveletSetup;

    DSP.Initialize(swghsbPML);
    DSP.DeleteAllWaveforms();
    DSP.DeleteAllSequences();
    
    // sequencer flags are not set
    UnsignedM1D seqFlags = DSP.ReadAllSequencerFlags(swghsbPML);
    CHECK(seqFlags == UnsignedM1D(swghsbPML.GetNumPins(),0x00000000));

    // define sequence
    DSP.DefineSequence("Seq1", swghsbPML);
    DSP.DefineSineWaveform("Wave", swghsbPML, 0.2, 0.0, 200.0E6, 0.0, 1000);
    DSP.DefineRampWaveform("Ramp1", swghsbPML, -1.0, -1.0, 1000);
    DSP.DefineRampWaveform("Ramp2", swghsbPML, 1.0, 1.0, 1000);
    DSP.DefineRampWaveform("Ramp3", swghsbPML, 1.0, 1.0, 1000);
    DSP.DefineRampWaveform("Ramp4", swghsbPML, 1.0, 1.0, 1000);
    DSP.DefineTriangleWaveform("Tri", swghsbPML, -1.0, 1.0, 1000);
    DSP.LoadWaveform("Tri");
    DSP.LoadWaveform("Ramp4");
    DSP.LoadWaveform("Ramp3");
    DSP.LoadWaveform("Ramp2");
    DSP.LoadWaveform("Ramp1");
    DSP.LoadWaveform("Wave");
    
    // load awghsb seq with pattern "Ramp1" as "Label_Ramp1" repeat 1 set flags to 0xFF
    WaveletSetup.WaveformName      = "Ramp1";   	    
    WaveletSetup.WaveletName       = "Label_Ramp1";          // ... as <JumpToWave>			       
    WaveletSetup.RepeatCount       = 1;                      // ... repeat <RepeatCount> plus <ExtraSamples>   
    WaveletSetup.ExtraSamples      = 0;                      // ... repeat <RepeatCount> plus <ExtraSamples>   
    WaveletSetup.LoopToWavelet     = NULL;                   // ... loop to <LoopToWavelet> 
    WaveletSetup.LoopCount         = 0;                      // ........for <LoopCount>    
    WaveletSetup.EnableMarkers     = true;                   // ... enable marker 
    WaveletSetup.SingleShotMarkers = false;                  // ......... single shot		       
    WaveletSetup.NotInPhase        = true;                   // ... start <not> in phase
    WaveletSetup.EndTriggerType    = DSP_TRIGGER_NEXT;       // ... end on trigger <JumpMode>		       
    WaveletSetup.JumpMode          = DSP_JUMP_IMMEDIATE;     // ......... <JumpMode>		       
    WaveletSetup.EnableJump        = false;                  // ... sequencer jump			       
    WaveletSetup.Flag              = DSP_SEQUENCER_FLAG_ALL; // ... set flags to <AllFlagsValue>		       
    WaveletSetup.AllFlagsValue     = 0x000000FF;             // ... set flags to <AllFlagsValue>                 
    DSP.AddWavelet("Seq1", WaveletSetup);
    CHECK(DSP.GetWaveletCount("Seq1") == S(1));
    
    // load awghsb seq with pattern "Ramp2" repeat 1023 times as "MyRamp2"
    WaveletSetup.WaveformName      = "Ramp2";   	    
    WaveletSetup.WaveletName       = "MyRamp2";
    WaveletSetup.RepeatCount       = 1023;
    WaveletSetup.ExtraSamples      = 0;                   
    WaveletSetup.LoopCount         = 0; 
    WaveletSetup.LoopToWavelet     = NULL;                  
    WaveletSetup.EnableMarkers     = false;                 
    WaveletSetup.SingleShotMarkers = false;
    WaveletSetup.NotInPhase        = false;
    WaveletSetup.EndTriggerType    = DSP_TRIGGER_NONE;
    WaveletSetup.JumpMode          = DSP_JUMP_SEAMLESS;
    WaveletSetup.EnableJump        = false;                  
    WaveletSetup.Flag              = DSP_SEQUENCER_FLAG_ALL;
    WaveletSetup.AllFlagsValue     = 0x00000011;            
    DSP.AddWavelet("Seq1", WaveletSetup);
    CHECK(DSP.GetWaveletCount("Seq1") == S(2)); 
    
    // load awghsb seq with pattern "Ramp3" repeat 1024 as "MyRamp3"
    WaveletSetup.WaveformName      = "Ramp3";   	    
    WaveletSetup.WaveletName       = "MyRamp3";
    WaveletSetup.RepeatCount       = 1024;
    WaveletSetup.ExtraSamples      = 0;                   
    WaveletSetup.LoopCount         = 0; 
    WaveletSetup.LoopToWavelet     = NULL;                  
    WaveletSetup.EnableMarkers     = false;                 
    WaveletSetup.SingleShotMarkers = false;
    WaveletSetup.NotInPhase        = false;
    WaveletSetup.EndTriggerType    = DSP_TRIGGER_NONE;
    WaveletSetup.JumpMode          = DSP_JUMP_SEAMLESS;
    WaveletSetup.EnableJump        = false;                  
    WaveletSetup.Flag              = DSP_SEQUENCER_FLAG_ALL;
    WaveletSetup.AllFlagsValue     = 0x00000011;            
    DSP.AddWavelet("Seq1", WaveletSetup); // should throw error since repeat count is too large
    CHECK(DSP.GetWaveletCount("Seq1") == S(3)); 
    
    // load awghsb seq with pattern "Ramp4" loop count 1023 as "MyRamp4"
    WaveletSetup.WaveformName      = "Ramp4";   	    
    WaveletSetup.WaveletName       = "MyRamp4";
    WaveletSetup.RepeatCount       = 1;
    WaveletSetup.ExtraSamples      = 0;                   
    WaveletSetup.LoopCount         = 1023; 
    WaveletSetup.LoopToWavelet     = NULL;                  
    WaveletSetup.EnableMarkers     = false;                 
    WaveletSetup.SingleShotMarkers = false;
    WaveletSetup.NotInPhase        = false;
    WaveletSetup.EndTriggerType    = DSP_TRIGGER_NONE;
    WaveletSetup.JumpMode          = DSP_JUMP_SEAMLESS;
    WaveletSetup.EnableJump        = false;                  
    WaveletSetup.Flag              = DSP_SEQUENCER_FLAG_ALL;
    WaveletSetup.AllFlagsValue     = 0x00000011;            
    DSP.AddWavelet("Seq1", WaveletSetup); // should throw error since loop count is too large
    CHECK(DSP.GetWaveletCount("Seq1") == S(4)); 
        
    DSP.Connect(swghsbPML, DSP_TO_DUT, DSP_MODE_SE);
    DSP.Connect(swghsbPML, DSP_TO_COAX1, DSP_MODE_SE);
    DSP.DisableLowSamplingMode(swghsbPML);
    DSP.SetSampleRate("Seq1", 100e6);
    DSP.SetOffsetMode      (swghsbPML, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset(swghsbPML, 0.0);              
    DSP.SetRange("Seq1", 1.0);
    FloatM1D gain(swghsbPML.GetNumPins(), 1.0);
    DSP.SetGain(swghsbPML, gain, DSP_ANALOG_GAIN);
    DSP.SetGain(swghsbPML, gain, DSP_DIGITAL_GAIN);
    DSP.Select("Seq1", swghsbPML);
    DSP.Prepare(); 

    DSP.Start(swghsbPML);
    
    // test done !!!    disconnect and clear all waveforms
    DSP.Disconnect(swghsbPML, DSP_TO_COAX1);

    DSP.DeleteAllSequences();
}


#ifdef DUMP_PROPERTIES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DUMP
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Dump)
{
  DumpDebug0("Dump");

  // dump properties
  UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("dsp")->GetPropertyManager()->DumpProperty(cout, UTL_PROPERTY_DUMP_ALL, swghsbPML);
}
#endif


