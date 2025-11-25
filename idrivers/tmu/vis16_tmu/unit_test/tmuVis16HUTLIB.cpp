//
// Copyright (C) LTX Corporation 2017-2018
//               ALL RIGHTS RESERVED
//
// Note: This file is shared for VIS16 and VI1x testing. The test fixtures for
// each of these instruments are similar in their loads for the VIS16 and VI1x
// A ports. However, some of the channels (0 based: 0, 2, 8, 10 & 12) do have some
// differences in their resistances and specs, e.g. 50 Ohm +-5% vs 2 100 Ohm +- 1% in parallel.
// All of the VI1x channels have a significant amount of additional trace length due to the addition of the Smart Matrix.
// This will impact current measurements and slew rates.
//

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "testerbus/manager/TesterBusIf.h"
#include <iomanip>
#include <vector>
#include <map>

using namespace std;

#define TEST_LoadBoardCheck
#define Test_VoltageComparators
#define Test_CurrentComparators
#define Test_MeasureVoltageICAtomic
#define Test_MeasureCurrentICAtomic
#define Test_MeasureCurrentICMatrix
#define Test_MeasureSineFrequencyByCount
#define Test_MeasureRampFrequencyByCount
#define Test_MeasureArbitraryFrequencyByCount
#define Test_MeasureVoltageIC
#define Test_SyncRefMeasureVoltage
#define Test_SyncRefMeasureHighCurrent  // 300mA
#define Test_SyncRefMeasureCurrent      // 3mA and 30mA
#define Test_SyncRefMeasureLowCurrent   // 300uA
#define Test_SyncRefMeasureMicroCurrent // 3uA
#define Test_SyncRefMeasureNanoCurrent  // 300nA
#define Test_SyncRefMeasureCurrentGangBy2
//#define Test_SyncRefMeasurePulseWidth    // TODO : Finish development of this test so it passes consistently
#define Test_DataSequencer

 //#define DO_DEBUG_EVENTS
 //#define DO_DEBUG_MEASURE_FALL_TIME_ATOMIC_PASS
 //#define DO_DEBUG_MEASURE_FALL_TIME_ATOMIC_FAIL
 //#define DO_DEBUG_TMU_SYNCREF_THRESHOLDS

 //#define TEST_MEASURE_FALL_TIME_ATOMIC_FAIL See SPR170475

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
    UTL_RESOURCE_MANAGER* rmgr = UTL_RESOURCE_MANAGER::instance();
    UTL_DELAY_MANAGER& delayMgr(*UTL_DELAY_MANAGER::GetDelayManager());

    //--------------------------------------------------------------------------
    const bool isPHX(!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix
    bool isVi1(false);
    const bool isVTAP(LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP");

    //--------------------------------------------------------------------------
    bool IsSim() {
        static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
        return isSim;
    }

    //--------------------------------------------------------------------------
    std::string TestName(const std::string& prettyFunction)
    {
        size_t colons = prettyFunction.find("::");
        if (colons == std::string::npos)
            return "::";
        size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
        size_t end = colons - begin;
        return prettyFunction.substr(begin, end);
    }

    //--------------------------------------------------------------------------
    class TestMsg 
    {
    private:
        const std::string _test;
    public:
        TestMsg(const std::string &test) : _test(test) {
            std::cout << "-----------------------------" << std::endl;
            std::cout << "Entering TEST(" << _test << ")" << std::endl;
        }

        ~TestMsg() {
            std::cout << "Exiting  TEST(" << _test << ")" << std::endl;
            std::cout << "-----------------------------" << std::endl;
        }
    };

    //----------------------------------------------------------------------------
    class KillCout
    {
    public:
        KillCout() { std::cout.setstate(std::ios_base::badbit); }
        ~KillCout() { std::cout.clear(); }
    };

    //----------------------------------------------------------------------------
    void ClearEvents()
    {
        KillCout kc;
        LTXC::Core::TesterBusIf().displayEvents(std::cout);
    }

    //----------------------------------------------------------------------------
    template<class TypeM1D, typename Type>
    class mkM1D: public TypeM1D
    {
    public:
        mkM1D(PinML pins, map<SITE, vector<Type> > values) :
                TypeM1D(pins.GetNumPins())
        {
            for (int pinNo = 0; pinNo < pins.GetNumPins(); pinNo++)
            {
                for (SiteIter siteItr = LoadedSites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    SITE siteNo = siteItr.GetValue();
                    (*this)[siteNo][pinNo] = values[siteNo][pinNo];
                }
            }
        }
    };
}

extern	bool	LtxSoftwareUnitTest;

#ifdef TEST_LoadBoardCheck
//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
  if ( isVTAP )
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1706, 0, 100))); // SQA DxV fixture
  else if ( isPHX )
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1505, 0, 100))); // CCTest load board
}
#endif

//-----------------------------------------------------------------------------
TEST( Setup )
{
    // use a pin we know is there for both VIS16 and VI1 to avoid a thrown exception for a non-existant pin
    std::string	hwTypeName = rmgr->GetHardwareTypeName( (*(UTL_GetInternalPinML( "pin2" ).Begin())).GetHardwareType() );
    isVi1 = (0 == hwTypeName.compare("VI1"));
}

//-----------------------------------------------------------------------------
#ifdef Test_VoltageComparators
TEST( VoltageComparators )
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    PinML pins("pinGroupWithoutLoadResistors");

    TMU.Initialize( pins );
    const int TMUVLevels = 3;
    double vol[ TMUVLevels ]    = { -1.5, -5.0, -12.0 };
    double voh[ TMUVLevels ]    = { 1.5, 5.0, 12.0 };
    double range[ TMUVLevels ]  = { 2.0, 6.0, 20.0 };

    double vLow[ TMUVLevels ]   = { -1.9, -5.5, -16.0 };
    double vFloat[ TMUVLevels ] = { 1.0, 4.0, 8.0 };
    double vHigh[ TMUVLevels ]  = { 1.9, 5.5, 16.0 };
    for( int i = 0; i < TMUVLevels; ++i ) {
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceV(pins, vLow[i], range[i]);
        VI.SetMeasureVRange(pins, range[i]);
        VI.SetClampsI(pins, 0.04);
        TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
        TMU.SetRange(pins, range[i], -range[i]);
        TMU.SetVoh(pins, voh[i]);
        TMU.SetVol(pins, vol[i]);
        TMU.SetRiseTimeMeasure(pins);
        CHECK_CLOSE( voh[i], TMU.GetVoh( pins ), 1e-10 );
        CHECK_CLOSE( vol[i], TMU.GetVol( pins ), 1e-10 );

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
        CHECK_EQUAL( IsSim() ? UTL::TM_FAIL : UTL::TM_PASS, stateRes );

        VI.ForceV(pins, vHigh[i], range[i]);
        TIME.Wait(0.005);
        TMU.ReadCompareState( pins, TMU_CMP_VOLTAGE, cmpState, TMU_CMP_STATE_HIGH );
        CHECK_EQUAL(UTL::TMU_CMP_STATE_HIGH, cmpState);
        TMU.TestCompareState ( pins, TMU_CMP_STATE_HIGH, TMU_CMP_VOLTAGE, stateRes);
        CHECK_EQUAL( IsSim() ? UTL::TM_FAIL : UTL::TM_PASS, stateRes );

        VI.ForceV(pins, 0.0);
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
    }
    TMU.Start( pins );
    CHECK_EQUAL( false, TMU.Wait( pins ) );
}
#endif

//-----------------------------------------------------------------------------
#ifdef Test_CurrentComparators
TEST( CurrentComparators )
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    PinML pins("pin2");

    const int TMUVLevels = 3;
    double vol[ TMUVLevels ]    = { -1.5, -5.0, -12.0 };
    double voh[ TMUVLevels ]    = { 1.5, 5.0, 12.0 };
    double range[ TMUVLevels ]  = { 2.0, 6.0, 20.0 };

    double vLow[ TMUVLevels ]   = { -1.9, -5.5, -16.0 };
    double vFloat[ TMUVLevels ] = { 1.0, 4.0, 8.0 };
    double vHigh[ TMUVLevels ]  = { 1.9, 5.5, 16.0 };

    FloatM1D loadRes(pins.GetNumPins());
    if ( isVi1 ) {
        loadRes[SITE_1][0] =   5.0e3;
        loadRes[SITE_2][0] = 500.0;
    } else {
        loadRes[SITE_1][0] =   5.1e3;
        loadRes[SITE_2][0] = 499.0;
    }

    for( int i = 0; i < TMUVLevels; ++i ) {
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceV(pins, vLow[i], range[i]);
        FloatM1D iHigh(pins.GetNumPins(), vHigh[i]*1.2);
        FloatM1D iol(pins.GetNumPins(), vol[i]);
        FloatM1D ioh(pins.GetNumPins(), voh[i]);
        iHigh = iHigh / loadRes;
        iol = iol / loadRes;
        ioh = ioh / loadRes;
        VI.SetMeasureIRange(pins, iHigh);
        VI.SetClampsI(pins, iHigh);

        TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);
        TMU.SetRange(pins, iHigh, -iHigh, TMU_MEASURE_CURRENT);
        TMU.SetIoh(pins, ioh);
        TMU.SetIol(pins, iol);
        TMU.SetRiseTimeMeasure(pins);
        CHECK_CLOSE( ioh, TMU.GetIoh( pins ), 1e-10 );
        CHECK_CLOSE( iol, TMU.GetIol( pins ), 1e-10 );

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
        CHECK_EQUAL( IsSim() ? UTL::TM_FAIL : UTL::TM_PASS, stateRes );

        VI.ForceV(pins, vHigh[i], range[i]);
        TIME.Wait(0.01);
        TMU.ReadCompareState( pins, TMU_CMP_CURRENT, cmpState, TMU_CMP_STATE_HIGH );
        CHECK_EQUAL(UTL::TMU_CMP_STATE_HIGH, cmpState);
        TMU.TestCompareState ( pins, TMU_CMP_STATE_HIGH, TMU_CMP_CURRENT, stateRes);
        CHECK_EQUAL( IsSim() ? UTL::TM_FAIL : UTL::TM_PASS, stateRes );

        VI.ForceV(pins, 0.0);
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
    }
}
#endif

//-----------------------------------------------------------------------------
#ifdef Test_MeasureVoltageICAtomic
TEST(MeasureVoltageICAtomic)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    PinML pins("pinGroupWithoutLoadResistors");

    TMU.SetInvalidMeasureValue( pins, 1e33);
    CHECK_CLOSE( 1e33, TMU.GetInvalidMeasureValue( pins ), 1e-10 );

    double time = 1.0e-3;
    FloatM1D aResults( pins.GetNumPins(), 0 );
    FloatM triggerTimeDelay(0.001);
    // FIXME See SPR172615 "VIS16/VI1x TMU.Start() fails with non-scalar parameters"
    // triggerTimeDelay[SITE_2] = 0.000999; // To exercise TMU_PR_START not scalar code

    VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-5 );
    VI.ForceV( pins, 2.0, 6.0 );
    VI.ForceI( pins, 100e-3, 100e-3 );
    VI.SetClampsV(pins, 6.0, -6.0);
    VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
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
    measVRange   = 6.0;
    wfSamples    = 450;
    wfSampleRate = 30000.0;
    wfLoopCount = 0;
    //measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);
    double dOffset = -5.0;
    double dAmpl = 10.0;

    VI.SetMeasureVRange ( pins, measVRange );

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );

    TMU.SetRange( pins, 5 V, -5 V, UTL::TMU_MEASURE_VOLTAGE );
    TMU.SetVohVol( pins, 2.0 V, -2.0 V );
    time = 0.002;  // rise time
    TMU.SetTimeout( 0.05 );
    TMU.SetTriggerTimeDelay(pins, triggerTimeDelay);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );

    VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
    TIME.Wait(0.01);

    VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", measVRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    double dStep = dAmpl/(wfSamples/3);
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr ) {
        if( ii < wfSamples/3 ) {
            (*dataS1DItr) = ii*dStep + dOffset;
        }
        else if( (ii >= wfSamples/3)  && (ii < (2*wfSamples)/3 ) ) {
            (*dataS1DItr) = dAmpl + dOffset;
        }
        else {
            (*dataS1DItr) = dAmpl - (ii - 2*wfSamples/3 + 1)*dStep + dOffset;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();

    TMUStatusM1D resStatus;

    // Measure Frequency atomic
    TMU.ReadStatus( pins, resStatus, UTL::TMU_STATUS_IDLE );
    CHECK_EQUAL( UTL::TMU_STATUS_IDLE, resStatus);
    TMU.SetVohVol( pins, 2.0 V, -2.0 V );
    double frequency = 66.7;
    TMU.SetFrequencyMeasure( pins, frequency );
    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
    TMU.Start( pins );
    CHECK_EQUAL(false, TMU.Wait(pins));
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), frequency ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << frequency << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( frequency, aResults, frequency * 0.1 );
    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    // Measure Period atomic
    TMU.SetVohVol( pins, 3.0 V, -3.0 V );
    time = 0.015;  // period
    TMU.SetPeriodMeasure( pins, 65.0 );
    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
    TMU.Start( pins );
    CHECK_EQUAL(false, TMU.Wait(pins));
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << time << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( time, aResults, time * 0.1 );
    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    // Measure Pulse Width atomic
    TMU.SetTimeout( 0.05 );
    TMU.SetVohVol( pins, 2.0 V, -2.0 V );
    time = 0.01;  // period
    TMU.SetPulseWidthMeasure( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW);
    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
    TMU.Start( pins );
    CHECK_EQUAL(false, TMU.Wait(pins));
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << time << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( time, aResults, time * 0.1 );
    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    // Measure Pulse Width atomic
    TMU.SetTimeout( 0.05 );
    TMU.SetVohVol( pins, 2.0 V, -2.0 V );
    time = 0.005;  // period
    TMU.SetPulseWidthMeasure( pins, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);
    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
    TMU.Start( pins );
    CHECK_EQUAL(false, TMU.Wait(pins));
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << time << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( time, aResults, time * 0.1 );
    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    VI.DeleteAllWaveforms();

    VI.Gate(pins, VI_GATE_OFF_LOZ); // forces 0V
    VI.Disconnect(pins);
}
#endif

