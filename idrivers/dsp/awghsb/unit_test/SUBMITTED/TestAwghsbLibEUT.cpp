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

#include <Unison.h>
#include <PinSupport.h>
#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"

//
#include "IDriver.h"
#include "AwgHsb/AwgHsbIDriver.h"
#include "DigHsb/DigHsbIDriver.h"
//#include "IDrivers/Core/MathLib/MathLib.h"
#include "fftw/signalGeneration.h"
#include "fftw/dspFunctions.h"

// StepTech Legacy IDrivers
#include "AwgHsb/AwgHsb.h"
#include "AwgHsb/AwgHsbBoard.h"
#include "InitTester.h"

#include <EVO_SyncReference.hxx>


namespace {

    bool PrepSyncTable(const char *Name)
    {
        bool ret = false;
        BaseSymbol *symb = TR_FindSymbol(Name);
	if (symb != NULL) 
	{
	    //          ev_RunTime.RegisterSyncRef((EVO_SyncReference *) symb);
            ret = ((EVO_SyncReference *) symb) -> Execute();
	}
	return ret;
    }
}

//-------------------------------------------------------------------------------
// SUPPORT
//-------------------------------------------------------------------------------
FloatS    S   (double v1)                                  
    { FloatS    v;      v = v1;                                                                                 return v; }
UnsignedS S   (int v1)                                      
    { UnsignedS v;      v = v1;                                                                                 return v; }
StringS   S   (const char* v1)                              
    { StringS   v;      v = v1;                                                                                 return v; }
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
FloatM1D    M1D (double v1, double v2, double v3, double v4)  
    { FloatM1D    v(2);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    v[SITE_1][1] = v3;    v[SITE_2][1] = v4;    return v; }
StringM1D   M1D (const char* v1, const char* v2)              
    { StringM1D   v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }
UnsignedM1D M1D (unsigned v1, unsigned v2)                    
    { UnsignedM1D v(1);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;                                                return v; }

FloatM2D  M2D  
    (double v1, double v2, double v3, double v4) { FloatM2D  v(2,2); v[SITE_1][0][0] = v1; v[SITE_1][0][1] = v2; v[SITE_2][0][0] = v3; v[SITE_2][0][1] = v4; return v; }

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




//-------------------------------------------------------------------------------
// TESTS
//-------------------------------------------------------------------------------
TEST(PrepSyncTable)
{
  // display test
  printf("##### PrepSyncTable ###############################################\n");
  CHECK(PrepSyncTable("MySyncTable"));
}

