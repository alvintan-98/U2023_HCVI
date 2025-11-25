/**
 * @file vis72_tmu_lbEUTLIB.cpp
 * @brief Contains the unit tests for the vis72 tmu lb driver.
 * @author Niek Colijn
 */

#include "UnisonDriver.h"
#include "vis72_lang.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include "dev/UTLBurstSupport.h"
#include <stdlib.h>
#include <iomanip>


//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace
{
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    #define USE_DECORATOR 1

    // return true is on simulator
    bool isSim()
    {
        static bool isSim = dvrMgr->isSimulator();
        return isSim;
    }

    /** @class OutputDecorator
     *  @brief Simple helper to generate entry- and exit debug statements
    */
    class OutputDecorator
    {
    public:
        #ifdef USE_DECORATOR
        OutputDecorator(const char* label)
        {
            std::cout << std::endl << "TEST(" << label << ")" << std::endl << "[" << std::endl;
        }
        ~OutputDecorator()
        {
            std::cout << "]" <<std::endl;
        }
        void Print(const char* msg) const
        {
            std::cout << "   " << msg << std::endl;
        }
        template<typename T> void Print(const char* label, const T& value) const
        {
            std::cout << "   " << label << " ; " << value << std::endl;
        }
        void PrintOutlined(const char* msg, int width) const
        {
            std::ostringstream buffer;
            buffer << "***     " << std::left << std::setw(width) << msg << "***";
            Print(buffer.str().c_str());
        }
        void PrintOutlined(const char* msg) const
        {
            PrintOutlined(msg,40);
        }
        #else
        OutputDecorator(const char*) {}
        void Print(const char*) const {}
        template<typename T> void Print(const char*, const T&) const {}
        void PrintOutlined(const char*, int width) const {}
        void PrintOutlined(const char* msg) const {}
        #endif
    };


}