//-----------------------------------------------------------------------------
#ifdef Test_MeasureCurrentICAtomic
TEST(MeasureCurrentICAtomic)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    PinML pins("pin2");

    FloatM1D loadRes(pins.GetNumPins());
    if ( isVi1 ) {
        loadRes[SITE_1][0] =   5.0e3;
        loadRes[SITE_2][0] = 500.0;
    } else {
        loadRes[SITE_1][0] =   5.1e3;
        loadRes[SITE_2][0] = 499.0;
    }

    TMU.SetInvalidMeasureValue( pins, 1e33);

    double time = 1.0e-3;
    double vRange = 6.0;
    FloatM1D aResults( pins.GetNumPins(), 0 );

    VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-9 );
    VI.ForceV( pins, 2.0, 6.0 );
    VI.ForceI( pins, 100e-3, 100e-3     );
    VI.SetClampsV(pins, 6.0, -6.0);
    VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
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
    measVRange   = 6.0;
    wfSamples    = 450;
    wfSampleRate = 3000.0;
    wfLoopCount = 0;
    //measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);
    double dOffset = -5.0;
    double dAmpl = 10.0;

    VI.ForceV(pins, 0, vRange);
    double vHigh = 5.0;
    FloatM1D iHigh(pins.GetNumPins(), vHigh);
    iHigh = iHigh / loadRes;

    FloatM1D iRange = iHigh * 1.2;

    VI.SetMeasureIRange(pins, iRange);
    VI.SetClampsI(pins, iRange);

    TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);
    CHECK_EQUAL( UTL::TMU_MEASURE_CURRENT, TMU.GetMeasureMode( pins ) );
    TMU.SetRange(pins, iRange, -iRange, TMU_MEASURE_CURRENT);
    TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.2));
    TMU.SetTimeout( 0.5 );
    TMU.SetTriggerTimeDelay(pins, 0.001);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );

    VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
    TIME.Wait(0.01);

    VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", measVRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    double dStep = dAmpl/(wfSamples/3);
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr ) {
        if( ii < wfSamples/3 ) {
            (*dataS1DItr) = ii*dStep + dOffset;
        }
        else if( (ii >= wfSamples/3)  && (ii < (2*wfSamples)/3 ) ) {
            (*dataS1DItr) = dAmpl + dOffset;
        }
        else {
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
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
    TMU.Start( pins );
    CHECK_EQUAL(false, TMU.Wait(pins));
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << time << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( time, aResults, time * 0.1 );
    TMUStatusM1D resStatus;
    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    // Measure Frequency atomic
    TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.2));
    TIME.Wait(0.005);
    double frequency = 6.67;
    TMU.SetFrequencyMeasure( pins, frequency );
    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
    TMU.Start( pins );
    CHECK_EQUAL(false, TMU.Wait(pins));
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), frequency ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << frequency << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( frequency, aResults, frequency * 0.1 );
    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    // Measure Period atomic
    TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.3));
    TIME.Wait(0.005);
    time = 0.15;  // period
    TMU.SetPeriodMeasure( pins, 6.50 );
    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
    TMU.Start( pins );
    CHECK_EQUAL(false, TMU.Wait(pins));
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << time << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( time, aResults, time * 0.1 );
    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    // Measure Pulse Width atomic
    TMU.SetTimeout( 0.5 );
    TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.3));
    TIME.Wait(0.005);
    time = 0.1;  // period
    TMU.SetPulseWidthMeasure( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW);
    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
    TMU.Start( pins );
    CHECK_EQUAL(false, TMU.Wait(pins));
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << time << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( time, aResults, time * 0.1 );
    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    // Measure Pulse Width atomic
    TMU.SetTimeout( 0.5 );
    TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.3));
    TIME.Wait(0.005);
    time = 0.05;  // period
    TMU.SetPulseWidthMeasure( pins, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);
    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
    TMU.Start( pins );
    CHECK_EQUAL(false, TMU.Wait(pins));
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << time << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( time, aResults, time * 0.1 );
    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    VI.DeleteAllWaveforms();

    VI.Gate(pins, VI_GATE_OFF_LOZ); // forces 0V
    VI.Disconnect(pins);
}
#endif

//-----------------------------------------------------------------------------
#ifdef Test_MeasureCurrentICMatrix
TEST(MeasureCurrentICMatrix)
{
    if ( ! isPHX || LtxSoftwareUnitTest )		//	do this for Phoenix only
        return;

    if ( ! isVi1 ) {  // skip this test for a VIS16 since it doesn't have a SmartMatrix
        return;
    }

    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    PinML pins("pinGroupMatrix");
    CHECK( pins.Valid() );

    FloatM1D loadRes(pins.GetNumPins());
    loadRes[SITE_1][0] =  5.0e3;
    loadRes[SITE_2][0] =  510.0;
    loadRes[SITE_1][1] =   10.0;
    loadRes[SITE_2][1] =   50.0;

    TMU.SetInvalidMeasureValue( pins, 1e33);

    double time = 1.0e-3;
    double vRange = 6.0;
    FloatM1D aResults( pins.GetNumPins(), 0 );

    VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-9 );
    VI.ForceV( pins, 2.0, 6.0 );
    VI.ForceI( pins, 100e-3, 100e-3 );
    VI.SetClampsV(pins, 6.0, -6.0);
    VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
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
    measVRange   = 6.0;
    wfSamples    = 450;
    wfSampleRate = 3000.0;
    wfLoopCount = 0;
    //measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);
    double dOffset = -5.0;
    double dAmpl = 10.0;

    VI.ForceV(pins, 0, vRange);
    double vHigh = 2.0;
    FloatM1D iHigh(pins.GetNumPins(), vHigh);
    iHigh = iHigh / loadRes;

    FloatM1D iRange = iHigh * 1.2;

    VI.SetMeasureIRange(pins, iRange);
    VI.SetClampsI(pins, iRange);

    VI.Force(pins, VI_FORCE_V, vHigh, vRange, 0.2);
    TIME.Wait(0.01);

    FloatM1D	result( pins.GetNumPins(), 0.0 );
    VI.MeasureIAverage( pins, result, iHigh);
    CHECK_CLOSE( vHigh, result * loadRes, vHigh * 0.15 );

    TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);
    CHECK_EQUAL( UTL::TMU_MEASURE_CURRENT, TMU.GetMeasureMode( pins ) );
    TMU.SetRange(pins, iRange, -iRange, TMU_MEASURE_CURRENT);
    TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.2));
    TMU.SetTimeout( 0.5 );
    TMU.SetTriggerTimeDelay(pins, 0.001);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );

    VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
    TIME.Wait(0.01);

    VI.DefineWaveform		( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange		( "MyArbWave", measVRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount	( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    double dStep = dAmpl/(wfSamples/3);
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr ) {
        if( ii < wfSamples/3 ) {
            (*dataS1DItr) = ii*dStep + dOffset;
        }
        else if( (ii >= wfSamples/3)  && (ii < (2*wfSamples)/3 ) ) {
            (*dataS1DItr) = dAmpl + dOffset;
        }
        else {
            (*dataS1DItr) = dAmpl - (ii - 2*wfSamples/3 + 1)*dStep + dOffset;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform		( "MyArbWave", dataM1D);
    VI.SelectWaveform	("MyArbWave", pins);
    VI.PrepareWaveform	();

    // Measure Rise Time atomic
    TMU.SetTimeout( 0.5 );
    TMU.SetRiseTimeMeasure( pins );
    TIME.Wait(0.005);
    time = 0.004;  // rise time
    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
    TMU.Start( pins );
    CHECK_EQUAL(false, TMU.Wait(pins));
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << time << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( time, aResults, time * 0.1 );

    TMUStatusM1D resStatus;
    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    // Measure Frequency atomic
    TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.2));
    TIME.Wait(0.005);
    double frequency = 6.67;
    TMU.SetFrequencyMeasure( pins, frequency );
    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
    TMU.Start( pins );
    CHECK_EQUAL(false, TMU.Wait(pins));
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), frequency ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << frequency << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( frequency, aResults, frequency * 0.1 );

    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    // Measure Period atomic
    TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.3));
    TIME.Wait(0.005);
    time = 0.15;  // period
    TMU.SetPeriodMeasure( pins, 6.50 );
    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
    TMU.Start( pins );
    CHECK_EQUAL(false, TMU.Wait(pins));
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << time << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( time, aResults, time * 0.1 );
    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    // Measure Pulse Width atomic
    TMU.SetTimeout( 0.5 );
    TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.3));
    TIME.Wait(0.005);
    time = 0.1;  // period
    TMU.SetPulseWidthMeasure( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW);
    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
    TMU.Start( pins );
    CHECK_EQUAL(false, TMU.Wait(pins));
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << time << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( time, aResults, time * 0.1 );

    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );
    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    // Measure Pulse Width atomic
    TMU.SetTimeout( 0.5 );
    TMU.SetIohIol(pins, iHigh*0.2, iHigh*(-0.3));
    TIME.Wait(0.005);
    time = 0.05;  // period
    TMU.SetPulseWidthMeasure( pins, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);
    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
    TMU.Start( pins );
    CHECK_EQUAL(false, TMU.Wait(pins));
    TMU.ReadMeasureAverage( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << time << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( time, aResults, time * 0.1 );

    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    VI.DeleteAllWaveforms();

    VI.Gate(pins, VI_GATE_OFF_LOZ); // forces 0V
    VI.Disconnect(pins);
}
#endif

//-----------------------------------------------------------------------------
#ifdef Test_MeasureSineFrequencyByCount
TEST(MeasureSineFrequencyByCount)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    PinML pins("pinGroupWithoutLoadResistors");

    TMU.SetInvalidMeasureValue( pins, 1e33);
    CHECK_CLOSE( 1e33, TMU.GetInvalidMeasureValue( pins ), 1e-10 );

    FloatM1D aResults( pins.GetNumPins(), 0 );

    VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-4 );
    VI.ForceV( pins, 2.0, 6.0 );
    VI.ForceI( pins, 100e-3, 100e-3 );
    VI.SetClampsV(pins, 6.0, -6.0);
    VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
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
    measVRange  = 6.0;
    wfAmplitude = 4.0;
    wfOffset    = 0.0;
    wfFrequency = 240.0;
    wfSamples   = 500;
    wfPhase     = -2.0;
    wfLoopCount = 200;
    //measSamples = (unsigned int)((1 / wfFrequency) / measDelay);

    VI.SetMeasureVRange ( pins, measVRange );

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );

    TMU.SetRange( pins, 5 V, -5 V, UTL::TMU_MEASURE_VOLTAGE );
    TMU.SetVohVol( pins, 2.0 V, -2.0 V );
    TMU.SetTimeout( 1.0 );
    TMU.SetTriggerTimeDelay(pins, 0.001);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );

    VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
    TIME.Wait(0.01);

    VI.DefineSineWaveform ( "SineWaveform",
                            pins,            // PinML structure
                            wfAmplitude,     // voltage or current sine wave amplitude
                            wfOffset,        // voltage or current sine wave offset
                            wfFrequency,     // Sine wave frequency in Hz
                            wfPhase,         // Sine wave phase in radians
                            wfSamples,       // number of samples in the waveform
                            VI_FORCE_V );
    VI.SetWaveformRange("SineWaveform", measVRange);
    VI.SetWaveformLoopCount("SineWaveform", wfLoopCount);
    VI.LoadWaveform("SineWaveform");

    VI.SelectWaveform("SineWaveform", pins);
    VI.PrepareWaveform();

    // TODO : Investigate whether an SPR is needed for the pulseCount affect on the measured frequency. For the waveform being used in this test,
    //        - pulseCounts between 10 and 150 yield a good measurement
    //        - as the pulseCount drops below 10 the measured frequency increases
    //        - as the pulse count increases above 150 the measured frequency decreases
    std::vector<unsigned int> const pulseCount = { 100 };
  //std::vector<unsigned int> const pulseCount = { 100, 0 };  // last value chosen for GCOV getCorrectPeriod(), adds 30 sec to EUT execution time
  //std::vector<unsigned int> const pulseCount = { 100, 0, 10081 };  // last 2 values chosen for GCOV getCorrectPeriod(), adds 6 min to EUT execution time

    for ( auto itr(pulseCount.begin()), iEnd(pulseCount.end()); itr != iEnd; ++itr ) {
      VI.StartWaveform(pins);
      VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

      TMU.MeasureFrequencyByCount(pins, *itr, wfFrequency, aResults, wfFrequency);
      std::cout << "-- line, " << __LINE__ << ", pulseCount, " << *itr << ", exp, " << wfFrequency << ", meas, " << aResults << std::endl;
      CHECK_CLOSE( wfFrequency, aResults, wfFrequency * 0.1 );

      TMUStatusM1D resStatus;
      TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
      CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
      CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY_COUNTER, TMU.GetMeasurementType( pins ) );

      VI.StopWaveform(pins);
      VI.DisconnectRipple( pins );
    }

    VI.DeleteAllWaveforms();

    VI.Gate(pins, VI_GATE_OFF_LOZ); // forces 0V
    VI.Disconnect(pins);
}
#endif

//-----------------------------------------------------------------------------
#ifdef Test_MeasureRampFrequencyByCount
TEST(MeasureRampFrequencyByCount)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    PinML pins("pinGroupWithoutLoadResistors");

    TMU.SetInvalidMeasureValue( pins, 1e33);
    CHECK_CLOSE( 1e33, TMU.GetInvalidMeasureValue( pins ), 1e-10 );

    double frequency = 100.0;
    FloatM1D aResults( pins.GetNumPins(), 0 );

    VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-5 );
    VI.ForceV( pins, 2.0, 6.0 );
    VI.ForceI( pins, 100e-3, 100e-3 );
    VI.SetClampsV(pins, 6.0, -6.0);
    VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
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
    measVRange   = 6.0;
    wfSamples    = 50;
    wfStartValue = -5.0;
    wfStopValue  = 5.0;
    wfSampleRate = 20000.0;
    wfLoopCount = 0;

    VI.SetMeasureVRange ( pins, measVRange );

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );

    frequency = wfSampleRate / wfSamples;

    TMU.SetRange( pins, 5 V, -5 V, UTL::TMU_MEASURE_VOLTAGE );
    TMU.SetVohVol( pins, 3.0 V, -3.0 V );
    TMU.SetTimeout( 0.03 );
    TMU.SetTriggerTimeDelay(pins, 0.01);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );
    TMU.SetRiseTimeMeasure( pins );

    VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
    TIME.Wait(0.01);

    VI.DefineRampWaveform ("RampWaveform", pins, wfStartValue, wfStopValue, wfSamples);
    VI.SetWaveformRange("RampWaveform", measVRange);
    VI.SetWaveformSampleRate("RampWaveform", wfSampleRate);
    VI.SetWaveformLoopCount("RampWaveform", wfLoopCount);
    VI.LoadWaveform("RampWaveform");

    VI.SelectWaveform("RampWaveform", pins);
    VI.PrepareWaveform();

    VI.StartWaveform(pins);
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

    TMU.MeasureFrequencyByCount(pins, 100, frequency, aResults, frequency);
    std::cout << "-- line, " << __LINE__ << ", exp, " << frequency << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( frequency, aResults, frequency * 0.1 );

    TMUStatusM1D resStatus;
    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY_COUNTER, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    VI.DeleteAllWaveforms();

    VI.Gate(pins, VI_GATE_OFF_LOZ); // forces 0V
    VI.Disconnect(pins);
}
#endif

//-----------------------------------------------------------------------------
#ifdef Test_MeasureArbitraryFrequencyByCount
TEST(MeasureArbitraryFrequencyByCount)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    PinML pins("pinGroupWithoutLoadResistors");

    TMU.SetInvalidMeasureValue( pins, 1e33);
    CHECK_CLOSE( 1e33, TMU.GetInvalidMeasureValue( pins ), 1e-10 );

    double frequency = 100.0;
    FloatM1D aResults( pins.GetNumPins(), 0 );

    VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-6 );
    VI.ForceV( pins, 2.0, 6.0 );
    VI.ForceI( pins, 100e-3, 100e-3 );
    VI.SetClampsV(pins, 6.0, -6.0);
    VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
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
    measVRange   = 6.0;
    wfSamples    = 300;
    wfSampleRate = 90000.0;
    wfLoopCount = 0;
    //measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);
    double dOffset = -5.0;
    double dAmpl = 10.0;

    frequency = wfSampleRate/wfSamples;
    VI.SetMeasureVRange ( pins, measVRange );

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );

    VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
    TIME.Wait(0.01);

    VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", measVRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    double dStep = dAmpl/(wfSamples/3);
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr ) {
        if( ii < 3*wfSamples/10 ) {
            (*dataS1DItr) = ii*dStep + dOffset;
        }
        else if( (ii >= 3*wfSamples/10)  && (ii < 7*wfSamples/10) ) {
            (*dataS1DItr) = dAmpl + dOffset;
        }
        else {
            (*dataS1DItr) = dAmpl - (ii - 7*wfSamples/10 + 1)*dStep + dOffset;
        }
    }

    TMU.SetRange( pins, 5 V, -5 V, UTL::TMU_MEASURE_VOLTAGE );
    TMU.SetVohVol( pins, 2.0 V, -2.0 V );
    TMU.SetTimeout( 1.0 );
    TMU.SetTriggerTimeDelay(pins, 0.001);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();
    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

    TIME.Wait(0.015);
    int pulseCount = 200;
    TMU.MeasureFrequencyByCount(pins, pulseCount, frequency, aResults, frequency);
    std::cout << "-- line, " << __LINE__ << ", exp, " << frequency << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( frequency, aResults, frequency * 0.1 );

    TMUStatusM1D resStatus;
    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY_COUNTER, TMU.GetMeasurementType( pins ) );

    FloatM1D resolutionM1D;
    double expResolution = frequency/(pulseCount * 1.1);
    TMU.ReadResolution(pins, resolutionM1D, expResolution);
    CHECK_CLOSE(expResolution, resolutionM1D, expResolution * 0.1);
    UnsignedM1D pulsesM1D;
    int expPulseCount = (int)(pulseCount*1.1);
    TMU.ReadPulseCount(pins, pulsesM1D, expPulseCount);
    int expPulseRes = (int)(expResolution * 2);
    CHECK_CLOSE(expPulseCount, pulsesM1D, expPulseRes);
    FloatM1D gateM1D;
    double expGateTime = pulseCount*1.1/frequency;
    TMU.ReadGateTime(pins, gateM1D, expGateTime);
    CHECK_CLOSE(expGateTime, gateM1D, expGateTime * 0.01);

    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    VI.DeleteAllWaveforms();

    VI.Gate(pins, VI_GATE_OFF_LOZ); // forces 0V
    VI.Disconnect(pins);
}
#endif