//-------------------------------------------------------------------------------
// PINS
//-------------------------------------------------------------------------------
TEST(Pins)
{
  // display test
  printf("##### Pins ########################################################\n");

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
    // display test
    printf("##### NoOp           ##############################################\n");
    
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
    // display test
    printf("##### Invalid Properties ##########################################\n");
    
    UnsignedM2D dataM2D, simDataM2D;
    FloatM1D    dataM1D;
    DSP.DefineSineWaveform("Wave", awghsb0PML, 0.2, 0.0, 200.0, 0.0, 1000);
    DSP.LoadWaveform("Wave");
    
    printf("----- Set Sample Clock Source Sync Ref ----------------------------\n");
    DSP.SetClockSourceSyncRef(awghsb0PML, "sync1");
    printf("----- Get Sample Clock Source Sync Ref ----------------------------\n");
    DSP.GetClockSourceSyncRef(awghsb0PML);
    printf("----- Set Sample Clock Reference Sync Ref -------------------------\n");
    DSP.SetClockReferenceSyncRef(awghsb0PML, "sync1");
    printf("----- Get Sample Clock Reference Sync Ref -------------------------\n");
    DSP.GetClockReferenceSyncRef(awghsb0PML);
    printf("----- Set Output Clock --------------------------------------------\n");
    FloatM1D clkFreq(awghsb0PML.GetNumPins(), FloatM(75e6));
    DSP.SetOutputClock(awghsb0PML, UTL::DSP_CLOCK_MODE_SQUARE, clkFreq);
    printf("----- Get Output Clock Mode ---------------------------------------\n");
    DSP.GetOutputClockMode(awghsb0PML);
    printf("----- Get Output Clock Freqency -----------------------------------\n");
    DSP.GetOutputClockFrequency(awghsb0PML);
    printf("----- Enable Low Precision Mode -----------------------------------\n");
    DSP.EnableLowPrecisionMode(awghsb0PML);
    printf("----- Disable Low Precision Mode ----------------------------------\n");
    DSP.DisableLowPrecisionMode(awghsb0PML);
    printf("----- Get Low Precision Mode --------------------------------------\n");
    DSP.GetLowPrecisionMode(awghsb0PML);
    printf("----- Enable Down Conversion Mode ---------------------------------\n");
    FloatM1D carrierFreq(awghsb0PML.GetNumPins(), 10e6);
    FloatM1D IF(awghsb0PML.GetNumPins(), 10e6);
    DSP.EnableDownconversionMode(awghsb0PML, carrierFreq, IF);
    printf("----- Disable Down Conversion Mode --------------------------------\n");
    DSP.DisableDownconversionMode(awghsb0PML);
    printf("----- Get Down Conversion Mode ------------------------------------\n");
    DSP.GetDownconversionMode(awghsb0PML);
    printf("----- Get Decimation Ratio ----------------------------------------\n");
    DSP.GetDecimationRatio(awghsb0PML);
    printf("----- Get LOFrequency ---------------------------------------------\n");  // no LOFrequency for awghsb  LO = carrier - IF and no IF for awghsb
    DSP.GetLOFrequency(awghsb0PML);
    printf("----- Get IF ------------------------------------------------------\n");
    DSP.GetIF(awghsb0PML);
    printf("----- SetInvalidMeasureValue --------------------------------------\n");
    DSP.SetInvalidMeasureValue(awghsb0PML, dataM1D);
    printf("----- GetInvalidMeasureValue --------------------------------------\n");
    DSP.GetInvalidMeasureValue(awghsb0PML);
    printf("----- Generate Triggers -------------------------------------------\n");
    DSP.GenerateInternalTriggers(awghsb0PML);
    printf("----- Read Overrange flags ----------------------------------------\n");
    DSP.ReadOverrangeFlag(awghsb0PML);
    printf("----- Set Band Reject Filter --------------------------------------\n");
    DSP.SetBandRejectFilter("Wave", DSP_FILTER_BAND_REJECT);
    printf("----- Get Band Reject Filter --------------------------------------\n");
    DSP.GetBandRejectFilter("Wave", awghsb0PML);
    printf("----- Set Trigger Delay -------------------------------------------\n");
    DSP.SetTriggerDelay(awghsb0PML, FloatS(1.0));
    printf("----- Set Trigger Delay -------------------------------------------\n");
    DSP.GetTriggerDelay(awghsb0PML);

    printf("----- Get Marker State --------------------------------------------\n");
    DSP.GetMarkerState(awghsb0PML, DSPMarkerS(UTL::DSP_MARKER_ALL));
    printf("----- Read Marker -------------------------------------------------\n");
    DSP.ReadMarkers("Wave", awghsb0PML, DSPMarkerS(UTL::DSP_MARKER_ALL), dataM2D, simDataM2D);
}

//-------------------------------------------------------------------------------
// Init
//-------------------------------------------------------------------------------
TEST(Initialization)
{
    // display test
    printf("##### Initialization ##############################################\n");
    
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
}