/** @brief Tests the default values after initialisation.*/
TEST( Defaults )
{
    OutputDecorator decorator("Defaults");

    // test using pinlist
    PinML pins("pinGroup1");
    CHECK( pins.Valid() );

    // ---------------------------------------------- Connect ----------------------------------------------
    CHECK_EQUAL( VIS72::TMU_LB::CONNECT_PATH_DFLT, TMU.GetConnectPath(pins) );

    VI.ForceV(pins, 0.0, 2.5);
    CHECK_CLOSE( VIS72::VI::MAX_I_FV0, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_CURRENT ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::VI::MIN_I_FV , TMU.GetRangeMin( pins, UTL::TMU_MEASURE_CURRENT ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_VMAX_DFLT, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_VOLTAGE ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_VMIN_DFLT, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_VOLTAGE ), VIS72::TMU_LB::DATA_TOLERANCE );
    
    VI.ForceV(pins, 0.0, 6.0);
    CHECK_CLOSE( VIS72::VI::MAX_I_FV1, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_CURRENT ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::VI::MIN_I_FV , TMU.GetRangeMin( pins, UTL::TMU_MEASURE_CURRENT ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_VMAX_DFLT, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_VOLTAGE ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_VMIN_DFLT, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_VOLTAGE ), VIS72::TMU_LB::DATA_TOLERANCE );
    
    VI.ForceV(pins, 0.0, 20.0);
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_IMAX_DFLT, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_CURRENT ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_IMIN_DFLT, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_CURRENT ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_VMAX_DFLT, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_VOLTAGE ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_VMIN_DFLT, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_VOLTAGE ), VIS72::TMU_LB::DATA_TOLERANCE );

    // ---------------------------------------------- Levels ----------------------------------------------=
    CHECK_CLOSE( VIS72::TMU_LB::VOH_DFLT, TMU.GetVoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::VOH_HYST_DFLT, TMU.GetVohHysteresis( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::VOL_DFLT, TMU.GetVol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::VOL_HYST_DFLT, TMU.GetVolHysteresis( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::IOH_DFLT, TMU.GetIoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::IOL_DFLT, TMU.GetIol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

    // ---------------------------------------------- Trigger ----------------------------------------------
    CHECK_EQUAL( VIS72::TMU_LB::TRIGGER_TYPE_DFLT, TMU.GetTriggerType( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::EDGE_TYPE_DFLT, TMU.GetTriggerEdge( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::TRIGGER_TIME_DELAY_DFLT, TMU.GetTriggerTimeDelay( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::TRIGGER_SYNC_DFLT, TMU.GetTriggerSyncRef( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::TRIGGER_EVENT_DELAY_DFLT, TMU.GetTriggerEventDelay( pins ) );


    // ---------------------------------------------- Measure ----------------------------------------------
    CHECK_CLOSE( UTL_FAIL_VALUE, TMU.GetInvalidMeasureValue( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_EQUAL( VIS72::TMU_LB::DIGITIZE_MODE_DFLT, TMU.GetDigitizeMode( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::MEASURE_TYPE_DFLT, TMU.GetMeasurementType( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::MEASURE_MODE_DFLT, TMU.GetMeasureMode( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::START_COMPARATOR_DFLT, TMU.GetStartComparator( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::STOP_COMPARATOR_DFLT, TMU.GetStopComparator( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::START_EDGE_DFLT, TMU.GetStartEdge( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::STOP_EDGE_DFLT, TMU.GetStopEdge( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::MEASURE_TRIGGER_MODE_DFLT, TMU.GetTriggerMode( pins ) );

    // ------------------------------------------- Miscellaneous -------------------------------------------
    CHECK_CLOSE( VIS72::TMU_LB::TIMEOUT_DFLT, TMU.GetTimeout(), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_EQUAL( VIS72::TMU_LB::MUX_MODE_DFLT, TMU.GetMuxMode( pins ));
    
    TMU.SetTimeout(10.0);
    TMU.SetInvalidMeasureValue(pins, 5.2);
    CHECK_CLOSE( 10.0, TMU.GetTimeout(), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( 5.2, TMU.GetInvalidMeasureValue( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    
    TMU.Initialize(pins);
    CHECK_CLOSE( VIS72::TMU_LB::TIMEOUT_DFLT, TMU.GetTimeout(), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( UTL_FAIL_VALUE, TMU.GetInvalidMeasureValue( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
}



TEST( NoOp )
{
    // run on simulator only
    if (!isSim())
    {
        return;
    }
    
    OutputDecorator decorator("NoOp");
    
}

TEST( Negatives )
{
    // run on simulator only
    if (!isSim())
    {
        return;
    }
    
    OutputDecorator decorator("Negatives");

    PinML pins("pinGroup1");
    CHECK(pins.Valid());

    // not supported
    TMU.Connect(pins, TMU_DIRECT_TO_DUT);
    TMU.Connect(pins, TMU_BUFFERED_TO_DUT);
    TMU.Connect(pins, TMU_DISCONNECTED);

    // hysteresis is fixed
    TMU.SetVoh( pins, VIS72::TMU_LB::VOH_DFLT, 0.0 );
    TMU.SetVol( pins, VIS72::TMU_LB::VOL_DFLT, 0.0 );
    
    // not supported
    TMU.SetVtrig(pins, 1.0);
    TMU.SetVtrig(pins, 1.0, 0.0);
    FloatM1D v = TMU.GetVtrig(pins);
    CHECK(v == UTL_VOID_VALUE);    
    v = TMU.GetVtrigHysteresis(pins);
    CHECK(v == UTL_VOID_VALUE);    
    
    // not supported
    TMU.SetRange( pins, 0.0, 0.0, UTL::TMU_MEASURE_VOLTAGE );
    TMU.SetRange( pins, 0.0, 0.0, UTL::TMU_MEASURE_CURRENT );
    
    // not supported
    TMU.SetFilter(pins, TMU_FILTER_BYPASS, 1.0);
    TMU.SetFilter(pins, TMU_FILTER_LOW_PASS, 1.0);
    TMUFilterTypeM1D ft = TMU.GetFilterType(pins);
    CHECK(ft == (int)UTL_VOID_VALUE);    
    v = TMU.GetFilterFrequency(pins);
    CHECK(v == UTL_VOID_VALUE);    
    
    // not supported
    TMU.SetPrescaler(pins, 1);
    UnsignedM1D uv = TMU.GetPrescaler(pins);    
    CHECK(uv == (unsigned)UTL_VOID_VALUE);    
   
    // not supported
    TMUStatStruct stats;
    TMU.ReadMeasureStats(pins, stats, stats);

    // Set TMU mode current
    TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);

    // Expect an error if the gate is set to HIZ
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_OFF_HIZ);
    TMU.Start(pins);
    
    // Expect an error when connect mode is through
    VI.Connect(pins, VI_TO_DUT, VI_MODE_THROUGH);
    TMU.Start(pins);
    
    // Expect an error when connect mode is VM
    VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
    TMU.Start(pins);
    
    // Expect an error when the VI is in FI mode
    VI.Disconnect(pins);
    VI.ForceI(pins, -0.02);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    TMU.Start(pins);
    
    // Expect an error when the VI is disconnected
    VI.Disconnect(pins);
    VI.ForceV(pins, 0.0);
    TMU.Start(pins);
    
    // test invalid sample counts
    TMU.SetRiseTimeMeasure(pins, 1000);
    TMU.SetFallTimeMeasure(pins, 1000);
    TMU.SetFrequencyMeasure(pins, 1.0, TMU_RISING_EDGE, 1000);
    TMU.SetPeriodMeasure(pins, 1.0, TMU_RISING_EDGE, 1000);
    TMU.SetPulseWidthMeasure(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 1000);
    TMU.SetDigitizeMeasure(pins, 1.0, 1000, TMU_DIGITIZE_ABSOLUTE);
    TMU.SetDutyCycleMeasure(pins, 1.0, TMU_RISING_EDGE, 1000);

    PinML pinA = "pin1";
    PinML pinB = "pin2";
    
    // Direction on a measure delay is ignored, so no error expected.
    TMU.SetDelayMeasure(pinA, pinB, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_INPUT_TO_INPUT, 1);
    TMU.SetDelayMeasure(pinA, pinB, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_INPUT_TO_OUTPUT, 1);
    TMU.SetDelayMeasure(pinA, pinB, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_OUTPUT_TO_INPUT, 1);
    TMU.SetDelayMeasure(pinA, pinB, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_OUTPUT_TO_OUTPUT, 1);

    TMU.SetRiseTimeMeasure(pins, 200);
    TMU.SetTriggerEventDelay( pins, 100 );
    
    pinA = "pin3";
    pinB = "pin7";
    // pins contains more pins then pinA
    TMU.SetTrigger( pins, pinA, UTL::TMU_TRIGGER_ON_PIN, UTL::TMU_FALLING_EDGE );
    // pinA is in a different slot from pinB
    TMU.SetTrigger( pinA, pinB, UTL::TMU_TRIGGER_ON_PIN, UTL::TMU_FALLING_EDGE );

    TMU.SetRiseTimeMeasure(pins);

    // SPR186145: Unsupported API check for TMU Measure Part
    PinM pin1 = "pin1";
    FloatM1D results;
    FloatS rate;
    FloatM2D samples;
    UnsignedM1D samplesM1D;
    FloatM2D waveformM2D(pins.GetNumPins());

    // Unsupported API: SetupWaveformMeasure Negative Test
    TMULevelStruct RiseLevel (pins.GetNumPins(), 2.4_V, 1.5_V, 0.6_V); // 80-50-20 of 3V
    TMULevelStruct FallLevel (pins.GetNumPins(), 2.1_V, 1.2_V, 0.9_V); // 70-40-30 of 3V
    TMU.SetupWaveformMeasure (pins, TMU_MEASURE_SE,     // Measure mode
                            RiseLevel, FallLevel,     // Measure levels
                            200_ns, 2_ns,               // Waveform capture period, Capture resolution
                            TMU_WAVEFORM_REPETITIVE,  // Type of waveform
                            10);       

    // Unsupported API: ReadMeasureDelayAverage Negative Test
    TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_REF_TO_INPUT, results, UTL_VOID);
    // Unsupported API: ReadMeasureDelaySamples Negative Test
    TMU.ReadMeasureDelaySamples(pin1, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results, UTL_VOID);
    // Unsupported API: ReadMeasureDelayAverage Negative Test
    TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, results, UTL_VOID);
    // Unsupported API: ReadMeasureDutyCycleSamples Negative Test
    TMU.ReadMeasureDutyCycleSamples(pin1, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, results, UTL_VOID);
    // Unsupported API: ReadMeasureFallTimeAverage Negative Test
    TMU.ReadMeasureFallTimeAverage(pins, TMU_CMP_HIGH, TMU_CMP_MID, results, UTL_VOID);
    // Unsupported API: ReadMeasureFallTimeSamples Negative Test
    TMU.ReadMeasureFallTimeSamples(pin1, TMU_CMP_HIGH, TMU_CMP_MID, results, UTL_VOID);
    // Unsupported API: ReadMeasurePulseWidthAverage Negative Test
    TMU.ReadMeasurePulseWidthAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, results, UTL_VOID);
    // Unsupported API: ReadMeasurePulseWidthSamples Negative Test
    TMU.ReadMeasurePulseWidthSamples(pin1, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, results, UTL_VOID);
    // Unsupported API: ReadMeasureRiseTimeAverage Negative Test
    TMU.ReadMeasureRiseTimeAverage(pins, TMU_CMP_LOW, TMU_CMP_MID, results, UTL_VOID);
    // Unsupported API: ReadMeasureRiseTimeSamples Negative Test
    TMU.ReadMeasureRiseTimeSamples(pin1, TMU_CMP_LOW, TMU_CMP_MID, results, UTL_VOID); 
    // Unsupported API: ReadMeasureWaveform Negative Test
    TMU.ReadMeasureWaveform(pin1, rate, samples, UTL_VOID);
    // Unsupported API: ReadMeasureWaveformCount Negative Test
    TMU.ReadMeasureWaveformCount(pins, samplesM1D, (FloatM)UTL_VOID);
    CHECK(samplesM1D == (unsigned int)UTL_VOID_VALUE);
    // Unsupported API: ReadReferenceWaveform Negative Test
    TMU.ReadReferenceWaveform(pins, rate, waveformM2D, (FloatM2D)UTL_VOID);
    // Unsupported API: ReadReferenceWaveformCount Negative Test
    TMU.ReadReferenceWaveformCount(pins, samplesM1D, (FloatM)UTL_VOID);    
    CHECK(samplesM1D == (unsigned int)UTL_VOID_VALUE);

    // Unsupported TMUTriggerTypeSTriggerType
    TMU.SetTrigger(pins, pins, UTL::TMU_TRIGGER_ON_SYNCREF);

    // Unsupported API: GetPathDelay
    FloatM1D PathDelay = TMU.GetPathDelay(pins, "AT1:SIGNAL");
    CHECK_EQUAL(0, PathDelay);
}

TEST( Constraints )
{
    OutputDecorator decorator("Constraints");

    PinML pins("pinGroup1");
    CHECK(pins.Valid());

    FloatS1D minFloat, maxFloat;

    // ---------------------------------------------- Connection --------------------------------------------
    TMU.GetConstraints( pins, TMU_CONSTR_RANGE_VMAX, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::RANGE_VMAX_MAX );
    CHECK( minFloat == VIS72::TMU_LB::RANGE_VMAX_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_RANGE_VMIN, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::RANGE_VMIN_MAX );
    CHECK( minFloat == VIS72::TMU_LB::RANGE_VMIN_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_RANGE_IMAX, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::RANGE_IMAX_MAX );
    CHECK( minFloat == VIS72::TMU_LB::RANGE_IMAX_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_RANGE_IMIN, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::RANGE_IMIN_MAX );
    CHECK( minFloat == VIS72::TMU_LB::RANGE_IMIN_MIN );

    // ---------------------------------------------- Levels ----------------------------------------------
    TMU.GetConstraints( pins, TMU_CONSTR_VOH, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::VOH_MAX );
    CHECK( minFloat == VIS72::TMU_LB::VOH_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_VOH_HYST, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::VOH_HYST_MAX );
    CHECK( minFloat == VIS72::TMU_LB::VOH_HYST_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_VOL, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::VOL_MAX );
    CHECK( minFloat == VIS72::TMU_LB::VOL_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_VOL_HYST, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::VOL_HYST_MAX );
    CHECK( minFloat == VIS72::TMU_LB::VOL_HYST_MIN );


    TMU.GetConstraints( pins, TMU_CONSTR_IOH, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::IOH_MAX );
    CHECK( minFloat == VIS72::TMU_LB::IOH_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_IOH_HYST, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::IOH_HYST_MAX );
    CHECK( minFloat == VIS72::TMU_LB::IOH_HYST_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_IOL, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::IOL_MAX );
    CHECK( minFloat == VIS72::TMU_LB::IOL_MIN );

    TMU.GetConstraints( pins, TMU_CONSTR_IOL_HYST, maxFloat, minFloat);
    CHECK( maxFloat == VIS72::TMU_LB::IOL_HYST_MAX );
    CHECK( minFloat == VIS72::TMU_LB::IOL_HYST_MIN );
}



TEST(Connections)
{
    OutputDecorator decorator("Connections");

    PinML pins("pinGroup1");
    CHECK(pins.Valid());

    TMU.Disconnect(pins);

    CHECK_EQUAL(TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins));
}

TEST( Levels )
{
    OutputDecorator decorator("Levels");

    PinML pins("allPins");
    CHECK(pins.Valid());

    const int TMUVLevels = 4;
    double voh[ TMUVLevels ] = { -1.0,  3.5, -1.5, 4.9 };
    double vol[ TMUVLevels ] = { -1.5, -2.5,  1.5, 1.9 };
    for( int i = 0, j = TMUVLevels - 1; i < TMUVLevels; ++i, j-- )
    {
        TMU.SetVoh( pins, voh[i]);
        CHECK_CLOSE( voh[i], TMU.GetVoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

        TMU.SetVol( pins, vol[i]);
        CHECK_CLOSE( vol[i], TMU.GetVol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

        TMU.SetVohVol( pins, voh[j], vol[j] );
        CHECK_CLOSE( voh[j], TMU.GetVoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
        CHECK_CLOSE( vol[j], TMU.GetVol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    }

    const int num_ranges = 7;
    double arr_irange[num_ranges] = {5e-6, 25e-6, 250e-6, 2.5e-3, 25e-3, 500e-3, 1000e-3};
    for(int range_index = 0; range_index < num_ranges; ++range_index)
    {
        double irange = arr_irange[range_index];
        int num_steps = 9;
        double step_size = (2 * irange) / (num_steps-1);
        
        VI.SetMeasureIRange(pins, irange);
        
        for( int i = 0; i < num_steps; ++i)
        {
            double iol = (i * step_size) - irange;
            double ioh = -iol;
            
            if(irange > 25e-3)
            {
                if(ioh < -100e-3) { ioh = -100e-3; }
                if(iol < -100e-3) { iol = -100e-3; }
            }
            
            TMU.SetIoh( pins, ioh );
            CHECK_CLOSE( ioh, TMU.GetIoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

            TMU.SetIol( pins, iol );
            CHECK_CLOSE( iol, TMU.GetIol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

            TMU.SetIohIol( pins, ioh, iol );
            CHECK_CLOSE( ioh, TMU.GetIoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
            CHECK_CLOSE( iol, TMU.GetIol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
        }
    }

    TMResultM stateRes;
    TMUCMPStateM1D cmpState( pins.GetNumPins() );
    const TMUCMPStateS testState( TMU_CMP_STATE_HIGH );
    const TMUCMPStateS voidState( UTL_VOID );

    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    VI.ForceV(pins, 1.0, 20.0);
    VI.SetMeasureIRange(pins, 2.5e-3);
    
    TMU.SetVohVol( pins, 0.0, -1.0 );
    TMU.SetIohIol( pins, -1e-3, -2e-3 );
    
    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    TMU.ReadCompareState( pins, TMU_CMP_VOLTAGE, cmpState, testState);
    CHECK_EQUAL( testState, cmpState );
    TMU.TestCompareState ( pins, testState, TMU_CMP_VOLTAGE, stateRes);
    CHECK_EQUAL( UTL::TM_PASS, stateRes );
    
    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    TMU.ReadCompareState( pins, TMU_CMP_VOLTAGE, cmpState, voidState);
    CHECK_EQUAL( TMU_CMP_STATE_FLOAT, cmpState );
    TMU.TestCompareState ( pins, testState, TMU_CMP_VOLTAGE, stateRes);
    CHECK_EQUAL( UTL::TM_PASS, stateRes );

    TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);
    TMU.ReadCompareState( pins, TMU_CMP_CURRENT, cmpState, testState );
    CHECK_EQUAL( testState, cmpState );
    TMU.TestCompareState ( pins, testState, TMU_CMP_CURRENT, stateRes);
    CHECK_EQUAL( UTL::TM_PASS, stateRes );
    
    TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);
    TMU.ReadCompareState( pins, TMU_CMP_CURRENT, cmpState, voidState );
    CHECK_EQUAL( TMU_CMP_STATE_FLOAT, cmpState );
    TMU.TestCompareState ( pins, testState, TMU_CMP_CURRENT, stateRes);
    CHECK_EQUAL( UTL::TM_PASS, stateRes );
    
    VI.Gate(pins, VI_GATE_OFF_HIZ);
    VI.Disconnect(pins);
    
}


TEST( Trigger )
{
    OutputDecorator decorator("Trigger");

    PinML pins("pinGroup1");
    CHECK(pins.Valid());

    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType( pins ) );
    CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetTriggerEdge( pins ) );
    CHECK_EQUAL( pins, TMU.GetMeasureTriggerPins() );

    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE, UTL::TMU_FALLING_EDGE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType( pins ) );
    CHECK_EQUAL( UTL::TMU_FALLING_EDGE, TMU.GetTriggerEdge( pins ) );

    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_ON_PIN );
    CHECK_EQUAL( UTL::TMU_TRIGGER_ON_PIN, TMU.GetTriggerType( pins ) );
    CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetTriggerEdge( pins ) );

    TMU.SetRiseTimeMeasure(pins);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_ON_PIN, UTL::TMU_RISING_EDGE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_ON_PIN, TMU.GetTriggerType( pins ) );
    CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetTriggerEdge( pins ) );
    
    TMU.SetRiseTimeMeasure(pins);
    TMU.SetTrigger( pins, "pinGroup2", UTL::TMU_TRIGGER_ON_PIN, UTL::TMU_RISING_EDGE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_ON_PIN, TMU.GetTriggerType( pins ) );
    CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetTriggerEdge( pins ) );
    
    PinML pinA = "pin5";
    PinML pinB = "pin6";
    TMU.SetRiseTimeMeasure(pinA);
    TMU.SetTrigger( pinA, pinB, UTL::TMU_TRIGGER_ON_PIN, UTL::TMU_RISING_EDGE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_ON_PIN, TMU.GetTriggerType( pins ) );
    CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetTriggerEdge( pins ) );
    for(int i_pin = 0; i_pin < pinA.GetNumPins(); ++i_pin)
    {
        CHECK_EQUAL(pinB[i_pin], TMU.GetMeasureTriggerPin(pinA[i_pin]));
    }    
    CHECK_EQUAL( pinB, TMU.GetMeasureTriggerPins() );
    
    TMU.SetFallTimeMeasure(pins);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_ON_PIN, UTL::TMU_FALLING_EDGE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_ON_PIN, TMU.GetTriggerType( pins ) );
    CHECK_EQUAL( UTL::TMU_FALLING_EDGE, TMU.GetTriggerEdge( pins ) );
    
    TMU.SetFrequencyMeasure(pins, 1.0e3);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_ON_PIN, UTL::TMU_RISING_EDGE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_ON_PIN, TMU.GetTriggerType( pins ) );
    
    TMU.SetPeriodMeasure(pins, 1.0e3);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_ON_PIN, UTL::TMU_FALLING_EDGE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_ON_PIN, TMU.GetTriggerType( pins ) );
    
    TMU.SetDigitizeMeasure(pins, 1.0e3, TMU_DIGITIZE_ABSOLUTE);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_ON_PIN, UTL::TMU_RISING_EDGE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_ON_PIN, TMU.GetTriggerType( pins ) );
    
    TMU.SetDutyCycleMeasure(pins, 1.0e3);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_ON_PIN, UTL::TMU_FALLING_EDGE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_ON_PIN, TMU.GetTriggerType( pins ) );

    TMU.SetPulseWidthMeasure(pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_HIGH);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_ON_PIN, UTL::TMU_RISING_EDGE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_ON_PIN, TMU.GetTriggerType( pins ) );
    
    TMU.SetPulseWidthMeasure(pins, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_ON_PIN, UTL::TMU_RISING_EDGE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_ON_PIN, TMU.GetTriggerType( pins ) );
    
    TMU.SetPulseWidthMeasure(pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_ON_PIN, UTL::TMU_FALLING_EDGE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_ON_PIN, TMU.GetTriggerType( pins ) );
    
    TMU.SetPulseWidthMeasure(pins, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_LOW);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_ON_PIN, UTL::TMU_FALLING_EDGE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_ON_PIN, TMU.GetTriggerType( pins ) );
    
    TMU.SetDelayMeasure(pinA, pinB, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW);
    TMU.SetTrigger( pinA, pinA, UTL::TMU_TRIGGER_ON_PIN, UTL::TMU_FALLING_EDGE );
    CHECK_EQUAL( UTL::TMU_TRIGGER_ON_PIN, TMU.GetTriggerType( pinA ) );

    // UTL::TMU_TRIGGER_ON_SYNCREF tested in HUT
    // reason: cannot add a syncref table in an EUT

    TMU.SetTriggerTimeDelay( pins, 1.0e-6 );
    CHECK_CLOSE( 1e-3, TMU.GetTriggerTimeDelay( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    
    TMU.SetTriggerTimeDelay( pins, 0.0 );
    CHECK_CLOSE( 0.0, TMU.GetTriggerTimeDelay( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

    TMU.SetTriggerEventDelay( pins, 0 );
    CHECK_EQUAL( 0, TMU.GetTriggerEventDelay(pins));
    
    TMU.SetTriggerEventDelay( pins, 50 );
    CHECK_EQUAL( 50, TMU.GetTriggerEventDelay(pins));
}


TEST( VoltageComparators )
{
    OutputDecorator decorator("VoltageComparators");

    PinML pins("pinGroup2");
    CHECK(pins.Valid());

    TMU.Initialize( pins );
    const int TMUVLevels = 4;
    double vol[ TMUVLevels ]    = {-1.5, -2.0, -1.5, -1.0};
    double voh[ TMUVLevels ]    = {-0.5, -1.5, -2.0, -2.5};
    double range[ TMUVLevels ]  = {2.5, 2.5, 6.0, 20.0};
    double vLow[ TMUVLevels ]   = {-1.9, 0.0, 0.0, 0.0};
    double vFloat[ TMUVLevels ] = {0.5, 1.0, 1.5, 2.0};
    double vHigh[ TMUVLevels ]  = {0.0, 2.0, 2.0, 2.5};

    for( int i = 0; i < TMUVLevels; ++i )
    {
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceV(pins, vLow[i], range[i]);

        TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
        CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );

        TMU.SetVoh(pins, voh[i]);
        TMU.SetVol(pins, vol[i]);
        TMU.SetRiseTimeMeasure(pins);
        CHECK_CLOSE( voh[i], TMU.GetVoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
        CHECK_CLOSE( vol[i], TMU.GetVol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

        TMUCMPStateM1D cmpState( pins.GetNumPins() );
        TIME.Wait(0.005);
        TMU.ReadCompareState( pins, TMU_CMP_VOLTAGE, cmpState, TMU_CMP_STATE_LOW );
        CHECK_EQUAL(UTL::TMU_CMP_STATE_LOW, cmpState);
        TMResultM stateRes;
        TMU.TestCompareState ( pins, TMU_CMP_STATE_LOW, TMU_CMP_VOLTAGE, stateRes);
        CHECK_EQUAL( UTL::TM_PASS, stateRes );

        VI.ForceV(pins, vFloat[i], range[i]);
        TIME.Wait(0.005);
        TMU.ReadCompareState( pins, TMU_CMP_VOLTAGE, cmpState, TMU_CMP_STATE_FLOAT );
        CHECK_EQUAL(UTL::TMU_CMP_STATE_FLOAT, cmpState);
        TMU.TestCompareState ( pins, TMU_CMP_STATE_FLOAT, TMU_CMP_VOLTAGE, stateRes);
        CHECK_EQUAL( UTL::TM_PASS, stateRes );

        VI.ForceV(pins, vHigh[i], range[i]);
        TIME.Wait(0.005);
        TMU.ReadCompareState( pins, TMU_CMP_VOLTAGE, cmpState, TMU_CMP_STATE_HIGH );
        CHECK_EQUAL(UTL::TMU_CMP_STATE_HIGH, cmpState);
        TMU.TestCompareState ( pins, TMU_CMP_STATE_HIGH, TMU_CMP_VOLTAGE, stateRes);
        CHECK_EQUAL( UTL::TM_PASS, stateRes );

        VI.ForceV(pins, 0.0);
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
    }
    TMU.Start( pins );
    CHECK_EQUAL( false, TMU.Wait( pins ) );

}

TEST( CurrentComparators )
{
    OutputDecorator decorator("CurrentComparators");

    PinML pins("pinGroup1");//PinML pins("pin2");
    CHECK(pins.Valid());

    const int TMUVLevels = 4;

    double iol[ TMUVLevels ]    = {0.0, 0.0, 0.0, 0.0};
    double ioh[ TMUVLevels ]    = {0.0, 0.0, 0.0, 0.0};
    double range[ TMUVLevels ]  = {2.4, 2.4, 2.4, 2.4};

    double vLow[ TMUVLevels ]   = {0.0, 0.0, 0.0, 0.0};
    double vFloat[ TMUVLevels ] = {0.0, 0.0, 0.0, 0.0};
    double vHigh[ TMUVLevels ]  = { 1.9, 2.1, 2.2, 2.3 };


    FloatM1D loadRes(pins.GetNumPins());
    loadRes[SITE_1][0] =   5.0e3; //   5 K
    loadRes[SITE_2][0] = 500.0; // 500
    loadRes[SITE_1][1] =   5.0e3; //   5 K
    loadRes[SITE_2][1] = 500.0; // 500

    for( int i = 0; i < TMUVLevels; ++i )
    {
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceV(pins, vLow[i], range[i]);
        FloatM1D iHigh(pins.GetNumPins(), vHigh[i]*1.2);
        FloatM1D iolM1D(pins.GetNumPins(), iol[i]);
        FloatM1D iohM1D(pins.GetNumPins(), ioh[i]);
        iHigh = iHigh / loadRes;
        iolM1D = iolM1D / loadRes;
        iohM1D = iohM1D / loadRes;
        VI.SetMeasureIRange(pins, iHigh);
        VI.SetClampsI(pins, iHigh);

        TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);
        CHECK_EQUAL( UTL::TMU_MEASURE_CURRENT, TMU.GetMeasureMode( pins ) );
        
        TMU.SetIoh(pins, iohM1D);
        TMU.SetIol(pins, iolM1D);
        TMU.SetRiseTimeMeasure(pins);
        CHECK_CLOSE( iohM1D, TMU.GetIoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
        CHECK_CLOSE( iolM1D, TMU.GetIol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

        TIME.Wait(0.01);

        TMUCMPStateM1D cmpState( pins.GetNumPins() );
        TMU.ReadCompareState( pins, TMU_CMP_CURRENT, cmpState, TMU_CMP_STATE_LOW );
        CHECK_EQUAL(UTL::TMU_CMP_STATE_LOW, cmpState);
        TMResultM stateRes;

        TMU.TestCompareState ( pins, TMU_CMP_STATE_LOW, TMU_CMP_CURRENT, stateRes);
        CHECK_EQUAL( UTL::TM_PASS, stateRes );

        VI.ForceV(pins, vFloat[i], range[i]);
        TIME.Wait(0.01);
        TMU.ReadCompareState( pins, TMU_CMP_CURRENT, cmpState, TMU_CMP_STATE_FLOAT );
        CHECK_EQUAL(UTL::TMU_CMP_STATE_FLOAT, cmpState);

        TMU.TestCompareState ( pins, TMU_CMP_STATE_FLOAT, TMU_CMP_CURRENT, stateRes);
        CHECK_EQUAL( UTL::TM_PASS, stateRes );

        VI.ForceV(pins, vHigh[i], range[i]);
        TIME.Wait(0.01);
        TMU.ReadCompareState( pins, TMU_CMP_CURRENT, cmpState, TMU_CMP_STATE_HIGH );
        CHECK_EQUAL(UTL::TMU_CMP_STATE_HIGH, cmpState);

        TMU.TestCompareState ( pins, TMU_CMP_STATE_HIGH, TMU_CMP_CURRENT, stateRes);
        CHECK_EQUAL( UTL::TM_PASS, stateRes );

        VI.ForceV(pins, 0.0);
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
    }
}

TEST(SetupMeasurement)
{
    OutputDecorator decorator("SetupMeasurement");

    PinML pins("pinGroup1");
    CHECK(pins.Valid());

    double time = 0;
    int numtests;
    int numtests_freq;
    int numtests_samples;

    FloatM1D aResults( pins.GetNumPins(), 0 );
    FloatM1D utlVoidM1D(pins.GetNumPins());
    FloatM2D utlVoidM2D(pins.GetNumPins());
    FloatM1D resultsM1D(pins.GetNumPins());
    FloatM2D resultsM2D(pins.GetNumPins());
    utlVoidM1D = UTL_VOID;
    utlVoidM2D = UTL_VOID;
    
    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE );
    CHECK_EQUAL( TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode(pins));
    TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT );
    CHECK_EQUAL( TMU_MEASURE_CURRENT, TMU.GetMeasureMode(pins));
    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE );
    CHECK_EQUAL( TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode(pins));

    TMU.SetTimeout( 2.0 );
    CHECK_CLOSE( 2.0, TMU.GetTimeout(), VIS72::TMU_LB::DATA_TOLERANCE );
    TMU.SetTimeout( 1.0 );
    CHECK_CLOSE( 1.0, TMU.GetTimeout(), VIS72::TMU_LB::DATA_TOLERANCE );
    
    TMU.SetTriggerEventDelay(pins, 10);
    CHECK_EQUAL(10, TMU.GetTriggerEventDelay(pins));

    TMU.SetInvalidMeasureValue( pins, 100);
    CHECK_CLOSE( 100, TMU.GetInvalidMeasureValue( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    TMU.SetInvalidMeasureValue( pins, 10000);
    CHECK_CLOSE( 10000, TMU.GetInvalidMeasureValue( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

    TMU.SetRiseTimeMeasure(pins);
    CHECK_EQUAL(TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType(pins));
    CHECK_EQUAL(1, TMU.GetMeasureSamples(pins));
    
    TMU.SetRiseTimeMeasure(pins, 100);
    CHECK_EQUAL(TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType(pins));
    CHECK_EQUAL(100, TMU.GetMeasureSamples(pins));
    
    // check reading samples using simvalue utlvoid
    TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
    CHECK_EQUAL(0.0, resultsM1D);
    TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
    CHECK_EQUAL(0.0, resultsM2D);
    
    TMU.SetFallTimeMeasure(pins);
    CHECK_EQUAL(TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType(pins));
    CHECK_EQUAL(1, TMU.GetMeasureSamples(pins));
    
    TMU.SetFallTimeMeasure(pins, 100);
    CHECK_EQUAL(TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType(pins));
    CHECK_EQUAL(100, TMU.GetMeasureSamples(pins));
    
    // check reading samples using simvalue utlvoid
    TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
    CHECK_EQUAL(0.0, resultsM1D);
    TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
    CHECK_EQUAL(0.0, resultsM2D);

    double exp_freq[] = {0.0238, 2.0e+3, 124.0e+3, 25e+6 };
    unsigned int samples_TSU[] = {1, 100, 100000, 268435456};
    unsigned int samples_FMU[] = {1, 100, 200, 4};
    TMU_EDGE_TYPE edges_start[]     = {TMU_FALLING_EDGE, TMU_RISING_EDGE};
    TMU_EDGE_TYPE edges_stop[]      = {TMU_FALLING_EDGE, TMU_RISING_EDGE};
    TMU_COMPARATOR comp_start[]     = {TMU_CMP_HIGH, TMU_CMP_LOW};
    TMU_COMPARATOR comp_stop[]      = {TMU_CMP_HIGH, TMU_CMP_LOW};
    TMU_DIGITIZE_MODE dig_mode[]    = {TMU_DIGITIZE_ABSOLUTE, TMU_DIGITIZE_RELATIVE};
    
    // make sure all arrays have the same number of elements where needed
    assert(sizeof(edges_start) == sizeof(edges_stop));
    assert(sizeof(edges_start) == sizeof(comp_start));
    assert(sizeof(edges_start) == sizeof(comp_stop));
    assert(sizeof(edges_start) == sizeof(dig_mode));
    assert(sizeof(samples_TSU) == sizeof(samples_FMU));
    
    numtests_freq = sizeof(exp_freq)/sizeof(double);
    numtests_samples = sizeof(samples_TSU)/sizeof(unsigned int);
    numtests = sizeof(edges_start)/sizeof(int);
    
    // Test Frequency, DutyCycle and Period measure settings (Variant 1)
    for(int ii = 0; ii < numtests_freq; ++ii)
    {
        TMU.SetFrequencyMeasure(pins, exp_freq[ii]);
        CHECK_EQUAL(TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType(pins));
        
        // check reading samples using simvalue utlvoid
        TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
        CHECK_EQUAL(0.0, resultsM1D);
        TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
        CHECK_EQUAL(0.0, resultsM2D);
        
        TMU.SetDutyCycleMeasure(pins, exp_freq[(numtests_freq-1)-ii]);
        CHECK_EQUAL(TMU_MEASURE_DUTY_CYCLE, TMU.GetMeasurementType(pins));
        
        // check reading samples using simvalue utlvoid
        TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
        CHECK_EQUAL(0.0, resultsM1D);
        TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
        CHECK_EQUAL(0.0, resultsM2D);
        
        TMU.SetPeriodMeasure(pins, exp_freq[ii]);
        CHECK_EQUAL(TMU_MEASURE_PERIOD, TMU.GetMeasurementType(pins));
        
        // check reading samples using simvalue utlvoid
        TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
        CHECK_EQUAL(0.0, resultsM1D);
        TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
        CHECK_EQUAL(0.0, resultsM2D);
    }    
    // Test Frequency, DutyCycle and Period measure settings (Variant 2)
    for(int ii = 0; ii < numtests_freq; ++ii)
    {
        for(int i_edge = 0; i_edge < numtests; ++i_edge)
        {
            TMU.SetFrequencyMeasure(pins, exp_freq[ii], edges_start[i_edge]);
            CHECK_EQUAL(TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType(pins));
            CHECK_EQUAL(edges_start[i_edge], TMU.GetStartEdge(pins));
            
            // check reading samples using simvalue utlvoid
            TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
            CHECK_EQUAL(0.0, resultsM1D);
            TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
            CHECK_EQUAL(0.0, resultsM2D);
            
            TMU.SetDutyCycleMeasure(pins, exp_freq[(numtests_freq-1)-ii], edges_start[(numtests-1)-i_edge]);
            CHECK_EQUAL(TMU_MEASURE_DUTY_CYCLE, TMU.GetMeasurementType(pins));
            CHECK_EQUAL(edges_start[(numtests-1)-i_edge], TMU.GetStartEdge(pins));
            
            // check reading samples using simvalue utlvoid
            TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
            CHECK_EQUAL(0.0, resultsM1D);
            TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
            CHECK_EQUAL(0.0, resultsM2D);
            
            TMU.SetPeriodMeasure(pins, exp_freq[ii], edges_start[i_edge]);
            CHECK_EQUAL(TMU_MEASURE_PERIOD, TMU.GetMeasurementType(pins));
            CHECK_EQUAL(edges_start[i_edge], TMU.GetStartEdge(pins));
            
            // check reading samples using simvalue utlvoid
            TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
            CHECK_EQUAL(0.0, resultsM1D);
            TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
            CHECK_EQUAL(0.0, resultsM2D);
        }
    }
    
    // Test Frequency, DutyCycle and Period measure settings (Variant 3)
    for(int ii = 0; ii < numtests_freq; ++ii)
    {
        for(int i_edge = 0; i_edge < numtests; ++i_edge)
        {
            for(int i_samples = 0; i_samples < numtests_samples; ++i_samples)
            {
                // resize the results array to the expected number of samples
                resultsM2D.Resize(pins.GetNumPins(), samples_FMU[i_samples], SV_CONTENT_LOSE);
                
                TMU.SetFrequencyMeasure(pins, exp_freq[ii], edges_start[i_edge], samples_FMU[i_samples]);
                CHECK_EQUAL(TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType(pins));
                CHECK_EQUAL(edges_start[i_edge], TMU.GetStartEdge(pins));
                CHECK_EQUAL(samples_FMU[i_samples], TMU.GetMeasureSamples(pins));
                
                // check reading samples using simvalue utlvoid
                TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
                CHECK_EQUAL(0.0, resultsM1D);
                TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                CHECK_EQUAL(0.0, resultsM2D);
                
                // resize the results array to the expected number of samples
                resultsM2D.Resize(pins.GetNumPins(), samples_FMU[(numtests_samples-1)-i_samples], SV_CONTENT_LOSE);
                
                TMU.SetDutyCycleMeasure(pins, exp_freq[(numtests_freq-1)-ii], edges_start[(numtests-1)-i_edge], samples_FMU[(numtests_samples-1)-i_samples]);
                CHECK_EQUAL(TMU_MEASURE_DUTY_CYCLE, TMU.GetMeasurementType(pins));
                CHECK_EQUAL(edges_start[(numtests-1)-i_edge], TMU.GetStartEdge(pins));
                CHECK_EQUAL(samples_FMU[(numtests_samples-1)-i_samples], TMU.GetMeasureSamples(pins));
                
                // check reading samples using simvalue utlvoid
                TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
                CHECK_EQUAL(0.0, resultsM1D);
                TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                CHECK_EQUAL(0.0, resultsM2D);
                
                // resize the results array to the expected number of samples
                resultsM2D.Resize(pins.GetNumPins(), samples_FMU[i_samples], SV_CONTENT_LOSE);
                
                TMU.SetPeriodMeasure(pins, exp_freq[ii], edges_start[i_edge], samples_FMU[i_samples]);
                CHECK_EQUAL(TMU_MEASURE_PERIOD, TMU.GetMeasurementType(pins));
                CHECK_EQUAL(edges_start[i_edge], TMU.GetStartEdge(pins));
                CHECK_EQUAL(samples_FMU[i_samples], TMU.GetMeasureSamples(pins));
                
                // check reading samples using simvalue utlvoid
                TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
                CHECK_EQUAL(0.0, resultsM1D);
                TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                CHECK_EQUAL(0.0, resultsM2D);
            }
        }
    }
    
    // Test PulseWidth measure settings (Varian 1))
    for(int i_edge = 0; i_edge < numtests; ++i_edge)
    {
        for(int i_cstart = 0; i_cstart < numtests; ++i_cstart)
        {
            for(int i_cstop = 0; i_cstop < numtests; ++i_cstop)
            {
                TMU.SetPulseWidthMeasure(pins, edges_start[i_edge], comp_start[i_cstart], comp_stop[i_cstop]);
                CHECK_EQUAL(TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pins));
                CHECK_EQUAL(edges_start[i_edge], TMU.GetStartEdge(pins));
                CHECK_EQUAL(comp_start[i_cstart], TMU.GetStartComparator(pins));
                CHECK_EQUAL(comp_stop[i_cstop], TMU.GetStopComparator(pins));
                
                // check reading samples using simvalue utlvoid
                TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
                CHECK_EQUAL(0.0, resultsM1D);
                TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                CHECK_EQUAL(0.0, resultsM2D);
            }
        }
    }
    
    // Test PulseWidth measure settings (Varian 2)
    for(int i_edge = 0; i_edge < numtests; ++i_edge)
    {
        for(int i_cstart = 0; i_cstart < numtests; ++i_cstart)
        {
            for(int i_cstop = 0; i_cstop < numtests; ++i_cstop)
            {
                for(int i_samples = 0; i_samples < numtests_samples; ++i_samples)
                {
                    // resize the results array to the expected number of samples
                    resultsM2D.Resize(pins.GetNumPins(), samples_FMU[i_samples], SV_CONTENT_LOSE);
                
                    TMU.SetPulseWidthMeasure(pins, edges_start[i_edge], comp_start[i_cstart], comp_stop[i_cstop], samples_FMU[i_samples]);
                    CHECK_EQUAL(TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pins));
                    CHECK_EQUAL(edges_start[i_edge], TMU.GetStartEdge(pins));
                    CHECK_EQUAL(comp_start[i_cstart], TMU.GetStartComparator(pins));
                    CHECK_EQUAL(comp_stop[i_cstop], TMU.GetStopComparator(pins));
                    CHECK_EQUAL(samples_FMU[i_samples], TMU.GetMeasureSamples(pins));
                    
                    // check reading samples using simvalue utlvoid
                    TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
                    CHECK_EQUAL(0.0, resultsM1D);
                    TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                    CHECK_EQUAL(0.0, resultsM2D);
                }
            }
        }
    }
    
    // Test Digitize settings (Variant 1)
    for(int ii = 0; ii < numtests_freq; ++ii)
    {
        for(int i_dig_mode = 0; i_dig_mode < numtests; ++i_dig_mode)
        {
            TMU.SetDigitizeMeasure(pins, exp_freq[ii], dig_mode[i_dig_mode]);
            CHECK_EQUAL(TMU_MEASURE_DIGITIZED, TMU.GetMeasurementType(pins));
            CHECK_EQUAL(dig_mode[i_dig_mode], TMU.GetDigitizeMode(pins));
            
            // check reading samples using simvalue utlvoid
            TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
            CHECK_EQUAL(0.0, resultsM1D);
            TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
            CHECK_EQUAL(0.0, resultsM2D);
        }
    }
    // Test Digitize settings (Variant 2)
    for(int ii = 0; ii < numtests_freq; ++ii)
    {    
        for(int i_samples = 0; i_samples < numtests_samples; ++i_samples)
        {
            for(int i_dig_mode = 0; i_dig_mode < numtests; ++i_dig_mode)
            {
                // resize the results array to the expected number of samples
                resultsM2D.Resize(pins.GetNumPins(), samples_FMU[i_samples], SV_CONTENT_LOSE);
                
                TMU.SetDigitizeMeasure(pins, exp_freq[ii], samples_FMU[i_samples], dig_mode[i_dig_mode]);
                CHECK_EQUAL(TMU_MEASURE_DIGITIZED, TMU.GetMeasurementType(pins));
                CHECK_EQUAL(samples_FMU[i_samples], TMU.GetMeasureSamples(pins));
                CHECK_EQUAL(dig_mode[i_dig_mode], TMU.GetDigitizeMode(pins));
                
                // check reading samples using simvalue utlvoid
                TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
                CHECK_EQUAL(0.0, resultsM1D);
                TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                CHECK_EQUAL(0.0, resultsM2D);
            }
        }
    }
    // Test Digitize settings (Variant 3)
    for(int ii = 0; ii < numtests_freq; ++ii)
    {    
        for(int i_edge = 0; i_edge < numtests; ++i_edge)
        {
            for(int i_samples = 0; i_samples < numtests_samples; ++i_samples)
            {
                for(int i_dig_mode = 0; i_dig_mode < numtests; ++i_dig_mode)
                {
                    // resize the results array to the expected number of samples
                    resultsM2D.Resize(pins.GetNumPins(), samples_FMU[i_samples], SV_CONTENT_LOSE);
                
                    TMU.SetDigitizeMeasure(pins, exp_freq[ii], samples_FMU[i_samples], edges_start[i_edge], dig_mode[i_dig_mode]);
                    CHECK_EQUAL(TMU_MEASURE_DIGITIZED, TMU.GetMeasurementType(pins));
                    CHECK_EQUAL(samples_FMU[i_samples], TMU.GetMeasureSamples(pins));
                    CHECK_EQUAL(edges_start[i_edge], TMU.GetStartEdge(pins));
                    CHECK_EQUAL(dig_mode[i_dig_mode], TMU.GetDigitizeMode(pins));
                    
                    // check reading samples using simvalue utlvoid
                    TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
                    CHECK_EQUAL(0.0, resultsM1D);
                    TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                    CHECK_EQUAL(0.0, resultsM2D);
                }
            }
        }
    }
    
    // Test Delay measure settings (Variant 1)
    PinML refPins = "pinGroup2";
    for(int ii = 0; ii < numtests_freq; ++ii)
    {
        for(int i_edge_start = 0; i_edge_start < numtests; ++i_edge_start)
        {
            for(int i_cstart = 0; i_cstart < numtests; ++i_cstart)
            {
                for(int i_edge_stop = 0; i_edge_stop < numtests; ++i_edge_stop)
                {
                    for(int i_cstop = 0; i_cstop < numtests; ++i_cstop)
                    {
                        TMU.SetDelayMeasure(pins, refPins, edges_start[i_edge_start], comp_start[i_cstart], edges_stop[i_edge_stop], comp_stop[i_cstop]);
                        CHECK_EQUAL(TMU_MEASURE_DELAY, TMU.GetMeasurementType(pins));
                        CHECK_EQUAL(refPins, TMU.GetMeasureRefPins());
                        for(int i_pin = 0; i_pin < pins.GetNumPins(); ++i_pin)
                        {
                            CHECK_EQUAL(refPins[i_pin], TMU.GetMeasureRefPin(pins[i_pin]));
                        }
                        CHECK_EQUAL(edges_start[i_edge_start], TMU.GetStartEdge(pins));
                        CHECK_EQUAL(comp_start[i_cstart], TMU.GetStartComparator(pins));
                        CHECK_EQUAL(edges_stop[i_edge_stop], TMU.GetStopEdge(pins));
                        CHECK_EQUAL(comp_stop[i_cstop], TMU.GetStopComparator(pins));
                        
                        // check reading samples using simvalue utlvoid
                        TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
                        CHECK_EQUAL(0.0, resultsM1D);
                        TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                        CHECK_EQUAL(0.0, resultsM2D);
                    }
                }
            }
        }
    }
    // Test Delay measure settings (Variant 2)
    for(int ii = 0; ii < numtests_freq; ++ii)
    {
        for(int i_edge_start = 0; i_edge_start < numtests; ++i_edge_start)
        {
            for(int i_cstart = 0; i_cstart < numtests; ++i_cstart)
            {
                for(int i_edge_stop = 0; i_edge_stop < numtests; ++i_edge_stop)
                {
                    for(int i_cstop = 0; i_cstop < numtests; ++i_cstop)
                    {
                        for(int i_samples = 0; i_samples < numtests_samples; ++i_samples)
                        {
                            // resize the results array to the expected number of samples
                            resultsM2D.Resize(pins.GetNumPins(), samples_FMU[i_samples], SV_CONTENT_LOSE);
                
                            TMU.SetDelayMeasure(pins, refPins, edges_start[i_edge_start], comp_start[i_cstart], edges_stop[i_edge_stop], comp_stop[i_cstop], samples_FMU[i_samples]);
                            CHECK_EQUAL(TMU_MEASURE_DELAY, TMU.GetMeasurementType(pins));
                            for(int i_pin = 0; i_pin < pins.GetNumPins(); ++i_pin)
                            {
                                CHECK_EQUAL(refPins[i_pin], TMU.GetMeasureRefPin(pins[i_pin]));
                            }
                            CHECK_EQUAL(edges_start[i_edge_start], TMU.GetStartEdge(pins));
                            CHECK_EQUAL(comp_start[i_cstart], TMU.GetStartComparator(pins));
                            CHECK_EQUAL(edges_stop[i_edge_stop], TMU.GetStopEdge(pins));
                            CHECK_EQUAL(comp_stop[i_cstop], TMU.GetStopComparator(pins));
                            CHECK_EQUAL(samples_FMU[i_samples], TMU.GetMeasureSamples(pins));
                            
                            // check reading samples using simvalue utlvoid
                            TMU.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
                            CHECK_EQUAL(0.0, resultsM1D);
                            TMU.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                            CHECK_EQUAL(0.0, resultsM2D);
                        }
                    }
                }
            }
        }
    }
    // Test Delay measure settings Variant 3 & 4 are not supported (Direction)
}


TEST(MeasureVoltageICAtomic)
{
    OutputDecorator decorator("MeasureVoltageICAtomic");

    // run both on simulator and tester
    PinML pins("pinGroup2");
    CHECK(pins.Valid());

    TMU.SetInvalidMeasureValue( pins, 1e33);
    CHECK_CLOSE( 1e33, TMU.GetInvalidMeasureValue( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

    double time = 1.0e-3;
    FloatM1D aResults( pins.GetNumPins(), 0 );

    VI.ForceV( pins, 2.0, 20.0 );
    VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
    VI.Gate( pins, VI_GATE_ON );

    //unsigned int measSamples;
    //double       measDelay;
    double       measVRange;
    double       wfAmplitude;
    double       wfOffset;
    double       wfFrequency;
    unsigned int wfSamples;
    double       wfStartValue;
    double       wfStopValue;
    double       wfSampleRate;
    double       wfPhase;
    unsigned int wfLoopCount;
    double       average;
    double       guardband = 0.1;

//------------------- Arbitrary Waveform --------------------
    //measDelay    = 400e-6;
    measVRange   = 20.0;
    wfSamples    = 450;
    wfSampleRate = 30000.0;
    wfLoopCount = 0;
    //measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);
    double dOffset = 8.0;
    double dAmpl = 10.0;


    VI.SetMeasureVRange ( pins, measVRange );

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );

    TMU.SetVohVol( pins, 2.0, -2.0 );


    time = 0.002;  // rise time
    TMU.SetTimeout( 0.05 );
    TMU.SetTriggerTimeDelay(pins, 0.0);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );

    VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", measVRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    double dStep = dAmpl/(wfSamples/3);
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr )
    {
        if( ii < wfSamples/3 )
        {
            (*dataS1DItr) = ii*dStep + dOffset;
        }
        else if( (ii >= wfSamples/3)  && (ii < (2*wfSamples)/3 ) )
        {
            (*dataS1DItr) = dAmpl + dOffset;
        }
        else
        {
            (*dataS1DItr) = dAmpl - (ii - 2*wfSamples/3 + 1)*dStep + dOffset;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();

    TMUStatusM1D resStatus;
    TMUStatusM1D voidStatus;
    voidStatus = UTL_VOID;

    // Measure Frequency atomic
    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( UTL::TMU_STATUS_IDLE, resStatus);
    TMU.SetVohVol( pins, 2.0, -2.0);
    double frequency = 66.7;  // period
    TMU.SetFrequencyMeasure( pins, frequency );

    VI.StartWaveform(pins );
    TMU.Start( pins );
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), frequency ) );
    CHECK_CLOSE( frequency, aResults, frequency * 0.1 );
    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    
    // Measure Period atomic
    TMU.SetVohVol( pins, 2.5 , -2.5  );//TMU.SetVohVol( pins, 3.0 , -3.0  );
    time = 0.015;  // period
    TMU.SetPeriodMeasure( pins, 65.0 );
    VI.StartWaveform(pins );
    TMU.Start( pins );
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    CHECK_CLOSE( time, aResults, time * 0.1 );
    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    
    // Measure Pulse Width atomic
    TMU.SetTimeout( 0.05 );
    TMU.SetVohVol( pins, 2.0, -2.0 );
    time = 0.01;  // period
    TMU.SetPulseWidthMeasure( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW);
    VI.StartWaveform(pins );
    TMU.Start( pins );
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    CHECK_CLOSE( time, aResults, time * 0.1 );
    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    
    // Measure Pulse Width atomic
    TMU.SetTimeout( 0.05 );
    TMU.SetVohVol( pins, 2.0 , -2.0 );
    time = 0.005;  // period
    TMU.SetPulseWidthMeasure( pins, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);
    VI.StartWaveform(pins );
    TMU.Start( pins );
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    CHECK_CLOSE( time, aResults, time * 0.1 );
    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    
    VI.DeleteWaveform("MyArbWave");
    VI.DeleteAllWaveforms();

    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
    VI.Disconnect(pins);
}

TEST(MeasureCurrentICAtomic)
{
    OutputDecorator decorator("MeasureCurrentICAtomic");


    // run both on simulator and tester
    PinML pins("pin2");

    FloatM1D loadRes(pins.GetNumPins());
    loadRes[SITE_1][0] =   5.0e3; //   5 K
    loadRes[SITE_2][0] = 500.0;   // 500

    TMU.SetInvalidMeasureValue( pins, 1e33);

    double time = 1.0e-3;
    double vRange = 20.0;
    FloatM1D aResults( pins.GetNumPins(), 0 );

    VI.ForceV(pins, 0.0, vRange);
    VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
    VI.Gate( pins, VI_GATE_ON );

    //unsigned int measSamples;
    //double       measDelay;
    double       measVRange;
    double       wfAmplitude;
    double       wfOffset;
    double       wfFrequency;
    unsigned int wfSamples;
    double       wfStartValue;
    double       wfStopValue;
    double       wfSampleRate;
    double       wfPhase;
    unsigned int wfLoopCount;
    double       average;
    double       guardband = 0.1;


//------------------- Arbitrary Waveform --------------------
    //measDelay    = 400e-6;
    measVRange   = 20.0;
    wfSamples    = 450;
    wfSampleRate = 3000.0;
    wfLoopCount = 0;
    //measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);
    double dOffset = 8.0;
    double dAmpl = 10.0;


    VI.ForceV(pins, 0, vRange);
    double vHigh = 30;//5;
    FloatM1D iHigh(pins.GetNumPins(), vHigh);
    iHigh = iHigh / loadRes;

    TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);
    CHECK_EQUAL( UTL::TMU_MEASURE_CURRENT, TMU.GetMeasureMode( pins ) );

    TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.2));
    TMU.SetTimeout( 0.5 );
    TMU.SetTriggerTimeDelay(pins, 0.0);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );

    VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", measVRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    double dStep = dAmpl/(wfSamples/3);
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr ) 
    {
        if( ii < wfSamples/3 ) 
        {
            (*dataS1DItr) = ii*dStep + dOffset;
        }
        else if( (ii >= wfSamples/3)  && (ii < (2*wfSamples)/3 ) ) 
        {
            (*dataS1DItr) = dAmpl + dOffset;
        }
        else 
        {
            (*dataS1DItr) = dAmpl - (ii - 2*wfSamples/3 + 1)*dStep + dOffset;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();

    // Measure Rise Time atomic
    TMU.SetTimeout( 0.5 );
    TMU.SetRiseTimeMeasure( pins );
    TIME.Wait(0.005);
    time = 0.01;  // rise time
    
    VI.StartWaveform(pins );
    
    TMUStatusM1D resStatus;
    TMUStatusM1D voidStatus;
    voidStatus = UTL_VOID;
    
    TMU.Start( pins );
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    CHECK_CLOSE( time, aResults, time * 0.1 );
    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);

    // Measure Frequency atomic
    TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.2));
    TIME.Wait(0.005);
    double frequency = 6.67;  // period
    TMU.SetFrequencyMeasure( pins, frequency );
    VI.StartWaveform(pins );
    TMU.Start( pins );
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), frequency ) );
    CHECK_CLOSE( frequency, aResults, frequency * 0.1 );
    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    
    // Measure Period atomic
    TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.3));
    TIME.Wait(0.005);
    time = 0.15;  // period
    TMU.SetPeriodMeasure( pins, 6.50 );
    VI.StartWaveform(pins );
    TMU.Start( pins );
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    CHECK_CLOSE( time, aResults, time * 0.1 );
    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    
    // Measure Pulse Width atomic
    TMU.SetTimeout( 0.5 );
    TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.3));
    TIME.Wait(0.005);
    time = 0.1;  // period
    TMU.SetPulseWidthMeasure( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW);
    VI.StartWaveform(pins );
    TMU.Start( pins );
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    CHECK_CLOSE( time, aResults, time * 0.1 );
    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    
    // Measure Pulse Width atomic
    TMU.SetTimeout( 0.5 );
    TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.3));
    TIME.Wait(0.005);
    time = 0.05;  // period
    TMU.SetPulseWidthMeasure( pins, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);
    VI.StartWaveform(pins );
    TMU.Start( pins );
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    CHECK_CLOSE( time, aResults, time * 0.1 );
    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    
    VI.DeleteWaveform("MyArbWave");
    VI.DeleteAllWaveforms();

    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
    VI.Disconnect(pins);
}