//-----------------------------------------------------------------------------
#ifdef Test_MeasureVoltageIC
TEST(MeasureVoltageIC)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    PinML pins("pinGroupWithoutLoadResistors");

    TMU.SetInvalidMeasureValue( pins, 1e33);
    CHECK_CLOSE( 1e33, TMU.GetInvalidMeasureValue( pins ), 1e-10 );

    double time = 1.0e-3;
    FloatM1D aResults( pins.GetNumPins(), 0 );

    VI.SetBandwidthV( pins, VI_COMP_MIN_SETTLING_TIME, 1.0E-5 );
    VI.ForceV( pins, 2.0, 6.0 );
    VI.ForceI( pins, 100e-3, 100e-3 );
    VI.SetClampsV(pins, 6.0, -6.0);
    VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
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
    measVRange   = 6.0;
    wfSamples    = 450;
    wfSampleRate = 30000.0;
    wfLoopCount = 0;
    //measSamples  = (unsigned int)((wfSamples / wfSampleRate) / measDelay + 0.01);
    double dOffset = -5.0;
    double dAmpl = 10.0;

    VI.SetMeasureVRange ( pins, measVRange );

    TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pins ) );

    TMU.SetRange( pins, 5 V, -5 V, UTL::TMU_MEASURE_VOLTAGE );
    TMU.SetVohVol( pins, 2.0 V, -2.0 V );
    time = 0.002;
    TMU.SetTimeout( 0.03 );
    TMU.SetTriggerTimeDelay(pins, 0.001 * 2);
    TMU.SetTrigger( pins, pins, UTL::TMU_TRIGGER_IMMEDIATE );

    VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
    TIME.Wait(0.01);

    VI.DefineWaveform( "MyArbWave", pins, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", measVRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    double dStep = dAmpl/(wfSamples/3);
    for( int ii =0; ii < wfSamples; ++ii, ++dataS1DItr ) {
        if( ii < wfSamples/3 ) {
            (*dataS1DItr) = ii*dStep + dOffset;
        }
        else if( (ii >= wfSamples/3)  && (ii < (2*wfSamples)/3 ) ) {
            (*dataS1DItr) = dAmpl + dOffset;
        }
        else {
            (*dataS1DItr) = dAmpl - (ii - 2*wfSamples/3 + 1)*dStep + dOffset;
        }
    }

    FloatM1D dataM1D(dataS1D);
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pins);
    VI.PrepareWaveform();
    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

    time = 0.01;
    TMU.MeasurePulseWidth( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW, aResults, FloatM1D( pins.GetNumPins(), time ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << time << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( time, aResults, time * 0.1 );

    TMUStatusM1D resStatus;
    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

    time = 0.005;
    TMU.MeasurePulseWidth( pins, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH, aResults, FloatM1D( pins.GetNumPins(), time ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << time << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( time, aResults, time * 0.1 );

    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

    time = 0.002;
    TIME.Wait(0.015);
    TMU.MeasureRiseTime( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << time << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( time, aResults, time * 0.1 );

    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

    time = 0.015;
    TIME.Wait(0.015);
    TMU.MeasurePeriod( pins, 66.7, UTL::TMU_FALLING_EDGE, aResults, FloatM1D( pins.GetNumPins(), time ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << time << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( time, aResults, time * 0.1 );

    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

    double frequency = 66.7;
    TMU.MeasureFrequency( pins, frequency, UTL::TMU_FALLING_EDGE, aResults, FloatM1D( pins.GetNumPins(), frequency ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << frequency << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( frequency, aResults, frequency * 0.1 );

    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    VI.StartWaveform(pins );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

    time = 0.002;
    TIME.Wait(0.005);
    TMU.MeasureFallTime( pins, aResults, FloatM1D( pins.GetNumPins(), time ) );
    std::cout << "-- line, " << __LINE__ << ", exp, " << time << ", meas, " << aResults << std::endl;
    CHECK_CLOSE( time, aResults, time * 0.1 );

    TMU.ReadStatus( pins, resStatus, TMUStatusM1D( pins.GetNumPins(), TMU_STATUS_IDLE ) );
    CHECK_EQUAL( TMU_STATUS_IDLE, resStatus );
    CHECK_EQUAL( UTL::TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType( pins ) );

    VI.StopWaveform(pins);
    VI.DisconnectRipple( pins );

    VI.DeleteAllWaveforms();

    VI.Gate(pins, VI_GATE_OFF_LOZ); // forces 0V
    VI.Disconnect(pins);
}
#endif

//-----------------------------------------------------------------------------
#ifdef Test_SyncRefMeasureVoltage
TEST(SyncRefMeasureVoltage)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    ClearEvents();

    //------------------------------------
    // Test Constants
    //------------------------------------

    const int numSyncRefs = 2;
    StringS      syncRefNames[numSyncRefs] = { "SyncRowNotShared", "SyncRowShared" };
    PinML        pinsTrigMLs [numSyncRefs] = { "trigOut", "trigOutShared" };

    double       vRange         = 6.0;
    double       measVRange     = vRange;
    double       wfVAmp         = 10.0;
    double       wfVHigh        = wfVAmp/2.0;
    double       iClamp         = 0.2;

    int          wfLoopCount    = 2;
    unsigned int wfSamples      = 450;
    double       wfSampleRate   = 30000.0;
    double       wfFrequency    = wfSampleRate / wfSamples;
    double       wfPeriod       = 1.0/wfFrequency;
    
    PinML        pinsML         = "pinGroupWithoutLoadResistors";
    FloatM       invalidMeasVal = 1e33;

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    double dStep = wfVAmp/(wfSamples/3);

    // Setup a waveform that starts and ends at 0V
    double currVal(0);
    for(int ii =0; ii < wfSamples; ++ii, ++dataS1DItr ) {
        if(ii < wfSamples/6 ) {
            currVal += dStep;
            (*dataS1DItr) = currVal; // ramp from 0V to +5V for first 6th of the waveform
        }
        else if(ii < (3*wfSamples)/6) {
            (*dataS1DItr) = currVal; // stay at 5V for the next 3rd of the waveform
        }
        else if(ii < (5*wfSamples)/6) {
            currVal -= dStep;
            (*dataS1DItr) = currVal; // ramp from +5V to -5V for next 3rd of the waveform
        }
        else { // ramp from -5V to 0V for last 6th of the waveform
            currVal += dStep;
            (*dataS1DItr) = currVal; 
        }
    }
    FloatM1D dataM1D(dataS1D);

    //------------------------------------
    // Test variables
    //------------------------------------

    double       expTime = 0.0;
    FloatM1D     aResultsM1D( pinsML.GetNumPins(), 0 );
    TMUStatusM1D resStatusM1D;

    //------------------------------------
    // Setup
    //------------------------------------

    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    TMU.SetMeasureMode(pinsML, TMU_MEASURE_VOLTAGE);
    CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode( pinsML ) );
    TMU.SetRange( pinsML, wfVHigh, -wfVHigh, UTL::TMU_MEASURE_VOLTAGE );
    TMU.SetTimeout( (wfLoopCount+3)*wfPeriod );
    TMU.SetInvalidMeasureValue( pinsML, invalidMeasVal);

    VI.SetBandwidthV( pinsML, VI_COMP_MIN_SETTLING_TIME, 1.0E-9 ); 
    VI.Force(pinsML, VI_FORCE_V, 0.0, vRange, iClamp);
    VI.Connect(pinsML, VI_TO_DUT ,  VI_MODE_REMOTE );
    VI.Gate( pinsML, VI_GATE_ON );

    VI.DefineWaveform( "MyArbWave", pinsML, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", measVRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pinsML);
    VI.PrepareWaveform();
    VI.ConnectRipple( pinsML, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );

    for(int syncRefTest(0); syncRefTest < numSyncRefs; ++syncRefTest) {

        StringS syncRefName = syncRefNames[syncRefTest];
        PinML pinsTrigML = pinsTrigMLs[syncRefTest];

        std::cout << "-- Testing " << syncRefName << std::endl;

        SYS.ConnectSyncRef(pinsTrigML, syncRefName);
        VI.ConnectSourceTrigger (pinsML, VI_TRIGGER_START, syncRefName);
        TMU.SetTrigger( pinsML, UTL::TMU_TRIGGER_ON_SYNCREF, syncRefName );
        CHECK_EQUAL( UTL::TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType( pinsML ) );
        CHECK_EQUAL( syncRefName, TMU.GetTriggerSyncRef( pinsML ) );

        //------------------------------------
        // Measure Fall Time atomic pass
        //------------------------------------

#ifdef DO_DEBUG_MEASURE_FALL_TIME_ATOMIC_PASS
        VI.StartMeasure(pinsML, VI_MEASURE_V, VI_MEASURE_SAMPLES, vRange, 1024, 0.015/512.0);
#endif

        expTime = 0.003;
        TMU.SetVohVol( pinsML, wfVHigh*0.6, -wfVHigh*0.6 );
        TMU.SetFallTimeMeasure( pinsML );
        CHECK_EQUAL( UTL::TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-1 + 1.0/3.0)*wfPeriod); // 1/3 of the way into the last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML ); 
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));

#ifdef DO_DEBUG_EVENTS
        LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
        DisplayEvents(__LINE__);
#endif

        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( pinsML.GetNumPins(), expTime ) );
        std::cout << "-- line, " << __LINE__ << ", exp, " << expTime << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * 0.1 );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( pinsML.GetNumPins(), TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(0.5*wfPeriod);
        VI.StopWaveform(pinsML);

#ifdef DO_DEBUG_MEASURE_FALL_TIME_ATOMIC_PASS
        FloatM2D vResultFallTimeAtomicPass;
        VI.ReadMeasureSamples(pinsML, vResultFallTimeAtomicPass, -99.0);
        DumpCapture(__LINE__, vResultFallTimeAtomicPass);
#endif

#ifdef TEST_MEASURE_FALL_TIME_ATOMIC_FAIL

        //------------------------------------
        // Measure Fall Time atomic fail See SPR170475
        //------------------------------------

#ifdef DO_DEBUG_MEASURE_FALL_TIME_ATOMIC_FAIL
        VI.StartMeasure(pinsML, VI_MEASURE_V, VI_MEASURE_SAMPLES, vRange, 2048, wfPeriod/512.0);
#endif

        expTime = 0.003;
        TMU.SetVohVol( pinsML, wfVHigh*0.6, -wfVHigh*0.6 );
        TMU.SetFallTimeMeasure( pinsML );
        CHECK_EQUAL( UTL::TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount)*wfPeriod); // Start capture too late
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML );
        SYS.GenerateTrigger(pinsTrigML);
        CHECK_EQUAL(false, TMU.Wait(pinsML)); // FIXME does not wait See SPR170475
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( pinsML.GetNumPins(), invalidMeasVal ) ); // FIXME does not wait. returns 0.See SPR170475
        std::cout << "-- line, " << __LINE__ << ", exp, " << invalidMeasVal << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( invalidMeasVal, aResultsM1D, invalidMeasVal * 0.1 ); // FIXME what is expected? See SPR170475
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( pinsML.GetNumPins(), TMU_STATUS_BUSY ) );
        CHECK_EQUAL( TMU_STATUS_BUSY, resStatusM1D ); // FIXME what is expected? See SPR170475

        TIME.Wait(0.5*wfPeriod); // FIXME how long to wait? See SPR170475
        VI.StopWaveform(pinsML);

#ifdef DO_DEBUG_MEASURE_FALL_TIME_ATOMIC_FAIL
        FloatM2D vResultFallTimeAtomicFail;
        VI.ReadMeasureSamples(pinsML, vResultFallTimeAtomicFail, -99.0);
        DumpCapture(__LINE__, vResultFallTimeAtomicFail);
#endif

#endif
        //------------------------------------
        // Measure Rise Time atomic
        //------------------------------------
        expTime = 0.002;
        TMU.SetVohVol( pinsML, wfVHigh*0.4, -wfVHigh*0.4 );
        TMU.SetRiseTimeMeasure( pinsML );
        CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 5.0/6.0)*wfPeriod); // 5/6 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML );
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( pinsML.GetNumPins(), expTime ) );
        std::cout << "-- line, " << __LINE__ << ", exp, " << expTime << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * 0.1 );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( pinsML.GetNumPins(), TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(1.0*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Pulse Width atomic TMU_RISING_EDGE
        //------------------------------------
        expTime = 0.01;
        TMU.SetVohVol( pinsML, wfVHigh*0.4, -wfVHigh*0.4 );
        TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW);
        CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 5.0/6.0)*wfPeriod); // 5/6 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML );
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( pinsML.GetNumPins(), expTime ) );
        std::cout << "-- line, " << __LINE__ << ", exp, " << expTime << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * 0.1 );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( pinsML.GetNumPins(), TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(1.0*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Pulse Width atomic TMU_FALLING_EDGE
        //------------------------------------
        expTime = 0.005;
        TMU.SetVohVol( pinsML, wfVHigh*0.4, -wfVHigh*0.4 );
        TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);
        CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 1.0/3.0)*wfPeriod); // 1/3 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML );
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( pinsML.GetNumPins(), expTime ) );
        std::cout << "-- line, " << __LINE__ << ", exp, " << expTime << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * 0.1 );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( pinsML.GetNumPins(), TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(0.5*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Period atomic
        //------------------------------------
        TMU.SetVohVol( pinsML, wfVHigh*0.4, -wfVHigh*0.4);
        TMU.SetPeriodMeasure( pinsML, wfFrequency );
        CHECK_EQUAL( UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType( pinsML ) );
        FloatM triggerTimeDelay(0.0005);
        // FIXME See SPR172615 "VIS16/VI1x TMU.Start() fails with non-scalar parameters"
        // triggerTimeDelay[SITE_2] = 0.000999; // To exercise TMU_PR_START not scalar code
        TMU.SetTriggerTimeDelay(pinsML, triggerTimeDelay); // Soon after the start of the waveform
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML );
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( pinsML.GetNumPins(), wfPeriod ) );
        std::cout << "-- line, " << __LINE__ << ", exp, " << wfPeriod << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( wfPeriod, aResultsM1D, wfPeriod * 0.1 );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( pinsML.GetNumPins(), TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(wfLoopCount*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Frequency atomic
        //------------------------------------
        TMU.SetVohVol( pinsML, wfVHigh*0.4, -wfVHigh*0.4 );
        TMU.SetFrequencyMeasure( pinsML, wfFrequency );
        CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, 0.0005); // Soon after the start of the waveform
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML );
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( pinsML.GetNumPins(), wfFrequency ) );
        std::cout << "-- line, " << __LINE__ << ", exp, " << wfFrequency << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( wfFrequency, aResultsM1D, wfFrequency * 0.1 );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( pinsML.GetNumPins(), TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(wfLoopCount*wfPeriod);
        VI.StopWaveform(pinsML);

        SYS.DisconnectSyncRef(pinsTrigML);
        VI.DisconnectSourceTrigger(pinsML, VI_TRIGGER_START);
    }

    //------------------------------------
    // Cleanup
    //------------------------------------
    VI.DisconnectRipple( pinsML );
    VI.Gate(pinsML, VI_GATE_OFF_LOZ); // forces 0V
    VI.Disconnect(pinsML);
    VI.DeleteAllWaveforms();
}
#endif