//-------------------------------------------------------------------------------
// Properties
//-------------------------------------------------------------------------------
TEST(Properties)
{
    // display test
    printf("##### Properties ##################################################\n");

    printf("----- Set\\Get ClockSource   ----------------------------------------\n");
    DSP.SetClockSource(swghsbPML, DSP_CLOCK_INTERNAL);
    CHECK(DSP.GetClockSource(swghsbPML) == EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_INTERNAL, DSP_CLOCK_INTERNAL));
    DSP.SetClockSource(swghsbPML, DSP_CLOCK_DUT);
    CHECK(DSP.GetClockSource(swghsbPML) == EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_DUT,      DSP_CLOCK_DUT     ));
    DSP.SetClockSource(swghsbPML, DSP_CLOCK_EXTERNAL);
    CHECK(DSP.GetClockSource(swghsbPML) == EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_EXTERNAL, DSP_CLOCK_EXTERNAL));
    DSP.SetClockSource(swghsbPML, DSP_CLOCK_SYNCBUS);
    //    CHECK(DSP.GetClockSource(swghsbPML) == EM1D<DSP_CLOCK_SOURCE>(DSP_CLOCK_SYNCBUS,  DSP_CLOCK_SYNCBUS ));

    // low sampling mode
    printf("----- Get\\Enable\\Disable LowSamplingMode  -------------------------\n");
    CHECK(DSP.GetLowSamplingMode(swghsbPML) == M1D(false, false));
    DSP.EnableLowSamplingMode(swghsbPML);
    CHECK(DSP.GetLowSamplingMode(swghsbPML) == M1D(true, true));
    DSP.DisableLowSamplingMode(swghsbPML);
    CHECK(DSP.GetLowSamplingMode(swghsbPML) == M1D(false, false));
    
    // dut impedance
    printf("----- Set\\Get DUTImpedance ----------------------------------------\n");
    CHECK(DSP.GetDUTImpedance(swghsbPML) == M1D(50.0, 50.0));
    DSP.SetDUTImpedance(swghsbPML, 0.0);
    CHECK(DSP.GetDUTImpedance(swghsbPML) == M1D(0.0, 0.0));
    
    // offset mode
    printf("----- Set\\Get OffsetMode  -----------------------------------------\n");
    CHECK(DSP.GetOffsetMode(swghsbPML) == EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_GROUND, DSP_OFFSET_GROUND));
    DSP.SetOffsetMode(swghsbPML, DSP_OFFSET_INTERNAL);
    CHECK(DSP.GetOffsetMode(swghsbPML) == EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_INTERNAL, DSP_OFFSET_INTERNAL));
    DSP.SetOffsetMode(swghsbPML, DSP_OFFSET_GROUND);
    CHECK(DSP.GetOffsetMode(swghsbPML) == EM1D<DSP_OFFSET_MODE>(DSP_OFFSET_GROUND, DSP_OFFSET_GROUND));
    
    // offset
    printf("----- Set\\Get Offset ----------------------------------------------\n");
    CHECK(DSP.GetCommonModeOffset(swghsbPML) == M1D(0.0, 0.0));
    DSP.SetCommonModeOffset(swghsbPML, 1.0);
    CHECK(DSP.GetCommonModeOffset(swghsbPML) == M1D(1.0, 1.0));
    DSP.SetCommonModeOffset(swghsbPML, 0.0);
    CHECK(DSP.GetCommonModeOffset(swghsbPML) == M1D(0.0, 0.0));
    
    // timeout
    printf("----- Set\\Get Timeout ---------------------------------------------\n");
    DSP.SetTimeout(2.2);
    CHECK(DSP.GetTimeout() == S(2.2));
    DSP.SetTimeout(1.0);
    CHECK(DSP.GetTimeout() == S(1.0));
    
    // upconversion - Enable/Disable
    printf("----- Enable\\Disable\\Get Upconvert --------------------------------\n");
    DSP.EnableUpconversionMode(swghsbPML, 30e6, DSP_Q_NORMAL);
    CHECK(DSP.GetUpconversionMode(swghsbPML) == M1D(true, true));
    CHECK(DSP.GetQInversion(swghsbPML) == EM1D<DSP_Q_INVERSION>(DSP_Q_NORMAL, DSP_Q_NORMAL));
    CHECK(DSP.GetCarrier(swghsbPML) == M1D(30e6, 30e6));
    DSP.EnableUpconversionMode(swghsbPML, 50e6, DSP_Q_INVERTED);
    CHECK(DSP.GetCarrier(swghsbPML) == M1D(50e6, 50e6));
    CHECK(DSP.GetUpconversionMode(swghsbPML) == M1D(true, true));
    CHECK(DSP.GetQInversion(swghsbPML) == EM1D<DSP_Q_INVERSION>(DSP_Q_INVERTED, DSP_Q_INVERTED));
    DSP.DisableUpconversionMode(swghsbPML);
    CHECK(DSP.GetUpconversionMode(swghsbPML) == M1D(false, false));
    
    // upconversion - interpolation mode/ratio
    printf("----- Enable\\Disable\\Get Interpolation ----------------------------\n");
    DSP.EnableInterpolationMode(swghsbPML);
    CHECK(DSP.GetInterpolationMode(swghsbPML) == M1D(true, true));
    DSP.DisableInterpolationMode(swghsbPML);
    CHECK(DSP.GetInterpolationMode(swghsbPML) == M1D(false, false));
    DSP.SetInterpolationRatio(swghsbPML, 4);
    CHECK(DSP.GetInterpolationRatio(swghsbPML) == M1D((unsigned int)4, (unsigned int)4));
    DSP.SetInterpolationRatio(swghsbPML, 1);
    CHECK(DSP.GetInterpolationRatio(swghsbPML) == M1D((unsigned int)1, (unsigned int)1));
    
    // connect path and mode
    printf("----- Connect\\Disconnect ------------------------------------------\n");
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
    
    printf("----- Set\\Get Gain  -----------------------------------------------\n");
    DSP.SetGain(swghsbPML, 0.5, DSP_ANALOG_GAIN);
    CHECK(DSP.GetGain(swghsbPML, DSP_ANALOG_GAIN) == M1D(0.5, 0.5));
    DSP.SetGain(swghsbPML, 1.0, DSP_ANALOG_GAIN);  
    CHECK(DSP.GetGain(swghsbPML, DSP_ANALOG_GAIN) == M1D(1.0, 1.0));

    printf("----- ConnectTrigger\\DisconnectTrigger ----------------------------\n");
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
    // display test
    printf("##### Invalid Conditions ##########################################\n");

    printf("----- ConnectTrigger  (invalid syncref) ---------------------------\n");
    DSP.ConnectTrigger(awghsb0PML, DSP_TRIGGER_START, "NonExistingSyncRef");

    printf("----- ConnectTrigger (invalid hw for marker) ----------------------\n");
    DSP.ConnectTrigger(awghsb0PML, DSP_TRIGGER_MARKER_1, "syncref3");

    printf("----- ConnectTrigger (invalid hw for trigger type NEXT) -----------\n");
    DSP.ConnectTrigger(awghsb0PML, DSP_TRIGGER_NEXT, "syncref3");

    printf("----- SetSequencerJump  -------------------------------------------\n");
    StringM1D label = M1D("NonExistingLabel", "NonExistingLabel");
    DSP.SetSequencerJump(awghsb0PML, label);

}