TEST(MeasureSineFrequencyByCount)
{
    OutputDecorator decorator("MeasureSineFrequencyByCount");

    // run both on simulator and tester
    PinML pins("pinGroup3");

    TMU.SetInvalidMeasureValue( pins, 1e33);
    CHECK_CLOSE( 1e33, TMU.GetInvalidMeasureValue( pins ), 1e-10 );

    FloatM1D float_voidM1D( pins.GetNumPins(), UTL_VOID );
    FloatM1D aResults( pins.GetNumPins(), 0 );

    VI.ForceV( pins, 0.0, 20.0 );
    VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
    VI.Gate( pins, VI_GATE_ON );

    //unsigned int measSamples;
    //double       measDelay;
    double       measVRange;
    double       wfAmplitude;
    double       wfOffset;
    double       wfFrequency;
    unsigned int wfSamples;
    double       wfStartValue;
    double       wfStopValue;
    double       wfSampleRate;
    double       wfPhase;
    unsigned int wfLoopCount;
    double       average;
    double       guardband = 0.1;

    //------------------ Sine Waveform --------------------

    //measDelay   = 20e-6;
    measVRange  = 20.0;
    wfAmplitude = 4.0;
    wfOffset    = 2.0;
    wfFrequency = 100.0;
    wfSamples   = 500;
    wfPhase     = -2.0;
    wfLoopCount = 200;
    //measSamples = (unsigned int)((1 / wfFrequency) / measDelay);

    VI.SetMeasureVRange ( pins, measVRange );

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );

    TMU.SetVohVol( pins, 4.0, 0.0);
    TMU.SetTimeout( 1.0 );
    TMU.SetTriggerTimeDelay(pins, 0.0);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );

    VI.DefineSineWaveform ( "SineWaveform",
            pins,              // PinML structure
            wfAmplitude,     // voltage or current sine wave amplitude
            wfOffset,        // voltage or current sine wave offset
            wfFrequency,          // Sine wave frequency in Hz
            wfPhase,         // Sine wave phase in radians
            wfSamples,        // number of samples in the waveform
            VI_FORCE_V );
    VI.SetWaveformRange("SineWaveform", measVRange);
    VI.SetWaveformLoopCount("SineWaveform", wfLoopCount);
    VI.LoadWaveform("SineWaveform");

    VI.SelectWaveform("SineWaveform", pins);
    VI.PrepareWaveform();

    VI.StartWaveform(pins);

    TMU.MeasureFrequencyByCount(pins, 100, wfFrequency, aResults, wfFrequency);
    CHECK_CLOSE( wfFrequency, aResults, 1.0e-6 );
    
    TMU.MeasureFrequencyByCount(pins, 100, wfFrequency, aResults, float_voidM1D);
    CHECK_CLOSE( wfFrequency, aResults, 1.0e-6 );

    TMUStatusM1D resStatus;
    TMUStatusM1D voidStatus;
    voidStatus = UTL_VOID;
    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY_COUNTER, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    //VI.DisconnectRipple( pins );
    VI.DeleteWaveform("SineWaveform");

    VI.DeleteAllWaveforms();

    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
    VI.Disconnect(pins);
}