//-----------------------------------------------------------------------------
#ifdef Test_SyncRefMeasureHighCurrent
TEST(SyncRefMeasureHighCurrent)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    ClearEvents();

    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    Sites savedSites = ActiveSites;

    //------------------------------------
    // Test Constants
    //------------------------------------

    const int numSyncRefs = 2;
    StringS      syncRefNames[numSyncRefs] = { "SyncRowNotShared", "SyncRowShared" };
    PinML        pinsTrigMLs [numSyncRefs] = { "trigOut", "trigOutShared" };

    double       vRange         = 6.0;
    double       measVRange     = vRange;
    double       wfVAmp         = 5.0;
    double       wfVHigh        = wfVAmp/2.0;
    double       iClamp         = 300e-3;

    unsigned int wfLoopCount    = 3; // 2 was OK for voltage but 3 required for current
    unsigned int wfSamples      = 450;
    double       wfSampleRate   = 30000.0;
    double       wfFrequency    = wfSampleRate / wfSamples;
    double       wfPeriod       = 1.0/wfFrequency;

    FloatM       invalidMeasVal = 1e33;

    PinML pinsML = "pin1";  // 1 pin, 2 sites
    int numPins(pinsML.GetNumPins());

    RunTime.SetActiveSites(SITE_1);

    FloatM1D loadResM1D = isVi1 ?
        mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 10.0 } }, { SITE_2, (vector<double> ) { 511.0e3 } } }) :
        mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 10.0 } }, { SITE_2, (vector<double> ) { 510.0e3 } } });

    FloatM1D iHighM1D(numPins, wfVHigh);
    iHighM1D = iHighM1D / loadResM1D;
    FloatM1D iRangeM1D = iHighM1D * 1.2;

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    double dStep = wfVAmp/(wfSamples/3);

    // Setup a waveform that starts and ends at 0V
    double currVal(0);
    for ( int ii = 0; ii < wfSamples; ++ii, ++dataS1DItr ) {
        if ( ii < wfSamples/6 ) {
            currVal += dStep;
            (*dataS1DItr) = currVal; // ramp from 0V to +2.5V for first 6th of the waveform
        }
        else if ( ii < (3*wfSamples)/6 ) {
            (*dataS1DItr) = currVal; // stay at 2.5V for the next 3rd of the waveform
        }
        else if ( ii < (5*wfSamples)/6 ) {
            currVal -= dStep;
            (*dataS1DItr) = currVal; // ramp from +2.5V to -2.5V for next 3rd of the waveform
        }
        else { // ramp from -2.5V to 0V for last 6th of the waveform
            currVal += dStep;
            (*dataS1DItr) = currVal; 
        }
    }
    FloatM1D dataM1D(dataS1D);

    //------------------------------------
    // Test variables
    //------------------------------------
    double       tolerance(0.05);
    FloatM1D     tolM1D(numPins, 0.1);
    FloatM1D     expTime ( numPins, 0 );
    FloatM1D     aResultsM1D( numPins, 0 );
    TMUStatusM1D resStatusM1D;

    //------------------------------------
    // Setup
    //------------------------------------

    TMU.SetMeasureMode(pinsML, TMU_MEASURE_CURRENT);
    TMU.SetRange(pinsML, iRangeM1D, -iRangeM1D, TMU_MEASURE_CURRENT);
    TMU.SetTimeout( (wfLoopCount+3)*wfPeriod );
    TMU.SetInvalidMeasureValue(pinsML, invalidMeasVal);

    VI.SetBandwidthV( pinsML, VI_COMP_MIN_SETTLING_TIME, 1.0E-9 );
    VI.SetMeasureIRange(pinsML, iRangeM1D);
    VI.Force(pinsML, VI_FORCE_V, 0.0, vRange, iClamp);
    VI.SetClampsV(pinsML, vRange, -vRange);
    VI.Connect(pinsML, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pinsML, VI_GATE_ON);

    VI.DefineWaveform( "MyArbWave", pinsML, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", measVRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pinsML);
    VI.PrepareWaveform();
    VI.ConnectRipple(pinsML, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED);

    for (int syncRefTest(0); syncRefTest < numSyncRefs; ++syncRefTest) {

        StringS syncRefName = syncRefNames[syncRefTest];
        PinML pinsTrigML = pinsTrigMLs[syncRefTest];

        std::cout << "-- Testing " << syncRefName << std::endl;

        SYS.ConnectSyncRef(pinsTrigML, syncRefName);
        VI.ConnectSourceTrigger (pinsML, VI_TRIGGER_START, syncRefName);
        TMU.SetTrigger( pinsML, UTL::TMU_TRIGGER_ON_SYNCREF, syncRefName );

        //------------------------------------
        // Measure Fall Time atomic
        //------------------------------------
        tolM1D = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } });
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.003 } }, { SITE_2, (vector<double> ) { 0.003 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.003 } }, { SITE_2, (vector<double> ) { 0.003  } } });
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", Fall time Thresholds, IOH, " << (iHighM1D*0.6) << ", IOL, " << (-iHighM1D*0.6) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.6, -iHighM1D*0.6);
        TMU.SetFallTimeMeasure( pinsML );
        CHECK_EQUAL( UTL::TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-1 + 1.0/3.0)*wfPeriod); // 1/3 of the way into the last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));

#ifdef DO_DEBUG_EVENTS
        LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
        DisplayEvents(__LINE__);
#endif

        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", Fall time, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(0.5*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Rise Time atomic
        //------------------------------------
        tolM1D = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } });
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.002 } }, { SITE_2, (vector<double> ) { 0.002 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.002 } }, { SITE_2, (vector<double> ) { 0.002 } } });
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", Rise time Thresholds, IOH, " << (iHighM1D*0.4) << ", IOL, " << (-iHighM1D*0.4) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetRiseTimeMeasure( pinsML );
        CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 5.0/6.0)*wfPeriod); // 5/6 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", Rise Time, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(1.0*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Pulse Width atomic TMU_RISING_EDGE
        //------------------------------------
        tolM1D = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } });
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.01 } }, { SITE_2, (vector<double> ) { 0.01 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.01 } }, { SITE_2, (vector<double> ) { 0.01 } } });
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", PWrising Thresholds, IOH, " << (iHighM1D*0.4) << ", IOL, " << (-iHighM1D*0.4) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPulseWidthMeasure(pinsML, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW);
        CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 5.0/6.0)*wfPeriod); // 5/6 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", PWrising, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(1.0*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Pulse Width atomic TMU_FALLING_EDGE
        //------------------------------------
        tolM1D = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } });
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.005 } }, { SITE_2, (vector<double> ) { 0.005 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.005 } }, { SITE_2, (vector<double> ) { 0.005 } } });
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", PWfalling Thresholds, IOH, " << (iHighM1D*0.4) << ", IOL, " << (-iHighM1D*0.4) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPulseWidthMeasure(pinsML, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);
        CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 1.0/3.0)*wfPeriod); // 1/3 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", PWfalling, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(0.5*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Period atomic
        //------------------------------------
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPeriodMeasure( pinsML, wfFrequency );
        CHECK_EQUAL( UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, 0.001); // Soon after the start of the waveform
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( numPins, wfPeriod ) );
        std::cout << "-- line, " << __LINE__ << ", Period, exp, " << wfPeriod << ", tol, " << tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( wfPeriod, aResultsM1D, wfPeriod * tolerance );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Frequency atomic
        //------------------------------------
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetFrequencyMeasure( pinsML, wfFrequency );
        CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, 0.001); // Soon after the start of the waveform
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( numPins, wfFrequency ) );
        std::cout << "-- line, " << __LINE__ << ", Freq, exp, " << wfFrequency << ", tol, " << tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( wfFrequency, aResultsM1D, wfFrequency * tolerance );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(wfPeriod);
        VI.StopWaveform(pinsML);

        SYS.DisconnectSyncRef(pinsTrigML);
        VI.DisconnectSourceTrigger(pinsML, VI_TRIGGER_START);
    }

    //------------------------------------
    // Cleanup
    //------------------------------------
    VI.DisconnectRipple( pinsML );
    VI.Gate(pinsML, VI_GATE_OFF_LOZ); // forces 0V
    VI.Disconnect(pinsML);
    VI.DeleteAllWaveforms();

    RunTime.SetActiveSites(savedSites);
}
#endif

//-----------------------------------------------------------------------------
#ifdef Test_SyncRefMeasureCurrent
TEST(SyncRefMeasureCurrent)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    ClearEvents();

    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    //------------------------------------
    // Test Constants
    //------------------------------------

    const int numSyncRefs = 2;
    StringS      syncRefNames[numSyncRefs] = { "SyncRowNotShared", "SyncRowShared" };
    PinML        pinsTrigMLs [numSyncRefs] = { "trigOut", "trigOutShared" };

    double       vRange         = 6.0;
    double       measVRange     = vRange;
    double       wfVAmp         = 7.5;
    double       wfVHigh        = wfVAmp/2.0;
    double       iClamp         = 30e-3;

    unsigned int wfLoopCount    = 3; // 2 was OK for voltage but 3 required for current
    unsigned int wfSamples      = 450;
    double       wfSampleRate   = 30000.0;
    double       wfFrequency    = wfSampleRate / wfSamples;
    double       wfPeriod       = 1.0/wfFrequency;

    FloatM       invalidMeasVal = 1e33;

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    double dStep = wfVAmp/(wfSamples/3);

    // Setup a waveform that starts and ends at 0V
    double currVal(0);
    for ( int ii = 0; ii < wfSamples; ++ii, ++dataS1DItr ) {
        if ( ii < wfSamples/6 ) {
            currVal += dStep;
            (*dataS1DItr) = currVal; // ramp from 0V to +3.75V for first 6th of the waveform
        }
        else if ( ii < (3*wfSamples)/6 ) {
            (*dataS1DItr) = currVal; // stay at 3.75V for the next 3rd of the waveform
        }
        else if ( ii < (5*wfSamples)/6 ) {
            currVal -= dStep;
            (*dataS1DItr) = currVal; // ramp from +3.75V to -3.75V for next 3rd of the waveform
        }
        else { // ramp from -3.75V to 0V for last 6th of the waveform
            currVal += dStep;
            (*dataS1DItr) = currVal; 
        }
#if 0
				std::cout << ii << ", " << currVal << std::endl;
#endif
    }
    FloatM1D dataM1D(dataS1D);

    PinML pinsML = "pin2";  // 1 pin, 2 sites
    int numPins(pinsML.GetNumPins());

    FloatM1D loadResM1D = (isVi1 ?
        mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 5.0e3 } }, { SITE_2, (vector<double> ) { 500.0 } } }) :
        mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 5.1e3 } }, { SITE_2, (vector<double> ) { 499.0 } } }))
        ;

    FloatM1D iHighM1D(numPins, wfVHigh);
    iHighM1D = iHighM1D / loadResM1D;
    FloatM1D iRangeM1D = iHighM1D * 1.2;

    //------------------------------------
    // Test variables
    //------------------------------------
    double       tolerance(0.05);
    FloatM1D     tolM1D(numPins, 0.1);
    FloatM1D     expTime ( numPins, 0 );
    FloatM1D     aResultsM1D( numPins, 0 );
    TMUStatusM1D resStatusM1D;

    //------------------------------------
    // Setup
    //------------------------------------

    TMU.SetMeasureMode(pinsML, TMU_MEASURE_CURRENT);
    TMU.SetRange(pinsML, iRangeM1D, -iRangeM1D, TMU_MEASURE_CURRENT);
    TMU.SetTimeout( (wfLoopCount+3)*wfPeriod );
    TMU.SetInvalidMeasureValue(pinsML, invalidMeasVal);

    VI.SetBandwidthV( pinsML, VI_COMP_MIN_SETTLING_TIME, 1.0E-9 );
    VI.SetMeasureIRange(pinsML, iRangeM1D);
    VI.Force(pinsML, VI_FORCE_V, 0.0, vRange, iClamp);
    VI.SetClampsI(pinsML, iRangeM1D);
    VI.SetClampsV(pinsML, vRange, -vRange);
    VI.Connect(pinsML, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pinsML, VI_GATE_ON);

    VI.DefineWaveform( "MyArbWave", pinsML, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", measVRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pinsML);
    VI.PrepareWaveform();
    VI.ConnectRipple(pinsML, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED);

    for (int syncRefTest(0); syncRefTest < numSyncRefs; ++syncRefTest) {

        StringS syncRefName = syncRefNames[syncRefTest];
        PinML pinsTrigML = pinsTrigMLs[syncRefTest];

        std::cout << "-- Testing " << syncRefName << std::endl;

        SYS.ConnectSyncRef(pinsTrigML, syncRefName);
        VI.ConnectSourceTrigger (pinsML, VI_TRIGGER_START, syncRefName);
        TMU.SetTrigger( pinsML, UTL::TMU_TRIGGER_ON_SYNCREF, syncRefName );

        //------------------------------------
        // Measure Fall Time atomic
        //------------------------------------
        tolM1D = (isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }))
            ;
        expTime = (isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.003 } }, { SITE_2, (vector<double> ) { 0.003 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.003 } }, { SITE_2, (vector<double> ) { 0.003 } } }))
            ;
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", Fall time Thresholds, IOH, " << (iHighM1D*0.6) << ", IOL, " << (-iHighM1D*0.6) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.6, -iHighM1D*0.6);
        TMU.SetFallTimeMeasure( pinsML );
        CHECK_EQUAL( UTL::TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-1 + 1.0/3.0)*wfPeriod); // 1/3 of the way into the last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));

#ifdef DO_DEBUG_EVENTS
        LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
        DisplayEvents(__LINE__);