TEST(Waveforms)
{
  // display test
  printf("##### Waveforms ###################################################\n");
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
  StringS1D seqName2(2);
  seqName2[0] = "Seq1"; seqName2[1] = "Seq2";
  CHECK_EQUAL(seqName2, DSP.GetSequenceNames(swghsbPML[0]));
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



//-------------------------------------------------------------------------------
// Sequencer
//-------------------------------------------------------------------------------
TEST(Sequencer)
{
  printf("##### Sequencer on swghsb  ########################################\n");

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
  
  DSP.Start(swghsbPML);
  
  
  DSP.DeleteAllWaveforms();
  DSP.DeleteAllSequences();
  
  DSP.DisconnectTrigger(swghsbPML, startTrigger);
  DSP.DisconnectTrigger(swghsbPML, stepTrigger);
}



TEST(LoadWaveform)
{
  // display test
  printf("##### LoadWaveform() ##############################################\n");
  DSP.Initialize(awghsb0PML+awghsb2PML+awghsb3PML+swghsbPML);
  
  FloatM amp(2.0);
  FloatM offset(0.0);
  FloatM freq(15e6);
  FloatM phase(0.0);
  UnsignedM pts(1200);
  DSP.DefineSineWaveform("sine", swghsbPML, amp, offset, freq, phase, pts);
  DSP.SetSampleRate("sine", freq);
  //  DSP.LoadWaveform("sine");
  printf("---LoadWaveform() with SineWaveform  Amp:2.0  Range 2.0 ---\n");
  DSP.LoadWaveform("sine", true);
  //  printf("---LoadNormalizedWaveform() with SineWaveform  Amp:2.0  Range 2.0 ---\n");
  //  DSP.LoadNormalizedWaveform("sine", true);

  DSP.Initialize(awghsb0PML+awghsb2PML+awghsb3PML+swghsbPML);

  DSP.DefineWaveform("Wave1", awghsb0PML);
  DSP.SetPoints("Wave1", 800);
  DSP.SetSampleRate("Wave1", 400e3);
  FloatM1D arbData( awghsb0PML.GetNumPins(), FloatM(2.0) );
  printf("---LoadWaveform() with ArbWaveform  Amp:2.0  Range 2.0 ---\n");
  DSP.LoadWaveform("Wave1", arbData);
  printf("---LoadNormalizedWaveform() with ArbWaveform  Amp:2.0  Range 2.0 ---\n");
  DSP.LoadNormalizedWaveform("Wave1", arbData, false);

}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTRAINTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Constraints)
{
  // display test
  printf("##### Constraints #################################################\n");

  // variables
  FloatS1D dmin, dmax;
  UnsignedS1D umin, umax;

  printf("----- Range : Single Ended ------REVISIT----------------------------\n");
  DSP.Connect(awghsb2PML, DSP_TO_DUT, DSP_MODE_SE);
  DSP.GetConstraints(awghsb2PML,  DSP_CONSTR_RANGE, dmax, dmin);
  CHECK_CLOSE(156.25e-3, dmin, 1.0e-6);
  CHECK_CLOSE(2.5,       dmax, 1.0e-6);
  DSP.SetDUTImpedance(awghsb2PML, 0.0);
  DSP.GetConstraints(awghsb2PML,  DSP_CONSTR_RANGE, dmax, dmin);
  CHECK_CLOSE(312.5e-3,  dmin, 1.0e-6);
  CHECK_CLOSE(5.0,       dmax, 1.0e-6);

  printf("----- Range : Differential ------REVISIT---------------------------\n");
  DSP.SetDUTImpedance(awghsb2PML, 50);
  DSP.Connect(awghsb2PML, DSP_TO_DUT, DSP_MODE_DIFF);
  DSP.GetConstraints(awghsb2PML,  DSP_CONSTR_RANGE, dmax, dmin);
  CHECK_CLOSE(312.5e-3,  dmin, 1.0e-6);
  CHECK_CLOSE(5.0,       dmax, 1.0e-6);
  DSP.SetDUTImpedance(awghsb2PML, 0.0);
  DSP.GetConstraints(awghsb2PML,  DSP_CONSTR_RANGE, dmax, dmin);
  CHECK_CLOSE(625.0e-3,  dmin, 1.0e-6);
  CHECK_CLOSE(10.0,      dmax, 1.0e-6);


  printf("----- Offset ------------------------------------------------------\n");
  DSP.SetDUTImpedance(awghsb2PML, 0.0);
  DSP.GetConstraints(awghsb2PML,  DSP_CONSTR_OFFSET, dmax, dmin);
  CHECK(dmin == -5);
  CHECK(dmax == 5);
  DSP.SetDUTImpedance(awghsb2PML, 50);
  DSP.GetConstraints(awghsb2PML,  DSP_CONSTR_OFFSET, dmax, dmin);
  CHECK(dmin == -2.5);
  CHECK(dmax == 2.5);

  printf("----- Points ------------------------------------------------------\n");
  DSP.GetConstraints(awghsb2PML,  DSP_CONSTR_POINTS, umax, umin);
  CHECK(umin == 1);
  CHECK(umax == 16777216);

  printf("----- Sample Rate -------------------------------------------------\n");
  DSP.GetConstraints(awghsb2PML,  DSP_CONSTR_SAMPLE_RATE, dmax, dmin);
  CHECK(dmin == 1144.41);
  CHECK(dmax == 250e6);
}