TEST(MeasureRampFrequencyByCount)
{
    OutputDecorator decorator("MeasureRampFrequencyByCount");

    PinML pins("pinGroup2");

    TMU.SetInvalidMeasureValue( pins, 1e33);
    CHECK_CLOSE( 1e33, TMU.GetInvalidMeasureValue( pins ), 1e-10 );

    double frequency = 100.0;
    FloatM1D aResults( pins.GetNumPins(), 0 );

    VI.ForceV( pins, 0.0, 20.0 );
    VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
    VI.Gate( pins, VI_GATE_ON );

    unsigned int measSamples;
    //double       measDelay;
    double       measVRange;
    double       wfAmplitude;
    double       wfOffset;
    double       wfFrequency;
    unsigned int wfSamples;
    double       wfStartValue;
    double       wfStopValue;
    double       wfSampleRate;
    double       wfPhase;
    unsigned int wfLoopCount;
    double       average;
    double       guardband = 0.1;

    //------------------- Ramp Waveform --------------------

    //measDelay    = 80e-6;
    measVRange   = 20.0;
    wfSamples    = 50;
    wfStartValue = -5.0;
    wfStopValue  = 5.0;
    wfSampleRate = 20000.0;
    wfLoopCount = 0;

    VI.SetMeasureVRange ( pins, measVRange );

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );

    frequency = wfSampleRate / wfSamples;

    TMU.SetVohVol( pins, 2.5, -2.5);//TMU.SetVohVol( pins, 3.0, -3.0);
    TMU.SetTimeout( 0.03 );
    TMU.SetTriggerTimeDelay(pins, 0.0);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );
    TMU.SetRiseTimeMeasure( pins );

    VI.DefineRampWaveform ("RampWaveform", pins, wfStartValue, wfStopValue, wfSamples);
    VI.SetWaveformRange("RampWaveform", measVRange);
    VI.SetWaveformSampleRate("RampWaveform", wfSampleRate);
    VI.SetWaveformLoopCount("RampWaveform", wfLoopCount);
    VI.LoadWaveform("RampWaveform");

    VI.SelectWaveform("RampWaveform", pins);
    VI.PrepareWaveform();

    VI.StartWaveform(pins);
    
    TMU.MeasureFrequencyByCount(pins, 100, frequency, aResults, frequency);

    CHECK_CLOSE( frequency, aResults, frequency * 0.1 );

    TMUStatusM1D resStatus;
    TMUStatusM1D voidStatus;
    voidStatus = UTL_VOID;
    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY_COUNTER, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    //VI.DisconnectRipple( pins );
    VI.DeleteWaveform("RampWaveform");

    VI.DeleteAllWaveforms();

    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
    VI.Disconnect(pins);
}