#endif

        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", Fall time, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(0.5*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Rise Time atomic
        //------------------------------------
        tolM1D = (isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.10 } }, { SITE_2, (vector<double> ) { 0.10 } } }))
            ;
        expTime = (isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.002, } }, { SITE_2, (vector<double> ) { 0.002 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.002, } }, { SITE_2, (vector<double> ) { 0.002 } } }))
            ;
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", Rise time Thresholds, IOH, " << (iHighM1D*0.4) << ", IOL, " << (-iHighM1D*0.4) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetRiseTimeMeasure( pinsML );
        CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 5.0/6.0)*wfPeriod); // 5/6 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", Rise Time, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(1.0*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Pulse Width atomic TMU_RISING_EDGE
        //------------------------------------
        tolM1D = (isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }))
            ;
        expTime = (isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.01 } }, { SITE_2, (vector<double> ) { 0.01 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.01 } }, { SITE_2, (vector<double> ) { 0.01 } } }))
            ;
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", PWrising Thresholds, IOH, " << (iHighM1D*0.4) << ", IOL, " << (-iHighM1D*0.4) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPulseWidthMeasure(pinsML, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW);
        CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 5.0/6.0)*wfPeriod); // 5/6 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", PWrising, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(1.0*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Pulse Width atomic TMU_FALLING_EDGE
        //------------------------------------
        tolM1D = (isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }))
            ;
        expTime = (isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.005 } }, { SITE_2, (vector<double> ) { 0.005 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.005 } }, { SITE_2, (vector<double> ) { 0.005 } } }))
            ;
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", PWfalling Thresholds, IOH, " << (iHighM1D*0.4) << ", IOL, " << (-iHighM1D*0.4) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPulseWidthMeasure(pinsML, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);
        CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 1.0/3.0)*wfPeriod); // 1/3 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", PWfalling, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(0.5*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Period atomic
        //------------------------------------
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPeriodMeasure( pinsML, wfFrequency );
        CHECK_EQUAL( UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, 0.001); // Soon after the start of the waveform
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( numPins, wfPeriod ) );
        std::cout << "-- line, " << __LINE__ << ", Period, exp, " << wfPeriod << ", tol, " << tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( wfPeriod, aResultsM1D, wfPeriod * tolerance );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Frequency atomic
        //------------------------------------
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetFrequencyMeasure( pinsML, wfFrequency );
        CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, 0.001); // Soon after the start of the waveform
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( numPins, wfFrequency ) );
        std::cout << "-- line, " << __LINE__ << ", Freq, exp, " << wfFrequency << ", tol, " << tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( wfFrequency, aResultsM1D, wfFrequency * tolerance );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(wfPeriod);
        VI.StopWaveform(pinsML);

        SYS.DisconnectSyncRef(pinsTrigML);
        VI.DisconnectSourceTrigger(pinsML, VI_TRIGGER_START);
    }

    //------------------------------------
    // Cleanup
    //------------------------------------
    VI.DisconnectRipple( pinsML );
    VI.Gate(pinsML, VI_GATE_OFF_LOZ); // forces 0V
    VI.Disconnect(pinsML);
    VI.DeleteAllWaveforms();
}
#endif

//-----------------------------------------------------------------------------
#ifdef Test_SyncRefMeasureLowCurrent
TEST(SyncRefMeasureLowCurrent)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    ClearEvents();

    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    Sites savedSites = ActiveSites;

    //------------------------------------
    // Test Constants
    //------------------------------------

    const int numSyncRefs = 2;
    StringS      syncRefNames[numSyncRefs] = { "SyncRowNotShared", "SyncRowShared" };
    PinML        pinsTrigMLs [numSyncRefs] = { "trigOut", "trigOutShared" };

    // Improve the margins for testing Pin1.Site2, that has the 510/511K Ohm 
    // load by increasing the waveform amplitude for just that Pin.Site to
    // roughly 38 volts (which should yield ~75uA).
    double       vRange         = 60.0;
    double       measVRange     = vRange;
    double       wfVAmp         = 76.65;
    double       wfVHigh        = wfVAmp/2.0;
    double       iClamp         = 300e-6;

    unsigned int wfLoopCount    = 3; // 2 was OK for voltage but 3 required for current
    unsigned int wfSamples      = 450;
    double       wfSampleRate   = 30000.0;
    double       wfFrequency    = wfSampleRate / wfSamples;
    double       wfPeriod       = 1.0/wfFrequency;

    FloatM       invalidMeasVal = 1e33;

    PinML pinsML = "pin1";  // 1 pin, 2 sites
    int numPins(pinsML.GetNumPins());

    RunTime.SetActiveSites(SITE_2);

    FloatM1D loadResM1D = isVi1 ?
        mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 10.0 } }, { SITE_2, (vector<double> ) { 511.0e3 } } }) :
        mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 10.0 } }, { SITE_2, (vector<double> ) { 510.0e3 } } });

    FloatM1D iHighM1D(numPins, wfVHigh);
    iHighM1D = iHighM1D / loadResM1D;
    FloatM1D iRangeM1D = iHighM1D * 1.2;

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    double dStep = wfVAmp/(wfSamples/3);

    // Setup a waveform that starts and ends at 0V
    double currVal(0);
    for ( int ii = 0; ii < wfSamples; ++ii, ++dataS1DItr ) {
        if ( ii < wfSamples/6 ) {
            currVal += dStep;
            (*dataS1DItr) = currVal; // ramp from 0V to +38.325V for first 6th of the waveform
        }
        else if ( ii < (3*wfSamples)/6 ) {
            (*dataS1DItr) = currVal; // stay at 38.325V for the next 3rd of the waveform
        }
        else if ( ii < (5*wfSamples)/6 ) {
            currVal -= dStep;
            (*dataS1DItr) = currVal; // ramp from +38.325V to -38.325V for next 3rd of the waveform
        }
        else { // ramp from -38.325V to 0V for last 6th of the waveform
            currVal += dStep;
            (*dataS1DItr) = currVal; 
        }
    }
    FloatM1D dataM1D(dataS1D);

    //------------------------------------
    // Test variables
    //------------------------------------
    double       tolerance(0.05);
    FloatM1D     tolM1D(numPins, 0.1);
    FloatM1D     expTime ( numPins, 0 );
    FloatM1D     aResultsM1D( numPins, 0 );
    TMUStatusM1D resStatusM1D;

    //------------------------------------
    // Setup
    //------------------------------------

    TMU.SetMeasureMode(pinsML, TMU_MEASURE_CURRENT);
    TMU.SetRange(pinsML, iRangeM1D, -iRangeM1D, TMU_MEASURE_CURRENT);
    TMU.SetTimeout( (wfLoopCount+3)*wfPeriod );
    TMU.SetInvalidMeasureValue(pinsML, invalidMeasVal);

    VI.SetBandwidthV( pinsML, VI_COMP_MIN_SETTLING_TIME, 1.0E-9 );
    VI.SetMeasureIRange(pinsML, iRangeM1D);
    VI.Force(pinsML, VI_FORCE_V, 0.0, vRange, iClamp);
    VI.SetClampsV(pinsML, vRange, -vRange);
    VI.Connect(pinsML, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pinsML, VI_GATE_ON);

    VI.DefineWaveform( "MyArbWave", pinsML, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", measVRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pinsML);
    VI.PrepareWaveform();
    VI.ConnectRipple(pinsML, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED);

    for (int syncRefTest(0); syncRefTest < numSyncRefs; ++syncRefTest) {

        StringS syncRefName = syncRefNames[syncRefTest];
        PinML pinsTrigML = pinsTrigMLs[syncRefTest];

        std::cout << "-- Testing " << syncRefName << std::endl;

        SYS.ConnectSyncRef(pinsTrigML, syncRefName);
        VI.ConnectSourceTrigger (pinsML, VI_TRIGGER_START, syncRefName);
        TMU.SetTrigger( pinsML, UTL::TMU_TRIGGER_ON_SYNCREF, syncRefName );

        //------------------------------------
        // Measure Fall Time atomic
        //------------------------------------
        tolM1D = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } });
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.003 } }, { SITE_2, (vector<double> ) { 0.003 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.003 } }, { SITE_2, (vector<double> ) { 0.003 } } });
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", Fall time Thresholds, IOH, " << (iHighM1D*0.6) << ", IOL, " << (-iHighM1D*0.6) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.6, -iHighM1D*0.6);
        TMU.SetFallTimeMeasure( pinsML );
        CHECK_EQUAL( UTL::TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-1 + 1.0/3.0)*wfPeriod); // 1/3 of the way into the last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));

#ifdef DO_DEBUG_EVENTS
        LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
        DisplayEvents(__LINE__);
#endif

        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", Fall time, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(0.5*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Rise Time atomic
        //------------------------------------
        tolM1D = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.10 } }, { SITE_2, (vector<double> ) { 0.10 } } });
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.002 } }, { SITE_2, (vector<double> ) { 0.002 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.002 } }, { SITE_2, (vector<double> ) { 0.002 } } });
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", Rise time Thresholds, IOH, " << (iHighM1D*0.4) << ", IOL, " << (-iHighM1D*0.4) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetRiseTimeMeasure( pinsML );
        CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 5.0/6.0)*wfPeriod); // 5/6 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", Rise Time, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(1.0*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Pulse Width atomic TMU_RISING_EDGE
        //------------------------------------
        tolM1D = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } });
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.01 } }, { SITE_2, (vector<double> ) { 0.01 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.01 } }, { SITE_2, (vector<double> ) { 0.01 } } });
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", PWrising Thresholds, IOH, " << (iHighM1D*0.4) << ", IOL, " << (-iHighM1D*0.4) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPulseWidthMeasure(pinsML, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW);
        CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 5.0/6.0)*wfPeriod); // 5/6 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", PWrising, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(1.0*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Pulse Width atomic TMU_FALLING_EDGE
        //------------------------------------
        tolM1D = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } });
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.005 } }, { SITE_2, (vector<double> ) { 0.005 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.005 } }, { SITE_2, (vector<double> ) { 0.005 } } });
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", PWfalling Thresholds, IOH, " << (iHighM1D*0.4) << ", IOL, " << (-iHighM1D*0.4) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPulseWidthMeasure(pinsML, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);
        CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 1.0/3.0)*wfPeriod); // 1/3 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", PWfalling, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(0.5*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Period atomic
        //------------------------------------
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPeriodMeasure( pinsML, wfFrequency );
        CHECK_EQUAL( UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, 0.001); // Soon after the start of the waveform
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( numPins, wfPeriod ) );
        std::cout << "-- line, " << __LINE__ << ", Period, exp, " << wfPeriod << ", tol, " << tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( wfPeriod, aResultsM1D, wfPeriod * tolerance );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Frequency atomic
        //------------------------------------
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetFrequencyMeasure( pinsML, wfFrequency );
        CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, 0.001); // Soon after the start of the waveform
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( numPins, wfFrequency ) );
        std::cout << "-- line, " << __LINE__ << ", Freq, exp, " << wfFrequency << ", tol, " << tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( wfFrequency, aResultsM1D, wfFrequency * tolerance );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(wfPeriod);
        VI.StopWaveform(pinsML);

        SYS.DisconnectSyncRef(pinsTrigML);
        VI.DisconnectSourceTrigger(pinsML, VI_TRIGGER_START);
    }

    //------------------------------------
    // Cleanup
    //------------------------------------
    VI.DisconnectRipple( pinsML );
    VI.Gate(pinsML, VI_GATE_OFF_LOZ); // forces 0V
    VI.Disconnect(pinsML);
    VI.DeleteAllWaveforms();

    RunTime.SetActiveSites(savedSites);
}
#endif

//-----------------------------------------------------------------------------
#ifdef Test_SyncRefMeasureMicroCurrent
TEST(SyncRefMeasureMicroCurrent)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    ClearEvents();

    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    Sites savedSites = ActiveSites;

    //------------------------------------
    // Test Constants
    //------------------------------------

    const int numSyncRefs = 2;
    StringS      syncRefNames[numSyncRefs] = { "SyncRowNotShared", "SyncRowShared" };
    PinML        pinsTrigMLs [numSyncRefs] = { "trigOut", "trigOutShared" };

    // Improve the margins for testing Pin1.Site2, that has the 510/511K Ohm 
    // load by increasing the waveform amplitude for just that Pin.Site to
    // roughly 1 volt (which should yield ~1.957uA).
    double       vRange         = 2.0;
    double       measVRange     = vRange;
    double       wfVAmp         = 2.0;
    double       wfVHigh        = wfVAmp/2.0;
    double       iClamp         = 3e-6;

    unsigned int wfLoopCount    = 3; // 2 was OK for voltage but 3 required for current
    unsigned int wfSamples      = 450;
    double       wfSampleRate   = 30000.0;
    double       wfFrequency    = wfSampleRate / wfSamples;
    double       wfPeriod       = 1.0/wfFrequency;

    FloatM       invalidMeasVal = 1e33;

    PinML pinsML = "pin1";  // 1 pin, 2 sites
    int numPins(pinsML.GetNumPins());

    RunTime.SetActiveSites(SITE_2);

    FloatM1D loadResM1D = isVi1 ?
        mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 10.0 } }, { SITE_2, (vector<double> ) { 511.0e3 } } }) :
        mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 10.0 } }, { SITE_2, (vector<double> ) { 510.0e3 } } });

    FloatM1D iHighM1D(numPins, wfVHigh);
    iHighM1D = iHighM1D / loadResM1D;
    FloatM1D iRangeM1D = iHighM1D * 1.2;

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    double dStep = wfVAmp/(wfSamples/3);

    // Setup a waveform that starts and ends at 0V
    double currVal(0);
    for ( int ii = 0; ii < wfSamples; ++ii, ++dataS1DItr ) {
        if ( ii < wfSamples/6 ) {
            currVal += dStep;
            (*dataS1DItr) = currVal; // ramp from 0V to +1V for first 6th of the waveform
        }
        else if ( ii < (3*wfSamples)/6 ) {
            (*dataS1DItr) = currVal; // stay at 1V for the next 3rd of the waveform
        }
        else if ( ii < (5*wfSamples)/6 ) {
            currVal -= dStep;
            (*dataS1DItr) = currVal; // ramp from +1V to -1V for next 3rd of the waveform
        }
        else { // ramp from -1V to 0V for last 6th of the waveform
            currVal += dStep;
            (*dataS1DItr) = currVal; 
        }
    }
    FloatM1D dataM1D(dataS1D);

    //------------------------------------
    // Test variables
    //------------------------------------
    double       tolerance(0.05);
    FloatM1D     tolM1D(numPins, 0.1);
    FloatM1D     expTime ( numPins, 0 );
    FloatM1D     aResultsM1D( numPins, 0 );
    TMUStatusM1D resStatusM1D;

    //------------------------------------
    // Setup
    //------------------------------------

    TMU.SetMeasureMode(pinsML, TMU_MEASURE_CURRENT);
    TMU.SetRange(pinsML, iRangeM1D, -iRangeM1D, TMU_MEASURE_CURRENT);
    TMU.SetTimeout( (wfLoopCount+3)*wfPeriod );
    TMU.SetInvalidMeasureValue(pinsML, invalidMeasVal);

    VI.SetBandwidthV( pinsML, VI_COMP_MIN_SETTLING_TIME, 1.0E-9 );
    VI.SetMeasureIRange(pinsML, iRangeM1D);
    VI.Force(pinsML, VI_FORCE_V, 0.0, vRange, iClamp);
    VI.SetClampsV(pinsML, vRange, -vRange);
    VI.Connect(pinsML, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pinsML, VI_GATE_ON);

    VI.DefineWaveform( "MyArbWave", pinsML, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", measVRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pinsML);
    VI.PrepareWaveform();
    VI.ConnectRipple(pinsML, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED);

    for (int syncRefTest(0); syncRefTest < numSyncRefs; ++syncRefTest) {

        StringS syncRefName = syncRefNames[syncRefTest];
        PinML pinsTrigML = pinsTrigMLs[syncRefTest];

        std::cout << "-- Testing " << syncRefName << std::endl;

        SYS.ConnectSyncRef(pinsTrigML, syncRefName);
        VI.ConnectSourceTrigger (pinsML, VI_TRIGGER_START, syncRefName);
        TMU.SetTrigger( pinsML, UTL::TMU_TRIGGER_ON_SYNCREF, syncRefName );

        //------------------------------------
        // Measure Fall Time atomic
        //------------------------------------
        tolM1D = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } });
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.003 } }, { SITE_2, (vector<double> ) { 0.003 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.003 } }, { SITE_2, (vector<double> ) { 0.003  } } });
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", Fall time Thresholds, IOH, " << (iHighM1D*0.6) << ", IOL, " << (-iHighM1D*0.6) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.6, -iHighM1D*0.6);
        TMU.SetFallTimeMeasure( pinsML );
        CHECK_EQUAL( UTL::TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-1 + 1.0/3.0)*wfPeriod); // 1/3 of the way into the last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));

#ifdef DO_DEBUG_EVENTS
        LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
        DisplayEvents(__LINE__);