TEST(SequencerFlags)
{

  printf("##### SetSequencerFlags  #########################################\n");
  printf("----- Set  Sequencer Flag -----------------------------------------\n");
  DSP.SetSequencerFlag(awghsb3PML, DSP_SEQUENCER_FLAG_1, BoolM1D(awghsb3PML.GetNumPins(), BoolM(true)));
  DSP.SetSequencerFlag(awghsb3PML, DSP_SEQUENCER_FLAG_2, BoolM1D(awghsb3PML.GetNumPins(), BoolM(true)));

  printf("----- Read Sequencer Flag -----------------------------------------\n");
  DSP.ReadSequencerFlag(awghsb3PML, DSPSequencerFlagM1D(awghsb3PML.GetNumPins(), DSPSequencerFlagM(DSP_SEQUENCER_FLAG_1)));
  // DSP.ReadSequencerFlag(PinM, DSPSequencerFlagM(DSP_SEQUENCER_FLAG_1));

  printf("----- Read Sequencer Flag -----------------------------------------\n");
  DSP.ReadAllSequencerFlags(awghsb3PML);

  printf("----- Wait for Sequencer Flag -------------------------------------\n");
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
  // display test
  printf("##### Invalid Constraints #########################################\n");

  // connection
  printf("----- Connect Path ------------------------------------------------\n");
  DSP.Connect(swghsbPML, DSP_TO_COAX2 , DSP_MODE_DIFF);
  printf("----- Connect Mode ------------------------------------------------\n");
  DSP.Connect(swghsbPML, DSP_TO_DUT , DSP_MODE_DIFF_AC);

  // sample clock
  printf("----- Clock Source ------------------------------------------------\n");
  DSP.SetClockSource(swghsbPML, DSP_CLOCK_DUT);
  printf("----- Clock Source Syncref ----------------------------------------\n");
  DSP.SetClockSourceSyncRef(swghsbPML, "banana");

  // offset mode
  printf("----- Offset Mode -------------------------------------------------\n");
  DSP.SetOffsetMode(swghsbPML, DSP_OFFSET_DUT);

  // range constraint
  printf("----- Waveform Range ----------------------------------------------\n");
  DSP.DefineWaveform("Wave2", swghsbPML);
  DSP.SetRange("Wave2", 25.0);
  DSP.Select("Wave2", swghsbPML);
  DSP.Prepare();

  // offset constraint
  printf("----- Waveform Offset ---------------------------------------------\n");
  DSP.DefineRampWaveform("ramp1", swghsbPML, -1.0, 1.0, 400);
  DSP.LoadWaveform("ramp1", true);
  DSP.SetOffsetMode(swghsbPML, DSP_OFFSET_INTERNAL);
  DSP.SetCommonModeOffset(swghsbPML, 10.4);
  DSP.Select("ramp1", swghsbPML);
  DSP.Prepare();

  DSP.SetDUTImpedance(swghsbPML, 0);
  DSP.SetCommonModeOffset(swghsbPML, 10.4);
  DSP.SetDUTImpedance(swghsbPML, 50);
  
  printf("----- Static Output ----------------------------------------------\n");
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
}