TEST(MeasureArbitraryFrequencyByCount)
{
    OutputDecorator decorator("MeasureArbitraryFrequencyByCount");

    PinML pins("pinGroup2");

    TMU.SetInvalidMeasureValue( pins, 1e33);
    CHECK_CLOSE( 1e33, TMU.GetInvalidMeasureValue( pins ), 1e-10 );

    double frequency = 100.0;
    FloatM1D aResults( pins.GetNumPins(), 0 );

    VI.ForceV( pins, 0.0, 20.0 );
    VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
    VI.Gate( pins, VI_GATE_ON );

    //unsigned int measSamples;
    //double       measDelay;
    double       measVRange;
    double       wfAmplitude;
    double       wfOffset;
    double       wfFrequency;
    unsigned int wfSamples;
    double       wfStartValue;
    double       wfStopValue;
    double       wfSampleRate;
    double       wfPhase;
    unsigned int wfLoopCount;
    double       average;
    double       guardband = 0.1;

//------------------- Arbitrary Waveform --------------------
    //measDelay    = 400e-6;
    measVRange   = 20.0;
    wfSamples    = 300;
    wfSampleRate = 90000.0;
    wfLoopCount = 0;
    //measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);
    double dOffset = 8.0;
    double dAmpl = 10.0;

    frequency = wfSampleRate/wfSamples;
    VI.SetMeasureVRange ( pins, measVRange );

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );

    VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", measVRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    double dStep = dAmpl/(wfSamples/3);
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr ) 
    {
        if( ii < 3*wfSamples/10 ) 
        {
            (*dataS1DItr) = ii*dStep + dOffset;
        }
        else if( (ii >= 3*wfSamples/10)  && (ii < 7*wfSamples/10) ) 
        {
            (*dataS1DItr) = dAmpl + dOffset;
        }
        else 
        {
            (*dataS1DItr) = dAmpl - (ii - 7*wfSamples/10 + 1)*dStep + dOffset;
        }
    }

    TMU.SetVohVol( pins, 2.0, -2.0);
    TMU.SetTimeout( 1.0 );
    TMU.SetTriggerTimeDelay(pins, 0.0);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();
    VI.StartWaveform(pins );

    FloatM1D resolutionM1D;
    UnsignedM1D pulsesM1D;
    
    FloatM1D float_voidM1D;
    UnsignedM1D uint_voidM1D;
    
    float_voidM1D = UTL_VOID;
    uint_voidM1D = UTL_VOID;
    
    TIME.Wait(0.015);
    int pulseCount = 200;
    double expResolution = frequency/pulseCount;

    TMU.MeasureFrequencyByCount(pins, pulseCount, frequency, aResults, frequency);

    CHECK_CLOSE( frequency, aResults, frequency * 0.001 );

    TMUStatusM1D resStatus;
    TMUStatusM1D voidStatus;
    voidStatus = UTL_VOID;
    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY_COUNTER, TMU.GetMeasurementType( pins ) );

    // check by letting the driver calculate
    TMU.ReadResolution(pins, resolutionM1D, float_voidM1D);
    CHECK_CLOSE(expResolution, resolutionM1D, 1.0e-6);
    
    // check by simulation value
    TMU.ReadResolution(pins, resolutionM1D, expResolution*2);
    CHECK_EQUAL(expResolution*2, resolutionM1D);
    
    // check by letting the driver calculate
    TMU.ReadPulseCount(pins, pulsesM1D, uint_voidM1D);
    CHECK_EQUAL(0, pulsesM1D);
    
    // check by simulation value
    TMU.ReadPulseCount(pins, pulsesM1D, pulseCount);
    CHECK_EQUAL(pulseCount, pulsesM1D);
    
    FloatM1D gateM1D;
    double expGateTime = pulseCount/frequency;
    
    // check by letting the driver calculate
    TMU.ReadGateTime(pins, gateM1D, float_voidM1D);
    CHECK_CLOSE(expGateTime, gateM1D, 1.0e-6);
    
    // check by simulation value
    TMU.ReadGateTime(pins, gateM1D, expGateTime*2);
    CHECK_CLOSE(expGateTime*2, gateM1D, 1.0e-6);
    
    VI.StopWaveform(pins);
    VI.DeleteAllWaveforms();

    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
    VI.Disconnect(pins);
}