#endif

        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", Fall time, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(0.5*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Rise Time atomic
        //------------------------------------
        tolM1D = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } });
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.002 } }, { SITE_2, (vector<double> ) { 0.002 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.002 } }, { SITE_2, (vector<double> ) { 0.002 } } });
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", Rise time Thresholds, IOH, " << (iHighM1D*0.4) << ", IOL, " << (-iHighM1D*0.4) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetRiseTimeMeasure( pinsML );
        CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 5.0/6.0)*wfPeriod); // 5/6 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", Rise Time, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(1.0*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Pulse Width atomic TMU_RISING_EDGE
        //------------------------------------
        tolM1D = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } });
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.01 } }, { SITE_2, (vector<double> ) { 0.01 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.01 } }, { SITE_2, (vector<double> ) { 0.01 } } });
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", PWrising Thresholds, IOH, " << (iHighM1D*0.4) << ", IOL, " << (-iHighM1D*0.4) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPulseWidthMeasure(pinsML, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW);
        CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 5.0/6.0)*wfPeriod); // 5/6 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", PWrising, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(1.0*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Pulse Width atomic TMU_FALLING_EDGE
        //------------------------------------
        tolM1D = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } });
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.005 } }, { SITE_2, (vector<double> ) { 0.005 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.005 } }, { SITE_2, (vector<double> ) { 0.005 } } });
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", PWfalling Thresholds, IOH, " << (iHighM1D*0.4) << ", IOL, " << (-iHighM1D*0.4) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPulseWidthMeasure(pinsML, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);
        CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 1.0/3.0)*wfPeriod); // 1/3 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", PWfalling, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(0.5*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Period atomic
        //------------------------------------
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPeriodMeasure( pinsML, wfFrequency );
        CHECK_EQUAL( UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, 0.001); // Soon after the start of the waveform
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( numPins, wfPeriod ) );
        std::cout << "-- line, " << __LINE__ << ", Period, exp, " << wfPeriod << ", tol, " << tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( wfPeriod, aResultsM1D, wfPeriod * tolerance );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Frequency atomic
        //------------------------------------
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetFrequencyMeasure( pinsML, wfFrequency );
        CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, 0.001); // Soon after the start of the waveform
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( numPins, wfFrequency ) );
        std::cout << "-- line, " << __LINE__ << ", Freq, exp, " << wfFrequency << ", tol, " << tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( wfFrequency, aResultsM1D, wfFrequency * tolerance );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(wfPeriod);
        VI.StopWaveform(pinsML);

        SYS.DisconnectSyncRef(pinsTrigML);
        VI.DisconnectSourceTrigger(pinsML, VI_TRIGGER_START);
    }

    //------------------------------------
    // Cleanup
    //------------------------------------
    VI.DisconnectRipple( pinsML );
    VI.Gate(pinsML, VI_GATE_OFF_LOZ); // forces 0V
    VI.Disconnect(pinsML);
    VI.DeleteAllWaveforms();

    RunTime.SetActiveSites(savedSites);
}
#endif

//-----------------------------------------------------------------------------
#ifdef Test_SyncRefMeasureNanoCurrent
TEST(SyncRefMeasureNanoCurrent)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    ClearEvents();

    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    Sites savedSites = ActiveSites;

    //------------------------------------
    // Test Constants
    //------------------------------------

    const int numSyncRefs = 2;
    StringS      syncRefNames[numSyncRefs] = { "SyncRowNotShared", "SyncRowShared" };
    PinML        pinsTrigMLs [numSyncRefs] = { "trigOut", "trigOutShared" };

    // Improve the margins for testing Pin1.Site2, that has the 510/511K Ohm 
    // load by increasing the waveform amplitude for just that Pin.Site to
    // roughly .1 volts (which should yield ~196nA).
    double       vRange         = 2.0;
    double       measVRange     = vRange;
    double       wfVAmp         = .2;
    double       wfVHigh        = wfVAmp/2.0;
    double       iClamp         = 300e-9;

    unsigned int wfLoopCount    = 3; // 2 was OK for voltage but 3 required for current
    unsigned int wfSamples      = 450;
    double       wfSampleRate   = 30000.0;
    double       wfFrequency    = wfSampleRate / wfSamples;
    double       wfPeriod       = 1.0/wfFrequency;

    FloatM       invalidMeasVal = 1e33;

    PinML pinsML = "pin1";  // 1 pin, 2 sites
    int numPins(pinsML.GetNumPins());

    RunTime.SetActiveSites(SITE_2);

    FloatM1D loadResM1D = isVi1 ?
        mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 10.0 } }, { SITE_2, (vector<double> ) { 511.0e3 } } }) :
        mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 10.0 } }, { SITE_2, (vector<double> ) { 510.0e3 } } });

    FloatM1D iHighM1D(numPins, wfVHigh);
    iHighM1D = iHighM1D / loadResM1D;
    FloatM1D iRangeM1D = iHighM1D * 1.2;

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    double dStep = wfVAmp/(wfSamples/3);

    // Setup a waveform that starts and ends at 0V
    double currVal(0);
    for ( int ii = 0; ii < wfSamples; ++ii, ++dataS1DItr ) {
        if ( ii < wfSamples/6 ) {
            currVal += dStep;
            (*dataS1DItr) = currVal; // ramp from 0V to +0.1V for first 6th of the waveform
        }
        else if ( ii < (3*wfSamples)/6 ) {
            (*dataS1DItr) = currVal; // stay at 0.1V for the next 3rd of the waveform
        }
        else if ( ii < (5*wfSamples)/6 ) {
            currVal -= dStep;
            (*dataS1DItr) = currVal; // ramp from +0.1V to -0.1V for next 3rd of the waveform
        }
        else { // ramp from -0.1V to 0V for last 6th of the waveform
            currVal += dStep;
            (*dataS1DItr) = currVal; 
        }
    }
    FloatM1D dataM1D(dataS1D);

    //------------------------------------
    // Test variables
    //------------------------------------
    double       tolerance(0.05);
    FloatM1D     tolM1D(numPins, 0.1);
    FloatM1D     expTime ( numPins, 0 );
    FloatM1D     aResultsM1D( numPins, 0 );
    TMUStatusM1D resStatusM1D;

    //------------------------------------
    // Setup
    //------------------------------------

    TMU.SetMeasureMode(pinsML, TMU_MEASURE_CURRENT);
    TMU.SetRange(pinsML, iRangeM1D, -iRangeM1D, TMU_MEASURE_CURRENT);
    TMU.SetTimeout( (wfLoopCount+3)*wfPeriod );
    TMU.SetInvalidMeasureValue(pinsML, invalidMeasVal);

    VI.SetBandwidthV( pinsML, VI_COMP_MIN_SETTLING_TIME, 1.0E-9 );
    VI.SetMeasureIRange(pinsML, iRangeM1D);
    VI.Force(pinsML, VI_FORCE_V, 0.0, vRange, iClamp);
    VI.SetClampsV(pinsML, vRange, -vRange);
    VI.Connect(pinsML, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pinsML, VI_GATE_ON);

    VI.DefineWaveform( "MyArbWave", pinsML, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", measVRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );
    VI.LoadWaveform( "MyArbWave", dataM1D);
    VI.SelectWaveform("MyArbWave", pinsML);
    VI.PrepareWaveform();
    VI.ConnectRipple(pinsML, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED);

    for (int syncRefTest(0); syncRefTest < numSyncRefs; ++syncRefTest) {

        StringS syncRefName = syncRefNames[syncRefTest];
        PinML pinsTrigML = pinsTrigMLs[syncRefTest];

        std::cout << "-- Testing " << syncRefName << std::endl;

        SYS.ConnectSyncRef(pinsTrigML, syncRefName);
        VI.ConnectSourceTrigger (pinsML, VI_TRIGGER_START, syncRefName);
        TMU.SetTrigger( pinsML, UTL::TMU_TRIGGER_ON_SYNCREF, syncRefName );

        //------------------------------------
        // Measure Fall Time atomic
        //------------------------------------
        tolM1D = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.10 } } });
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.003 } }, { SITE_2, (vector<double> ) { 0.0034 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.003 } }, { SITE_2, (vector<double> ) { 0.0034 } } });
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", Fall time Thresholds, IOH, " << (iHighM1D*0.6) << ", IOL, " << (-iHighM1D*0.6) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.6, -iHighM1D*0.6);
        TMU.SetFallTimeMeasure( pinsML );
        CHECK_EQUAL( UTL::TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-1 + 1.0/3.0)*wfPeriod); // 1/3 of the way into the last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));

#ifdef DO_DEBUG_EVENTS
        LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
        DisplayEvents(__LINE__);
#endif

        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", Fall time, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(0.5*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Rise Time atomic
        //------------------------------------
        tolM1D = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.10 } }, { SITE_2, (vector<double> ) { 0.10 } } });
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.002 } }, { SITE_2, (vector<double> ) { 0.0024 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.002 } }, { SITE_2, (vector<double> ) { 0.0024 } } });
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", Rise time Thresholds, IOH, " << (iHighM1D*0.4) << ", IOL, " << (-iHighM1D*0.4) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetRiseTimeMeasure( pinsML );
        CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 5.0/6.0)*wfPeriod); // 5/6 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", Rise Time, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(1.0*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Pulse Width atomic TMU_RISING_EDGE
        //------------------------------------
        tolM1D = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } });
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.01 } }, { SITE_2, (vector<double> ) { 0.01 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.01 } }, { SITE_2, (vector<double> ) { 0.01 } } });
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", PWrising Thresholds, IOH, " << (iHighM1D*0.4) << ", IOL, " << (-iHighM1D*0.4) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPulseWidthMeasure(pinsML, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW);
        CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 5.0/6.0)*wfPeriod); // 5/6 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", PWrising, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(1.0*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Pulse Width atomic TMU_FALLING_EDGE
        //------------------------------------
        tolM1D = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.05 } }, { SITE_2, (vector<double> ) { 0.05 } } });
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.005 } }, { SITE_2, (vector<double> ) { 0.005 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.005 } }, { SITE_2, (vector<double> ) { 0.005 } } });
#ifdef DO_DEBUG_TMU_SYNCREF_THRESHOLDS
        std::cout << "-- line, " << __LINE__ << ", PWfalling Thresholds, IOH, " << (iHighM1D*0.4) << ", IOL, " << (-iHighM1D*0.4) << std::endl;
#endif
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPulseWidthMeasure(pinsML, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);
        CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 1.0/3.0)*wfPeriod); // 1/3 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", PWfalling, exp, " << expTime << ", tol, " << tolM1D << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolM1D );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(0.5*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Period atomic
        //------------------------------------
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPeriodMeasure( pinsML, wfFrequency );
        CHECK_EQUAL( UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, 0.001); // Soon after the start of the waveform
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( numPins, wfPeriod ) );
        std::cout << "-- line, " << __LINE__ << ", Period, exp, " << wfPeriod << ", tol, " << tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( wfPeriod, aResultsM1D, wfPeriod * tolerance );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Frequency atomic
        //------------------------------------
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetFrequencyMeasure( pinsML, wfFrequency );
        CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, 0.001); // Soon after the start of the waveform
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( numPins, wfFrequency ) );
        std::cout << "-- line, " << __LINE__ << ", Freq, exp, " << wfFrequency << ", tol, " << tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( wfFrequency, aResultsM1D, wfFrequency * tolerance );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( numPins, TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(wfPeriod);
        VI.StopWaveform(pinsML);

        SYS.DisconnectSyncRef(pinsTrigML);
        VI.DisconnectSourceTrigger(pinsML, VI_TRIGGER_START);
    }

    //------------------------------------
    // Cleanup
    //------------------------------------
    VI.DisconnectRipple( pinsML );
    VI.Gate(pinsML, VI_GATE_OFF_LOZ); // forces 0V
    VI.Disconnect(pinsML);
    VI.DeleteAllWaveforms();

    RunTime.SetActiveSites(savedSites);
}
#endif

//-----------------------------------------------------------------------------
#ifdef Test_SyncRefMeasureCurrentGangBy2
TEST(SyncRefMeasureCurrentGangBy2)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    ClearEvents();

    //------------------------------------
    // Test Constants
    //------------------------------------

    const int numSyncRefs = 1;
    StringS      syncRefNames[numSyncRefs] = { "SyncRowNotShared" };
    PinML        pinsTrigMLs [numSyncRefs] = { "trigOut"};

    double       vRange         = 20.0;
    double       measVRange     = vRange;
    double       wfVAmp         = 20.0;
    double       wfVHigh        = wfVAmp/2.0;
    double       iClamp         = 0.2;

    unsigned int wfLoopCount    = 3; // 2 was OK for voltage but 3 required for current
    unsigned int wfSamples      = 450;
    double       wfSampleRate   = 30000.0;
    double       wfFrequency    = wfSampleRate / wfSamples;
    double       wfPeriod       = 1.0/wfFrequency;

    PinML        pinsML         = "pinGroupGangBy2";  // 1 pin, 2 sites
    FloatM       invalidMeasVal = 1e33;

    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    FloatM1D loadResM1D = mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 50.0 } }, { SITE_2, (vector<double> ) { 50.0 } } });

    FloatM1D iHighM1D(pinsML.GetNumPins(), wfVHigh);
    iHighM1D = iHighM1D / loadResM1D;
    FloatM1D iRangeM1D = iHighM1D * 1.2;

    FloatS1D dataS1D(wfSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    double dStep = wfVAmp/(wfSamples/3);

    // Setup a waveform that starts and ends at 0V
    double currVal(0);
    for ( int ii(0); ii < wfSamples; ++ii, ++dataS1DItr ) {
        if ( ii < wfSamples/6 ) {
            currVal += dStep;
            (*dataS1DItr) = currVal; // ramp from 0V to +10V for first 6th of the waveform
        }
        else if ( ii < (3*wfSamples)/6 ) {
            (*dataS1DItr) = currVal; // stay at 10V for the next 3rd of the waveform
        }
        else if ( ii < (5*wfSamples)/6 ) {
            currVal -= dStep;
            (*dataS1DItr) = currVal; // ramp from +10V to -10V for next 3rd of the waveform
        }
        else { // ramp from -10V to 0V for last 6th of the waveform
            currVal += dStep;
            (*dataS1DItr) = currVal;
        }
    }
    FloatM1D dataM1D(dataS1D);

    //------------------------------------
    // Test variables
    //------------------------------------
    double       tolerance(0.1);
    FloatM1D     expTime ( pinsML.GetNumPins(), 0 );
    FloatM1D     aResultsM1D( pinsML.GetNumPins(), 0 );
    TMUStatusM1D resStatusM1D;

    //------------------------------------
    // Setup
    //------------------------------------

    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    TMU.SetMeasureMode(pinsML, TMU_MEASURE_CURRENT);
    TMU.SetRange(pinsML, iRangeM1D, -iRangeM1D, TMU_MEASURE_CURRENT);
    TMU.SetTimeout( (wfLoopCount+3)*wfPeriod );
    TMU.SetInvalidMeasureValue( pinsML, invalidMeasVal );

    VI.SetBandwidthV( pinsML, VI_COMP_MIN_SETTLING_TIME, 1.0E-9 );
    VI.Force(pinsML, VI_FORCE_V, 0.0, vRange, iClamp);
    VI.SetMeasureIRange(pinsML, iRangeM1D);
    VI.SetClampsI(pinsML, iRangeM1D);
    VI.SetClampsV(pinsML, vRange, -vRange);
    VI.Connect(pinsML, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate( pinsML, VI_GATE_ON );

    VI.DefineWaveform( "MyArbWave", pinsML, VI_FORCE_V );
    VI.SetWaveformRange( "MyArbWave", measVRange );
    VI.SetWaveformSampleRate( "MyArbWave", wfSampleRate );
    VI.SetWaveformLoopCount( "MyArbWave", wfLoopCount );
    VI.LoadWaveform( "MyArbWave", dataM1D );
    VI.SelectWaveform("MyArbWave", pinsML);
    VI.PrepareWaveform();
    VI.ConnectRipple(pinsML, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED);

    for (int syncRefTest(0); syncRefTest < numSyncRefs; ++syncRefTest) {

        StringS syncRefName = syncRefNames[syncRefTest];
        PinML pinsTrigML = pinsTrigMLs[syncRefTest];

        std::cout << "-- Testing " << syncRefName << std::endl;

        SYS.ConnectSyncRef(pinsTrigML, syncRefName);
        VI.ConnectSourceTrigger (pinsML, VI_TRIGGER_START, syncRefName);
        TMU.SetTrigger( pinsML, UTL::TMU_TRIGGER_ON_SYNCREF, syncRefName );

        //------------------------------------
        // Measure Fall Time atomic
        //------------------------------------
        tolerance = isVi1 ? 0.25 : 0.20;
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.00287 } }, { SITE_2, (vector<double> ) { 0.00287 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.00288 } }, { SITE_2, (vector<double> ) { 0.00288 } } });
        TMU.SetIohIol(pinsML, iHighM1D*0.6, -iHighM1D*0.6);
        TMU.SetFallTimeMeasure( pinsML );
        CHECK_EQUAL( UTL::TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-1 + 1.0/3.0)*wfPeriod); // 1/3 of the way into the last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));