//-------------------------------------------------------------------------------
// INVALID TASKS
//-------------------------------------------------------------------------------
TEST(InvalidTasks)
{
  // display test
  printf("##### Invalid Tasks ###############################################\n");

  printf("----- Connect DUT Trigger -----------------------------------------\n");
  DSP.ConnectDUTTrigger(allAwghsbPML, DSP_TRIGGER_START, DSP_TRIGGER_RISING);
  printf("----- Connect Internal Trigger ------------------------------------\n");
  DSP.ConnectTrigger(allAwghsbPML, DSP_TRIGGER_START, 0, 0.0);
  printf("----- Load Markers ------------------------------------------------\n");
  UnsignedM2D data;
  DSP.LoadMarkers("wave", allAwghsbPML, DSP_MARKER_1, data);
  printf("----- Set Clock Reference Syncref ---------------------------------\n");
  DSP.SetClockReferenceSyncRef(allAwghsbPML, "");
  printf("----- Clock Reference ---------------------------------------------\n");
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

    // display test
    printf("##### Markers ####################################################\n");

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

    printf("----- Get    ----------------------------------------------------\n");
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
    printf("##### Define Sine Waveform ########################################\n");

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
    printf("##### Define Ramp Waveform ########################################\n");

    FloatM    startLevel(1.0);
    FloatM    stopLevel(0.0);

    DSP.DefineRampWaveform("ramp1", allAwghsbPML, startLevel, stopLevel, 1000);

    CHECK_CLOSE (startLevel, DSP.GetRampStartLevel("ramp1"), 0.001); 
    CHECK_CLOSE (stopLevel,  DSP.GetRampStopLevel ("ramp1"), 0.001); 
}