TEST(MeasureVoltageIC)
{
    OutputDecorator decorator("MeasureVoltageIC");

    PinML pins("pinGroup2");

    TMU.SetInvalidMeasureValue( pins, 1e33);
    CHECK_CLOSE( 1e33, TMU.GetInvalidMeasureValue( pins ), 1e-10 );

    double time = 1.0e-3;
    FloatM1D aResults( pins.GetNumPins(), 0 );

    VI.ForceV( pins, 0.0, 20.0 );
    VI.Connect(pins, VI_TO_DUT ,  VI_MODE_REMOTE );
    VI.Gate( pins, VI_GATE_ON );

    //unsigned int measSamples;
    //double       measDelay;
    double       measVRange;
    double       wfAmplitude;
    double       wfOffset;
    double       wfFrequency;
    unsigned int wfSamples;
    double       wfStartValue;
    double       wfStopValue;
    double       wfSampleRate;
    double       wfPhase;
    unsigned int wfLoopCount;
    double       average;
    double       guardband = 0.1;

//------------------- Arbitrary Waveform --------------------
    //measDelay    = 400e-6;
    measVRange   = 20.0;
    wfSamples    = 450;
    wfSampleRate = 30000.0;
    wfLoopCount = 0;
    //measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);
    double dOffset = 8.0;
    double dAmpl = 10.0;

    VI.SetMeasureVRange ( pins, measVRange );

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );

    TMU.SetVohVol( pins, 2.0, -2.0);
    time = 0.002;
    TMU.SetTimeout( 0.03 );
    TMU.SetTriggerTimeDelay(pins, 0.0);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );

    VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", measVRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    double dStep = dAmpl/(wfSamples/3);
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr ) 
    {
        if( ii < wfSamples/3 ) 
        {
            (*dataS1DItr) = ii*dStep + dOffset;
        }
        else if( (ii >= wfSamples/3)  && (ii < (2*wfSamples)/3 ) ) 
        {
            (*dataS1DItr) = dAmpl + dOffset;
        }
        else 
        {
            (*dataS1DItr) = dAmpl - (ii - 2*wfSamples/3 + 1)*dStep + dOffset;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();
    VI.StartWaveform(pins );
    
    time = 0.01;
    TMU.MeasurePulseWidth( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW, aResults, FloatM1D( pins.GetNumPins(), time ) );
    CHECK_CLOSE( time, aResults, time * 0.1 );

    TMUStatusM1D resStatus;
    TMUStatusM1D voidStatus;
    voidStatus = UTL_VOID;
    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    
    VI.StartWaveform(pins );
    
    time = 0.005;
    TMU.MeasurePulseWidth( pins, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH, aResults, FloatM1D( pins.GetNumPins(), time ) );
    CHECK_CLOSE( time, aResults, time * 0.1 );

    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    
    VI.StartWaveform(pins );
    
    time = 0.002;
    TIME.Wait(0.015);
    TMU.MeasureRiseTime( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    CHECK_CLOSE( time, aResults, time * 0.1 );

    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    
    VI.StartWaveform(pins );
    
    time = 0.015;
    TIME.Wait(0.015);
    TMU.MeasurePeriod( pins, 66.7, UTL::TMU_FALLING_EDGE, aResults, FloatM1D( pins.GetNumPins(), time ) );
    CHECK_CLOSE( time, aResults, time * 0.1 );

    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    
    VI.StartWaveform(pins );
    
    double frequency = 66.7;
    TMU.MeasureFrequency( pins, frequency, UTL::TMU_FALLING_EDGE, aResults, FloatM1D( pins.GetNumPins(), frequency ) );
    CHECK_CLOSE( frequency, aResults, frequency * 0.1 );

    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    
    VI.StartWaveform(pins );
    
    time = 0.002;
    TIME.Wait(0.005);
    TMU.MeasureFallTime( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    CHECK_CLOSE( time, aResults, time * 0.1 );

    TMU.ReadStatus( pins, resStatus, voidStatus );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    VI.DeleteWaveform("MyArbWave");
    VI.DeleteAllWaveforms();

    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
    VI.Disconnect(pins);
}

/** @brief Tests the default status values at eot.*/
TEST(DefaultAtEndOfTest)
{
    OutputDecorator decorator("DefaultAtEndOfTest");

    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD);
    
    // test using pinlist
    PinML pins("pinGroup1");
    CHECK( pins.Valid() );

    // ---------------------------------------------- Connect ----------------------------------------------
    CHECK_EQUAL( VIS72::TMU_LB::CONNECT_PATH_DFLT, TMU.GetConnectPath(pins) );

    VI.ForceV(pins, 0.0, 2.5);
    CHECK_CLOSE( VIS72::VI::MAX_I_FV0, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_CURRENT ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::VI::MIN_I_FV , TMU.GetRangeMin( pins, UTL::TMU_MEASURE_CURRENT ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_VMAX_DFLT, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_VOLTAGE ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_VMIN_DFLT, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_VOLTAGE ), VIS72::TMU_LB::DATA_TOLERANCE );
    
    VI.ForceV(pins, 0.0, 6.0);
    CHECK_CLOSE( VIS72::VI::MAX_I_FV1, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_CURRENT ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::VI::MIN_I_FV , TMU.GetRangeMin( pins, UTL::TMU_MEASURE_CURRENT ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_VMAX_DFLT, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_VOLTAGE ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_VMIN_DFLT, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_VOLTAGE ), VIS72::TMU_LB::DATA_TOLERANCE );
    
    VI.ForceV(pins, 0.0, 20.0);
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_IMAX_DFLT, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_CURRENT ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_IMIN_DFLT, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_CURRENT ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_VMAX_DFLT, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_VOLTAGE ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::RANGE_VMIN_DFLT, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_VOLTAGE ), VIS72::TMU_LB::DATA_TOLERANCE );

    // ---------------------------------------------- Levels ----------------------------------------------=
    CHECK_CLOSE( VIS72::TMU_LB::VOH_DFLT, TMU.GetVoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::VOH_HYST_DFLT, TMU.GetVohHysteresis( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::VOL_DFLT, TMU.GetVol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::VOL_HYST_DFLT, TMU.GetVolHysteresis( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::IOH_DFLT, TMU.GetIoh( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_CLOSE( VIS72::TMU_LB::IOL_DFLT, TMU.GetIol( pins ), VIS72::TMU_LB::DATA_TOLERANCE );

    // ---------------------------------------------- Trigger ----------------------------------------------
    CHECK_EQUAL( VIS72::TMU_LB::TRIGGER_TYPE_DFLT, TMU.GetTriggerType( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::EDGE_TYPE_DFLT, TMU.GetTriggerEdge( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::TRIGGER_TIME_DELAY_DFLT, TMU.GetTriggerTimeDelay( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::TRIGGER_SYNC_DFLT, TMU.GetTriggerSyncRef( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::TRIGGER_EVENT_DELAY_DFLT, TMU.GetTriggerEventDelay( pins ) );


    // ---------------------------------------------- Measure ----------------------------------------------
    CHECK_CLOSE( UTL_FAIL_VALUE, TMU.GetInvalidMeasureValue( pins ), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_EQUAL( VIS72::TMU_LB::DIGITIZE_MODE_DFLT, TMU.GetDigitizeMode( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::MEASURE_TYPE_DFLT, TMU.GetMeasurementType( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::MEASURE_MODE_DFLT, TMU.GetMeasureMode( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::START_COMPARATOR_DFLT, TMU.GetStartComparator( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::STOP_COMPARATOR_DFLT, TMU.GetStopComparator( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::START_EDGE_DFLT, TMU.GetStartEdge( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::STOP_EDGE_DFLT, TMU.GetStopEdge( pins ) );
    CHECK_EQUAL( VIS72::TMU_LB::MEASURE_TRIGGER_MODE_DFLT, TMU.GetTriggerMode( pins ) );

    // ------------------------------------------- Miscellaneous -------------------------------------------
    CHECK_CLOSE( VIS72::TMU_LB::TIMEOUT_DFLT, TMU.GetTimeout(), VIS72::TMU_LB::DATA_TOLERANCE );
    CHECK_EQUAL( VIS72::TMU_LB::MUX_MODE_DFLT, TMU.GetMuxMode( pins ));
}

TEST(TestGcovImproving)
{
    OutputDecorator decorator("SPR185841 GCOV Improving");

    PinML const pin1("pin1");
    PinML const pinsG1("pinGroup1");
    FloatM1D aResults(pin1.GetNumPins(), 0);
    FloatM2D resultsM2D(pin1.GetNumPins());
    FloatM2D utlVoidM2D(pin1.GetNumPins());
    utlVoidM2D = UTL_VOID;

    //*****Improve vis72_tmu_lb_pr_readsamples GCOV*****//
    // Measure type TMU_MEASURE_FREQUENCY_COUNTER cannot be combined with ReadMeasureSamples in VIS72_TMU_PR_READ_SAMPLES::Read
    TMU.MeasureFrequencyByCount(pin1, 100, 100.0, aResults, 100.0);
    TMU.ReadMeasureSamples(pin1, resultsM2D, utlVoidM2D);        

    // max_usersample > results_dim is true in VIS72_TMU_PR_READ_SAMPLES::Read
    // Results array is not large enough to hold all the samples
    TMU.SetDutyCycleMeasure(pin1, 1.0, TMU_RISING_EDGE, 1000);
    TMU.ReadMeasureSamples(pin1, resultsM2D, utlVoidM2D);

    //*****Improve vis72_tmu_lb_pr_measure_cnt_setup GCOV*****//
    // if(0 >= (*it_freq)) in VIS72_TMU_PR_MEASURE_COUNT_SETUP::Write
    TMU.MeasureFrequencyByCount(pin1, 100, -100.0, aResults, 100.0);
    // if( 0 == (*it_pulses)) in VIS72_TMU_PR_MEASURE_COUNT_SETUP::Write
    TMU.MeasureFrequencyByCount(pin1, 0, 100.0, aResults, 100.0);
    // if ( (*it_pulses) / (*it_freq) < VIS72::TMU_LB::READ_GATE_TIME_MIN ) in VIS72_TMU_PR_MEASURE_COUNT_SETUP::Write
    TMU.MeasureFrequencyByCount(pin1, 1, 500000000, aResults, 100.0);
    // if ( (*it_pulses) / (*it_freq) > VIS72::TMU_LB::READ_GATE_TIME_MAX ) in VIS72_TMU_PR_MEASURE_COUNT_SETUP::Write
    TMU.MeasureFrequencyByCount(pin1, 100, 1.0, aResults, 100.0);

    //*****Improve vis72_tmu_lb_pr_trigger GCOV*****//
    // case TMU_MEASURE_FREQUENCY in VIS72_TMU_PR_TRIGGER_DELAY_SETUP::Write for UTL_TMU_EVENT_DELAY_TASK
    TMU.SetFrequencyMeasure(pin1, 1.0e3);
    TMU.SetTriggerEventDelay(pin1, 100);

    // case TMU_TRIGGER_ON_SYNCREF in VIS72_TMU_PR_TRIGGER_SETUP::Write
    // executing VIS72_TMU_PR_TRIGGER_SETUP::WriteTypeOnSyncRef
    UnitTestSetupObjects setupObjects("SyncTable1");
    StringS syncRefName("Sync1");
    TMU.SetTrigger(pin1, TMU_TRIGGER_ON_SYNCREF, syncRefName);

    //*****Improve vis72_tmu_lb_pr_measure_setup GCOV*****//
    FloatM1D exp_freq(pinsG1.GetNumPins(), 0);
    UnsignedM1D samples_FMU(pinsG1.GetNumPins(), 1);
    // if ( freq < MIN_EXPECTED_FREQ || freq > MAX_EXPECTED_FREQ) in VIS72_TMU_PR_MEASURE_SETUP::CheckExpectedFrequency
    // Sample count outside allowed range. Measure Type: TMU_MEASURE_TYPE::TMU_MEASURE_FREQUENCY, Minimum value: 1, Maximum value: 510
    // Expected frequency outside allowed range.
    samples_FMU[SITE_1][1] = 520;   
    TMU.SetFrequencyMeasure(pinsG1, exp_freq, TMU_FALLING_EDGE, samples_FMU);
    samples_FMU[SITE_1][1] = 20;   
    TMU.SetFrequencyMeasure(pinsG1, exp_freq, TMU_FALLING_EDGE, samples_FMU);
    // Sample count outside allowed range. Measure Type: TMU_MEASURE_TYPE::TMU_MEASURE_FREQUENCY, Minimum value: 1, Maximum value: 510
    // Expected frequency outside allowed range
    exp_freq[SITE_1][1] = 100;
    TMU.SetFrequencyMeasure(pinsG1, exp_freq, TMU_FALLING_EDGE, samples_FMU);

    // invalid EdgeType for UTL_TMU_MEASURE_FREQUENCY_TASK in VIS72_TMU_PR_MEASURE_SETUP::Validate
    // Value out of range
    TMU.SetFrequencyMeasure(pin1, 0.0238, (TMUEdgeTypeS)1000);
    // invalid EdgeType for UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK in VIS72_TMU_PR_MEASURE_SETUP::Validate
    // Value out of range
    TMU.SetPeriodMeasure(pin1, 0.0238, (TMUEdgeTypeS)1000);
    // invalid EdgeType for UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK in VIS72_TMU_PR_MEASURE_SETUP::Validate
    // Value out of range
    TMU.SetPulseWidthMeasure(pin1, UTL::TMU_RISING_EDGE, (TMUComparatorS)100, UTL::TMU_CMP_HIGH);    

    // pins.GetNumPins() != st.RefPins.GetNumPins() is true for case UTL_TMU_ATOMIC_MEASURE_DELAY_TASK in VIS72_TMU_PR_MEASURE_SETUP::Validate
    // Number of pins in the pin selection does not match the number of refPins provided
    TMU.SetDelayMeasure(pin1, pinsG1, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_INPUT_TO_INPUT, 1);
    // The pin and its refpin must be on the same slot and segment
    TMU.SetDelayMeasure(pin1, "sysTrigOut12", TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_INPUT_TO_INPUT, 1);

    /* vis72_tmu_lb_pr_levels */
    // VIS72_TMU_PR_ILEVELS_SETUP::WriteIoh
    // IOH value outside of current VI MIrange (0.025A)
    TMU.SetIoh(pinsG1, 0.05);

    // VIS72_TMU_PR_ILEVELS_SETUP::WriteIol
    // IOL value outside of current VI MIrange (0.025A)
    TMU.SetIol(pinsG1, 0.05);

    // VIS72_TMU_PR_ILEVELS_SETUP::WriteIohIol
    // IOL value outside of current VI MIrange (0.025A)
    TMU.SetIohIol(pinsG1, 0.02, 0.05);

    // VIS72_TMU_PR_ILEVELS_SETUP::WriteIohIol
    // IOH value outside of current VI MIrange (0.025A)
    TMU.SetIohIol(pinsG1, 0.05, 0.02);

    /* vis72_tmu_lb_pr_start */
    FloatM2D a_result;
    FloatM1D b_result;
    FloatM2D c_result;

    double frequency = 66.7;
    TIME.Wait(0.005);
    TMU.MeasureDigitize(pinsG1, frequency, UnsignedM(20), TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE, a_result, frequency);
    CHECK_EQUAL(UTL::TMU_MEASURE_DIGITIZED, TMU.GetMeasurementType(pinsG1));

    TIME.Wait(0.005);
    TMU.SetTrigger(pinsG1, pinsG1, UTL::TMU_TRIGGER_ON_PIN);
    TMU.MeasureDutyCycle(pinsG1, frequency, TMU_RISING_EDGE, 10, b_result, frequency);
    CHECK_EQUAL(UTL::TMU_MEASURE_DUTY_CYCLE, TMU.GetMeasurementType(pinsG1));

    TIME.Wait(0.005);
    // UTL::TMU_TRIGGER_ON_SYNCREF tested in HUT. Reason: cannot add a syncref table in an EUT
    // TMU.SetTrigger(pins, pins, UTL::TMU_TRIGGER_ON_SYNCREF);
    TMU.MeasureDelay(pinsG1, PinML("pinGroup2"), TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 1, c_result, 0.0);
    CHECK_EQUAL(UTL::TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinsG1));
}