#ifdef DO_DEBUG_EVENTS
        LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
        DisplayEvents(__LINE__);
#endif

        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", Fall Time, exp, " << expTime << ", tol, " << tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolerance );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( pinsML.GetNumPins(), TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(0.5*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Rise Time atomic
        //------------------------------------
        tolerance = isVi1 ? 0.2 : 0.4;
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.00218 } }, { SITE_2, (vector<double> ) { 0.00218 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.00211 } }, { SITE_2, (vector<double> ) { 0.00211 } } });
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetRiseTimeMeasure( pinsML );
        CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 5.0/6.0)*wfPeriod); // 5/6 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", Rise Time, exp, " << expTime << ", tol, " << tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolerance );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( pinsML.GetNumPins(), TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(1.0*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Pulse Width atomic TMU_RISING_EDGE
        //------------------------------------
        tolerance = isVi1 ? 0.5 : 0.5;
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.01045 } }, { SITE_2, (vector<double> ) { 0.01045 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.00999 } }, { SITE_2, (vector<double> ) { 0.00999 } } });
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW );
        CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 5.0/6.0)*wfPeriod); // 5/6 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", PWrising, exp, " << expTime << ", tol, " << tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolerance );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( pinsML.GetNumPins(), TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(1.0*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Pulse Width atomic TMU_FALLING_EDGE
        //------------------------------------
        tolerance = isVi1 ? 0.5 : 0.5;
        expTime = isVi1 ?
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.00454 } }, { SITE_2, (vector<double> ) { 0.00454 } } }) :
            mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 0.0052 } }, { SITE_2, (vector<double> ) { 0.0052 } } });
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);
        CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, (wfLoopCount-2 + 1.0/3.0)*wfPeriod); // 1/3 of the way into the next to last period
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, expTime );
        std::cout << "-- line, " << __LINE__ << ", PWfalling, exp, " << expTime << ", tol, " << tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( expTime, aResultsM1D, expTime * tolerance );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( pinsML.GetNumPins(), TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(0.5*wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Period atomic
        //------------------------------------
        tolerance = isVi1 ? 0.05 : 0.05;
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetPeriodMeasure( pinsML, wfFrequency );
        CHECK_EQUAL( UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, 0.001); // Soon after the start of the waveform
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( pinsML.GetNumPins(), wfPeriod ) );
        std::cout << "-- line, " << __LINE__ << ", Period, exp, " << wfPeriod << ", tol, " << tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( wfPeriod, aResultsM1D, wfPeriod * tolerance );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( pinsML.GetNumPins(), TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(wfPeriod);
        VI.StopWaveform(pinsML);

        //------------------------------------
        // Measure Frequency atomic
        //------------------------------------
        tolerance = isVi1 ? 0.05 : 0.05;
        TMU.SetIohIol(pinsML, iHighM1D*0.4, -iHighM1D*0.4);
        TMU.SetFrequencyMeasure( pinsML, wfFrequency );
        CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pinsML ) );
        TMU.SetTriggerTimeDelay(pinsML, 0.001); // Soon after the start of the waveform
        TMU.Start( pinsML );
        VI.StartWaveform(pinsML);
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait( wfLoopCount*wfPeriod ); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage( pinsML, aResultsM1D, FloatM1D( pinsML.GetNumPins(), wfFrequency ) );
        std::cout << "-- line, " << __LINE__ << ", Freq, exp, " << wfFrequency << ", tol, " << tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE( wfFrequency, aResultsM1D, wfFrequency * tolerance );
        TMU.ReadStatus( pinsML, resStatusM1D, TMUStatusM1D( pinsML.GetNumPins(), TMU_STATUS_IDLE ) );
        CHECK_EQUAL( TMU_STATUS_IDLE, resStatusM1D );
        TIME.Wait(wfPeriod);
        VI.StopWaveform(pinsML);

        SYS.DisconnectSyncRef(pinsTrigML);
        VI.DisconnectSourceTrigger(pinsML, VI_TRIGGER_START);
    }

    //------------------------------------
    // Cleanup
    //------------------------------------
    VI.DisconnectRipple( pinsML );
    VI.Gate(pinsML, VI_GATE_OFF_LOZ); // forces 0V
    VI.Disconnect(pinsML);
    VI.DeleteAllWaveforms();

    RunTime.SetActiveSites(savedSites);
}
#endif

//-----------------------------------------------------------------------------
#ifdef Test_SyncRefMeasurePulseWidth
// GCOV testing revealed a lack of coverage for the following scenarios:
// MeasType StartEdge StartComparator StopComparator
//    V      Rising        High           Low
//    V      Rising        Low            High
//    V      Falling       High           High
//    V      Falling       High           Low
//    I      Rising        Low            High
//    I      Rising        Low            Low
//    I      Falling       High           High
//    I      Falling       High           Low
//    I      Falling       Low            Low
//
// TODO : finish development of this test so that the above scenarios are covered. Some of the issues to be resolved:
// [1] This test is behaving differently when it is run by itself vs with the previous tests enabled
// [2] This test is behaving differently when an individual scenario is run vs looping through the defined scenarios
// [3] This test is behaving differently for VIS16 vs VI1

struct Test_MeasPulseWidthInfo {
  std::string           scenarioTag;
  double         const  threshold_H;
  double         const  threshold_L;
  double         const  triggerDelay;
  TMU_EDGE_TYPE  const  startEdge;
  TMU_COMPARATOR const  startComparator;
  TMU_COMPARATOR const  stopComparator;
  double         const  expect;             // TODO : deteremine if different values needed for VIS16 vs VI1
  double         const  tolerance;          // TODO : deteremine if different values needed for VIS16 vs VI1
};
 
TEST( SyncRefMeasurePulseWidth )
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    ClearEvents();

    //------------------------------------
    // Test Constants
    //------------------------------------

    StringS      syncRefName    = "SyncRowNotShared";
    PinML        pinsTrigML     = "trigOut";
    PinML        pinsML         = "pinGroupGangBy2";  // 1 pin, 2 sites

    double       vRange         = 6.0;
    double       iClamp         = 0.2;
    double       wfAmplitude    = 5.0;  // Vpeak
    double       wfOffset       = 0.0;
    double       wfPhase        = 0.0;

    // The instrument specs indicate the signal generator should be able to
    // achieve 10KHz. At that rate, the sine waveform signal on the scope was not well
    // behaved. For example, more than 3 periods produced; Anomolies at the start and end
    // of the waveform.
    unsigned int wfLoopCount    = 3;
    unsigned int wfSamples      = 500; // 1024;
    double       wfSampleRate   = 240.0 * wfSamples;  // 0.5 * 1024000.0; // 1KHz(1024000.0);10KHz(10240000.0);
    double       wfFrequency    = wfSampleRate / wfSamples;
    double       wfPeriod       = 1.0/wfFrequency;

    FloatM       invalidMeasVal = 1e33;

    Sites savedSites = ActiveSites;
    SITE runSite(ActiveSites.Begin().GetValue());
    CHECK_EQUAL(SITE_1, runSite);
    RunTime.SetActiveSites(runSite);

    FloatM1D loadResM1D = mkM1D<FloatM1D, double>(pinsML, (map<SITE, vector<double> > ) { { SITE_1, (vector<double> ) { 50.0 } }, { SITE_2, (vector<double> ) { 50.0 } } });

    FloatM1D iHighM1D(pinsML.GetNumPins(), wfAmplitude);
    iHighM1D = iHighM1D / loadResM1D;
    FloatM1D iRangeM1D = iHighM1D * 1.2;

    //------------------------------------
    // Test variables
    //------------------------------------
    FloatM1D     expTime ( pinsML.GetNumPins(), 0 );
    FloatM1D     aResultsM1D( pinsML.GetNumPins(), 0 );
    TMUStatusM1D resStatusM1D;

    //------------------------------------
    // Setup
    //------------------------------------

    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    VI.SetBandwidthV( pinsML, VI_COMP_MIN_SETTLING_TIME, 1.0E-9 );
    VI.Force(pinsML, VI_FORCE_V, 0.0, vRange, iClamp);
    VI.Connect(pinsML, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate( pinsML, VI_GATE_ON );

    VI.DefineSineWaveform ( "SineWaveform",
                            pinsML,          // PinML structure
                            wfAmplitude,     // voltage or current sine wave amplitude
                            wfOffset,        // voltage or current sine wave offset
                            wfFrequency,     // Sine wave frequency in Hz
                            wfPhase,         // Sine wave phase in radians
                            wfSamples,       // number of samples in the waveform
                            VI_FORCE_V );

    VI.SetWaveformRange("SineWaveform", vRange);
    VI.SetWaveformLoopCount("SineWaveform", wfLoopCount);
    VI.LoadWaveform("SineWaveform");
    VI.SelectWaveform("SineWaveform", pinsML);
    VI.PrepareWaveform();
    VI.ConnectRipple(pinsML, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED);

    SYS.ConnectSyncRef(pinsTrigML, syncRefName);
    VI.ConnectSourceTrigger (pinsML, VI_TRIGGER_START, syncRefName);
    TMU.SetTrigger( pinsML, UTL::TMU_TRIGGER_ON_SYNCREF, syncRefName );

    TMU.SetTimeout( (wfLoopCount+3)*wfPeriod );
    TMU.SetInvalidMeasureValue( pinsML, invalidMeasVal );

#if 1  // Test Measure Voltage scenarios
    std::vector<Test_MeasPulseWidthInfo> const valuesMV {
      // scenarioTag,    threshold_H, threshold_L, triggerDelay,    startEdge,             startComparator,   stopComparator,    expect,         tolerance
      {  "PWrisingVhl",  0.0,         0.0,         0.75 * wfPeriod, UTL::TMU_RISING_EDGE,  UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW,  wfPeriod / 2.0, 0.05 }, 
      {  "PWrisingVlh",  0.0,         0.0,         0.75 * wfPeriod, UTL::TMU_RISING_EDGE,  UTL::TMU_CMP_LOW,  UTL::TMU_CMP_HIGH, wfPeriod / 2.0, 0.05 }, 
////  {  "PWrisingVhh",  0.0,         0.0,         0.75 * wfPeriod, UTL::TMU_RISING_EDGE,  UTL::TMU_CMP_HIGH, UTL::TMU_CMP_HIGH, wfPeriod / 2.0, 0.05 }, 
////  {  "PWrisingVll",  0.0,         0.0,         0.75 * wfPeriod, UTL::TMU_RISING_EDGE,  UTL::TMU_CMP_LOW,  UTL::TMU_CMP_LOW,  wfPeriod / 2.0, 0.05 }, 
      {  "PWfallingVlh", 0.0,         0.0,         1.25 * wfPeriod, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW,  UTL::TMU_CMP_HIGH, wfPeriod / 2.0, 0.05 }, 
      {  "PWfallingVhl", 0.0,         0.0,         1.25 * wfPeriod, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW,  wfPeriod / 2.0, 0.05 }, 
////  {  "PWfallingVhh", 0.0,         0.0,         1.25 * wfPeriod, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_HIGH, wfPeriod / 2.0, 0.05 }, 
////  {  "PWfallingVll", 0.0,         0.0,         1.25 * wfPeriod, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW,  UTL::TMU_CMP_LOW,  wfPeriod / 2.0, 0.05 }, 
    };

    TMU.SetMeasureMode(pinsML, TMU_MEASURE_VOLTAGE);
    TMU.SetRange(pinsML, wfAmplitude, -wfAmplitude, TMU_MEASURE_VOLTAGE);

    //------------------------------------
    // Measure Pulse Width atomic Voltage TMU_RISING_EDGE
    //------------------------------------
    //TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW ); // has  10% failure rate (on MDC VI1x11518938)  where measured value is sub 100uS
                                                                                                     // has  70% failure rate (on MDC TB3 VIS16) where measured value is sub 100uS
                                                                                                     // has  99% failure rate (on NDC VI1x 11518908) where measured value is sub 100uS
    //TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);  // has  10% failure rate (on MDC VI1x)  where measured value is sub 100uS
                                                                                                     // has  99% failure rate (on VIS16) where measured value is sub 100uS
    //TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_LOW);   // has 100% failure rate (on VI1x)  where measured value is sub 100uS
    //TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_HIGH); // has  99% failure rate (on VI1x)  where measured value is sub 100uS
    //------------------------------------
    // Measure Pulse Width atomic Voltage TMU_FALLING_EDGE
    //------------------------------------
    //TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);   // has   1% failure rate (on MDC VI1x 11518938)  where measured value is sub 100uS
                                                                                                       // has  70% failure rate (on MDC TB3 VIS16)      where measured value is sub 100uS
    //TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW);   // has   1% failure rate (on MDC VI1x 11518938)  where measured value is sub 100uS
                                                                                                       // has 100% failure rate (on MDC TB3 VIS16)      where measured value is sub 100uS
    //TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_HIGH);  // has  98% failure rate (on MDC VI1x 11518938)  where measured value is sub 100uS
                                                                                                       // has  98% failure rate (on MDC TB3 VIS16)      where measured value is sub 100uS
    //TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_LOW);    // has 100% failure rate (on MDC VI1x 11518938)  where measured value is sub 100uS
                                                                                                       // has 100% failure rate (on MDC TB3 VIS16)      where measured value is sub 100uS

    for ( auto itr(valuesMV.begin()), iEnd(valuesMV.end()); itr != iEnd; ++itr ) {
        Test_MeasPulseWidthInfo const &t_mpwi(*itr);
        expTime = t_mpwi.expect;

        TMU.SetVohVol(pinsML, t_mpwi.threshold_H, t_mpwi.threshold_L);
        TMU.SetPulseWidthMeasure(pinsML, t_mpwi.startEdge, t_mpwi.startComparator, t_mpwi.stopComparator);
        CHECK_EQUAL(UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pinsML ));
        TMU.SetTriggerTimeDelay(pinsML, t_mpwi.triggerDelay);
        TMU.Start(pinsML);
        VI.StartWaveform(pinsML);
        //TIME.WaitForAllDelays();  // allow settling time to occur
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage(pinsML, aResultsM1D, expTime);
        std::cout << "-- line, " << __LINE__ << ", " << t_mpwi.scenarioTag << ", exp, " << expTime << ", tol, " << t_mpwi.tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE(expTime, aResultsM1D, expTime * t_mpwi.tolerance);
        TMU.ReadStatus(pinsML, resStatusM1D, TMUStatusM1D( pinsML.GetNumPins(), TMU_STATUS_IDLE ));
        CHECK_EQUAL(TMU_STATUS_IDLE, resStatusM1D);
        TIME.Wait(1.0*wfPeriod);
        VI.StopWaveform(pinsML);
        VI.ForceV(pinsML, 0.0, vRange);
        // Need min 5ms delay for Phoenix system with D2P adaptor
        delayMgr.Wait(0.005);
    }