TEST (Triangle)
{
    printf("##### Define Tri Waveform #########################################\n");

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
  printf("##### ExtendedValidation ##########################################\n");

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

  printf("----- enable upconvert on all  all awghsb channels ----------------\n");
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

  
  printf("----- SetFilter (should select AWGHSB_FILTER_10MHZ)  --------------\n");
  DSP.SetFilter("Seq1", DSP_FILTER_LOW_PASS, 5e6);

  DSPTriggerTypeS startTrigger(DSP_TRIGGER_START);
  DSPTriggerTypeS nextTrigger(DSP_TRIGGER_NEXT);
  printf("----- ConnectTrigger START ----------------------------------------\n");
  DSP.ConnectTrigger(allAwghsbPML, startTrigger, "startSyncRef");
  printf("----- ConnectTrigger NEXT -----------------------------------------\n");
  DSP.ConnectTrigger(allAwghsbPML, nextTrigger,  "nextSyncRef");

  printf("----- LoadMarkers    ----------------------------------------------\n");
  UnsignedM2D markerDataM2D(allAwghsbPML.GetNumPins(), 0);
  DSP.LoadMarkers("Ramp1", allAwghsbPML, markerDataM2D);

  DSP.Connect(allAwghsbPML, DSP_TO_DUT, DSP_MODE_SE);
  DSP.DisableLowSamplingMode(allAwghsbPML);
  DSP.SetSampleRate("Seq1", 100e6);
  DSP.SetCommonModeOffset(allAwghsbPML, 0.0);
  DSP.SetRange("Seq1", 1.0);
  DSP.SetGain(allAwghsbPML, 1.0, DSP_ANALOG_GAIN);
  DSP.Select("Seq1", allAwghsbPML);
  
  printf("----- Prepare -----------------------------------------------------\n");
  DSP.Prepare();

  //  printf("----- SetSequencerJump --------------------------------------------\n");  FIXME
  //  StringM1D labelM1D = M1D("MyRamp1", "MyRamp2");
  //  DSP.SetSequencerJump(awghsb0PML, labelM1D);    

  printf("----- GetFilter ---------------------------------------------------\n");
  //  CHECK(DSP.GetFilter("Seq1", swghsbPML) == EM1D<DSP_FILTER_TYPE>(DSP_FILTER_LOW_PASS, DSP_FILTER_LOW_PASS));
  //  CHECK(DSP.GetFilterFrequency("Seq1", swghsbPML) == M1D(5000000.0, 5000000.0));

  printf("----- Start   -----------------------------------------------------\n");
  DSP.Start(allAwghsbPML);
  
  printf("----- DisconnectTrigger START -------------------------------------\n");
  DSP.DisconnectTrigger(allAwghsbPML, startTrigger);
  printf("----- DisconnectTrigger NEXT  -------------------------------------\n");
  DSP.DisconnectTrigger(allAwghsbPML, nextTrigger);
  printf("----- ClearMarkers (ALL)-------------------------------------------\n");
  DSP.ClearMarker("Ramp1", allAwghsbPML);  
  printf("----- ClearMarkers (single)   -------------------------------------\n");
  DSP.ClearMarker("Ramp1", allAwghsbPML, DSPMarkerS(DSP_MARKER_1));    // identical to ClearMarkers ALL


  printf("----- disable upconvert on all awghsb channels --------------------\n");
  DSP.DisableUpconversionMode(allAwghsbPML);

  // some house cleaning
  DSP.DeleteAllWaveforms();
  DSP.DeleteAllSequences();
 
}



TEST (EPR134467)
{
    printf("##### EPR134467 Default Gain and Range should not cause errors ####\n");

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
TEST(EPR134839)
{
    printf("##### EPR134839 ~UTL_SEQUENCE should delete its wavelets ##########\n");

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



// 


#ifdef DUMP_PROPERTIES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DUMP
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Dump)
{
  // display test
  printf("##### Dump Properties #############################################\n");

  // dump properties
  UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("dsp")->GetPropertyManager()->DumpProperty(cout, UTL_PROPERTY_DUMP_ALL, swghsbPML);
}
#endif