#ifdef DO_DEBUG_EVENTS
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
    DisplayEvents(__LINE__);
#endif
#endif
#if 1  // Test Measure Current scenarios
    double const threshold(iHighM1D[runSite][0]);

    std::vector<Test_MeasPulseWidthInfo> const valuesMI {
      // scenarioTag,    threshold_H,    threshold_L,    triggerDelay,    startEdge,             startComparator,   stopComparator,    expect,         tolerance
      {  "PWrisingIhl",  -threshold*0.9,  threshold*0.9, 0.75 * wfPeriod, UTL::TMU_RISING_EDGE,  UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW,  .002234,        0.02 }, 
      {  "PWrisingIlh",   threshold*0.9, -threshold*0.9, 0.75 * wfPeriod, UTL::TMU_RISING_EDGE,  UTL::TMU_CMP_LOW,  UTL::TMU_CMP_HIGH, .001733,        0.02 }, 
////  {  "PWrisingIhh",  -threshold*0.9,  threshold*0.9, 0.75 * wfPeriod, UTL::TMU_RISING_EDGE,  UTL::TMU_CMP_HIGH, UTL::TMU_CMP_HIGH, TBD,            0.02 }, 
////  {  "PWrisingIll",   threshold*0.9, -threshold*0.9, 0.75 * wfPeriod, UTL::TMU_RISING_EDGE,  UTL::TMU_CMP_LOW,  UTL::TMU_CMP_LOW,  TBD,            0.02 }, 
      {  "PWfallingIlh", -threshold*0.9,  threshold*0.9, 1.25 * wfPeriod, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW,  UTL::TMU_CMP_HIGH, .001926,        0.02 }, 
      {  "PWfallingIhl",  threshold*0.9, -threshold*0.9, 1.25 * wfPeriod, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW,  .001471,        0.02 }, 
////  {  "PWfallingIhh",  threshold*0.9, -threshold*0.9, 1.25 * wfPeriod, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_HIGH, TBD,            0.02 }, 
////  {  "PWfallingIll", -threshold*0.9,  threshold*0.9, 1.25 * wfPeriod, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW,  UTL::TMU_CMP_LOW,  TBD,            0.02 }, 
    };

    TMU.SetMeasureMode(pinsML, TMU_MEASURE_CURRENT);
    TMU.SetRange(pinsML, iRangeM1D, -iRangeM1D, TMU_MEASURE_CURRENT);

    //------------------------------------
    // Measure Pulse Width atomic Current TMU_RISING_EDGE
    //------------------------------------
    //TMU.SetIohIol(pinsML, -iHighM1D*0.9, iHighM1D*0.9);
    //TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW ); // has   0% failure rate (on MDC VI1x11518938) where measured value is sub 100uS
                                                                                                     // has xxx% failure rate (on NDC VI1x 11518908) where measured value is sub 100uS
                                                                                                     // has   0% failure rate (on MDC TB3 VIS16) where measured value is sub 100uS
    //TMU.SetIohIol(pinsML, iHighM1D*0.9, -iHighM1D*0.9);
    //TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);  // has   0% failure rate (on MDC VI1x) where measured value is sub 100uS
                                                                                                     // has   0% failure rate (on MDC TB3 VIS16) where measured value is sub 100uS
    //TMU.SetIohIol(pinsML, iHighM1D*0.9, -iHighM1D*0.9);
    //TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_LOW);   // has 100% failure rate (on VI1x) where measured value is sub 100uS
                                                                                                     // has 100% failure rate (on MDC TB3 VIS16) where measured value is sub 100uS
    //TMU.SetIohIol(pinsML, -iHighM1D*0.9, iHighM1D*0.9);
    //TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_HIGH); // has 100% failure rate (on VI1x) where measured value is sub 100uS
                                                                                                     // has 100% failure rate (on MDC TB3 VIS16) where measured value is sub 100uS
    //------------------------------------
    // Measure Pulse Width atomic Current TMU_FALLING_EDGE
    //------------------------------------
    //TMU.SetIohIol(pinsML, -iHighM1D*0.9, iHighM1D*0.9);
    //TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_HIGH);   // has   0% failure rate (on MDC VI1x 11518938) where measured value is sub 100uS
                                                                                                       // has   0% failure rate (on MDC TB3 VIS16) where measured value is sub 100uS
    //TMU.SetIohIol(pinsML, iHighM1D*0.9, -iHighM1D*0.9);
    //TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_LOW);   // has   0% failure rate (on MDC VI1x 11518938) where measured value is sub 100uS
                                                                                                       // has   0% failure rate (on MDC TB3 VIS16) where measured value is sub 100uS
    //TMU.SetIohIol(pinsML, iHighM1D*0.9, -iHighM1D*0.9);
    //TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_HIGH);  // has 100% failure rate (on MDC VI1x 11518938) where measured value is sub 100uS
                                                                                                       // has 100% failure rate (on MDC TB3 VIS16) where measured value is sub 100uS
    //TMU.SetIohIol(pinsML, -iHighM1D*0.9, iHighM1D*0.9);
    //TMU.SetPulseWidthMeasure( pinsML, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, UTL::TMU_CMP_LOW);    // has 100% failure rate (on MDC VI1x 11518938) where measured value is sub 100uS
                                                                                                       // has 100% failure rate (on MDC TB3 VIS16) where measured value is sub 100uS

    for ( auto itr(valuesMI.begin()), iEnd(valuesMI.end()); itr != iEnd; ++itr ) {
        Test_MeasPulseWidthInfo const &t_mpwi(*itr);
        expTime = t_mpwi.expect;

        TMU.SetIohIol(pinsML, t_mpwi.threshold_H, t_mpwi.threshold_L);
        TMU.SetPulseWidthMeasure(pinsML, t_mpwi.startEdge, t_mpwi.startComparator, t_mpwi.stopComparator);
        CHECK_EQUAL(UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pinsML ));
        TMU.SetTriggerTimeDelay(pinsML, t_mpwi.triggerDelay);
        TMU.Start(pinsML);
        VI.StartWaveform(pinsML);
        //TIME.WaitForAllDelays();  // allow settling time to occur
        SYS.GenerateTrigger(pinsTrigML);
        TIME.Wait(wfLoopCount*wfPeriod); // FIXME remove when TMU.Wait is fixed. See SPR170475
        CHECK_EQUAL(false, TMU.Wait(pinsML));
        TMU.ReadMeasureAverage(pinsML, aResultsM1D, expTime);
        std::cout << "-- line, " << __LINE__ << ", " << t_mpwi.scenarioTag << ", exp, " << expTime << ", tol, " << t_mpwi.tolerance << ", meas, " << aResultsM1D << std::endl;
        CHECK_CLOSE(expTime, aResultsM1D, expTime * t_mpwi.tolerance);
        TMU.ReadStatus(pinsML, resStatusM1D, TMUStatusM1D( pinsML.GetNumPins(), TMU_STATUS_IDLE ));
        CHECK_EQUAL(TMU_STATUS_IDLE, resStatusM1D);
        TIME.Wait(1.0*wfPeriod);
        VI.StopWaveform(pinsML);
        VI.ForceV(pinsML, 0.0, vRange);
        // Need min 5ms delay for Phoenix system with D2P adaptor
        delayMgr.Wait(0.005);
    }
#ifdef DO_DEBUG_EVENTS
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
    DisplayEvents(__LINE__);
#endif
#endif

    //------------------------------------
    // Cleanup
    //------------------------------------
    VI.DisconnectRipple( pinsML );
    VI.Gate(pinsML, VI_GATE_OFF_LOZ); // forces 0V
    VI.Disconnect(pinsML);
    VI.DisconnectSourceTrigger(pinsML, VI_TRIGGER_START);
    VI.DeleteAllWaveforms();

    RunTime.SetActiveSites(ActiveSites);
}
#endif

//-----------------------------------------------------------------------------
#ifdef Test_DataSequencer
TEST( DataSequencer )
{
    if ( ! isPHX )        //    do this for Phoenix only
        return;

    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
    ClearEvents();

    PinML pins("pinGroupWithoutLoadResistors");

    TMU.SetInvalidMeasureValue( pins, 32767.0);
    TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);
    TMU.SetTimeout( 1.0 );
    TMU.SetRange(pins, 20.0, -20.0);
    TMU.SetVoh(pins,  16.0);
    TMU.SetVol(pins, -16.0);
    TMU.SetIoh(pins,  20.0 / 500.0);
    TMU.SetIol(pins, -18.0 / 500.0);
    TMU.SetFrequencyMeasure( pins, 66.7 );
    TMU.SetTriggerTimeDelay(pins, 0.1);

    SEQ.DeleteAll();
    SEQ.BeginRecording("TMU_DATA_SEQUENCE_RISE_TIME_TEST");
    {
        TMU.SetInvalidMeasureValue( pins, 777);
        TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
        TMU.SetTimeout( 0.075 );
        TMU.SetRange(pins, 2.0, -1.75);
        TMU.SetVoh(pins,   1.5);
        TMU.SetVol(pins,  -1.75);
        TMU.SetIoh(pins,   1.5 / 500.0);
        TMU.SetIol(pins,  -2.5 / 5e3);
        TMU.SetRiseTimeMeasure(pins);
        TMU.SetTriggerTimeDelay(pins, 0.001);
    }
    SEQ.EndRecording();

    SEQ.BeginRecording("TMU_DATA_SEQUENCE_FALL_TIME_TEST");
    {
        TMU.SetInvalidMeasureValue( pins, 4096);
        TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);
        TMU.SetTimeout( 0.25 );
        TMU.SetRange(pins, 4.0, -3.5);
        TMU.SetVoh(pins,   3.5);
        TMU.SetVol(pins,  -5.75);
        TMU.SetIoh(pins,   5.5 / 500.0);
        TMU.SetIol(pins,  -4.5 / 5e3);
        TMU.SetFallTimeMeasure(pins);
        TMU.SetTriggerTimeDelay(pins, 0.005);
    }
    SEQ.EndRecording();

    SEQ.BeginRecording("TMU_DATA_SEQUENCE_PULSE_WIDTH_TEST");
    {
        TMU.SetPulseWidthMeasure( pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_HIGH );
        TMU.SetVohVol( pins, 2.25 V, -3.5 V );
        TMU.SetIohIol( pins, 22.0 / 500, -7.5 / 5000.0 );
        TMU.SetRange(pins, 14.0, -3.5);
        TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE);
    }
    SEQ.EndRecording();

    //    These should be the values before running any sequence
    //
    CHECK_CLOSE(  32767.0,             TMU.GetInvalidMeasureValue( pins ), 1e-10 );
    CHECK_CLOSE(  20.0,                TMU.GetRangeMax( pins ), 1e-10 );
    CHECK_CLOSE(  -20.0,            TMU.GetRangeMin( pins ), 1e-10 );
    //    CHECK_CLOSE(  1.0,                TMU.GetTimeout(), 1e-10 );
    CHECK_CLOSE(  16.0,             TMU.GetVoh( pins ), 1e-10 );
    CHECK_CLOSE( -16.0,                TMU.GetVol( pins ), 1e-10 );
    CHECK_CLOSE(  20.0 / 500.0,     TMU.GetIoh( pins ), 1e-10 );
    CHECK_CLOSE( -18.0 / 500.0,     TMU.GetIol( pins ), 1e-10 );
    CHECK_CLOSE(  0.1,                TMU.GetTriggerTimeDelay(pins), 1e-10 );
    CHECK_EQUAL( UTL::TMU_MEASURE_CURRENT,      TMU.GetMeasureMode( pins ) );
    CHECK_EQUAL( UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pins ) );

    SEQ.Start("TMU_DATA_SEQUENCE_RISE_TIME_TEST");
    if (SEQ.Wait()) {
        SEQ.Stop();
    }

    //    These should be the values after running the TMU_DATA_SEQUENCE_RISE_TIME_TEST sequence
    //
    CHECK_CLOSE(  777.0,         TMU.GetInvalidMeasureValue( pins ), 1e-10 );
    CHECK_CLOSE(  2.0,            TMU.GetRangeMax( pins ), 1e-10 );
    CHECK_CLOSE(  -2.0,            TMU.GetRangeMin( pins ), 1e-10 );
    CHECK_CLOSE(  0.075,         TMU.GetTimeout(), 1e-10 );
    CHECK_CLOSE(  1.5,             TMU.GetVoh( pins ), 1e-10 );
    CHECK_CLOSE( -1.75,         TMU.GetVol( pins ), 1e-10 );
    CHECK_CLOSE(  1.5 / 500.0,     TMU.GetIoh( pins ), 1e-10 );
    CHECK_CLOSE( -2.5 / 5.0e3,     TMU.GetIol( pins ), 1e-10 );
    CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE,      TMU.GetMeasureMode( pins ) );
    CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME,     TMU.GetMeasurementType( pins ) );
    CHECK_CLOSE(  0.001,        TMU.GetTriggerTimeDelay(pins), 1e-10 );

    SEQ.Start("TMU_DATA_SEQUENCE_FALL_TIME_TEST");
    if (SEQ.Wait()) {
        SEQ.Stop();
    }

    //    These should be the values after running the TMU_DATA_SEQUENCE_FALL_TIME_TEST sequence
    //
    CHECK_CLOSE(  4096.0,         TMU.GetInvalidMeasureValue( pins ), 1e-10 );
    CHECK_CLOSE(  6.0,            TMU.GetRangeMax( pins ), 1e-10 );
    CHECK_CLOSE(  -6.0,            TMU.GetRangeMin( pins ), 1e-10 );
    CHECK_CLOSE(  0.25,         TMU.GetTimeout(), 1e-10 );
    CHECK_CLOSE(  3.5,             TMU.GetVoh( pins ), 1e-10 );
    CHECK_CLOSE( -5.75,         TMU.GetVol( pins ), 1e-10 );
    CHECK_CLOSE(  5.5 / 500.0,     TMU.GetIoh( pins ), 1e-10 );
    CHECK_CLOSE( -4.5 / 5.0e3,     TMU.GetIol( pins ), 1e-10 );
    CHECK_EQUAL( UTL::TMU_MEASURE_CURRENT,      TMU.GetMeasureMode( pins ) );
    CHECK_EQUAL( UTL::TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType( pins ) );
    CHECK_CLOSE(  0.005,        TMU.GetTriggerTimeDelay(pins), 1e-10 );

    SEQ.Start("TMU_DATA_SEQUENCE_PULSE_WIDTH_TEST");
    if (SEQ.Wait()) {
        SEQ.Stop();
    }

    //    These should be the values after running the TMU_DATA_SEQUENCE_PULSE_WIDTH_TEST sequence
    //
    CHECK_CLOSE(  4096.0,         TMU.GetInvalidMeasureValue( pins ), 1e-10 );
    CHECK_CLOSE(  20.0,            TMU.GetRangeMax( pins ), 1e-10 );
    CHECK_CLOSE( -20.0,            TMU.GetRangeMin( pins ), 1e-10 );
    CHECK_CLOSE(  0.25,         TMU.GetTimeout(), 1e-10 );
    CHECK_CLOSE(  2.25,         TMU.GetVoh( pins ), 1e-10 );
    CHECK_CLOSE( -3.5,             TMU.GetVol( pins ), 1e-10 );
    CHECK_CLOSE( 22.0 / 500.0,     TMU.GetIoh( pins ), 1e-10 );
    CHECK_CLOSE( -7.5 / 5.0e3,     TMU.GetIol( pins ), 1e-10 );
    CHECK_EQUAL( UTL::TMU_MEASURE_VOLTAGE,      TMU.GetMeasureMode( pins ) );
    CHECK_EQUAL( UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ) );
    CHECK_CLOSE(  0.005,        TMU.GetTriggerTimeDelay(pins), 1e-10 );

    SEQ.DeleteAll();
}
#endif
