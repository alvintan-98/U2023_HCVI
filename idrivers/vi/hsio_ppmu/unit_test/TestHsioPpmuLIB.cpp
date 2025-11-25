//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestHSIOPPMULib.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//This unit tests all the functionality of the HSIO PPMU IOs.
//Requires the tester channel in the .uno file matching with the
//tester configuration either in configuration file of the simulator
//or the tester hardware.
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include <unit_test/LtxUtso.h>
#include <HsioCtrl.h>
#include <math.h>

using namespace std;

//------------------------------- ----------------------------------------------
// DEFINITIONS/DECLARATIONS
//-----------------------------------------------------------------------------


static double MAX_V =  3.5; // hsio vforce max
static double MIN_V = -1.2; // hsio vforce min
static double MAX_CLAMP_V = 4.0;  // hsio vclamp can go to 4.0
static double MIN_CLAMP_V = -1.5; // hsio vclamp can go to -1.5
static double MAX_I =  32.0e-3;
static double MIN_I = -32.0e-3;
static double MAX_CLAMP_I =  40.0e-3;
static double MIN_CLAMP_I = -40.0e-3;

#define V_EPSILON 0.1
#define I_EPSILON 0.005
#define Iu_EPSILON 5e-6

bool isEUT = false;
namespace {

    UTL_DRIVER_MANAGER *dvrMgr;
    PinM HsioPin = "TxPin1P";                   // Change to PinMl
    PinML THsioPins = "THsioPins";
    PinML THsioPinsP  = "THsioPins_P";
    PinML THsioPinsN  = "THsioPins_N";
    PinML RHsioPins = "RHsioPins";
    PinML RHsioPinsP  = "RHsioPins_P";
    PinML RHsioPinsN  = "RHsioPins_N";
    PinML AllHsioPins = "AllLanes";

    bool isSim() {
      static bool isSim = dvrMgr->isSimulator();
      return isSim;
    }

}

static bool checkReg(const reg_names regName, PinML pins, const unsigned int mask, const unsigned int expectedValue, const char * msg)
{
	IntM1D intReadData(pins.GetNumPins());
	CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    HsioCtrl->HsioRead(regName, pins, intReadData);
    //cout << "---" << msg << endl;
    //cout << "intReadData: " << hex << intReadData << endl;
    //cout << "mask: " << hex << mask << endl;
    if ((intReadData & mask) != (expectedValue & mask)) {
    	cout << "Register:" << msg << ": 0x" << hex << (intReadData & mask) << " not equal to expected data: 0x" << hex << expectedValue << endl;
        return false;
    }
    return true;
}

static void dumpReg(const char * traceMsg, PinML pins, bool dump) {

  CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();

  cout << traceMsg << endl;

  if (!dump) return;

  IntM1D intReadData(pins.GetNumPins());
  FloatM1D floatReadData(pins.GetNumPins());

  HsioCtrl->HsioRead(STXDPCTL, pins, intReadData);
  cout << hex << "STXDPCTL : " << intReadData << endl;

  HsioCtrl->HsioRead(BDUTRLYCTL, pins, intReadData);
  cout << hex << "BDUTRLYCTL : " << intReadData << endl;

  HsioCtrl->HsioRead(STXDPCTL, pins, intReadData);
  cout << hex << "STXDPCTL : " << intReadData << endl;

  HsioCtrl->HsioRead(LOTXOOBCTL, pins, intReadData);
  cout << hex << "LOTXOOBCTL : " << intReadData << endl;

  HsioCtrl->HsioRead(LOTXCSR, pins, intReadData);
  cout << hex << "LOTXCSR : " << intReadData << endl;

  HsioCtrl->HsioRead(BVSFTP, pins, floatReadData);
  cout << "BVSFTP : " << floatReadData << endl;

  HsioCtrl->HsioRead(BVSFTN, pins, floatReadData);
  cout << "BVSFTN : " << floatReadData << endl;

  HsioCtrl->HsioRead(BFAULT, pins, intReadData);
  cout << "BFAULT : " << intReadData << endl;


  HsioCtrl->HsioRead(LORXCSR, pins, intReadData);
  cout << hex << "LORXCSR : " << intReadData << endl;


  HsioCtrl->HsioRead(SDRHCR, pins, floatReadData);
  cout << "SDRHCR : " << floatReadData << endl;

  HsioCtrl->HsioRead(SDRSCR, pins, floatReadData);
  cout << "SDRSCR : " << floatReadData << endl;

  HsioCtrl->HsioRead(SLVLCTRL, pins, intReadData);
  cout << hex << "SLVLCTRL : " << intReadData << endl;

  HsioCtrl->HsioRead(SRXDPCTL, pins, intReadData);
  cout << hex << "SRXDPCTL : " << intReadData << endl;

  HsioCtrl->HsioRead(BDUTRLYCTL, pins, intReadData);
  cout << hex << "BDUTRLYCTL : " << intReadData << endl;

  HsioCtrl->HsioRead(BPMUVRANGE, pins, intReadData);
  cout << hex << "BPMUVRANGE : " << intReadData << endl;

  HsioCtrl->HsioRead(BPMUIRANGE, pins, intReadData);
  cout << hex << "BPMUIRANGE : " << intReadData << endl;

  HsioCtrl->HsioRead(BLVLINHL, pins, intReadData);
  cout << hex << "BLVLINHL : " << intReadData << endl;

  HsioCtrl->HsioRead(BLVLINHH, pins, intReadData);
  cout << hex << "BLVLINHH : " << intReadData << endl;

  HsioCtrl->HsioRead(BPMUCFG, pins, intReadData);
  cout << hex << "BPMUCFG : "  << intReadData << endl;
  HsioCtrl->HsioRead(BPMUCHDIAG, pins, intReadData);
  cout << hex << "BPMUCHDIAG : "  << intReadData << endl;
  HsioCtrl->HsioRead(BPMUIF, pins, floatReadData);
  cout << hex << "BPMUIF : "  << floatReadData << endl;
  HsioCtrl->HsioRead(BPMUVF, pins, floatReadData);
  cout << hex << "BPMUVF : "  << floatReadData << endl;
  HsioCtrl->HsioRead(BPMUVCH, pins, floatReadData);
  cout << hex << "BPMUVCH : "  << floatReadData << endl;
  HsioCtrl->HsioRead(BPMUVCHCR, pins, floatReadData);
  cout << hex << "BPMUVCHCR : "  << floatReadData << endl;
  HsioCtrl->HsioRead(BPMUVCL, pins, floatReadData);
  cout << hex << "BPMUVCL : "  << floatReadData << endl;
  HsioCtrl->HsioRead(BPMUVCLCR, pins, floatReadData);
  cout << hex << "BPMUVCLCR : "  << floatReadData << endl;
  HsioCtrl->HsioRead(BPMUIRANGE, pins, intReadData);
  cout << hex << "BPMUIRANGE : "  << intReadData << endl;
  HsioCtrl->HsioRead(BPMUDRVCFG, pins, intReadData);
  cout << hex << "BPMUDRVCFG : " << intReadData << endl;
  HsioCtrl->HsioRead(BPMUDRVEN, pins, intReadData);
  cout << hex << "BPMUDRVEN : " << intReadData << endl;

  HsioCtrl->HsioRead(BCHSEL, pins, intReadData);
  cout << hex << "BCHSEL : "  << intReadData << endl;

  HsioCtrl->HsioRead(BCHCTL, pins, intReadData);
  cout << hex << "BCHCTL : "  << intReadData << endl;

  HsioCtrl->HsioRead(BPMUADC, pins, intReadData);
  cout << hex << "BPMUADC : "  << intReadData << endl;

  HsioCtrl->HsioRead(BPMUMON, pins, intReadData);
  cout << hex << "BPMUMON : "  << intReadData << endl;

  HsioCtrl->HsioRead(BADCMUXHI, pins, intReadData);
  cout << hex << "BADCMUXHI : "  << intReadData << endl;

  HsioCtrl->HsioRead(BADCMUXLO, pins, intReadData);
  cout << hex << "BADCMUXLO : "  << intReadData << endl;

  HsioCtrl->HsioRead(BADCMST, pins, intReadData);
  cout << hex << "BADCMST : "  << intReadData << endl;

  HsioCtrl->HsioRead(BPMUICH, pins, floatReadData);
  cout << hex << "BPMUICH : "  << floatReadData << endl;

  HsioCtrl->HsioRead(BPMUICL, pins, floatReadData);
  cout << hex << "BPMUICL : "  << floatReadData<< endl;

  cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!END of dumpReg!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;

}


//
//-----------------------------------------------------------------------------
// TESTS
//-----------------------------------------------------------------------------
//

TEST( Begin )
{
    if ( isSim() ) {
        printf ("\n--- Simulating tester ---\n");
    }
    else {
        printf ("\n--- Using tester ---\n");
    }
    printf( "--- Using %d sites ---\n\n", ActiveSites.GetNumSites() );

}



TEST( ConstraintsGetML )
{
    printf ("\n--- ConstraintsGetML ---\n\n");

    CHECK( THsioPins.Valid() );

    FloatS1D minFloat, maxFloat;
    UnsignedS1D minUnsigned, maxUnsigned;
    UnsignedS1D minInt, maxInt;

    RunTime.Breakpoint("Before ConstraintsCheck","Before ConstraintsCheck");
    VI.GetConstraints ( THsioPins, VI_CONSTR_VFORCE, maxFloat, minFloat);
    CHECK_CLOSE ( MAX_CLAMP_V, maxFloat, 1.0e-6 );
    CHECK_CLOSE ( MIN_CLAMP_V, minFloat, 1.0e-6 );

    VI.GetConstraints ( THsioPins, VI_CONSTR_IFORCE, maxFloat, minFloat);
    CHECK_CLOSE ( MAX_I, maxFloat, 1.0e-6 );
    CHECK_CLOSE ( MIN_I, minFloat, 1.0e-6 );

//  Note: This section return MAX/MIN_I/V_Range instead of MAX/MIN_I/V_CLAMP in HUT(works the other way in EUT)

//    VI.GetConstraints ( THsioPins, VI_CONSTR_VCLAMP_MAX, maxFloat, minFloat);
//    CHECK_CLOSE ( MAX_V, maxFloat, 1.0e-6 );
//    CHECK_CLOSE ( MIN_V, minFloat, 1.0e-6 );
//
//    VI.GetConstraints ( THsioPins, VI_CONSTR_VCLAMP_MIN, maxFloat, minFloat);
//    CHECK_CLOSE ( MAX_V, maxFloat, 1.0e-6 );
//    CHECK_CLOSE ( MIN_V, minFloat, 1.0e-6 );
//
//    VI.GetConstraints ( THsioPins, VI_CONSTR_ICLAMP_MAX, maxFloat, minFloat);
//    CHECK_CLOSE ( MAX_I, maxFloat, 1.0e-6 );
//    CHECK_CLOSE ( MIN_I, minFloat, 1.0e-6 );
//
//    VI.GetConstraints ( THsioPins, VI_CONSTR_ICLAMP_MIN, maxFloat, minFloat);
//    CHECK_CLOSE ( MAX_I, maxFloat, 1.0e-6 );
//    CHECK_CLOSE ( MIN_I, minFloat, 1.0e-6 );
    RunTime.Breakpoint("After ConstraintsCheck","After ConstraintsCheck");
}

// This test is mainly for software coverage. Hardware initialize coverage is in Initialize_Hardware test later
TEST(Defaults)
{
  printf ("\n--- Defaults ---\n\n");
  PinML pins = AllHsioPins;

  VI.Initialize ( pins );
  dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    // loop twice: first loop for POST_LOAD and second loop for PROGRAM_START
    for (int cnt = 0; cnt < 2; ++cnt)
    {
    // Config
        CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode( pins ) );

        CHECK_CLOSE( MAX_V, VI.GetConfigV( pins ), 1e-10 );
        CHECK_CLOSE( MAX_I, VI.GetConfigI( pins ), 1e-9 );

    // Connect
        CHECK_EQUAL( VI_DISCONNECTED, VI.GetConnectPath( pins ) );
        CHECK_EQUAL( VI_MODE_LOCAL, VI.GetConnectMode( pins ) );
        CHECK_EQUAL( VI_MODE_LOCAL, VI.GetConnectDZMode( pins ) );
        CHECK_EQUAL( VI_SWITCH_HOT, VI.GetSwitchMode( pins ) );
        CHECK_EQUAL( VI_GATE_ON, VI.GetGateState( pins ) );

    // Clamp / Force
        CHECK_CLOSE( MAX_CLAMP_I, VI.GetClampImax( pins ), 1e-9 );
        CHECK_CLOSE( MIN_CLAMP_I, VI.GetClampImin( pins ), 1e-9 );
        CHECK_CLOSE( MAX_CLAMP_V, VI.GetClampVmax( pins ), 1e-10 );
        CHECK_CLOSE( MIN_CLAMP_V, VI.GetClampVmin( pins ), 1e-10 );
        CHECK_EQUAL( VI_FORCE_V, VI.GetForceType( pins ) );
        CHECK_CLOSE( 0.0, VI.GetForceV( pins ), 1e-10 );
        CHECK_CLOSE( MAX_V, VI.GetForceVRange( pins ), 1e-10 );
        CHECK_CLOSE( 0.0, VI.GetForceI( pins ), 1e-10 );
        CHECK_CLOSE( 8e-3, VI.GetForceIRange( pins ), 1e-9 );

        // Measure

        CHECK_CLOSE( UTL_FAIL_VALUE, VI.GetInvalidMeasureValue( pins ), 1e-10 );
        CHECK_CLOSE( MAX_V, VI.GetMeasureVRange( pins ), 1e-10 );
        CHECK_CLOSE( 8e-3, VI.GetMeasureIRange( pins ), 1e-9 ); // dut safe mode will set to 8mA range
        CHECK_EQUAL( 1, VI.GetMeasureSamples( pins ) );
        CHECK_CLOSE( 0.0, VI.GetMeasureDelay( pins ), 1e-10 );
        CHECK_EQUAL( VI_FILTER_BYPASS, VI.GetMeasureFilterType( pins ) );
        CHECK_CLOSE( 0.0, VI.GetMeasureFilterFrequency( pins ), 1e-10 ); //??? not in spec
        //if ( defaultMeasureSetupClarified ) {
        CHECK_EQUAL( VI_MEASURE_UNDEFINED, VI.GetMeasureType(pins) ); //??? not in spec
        CHECK_EQUAL( MEASURE_PARALLEL, VI.GetMeasureMethod() );//??? not in spec
        //}
        CHECK_EQUAL( VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins) );

    // Misc
        CHECK_EQUAL( 1.0, VI.GetTimeout() );
        CHECK_EQUAL( VI_ALARM_NONE, VI.ReadAlarms( pins ) );
        CHECK_EQUAL( 1.0, VI.ReadDutyCycleCredit( pins ) );
        CHECK_EQUAL( MAX_V, VI.GetRailVmax( pins ) );
        CHECK_EQUAL( MIN_V, VI.GetRailVmin( pins ) );
        CHECK_EQUAL( VI_ACCURACY_HIGH, VI.GetAccuracy( pins ) );
    	FloatM1D outputResistanceM1D = VI.ReadOutputResistance(pins);
    	CHECK_CLOSE(5.0, outputResistanceM1D, 5.0);


        // test again after sot
        dvrMgr->GetDriver("hsio_ppmu")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
    }
  // no need to test using single pin to test get default values
  // test using single pin performed when testing get apis
}

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)

TEST(NoOp)
{
  // run on simulator only
    if ( ! isSim() ) //    make this a simulator only test
    {
        return;
    }

    printf ("\n--- NoOp ---\n\n");

    // test using pinlist
    PinML pins = AllHsioPins;

// Config
    VI.SetConfig(pins, 1.0, 2.0e-3);
    CHECK_EQUAL( MAX_V, VI.GetConfigV( pins ) );
    CHECK_CLOSE( MAX_I, VI.GetConfigI( pins ), 1e-9 );
    CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode( pins ) );

    VI.SetConfig( pins, 1.0, 2.0e-3, VI_CONFIG_PULSED );
    CHECK_EQUAL( MAX_V, VI.GetConfigV( pins ) );
    CHECK_CLOSE( MAX_I, VI.GetConfigI( pins ), 1e-9 );
    CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode( pins ) );

    VI.SetConfig ( pins, 3.0, 0.01, VI_CONFIG_PULSED );
    CHECK_EQUAL( MAX_V, VI.GetConfigV( pins ) );
    CHECK_CLOSE( MAX_I, VI.GetConfigI( pins ), 1e-9);
    CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode( pins ) );

    VI.SetConfigIndependent( pins );
    CHECK_EQUAL( MAX_V, VI.GetConfigV( pins ) );
    CHECK_CLOSE( MAX_I, VI.GetConfigI( pins ), 1e-9 );
    CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode( pins ) );

// Connect
    VI.ConnectDZ( pins, VI_MODE_REMOTE );
    CHECK_EQUAL( VI_DISCONNECTED, VI.GetConnectPath( pins ) );
    CHECK_EQUAL( VI_MODE_LOCAL, VI.GetConnectMode( pins ) );
    CHECK_EQUAL( VI_MODE_LOCAL, VI.GetConnectDZMode( pins ) );
    VI.Disconnect( pins);

    VI.SetSwitchMode( pins, VI_SWITCH_AUTO );
    CHECK_EQUAL( VI_SWITCH_HOT, VI.GetSwitchMode( pins ) );

    CHECK_EQUAL( VI_GATE_ON, VI.GetGateState( pins ) );
    VI.Gate( pins, VI_GATE_OFF_LOZ );
    CHECK_EQUAL( VI_GATE_ON, VI.GetGateState( pins ) );

// Measure
    VI.SetMeasureFilter( pins, VI_FILTER_LOW_PASS, 1.0);
    CHECK_EQUAL( VI_FILTER_BYPASS, VI.GetMeasureFilterType( pins ) );
    CHECK_CLOSE( 0.0, VI.GetMeasureFilterFrequency( pins ), 1e-9 );
    VI.ClearMeasurements( pins );

// Compensation
    VI.SetDefaultBandwidth( pins );

// Miscellaneous
    VI.WaitForCharge( pins );
    VI.SetRailsV( pins, MAX_V, MIN_V );
    VI.SetRailsV( pins, MAX_V, MIN_V, VI_RAILS_POSITIVE );
    VI.SetRailsV( pins, MAX_V, MIN_V, VI_RAILS_NEGATIVE );
    VI.SetRailsV( pins, MAX_V, MIN_V, VI_RAILS_BALANCED );
    VI.SetAccuracy( pins, VI_ACCURACY_LOW );
    CHECK_EQUAL( VI_ACCURACY_HIGH, VI.GetAccuracy( pins ) );
}

TEST(NegativeTests)
{
    if ( !isEUT )  // negative test err file only needs to be verified in EUT 
        return;    // no need to maintain HUT or LIB err file with no extra test coverage

    printf ("\n--- NegativeTests ---\n\n");

    PinML pins = AllHsioPins;

// Config - none

// Connect
    enum { VIConnectModeSize = 2, VIGateModeSize = 3, VIMeasTrigTypeSize = 2, VITrigTypeSize = 3 };

    VI_CONNECT_MODE modes[ VIConnectModeSize ] = {     VI_MODE_REMOTE_HIZ,
                                                    VI_MODE_THROUGH };
    VI.Connect( pins, VI_LOOPBACK, VI_MODE_LOCAL);
    for ( int mdx = 0; mdx < VIConnectModeSize; ++mdx )
        VI.Connect( pins, VI_TO_DUT, modes[ mdx ] );
    VI.ConnectMS( pins );
    ConnectStateM1D csv = VI.GetMSState( pins );
    CHECK(csv == (int)UTL_VOID_VALUE);
    VI.DisconnectMS( pins );
    VI.Gate( pins, VI_GATE_OFF_HIZ );

    VI_GATE_MODE gateModes[ VIGateModeSize ] = {    VI_GATE_NO_AUTO_OFF,
                                                    VI_GATE_AUTO_OFF,
                                                    VI_GATE_TRIGGERED};
    for ( int gdx = 0; gdx < VIGateModeSize; ++gdx )
        VI.SetGateMode( pins, gateModes[ gdx ] );
    VIGateModeM1D gmv = VI.GetGateMode( pins );
    CHECK(gmv == (int)UTL_VOID_VALUE);
    VI.SetGateTime( pins, 1.0);
    FloatM1D fv = VI.GetGateTime( pins );
    CHECK(fv == UTL_VOID_VALUE);

    VI_TRIGGER_TYPE trigTypes[VITrigTypeSize] = {    VI_TRIGGER_START,
                                                     VI_TRIGGER_STEP,
                                                     VI_TRIGGER_GATE };
    for ( int tdx = 0; tdx < VIMeasTrigTypeSize; ++tdx )
    {
        //VI.ConnectMeasureTrigger( pins, trigTypes[ tdx ], "syncRef1"); generate multiple exceptions depends on how EUT was activated
        VI.DisconnectMeasureTrigger(pins, trigTypes[ tdx ]);
        csv = VI.GetMeasureTriggerConnectState( pins, trigTypes[ tdx ] );
        CHECK(csv == (int)UTL_VOID_VALUE);
        StringS1D sv = VI.GetMeasureTriggerSyncRef( pins, trigTypes[ tdx ] );
        CHECK(sv == "");
    }
    for ( int tdx = 0; tdx < VITrigTypeSize; ++tdx )
    {
        //VI.ConnectSourceTrigger( pins, trigTypes[ tdx ], "syncRef1"); generate multiple exceptions depends on how EUT was activated
        VI.DisconnectSourceTrigger(pins, trigTypes[ tdx ]);
        csv = VI.GetSourceTriggerConnectState( pins, trigTypes[ tdx ] );
        CHECK(csv == (int)UTL_VOID_VALUE);
        StringS1D sv = VI.GetSourceTriggerSyncRef( pins, trigTypes[ tdx ] );
        CHECK(sv == "");
    }

// Clamps - none

// Force - none

// Measure
    FloatM1D utlVoidM1D( pins.GetNumPins());
    utlVoidM1D = UTL_VOID;
    FloatM2D utlVoidM2D( pins.GetNumPins() );
    utlVoidM2D = UTL_VOID;

    VI.MeasureVSamples( pins, utlVoidM2D, 1.0 );
    VI.MeasureVdiffAverage( pins, pins, utlVoidM1D, 1.0 );
    VI.MeasureVdiffSamples( pins, pins, utlVoidM2D, 1.0 );
    VI.MeasureISamples( pins, utlVoidM2D, 1.0 );

    enum { VIMeasTypeSize = 5 };

    VI_MEASURE_TYPE measTypes[ VIMeasTypeSize ] = { VI_MEASURE_RAIL_MAX,
                                                    VI_MEASURE_RAIL_MIN,
                                                    VI_MEASURE_MS_HS,
                                                    VI_MEASURE_MS_LS,
                                                    VI_MEASURE_VCHARGE };
    VI.StartMeasure( pins, VI_MEASURE_V, VI_MEASURE_SAMPLES );
    for ( int mdx = 0; mdx < VIMeasTypeSize; ++mdx )
        VI.StartMeasure( pins, measTypes[ mdx ], VI_MEASURE_AVERAGE );
    VI.StartMeasureDiff( pins, pins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 2.0, 4, 1.0 );
    VI.StartMeasureDiff( pins, pins, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, 2.0, 1, 10.0 );
    VI.GetMeasureRefPins(); // no error.
    VI.ReadMeasureSamples( pins, utlVoidM2D, 1.0 );

// Ripple
    enum { VIRipPathSize = 5, VIRipModeSize = 2 };
    VI_RIPPLE_CONNECT_PATH ripPath[ VIRipPathSize ] = { VI_RIPPLE_TO_DUT,
                                                        VI_RIPPLE_TO_DUT_DIFF,
                                                        VI_RIPPLE_TO_ABUS,
                                                        VI_RIPPLE_TO_ABUS_DIFF,
                                                        VI_RIPPLE_SOURCE };
    VI_RIPPLE_MODE ripMode[ VIRipModeSize ] = {    VI_RIPPLE_NONINVERTED, VI_RIPPLE_INVERTED };
    for( int pdx = 0; pdx < VIRipPathSize; pdx ++ )
        for( int mdx = 0; mdx < VIRipModeSize; mdx ++ )
        {
            VI.ConnectRipple( pins, ripPath[ pdx ], ripMode[ mdx ] );
            VIRippleConnectPathM1D rcpv = VI.GetRippleConnectPath( pins );
            CHECK(rcpv == (int)UTL_VOID_VALUE);
            VIRippleModeM1D rmv = VI.GetRippleMode( pins );
            CHECK(rmv == (int)UTL_VOID_VALUE);
            VI.DisconnectRipple( pins );
        }
    VI.SetRippleGain( pins, utlVoidM1D );
    fv = VI.GetRippleGain( pins );
    CHECK(fv == UTL_VOID_VALUE);

// Waveform???: Following sections generate no error as other ppmu driver. except those marked good
    enum { VIForceTypeSize = 2 };
    VI_FORCE_TYPE forceType[ VIForceTypeSize ] = { VI_FORCE_V, VI_FORCE_I };
    for( int fdx = 0; fdx < VIForceTypeSize; fdx ++ )
    {
        VI.DefineWaveform( "WaveForm", pins, forceType[ fdx ] ); // Following 4 generate no Exceptions??
        VI.DefineSineWaveform( "SineWaveform", pins, 1.3 V, 1.4 V, 1 kHz, 0.15, 16, forceType[ fdx ] );
        VI.DefineRampWaveform ( "RampWaveform", pins, 0 V, 3.4 V, 100, forceType[ fdx ] );
        VI.DefineTriangleWaveform ( "TriangleWaveform", pins, 0 V, 3.2 V, 100, forceType[ fdx ] );
    }
    VI.GetWaveformType( "WaveForm" );
    VI.GetWaveformForceType( "WaveForm" );
    VI.GetWaveformSamples( "WaveForm" );
    VI.SetWaveformSampleRate( "WaveForm", 10000.0);
    VI.GetWaveformSampleRate( "WaveForm", pins );
    VI.SetWaveformRange( "WaveForm", 0.01 );
    VI.GetWaveformRange( "WaveForm", pins ); //good
    VI.SetWaveformLoopCount( "WaveForm", 10 );
    VI.GetWaveformLoopCount( "WaveForm" );
    VI.GetSineWaveformAmplitude( "SineWaveform" );
    VI.GetSineWaveformOffset( "SineWaveform" );
    VI.GetSineWaveformPhase( "SineWaveform" );
    VI.GetSineWaveformFrequency( "SineWaveform" );
    VI.GetRampWaveformStartLevel( "RampWaveform" );
    VI.GetRampWaveformStopLevel( "RampWaveform" );
    VI.GetTriangleWaveformStartLevel( "TriangleWaveform" );
    VI.GetTriangleWaveformPeakLevel( "TriangleWaveform" );
    VI.LoadWaveform( "WaveForm", utlVoidM1D ); //good
    //VI.StartWaveform( "WaveForm", pins, 1, 15 ); //???
    VI.StopWaveform( pins );
    VI.SelectWaveform( "WaveForm", pins); //good
    VI.SelectWaveform( "WaveForm", pins, 1, 1);
    VI.PrepareWaveform(); //good
    PinM pin("pin10");
    VI.GetWaveformNames( pin );// End of above no error waveform section
    VI.DeleteWaveform( "WaveForm" );
    VI.DeleteAllWaveforms();

// Compensation
    enum { VICompTypeSize = 3 };
    VI_COMPENSATION_TYPE compType[ VICompTypeSize ] = {     VI_COMP_MIN_RISE_TIME,
                                                            VI_COMP_MIN_SETTLING_TIME,
                                                            VI_COMP_MIN_OVERSHOOT };
    for( int cdx = 0; cdx < VICompTypeSize; cdx ++ )
    {
        VI.SetBandwidthV( pins, compType[ cdx ], 0.1 );
        VICompensationTypeM1D ctv = VI.GetCompensationVType( pins );
        CHECK(ctv == (int)UTL_VOID_VALUE);
    }
    fv = VI.GetCompensationVCload( pins );
    CHECK(fv == UTL_VOID_VALUE);
    VI.SetBandwidth( pins, utlVoidM1D );
    fv = VI.GetBandwidth( pins );
    CHECK(fv == UTL_VOID_VALUE);
    VI.SetAmmeterCompensation( pins, true );
    VI.SetAmmeterCompensation( pins, false );
    BoolM1D bv = VI.GetAmmeterCompensationState( pins );
    CHECK(bv == (int)UTL_VOID_VALUE);
    VI.SetBandwidthFactors( pins, utlVoidM1D, utlVoidM1D, utlVoidM1D );
    VI.GetBandwidthFactors( pins, utlVoidM1D, utlVoidM1D, utlVoidM1D );
    CHECK(utlVoidM1D == UTL_VOID_VALUE);

// Miscellaneous
    VI.EnableAutomaticRails( pins );    // no error
    VI.SetSource( pins, VI_SOURCE_VIS );
    VI.SetSource( pins, VI_SOURCE_PAS );
    VISourceM1D srcv = VI.GetSource( pins );
    CHECK(srcv == (int)UTL_VOID_VALUE);
}

TEST( MiscellaneousGetML )
{
    printf ("\n--- MiscellaneousGetML ---\n\n");

    VI.Initialize ( HsioPin );
    VI.Initialize ( AllHsioPins );
    VI.Initialize ( THsioPins );

    FloatS1D minFloat, maxFloat;
    UnsignedS1D minUnsigned, maxUnsigned;
    UnsignedS1D minInt, maxInt;

    VI.SetDefaultBandwidth ( THsioPins );

    VI.SetTimeout ( 0.005 );
    FloatS timeOut = VI.GetTimeout();
    CHECK_CLOSE( 0.005, timeOut, 1.0e-6 );

    VI.SetTimeout ( 1.5 );
    timeOut = VI.GetTimeout();
    CHECK_CLOSE( 1.5, timeOut, 1.0e-6 );

    VI.Wait ( THsioPins );
    VI.WaitForCharge ( THsioPins );

    IntM1D alarms = VI.ReadAlarms ( THsioPins );
    CHECK_EQUAL( VI_ALARM_NONE, alarms );

    FloatM1D dutyCycle = VI.ReadDutyCycleCredit ( THsioPins );

    VI.SetRailsV ( THsioPins, 1.0, -1.0 );
    VI.SetRailsV ( THsioPins, 1.0, -1.0, VI_RAILS_POSITIVE );
    VI.SetRailsV ( THsioPins, 1.0, -1.0, VI_RAILS_NEGATIVE );
    VI.SetRailsV ( THsioPins, 1.0, -1.0, VI_RAILS_BALANCED );
    FloatM1D maxRails = VI.GetRailVmax ( THsioPins );
    FloatM1D minRails = VI.GetRailVmin ( THsioPins );

    VI.SetAccuracy ( THsioPins, VI_ACCURACY_HIGH );
    VI.SetAccuracy ( THsioPins, VI_ACCURACY_LOW );
    VIAccuracyM1D accuracy = VI.GetAccuracy( THsioPins );
    CHECK_EQUAL ( VI_ACCURACY_HIGH, accuracy );

    FloatS1D maxFConstraint;
    FloatS1D minFConstraint;
    IntS1D maxIConstraint;
    IntS1D minIConstraint;

    VI.GetConstraints( THsioPins, VI_CONSTR_VFORCE, maxFConstraint, minFConstraint );
    VI.GetConstraints( THsioPins, VI_CONSTR_IFORCE, maxFConstraint, minFConstraint );

    VI.GetConstraints( THsioPins, VI_CONSTR_VCLAMP_MAX, maxFConstraint, minFConstraint );
    VI.GetConstraints( THsioPins, VI_CONSTR_VCLAMP_MIN, maxFConstraint, minFConstraint );
    VI.GetConstraints( THsioPins, VI_CONSTR_ICLAMP_MAX, maxFConstraint, minFConstraint );
    VI.GetConstraints( THsioPins, VI_CONSTR_ICLAMP_MIN, maxFConstraint, minFConstraint );

    VI.GetConstraints( THsioPins, VI_CONSTR_VMEASURE, maxFConstraint, minFConstraint );
    VI.GetConstraints( THsioPins, VI_CONSTR_IMEASURE, maxFConstraint, minFConstraint );
    VI.GetConstraints( THsioPins, VI_CONSTR_MEASURE_SAMPLES, maxIConstraint, minIConstraint );
    VI.GetConstraints( THsioPins, VI_CONSTR_MEASURE_DELAY, maxFConstraint, minFConstraint );

    VI.GetConstraints( THsioPins, VI_CONSTR_RLOAD, maxFConstraint, minFConstraint );
#if 0 // ???? added to driver
    VI.GetConstraints( THsioPins, VI_CONSTR_GATE_TIME, maxFConstraint, minFConstraint );
    VI.GetConstraints( THsioPins, VI_CONSTR_RIPPLE_GAIN, maxFConstraint, minFConstraint );
    VI.GetConstraints( THsioPins, VI_CONSTR_CLOAD, maxFConstraint, minFConstraint );
    VI.GetConstraints( THsioPins, VI_CONSTR_COMP_T1, maxFConstraint, minFConstraint );
    VI.GetConstraints( THsioPins, VI_CONSTR_COMP_T2, maxFConstraint, minFConstraint );
    VI.GetConstraints( THsioPins, VI_CONSTR_COMP_GAIN, maxFConstraint, minFConstraint );

    VI.GetConstraints( THsioPins, VI_CONSTR_WAVEFORM_SAMPLE_RATE, maxFConstraint, minFConstraint );
    VI.GetConstraints( THsioPins, VI_CONSTR_WAVEFORM_LOOP_COUNT, maxIConstraint, minIConstraint );
    VI.GetConstraints( THsioPins, VI_CONSTR_WAVEFORM_SAMPLES, maxIConstraint, minIConstraint );
#endif

}


TEST( ConfigurationSetGetML )
{
    printf ("\n--- ConfigurationSetGetML ---\n\n");

    FloatM1D volts;
    FloatM1D amps;
    VIConfigModeM1D configMode;
    VIConfigModeM newConfig(VI_CONFIG_CONTINUOUS);

    // Default
    VI.SetConfigIndependent( AllHsioPins );

    VI.SetConfig( AllHsioPins, 5.0, 0.021, VI_CONFIG_CONTINUOUS ); //    PASSES
    volts = VI.GetConfigV ( AllHsioPins );
    amps = VI.GetConfigI ( AllHsioPins );
    configMode = VI.GetConfigMode( AllHsioPins );
    //CHECK_CLOSE( 5.0, volts, 1.0e-6 ); //SHN - docs say this should be ignored by ppmu
    //CHECK_CLOSE( 0.021, amps, 1.0e-6 );
    CHECK_CLOSE( MAX_V, volts, 1.0e-6 );
    CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
    CHECK( configMode == VI_CONFIG_CONTINUOUS );

    VI.SetConfig( AllHsioPins, FloatM(5.5), FloatM(0.023), newConfig ); //    PASSES
    volts = VI.GetConfigV ( AllHsioPins );
    amps = VI.GetConfigI ( AllHsioPins );
    configMode = VI.GetConfigMode( AllHsioPins );
    //CHECK_CLOSE( 5.5, volts, 1.0e-6 );
    //CHECK_CLOSE( 0.023, amps, 1.0e-6 );
    CHECK_CLOSE( MAX_V, volts, 1.0e-6 );
    CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
    CHECK( configMode == VI_CONFIG_CONTINUOUS );

    VI.SetConfig( THsioPins, 5.0, 0.021 ); //    PASSES
    volts = VI.GetConfigV ( THsioPins );
    amps = VI.GetConfigI ( THsioPins );
    configMode = VI.GetConfigMode( THsioPins );
    //CHECK_CLOSE( 5.0, volts, 1.0e-6 );
    //CHECK_CLOSE( 0.021, amps, 1.0e-6 );
    CHECK_CLOSE( MAX_V, volts, 1.0e-6 );
    CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
    CHECK( configMode == VI_CONFIG_CONTINUOUS );

    VI.SetConfig( AllHsioPins, 8.0, 0.019, VI_CONFIG_CONTINUOUS ); //    FAILS
    volts = VI.GetConfigV( AllHsioPins );
    amps = VI.GetConfigI( AllHsioPins );
    configMode = VI.GetConfigMode( AllHsioPins );
    //CHECK_CLOSE( 5.5, volts, 1.0e-6 );
    //CHECK_CLOSE( 0.023, amps, 1.0e-6 );
    CHECK_CLOSE( MAX_V, volts, 1.0e-6 );
    CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
    CHECK( configMode == VI_CONFIG_CONTINUOUS );

    //if (additionalNegativeTests) {
      VI.SetConfig( AllHsioPins, 6.0, 0.026 ); //    FAILS
      volts = VI.GetConfigV( AllHsioPins );
      amps = VI.GetConfigI( AllHsioPins );
      configMode = VI.GetConfigMode( AllHsioPins );
      //CHECK_CLOSE( 5.5, volts, 1.0e-6 );
      //CHECK_CLOSE( 0.023, amps, 1.0e-6 );
      CHECK_CLOSE( MAX_V, volts, 1.0e-6 );
      CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
      CHECK( configMode == VI_CONFIG_CONTINUOUS );
    //}
    VI.SetConfig( AllHsioPins, MAX_V, MAX_I, VI_CONFIG_PULSED ); //    PASSES but fails to change mode
    volts = VI.GetConfigV( AllHsioPins );
    amps = VI.GetConfigI( AllHsioPins );
    configMode = VI.GetConfigMode( AllHsioPins );
    CHECK_CLOSE( MAX_V, volts, 1.0e-6 );
    CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
    CHECK( configMode == VI_CONFIG_CONTINUOUS );

    VI.SetConfig( THsioPins, 6.25, 0.024 ); //    PASSES
    volts = VI.GetConfigV( THsioPins );
    amps = VI.GetConfigI( THsioPins );
    configMode = VI.GetConfigMode( THsioPins );
    //CHECK_CLOSE( 6.25, volts, 1.0e-6 );
    //CHECK_CLOSE( 0.024, amps, 1.0e-6 );
    CHECK_CLOSE( MAX_V, volts, 1.0e-6 );
    CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
    CHECK( configMode == VI_CONFIG_CONTINUOUS );

    VI.SetConfig( AllHsioPins, 6.23, 0.02444 ); //    PASSES
    volts = VI.GetConfigV( AllHsioPins );
    amps = VI.GetConfigI( AllHsioPins );
    configMode = VI.GetConfigMode( AllHsioPins );
    //CHECK_CLOSE( 6.23, volts, 1.0e-6 );
    //CHECK_CLOSE( 0.02444, amps, 1.0e-6 );
    CHECK( configMode == VI_CONFIG_CONTINUOUS );

    VI.SetConfig( AllHsioPins, 5.23, 0.01444 ); //    PASSES
    volts = VI.GetConfigV( AllHsioPins );
    amps = VI.GetConfigI( AllHsioPins );
    configMode = VI.GetConfigMode( AllHsioPins );
    //CHECK_CLOSE( 5.23, volts, 1.0e-6 );
    //CHECK_CLOSE( 0.01444, amps, 1.0e-6 );
    CHECK( configMode == VI_CONFIG_CONTINUOUS );

    VI.SetConfig( AllHsioPins, MAX_V, MAX_I ); //    PASSES
    volts = VI.GetConfigV( AllHsioPins );
    amps = VI.GetConfigI( AllHsioPins );
    configMode = VI.GetConfigMode( AllHsioPins );
    CHECK_CLOSE( MAX_V, volts, 1.0e-6 );
    CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
    CHECK( configMode == VI_CONFIG_CONTINUOUS );

}

// Analog pins are one-based
TEST(AnalogPinBase)
{
  int pinIdx(0);
  int adapterChanExpectHUT[2][2] = { {0, 7}, {0, 7} };
  int adapterChanExpectEUT[2][4] = { {0, 1, 0, 1}, {7, 6, 7, 6} };
  
  PinM pin("TxPin1P");
  IntM chans(pin.GetSlotChannel());
  if (isSim()) {
    CHECK_EQUAL(adapterChanExpectEUT[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpectEUT[pinIdx][1], chans[SITE_2]);
    CHECK_EQUAL(adapterChanExpectEUT[pinIdx][2], chans[SITE_3]);
    CHECK_EQUAL(adapterChanExpectEUT[pinIdx][3], chans[SITE_4]);
    //std::cout << "HSIO GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << ", " << chans[SITE_3] << ", " << chans[SITE_4] << std::endl;
  } else {
    CHECK_EQUAL(adapterChanExpectHUT[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpectHUT[pinIdx][1], chans[SITE_2]);
    //std::cout << "HSIO GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
  }

  PinML pins("TxPin1P+RxPin1P");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    if (isSim()) {
      CHECK_EQUAL(adapterChanExpectEUT[pinIdx][0], chans[SITE_1]);
      CHECK_EQUAL(adapterChanExpectEUT[pinIdx][1], chans[SITE_2]);
      CHECK_EQUAL(adapterChanExpectEUT[pinIdx][2], chans[SITE_3]);
      CHECK_EQUAL(adapterChanExpectEUT[pinIdx][3], chans[SITE_4]);
      //std::cout << "HSIO GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << ", " << chans[SITE_3] << ", " << chans[SITE_4] << std::endl;
    } else {
      CHECK_EQUAL(adapterChanExpectHUT[pinIdx][0], chans[SITE_1]);
      CHECK_EQUAL(adapterChanExpectHUT[pinIdx][1], chans[SITE_2]);
      //std::cout << "HSIO GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
    }
  }
}

TEST( ConnectDisconnectSetGetM )
{
    printf ("\n--- ConnectDisconnectSetGetM ---\n\n");

    // Connect Execute
    VI.Connect ( HsioPin, VI_TO_DUT, VI_MODE_LOCAL );

    // Connect Get
    VIConnectPathM path = VI.GetConnectPath ( HsioPin );
    VIConnectModeM hsMode = VI.GetConnectMode ( HsioPin );
    VIConnectModeM lsMode = VI.GetConnectDZMode ( HsioPin );

    CHECK(path == VI_TO_DUT);
    CHECK(hsMode == VI_MODE_LOCAL);
    CHECK(lsMode == VI_MODE_LOCAL);

    // Connect Execute
    VI.Connect ( THsioPins, VI_TO_DUT, VI_MODE_REMOTE );

    // Connect Get
    path = VI.GetConnectPath ( HsioPin );
    hsMode = VI.GetConnectMode ( HsioPin );
    lsMode = VI.GetConnectDZMode ( HsioPin );
    CHECK(path == VI_TO_DUT);
    CHECK(hsMode != VI_MODE_REMOTE);
    CHECK(lsMode != VI_MODE_REMOTE);

    // Connect Execute
    VI.Connect ( HsioPin, VI_TO_DUT, VI_MODE_LOCAL );

    // Connect Get
    path = VI.GetConnectPath ( HsioPin );
    hsMode = VI.GetConnectMode ( HsioPin );
    lsMode = VI.GetConnectDZMode ( HsioPin );
    CHECK(path == VI_TO_DUT);
    CHECK(hsMode == VI_MODE_LOCAL);
    CHECK(lsMode == VI_MODE_LOCAL);

    //if (additionalNegativeTests) {
      // Connect Execute
      //VI.Connect ( HsioPin, VI_TO_DUT, VI_MODE_REMOTE_HIZ );
      //VI.ConnectDZ ( HsioPin, VI_MODE_REMOTE );

      // Connect Get
      path = VI.GetConnectPath ( HsioPin );
      hsMode = VI.GetConnectMode ( HsioPin );
      lsMode = VI.GetConnectDZMode ( HsioPin );
      CHECK(path == VI_TO_DUT);
      CHECK(hsMode == VI_MODE_LOCAL);
      CHECK(lsMode == VI_MODE_LOCAL);
    //}
    // Connect Execute
    VI.Connect ( HsioPin, VI_TO_DUT, VI_MODE_LOCAL );
    VI.ConnectDZ ( HsioPin, VI_MODE_REMOTE );

    // Connect Get
    path = VI.GetConnectPath ( HsioPin );
    hsMode = VI.GetConnectMode ( HsioPin );
    lsMode = VI.GetConnectDZMode ( HsioPin );
    CHECK(path == VI_TO_DUT);
    CHECK(hsMode == VI_MODE_LOCAL);
    CHECK(lsMode != VI_MODE_REMOTE);

    // Connect Execute
    VI.Connect ( HsioPin, VI_TO_DUT, VI_MODE_REMOTE );
    VI.ConnectDZ ( HsioPin, VI_MODE_LOCAL );

    // Connect Get
    path = VI.GetConnectPath ( HsioPin );
    hsMode = VI.GetConnectMode ( HsioPin );
    lsMode = VI.GetConnectDZMode ( HsioPin );
    CHECK(path == VI_TO_DUT);
    CHECK(hsMode != VI_MODE_REMOTE);
    CHECK(lsMode == VI_MODE_LOCAL);

    // Connect Execute
    VI.Connect ( HsioPin, VI_TO_DUT, VI_MODE_VM );

    //if (additionalNegativeTests) {
    //  VI.ConnectDZ ( HsioPin, VI_MODE_THROUGH );
    //}
    // Connect Get
    path = VI.GetConnectPath ( HsioPin );
    hsMode = VI.GetConnectMode ( HsioPin );
    lsMode = VI.GetConnectDZMode ( HsioPin );
    CHECK(path == VI_TO_DUT);
    CHECK(hsMode == VI_MODE_VM);
    //if (hsModeCanBeDifferentThanLSMode) {
    CHECK(lsMode == VI_MODE_LOCAL);
    //}
    // Connect Execute
    VI.Connect ( HsioPin, VI_TO_DUT, VI_MODE_REMOTE );

    // Connect Get
    path = VI.GetConnectPath ( HsioPin );
    hsMode = VI.GetConnectMode ( HsioPin );
    lsMode = VI.GetConnectDZMode ( HsioPin );
    CHECK(path == VI_TO_DUT); //    last valid connect statement
    CHECK(hsMode == VI_MODE_LOCAL);
    CHECK(lsMode == VI_MODE_LOCAL);

    // Disconnect
    VI.Disconnect ( HsioPin );
    path = VI.GetConnectPath ( HsioPin );
    hsMode = VI.GetConnectMode ( HsioPin );
    lsMode = VI.GetConnectDZMode ( HsioPin );
    CHECK(path == VI_DISCONNECTED);
    CHECK(hsMode == VI_MODE_LOCAL);
    CHECK(lsMode == VI_MODE_LOCAL);
}



TEST( ConnectDisconnectSetGetML )
{

    // Legal and illegal analog bus connections, et al.
    printf ("\n--- ConnectDisconnectSetGetML ---\n\n");

    // Connect Execute
    VI.Connect ( THsioPins, VI_TO_DUT, VI_MODE_LOCAL );

    // Connect Get
    VIConnectPathM1D path = VI.GetConnectPath ( THsioPins );
    VIConnectModeM1D hsMode = VI.GetConnectMode ( THsioPins );
    VIConnectModeM1D lsMode = VI.GetConnectDZMode ( THsioPins );
    CHECK_EQUAL( VI_TO_DUT, path );
    CHECK(hsMode == VI_MODE_LOCAL);
    CHECK(lsMode == VI_MODE_LOCAL);

    // Connect Execute
    VI.Connect ( THsioPins, VI_TO_DUT, VI_MODE_REMOTE );

    // Connect Get
    path = VI.GetConnectPath ( THsioPins );
    hsMode = VI.GetConnectMode ( THsioPins );
    lsMode = VI.GetConnectDZMode ( THsioPins );
    CHECK_EQUAL( VI_TO_DUT, path );
    CHECK(hsMode != VI_MODE_REMOTE);
    CHECK(lsMode != VI_MODE_REMOTE);

    // Connect Execute
    VI.Connect ( THsioPins, VI_TO_DUT, VI_MODE_REMOTE );
    VI.ConnectDZ ( THsioPins, VI_MODE_REMOTE );

    // Connect Get
    path = VI.GetConnectPath ( THsioPins );
    hsMode = VI.GetConnectMode ( THsioPins );
    lsMode = VI.GetConnectDZMode ( THsioPins );
    CHECK_EQUAL( VI_TO_DUT, path );
    CHECK(hsMode != VI_MODE_REMOTE);
    CHECK(lsMode != VI_MODE_REMOTE);

    // Connect Execute
    VI.Connect ( THsioPins, VI_TO_DUT, VI_MODE_REMOTE );
    VI.ConnectDZ ( THsioPins, VI_MODE_LOCAL );

    // Connect Get
    path = VI.GetConnectPath ( THsioPins );
    hsMode = VI.GetConnectMode ( THsioPins );
    lsMode = VI.GetConnectDZMode ( THsioPins );
    CHECK(path == VI_TO_DUT);
    CHECK(hsMode != VI_MODE_REMOTE);
    CHECK(lsMode == VI_MODE_LOCAL);

    // Connect Execute
    VI.Connect ( THsioPins, VI_TO_DUT, VI_MODE_LOCAL );
    VI.ConnectDZ ( THsioPins, VI_MODE_REMOTE );

    // Connect Get
    path = VI.GetConnectPath ( THsioPins );
    hsMode = VI.GetConnectMode ( THsioPins );
    lsMode = VI.GetConnectDZMode ( THsioPins );
    CHECK(path == VI_TO_DUT);
    CHECK(hsMode == VI_MODE_LOCAL);
    CHECK(lsMode != VI_MODE_REMOTE);

    // Connect Execute
    VI.Connect ( THsioPins, VI_TO_DUT, VI_MODE_REMOTE );

    // Connect Get
    path = VI.GetConnectPath ( THsioPins );
    hsMode = VI.GetConnectMode ( THsioPins );
    lsMode = VI.GetConnectDZMode ( THsioPins );
    CHECK(path == VI_TO_DUT); //    last valid connect statement
    CHECK(hsMode != VI_MODE_REMOTE);
    CHECK(lsMode != VI_MODE_REMOTE);

    // Connect Execute
    VI.Connect ( THsioPins, VI_TO_DUT, VI_MODE_LOCAL );

    // Connect Get
    path = VI.GetConnectPath ( THsioPins );
    hsMode = VI.GetConnectMode ( THsioPins );
    lsMode = VI.GetConnectDZMode ( THsioPins );
    CHECK(path == VI_TO_DUT);
    CHECK(hsMode == VI_MODE_LOCAL);
    CHECK(lsMode == VI_MODE_LOCAL);


    VI.Disconnect ( THsioPins );
    path = VI.GetConnectPath ( THsioPins );
    hsMode = VI.GetConnectMode ( THsioPins );
    lsMode = VI.GetConnectDZMode ( THsioPins );
    CHECK(path == VI_DISCONNECTED);
    //if (dontUseVImodeVMforDisconnect) {
      CHECK(hsMode == VI_MODE_LOCAL);
      CHECK(lsMode == VI_MODE_LOCAL);
    //}
    VI.Disconnect ( THsioPins );
    path = VI.GetConnectPath ( THsioPins );
    hsMode = VI.GetConnectMode ( THsioPins );
    lsMode = VI.GetConnectDZMode ( THsioPins );
    CHECK(path == VI_DISCONNECTED);
    //if (dontUseVImodeVMforDisconnect) {
      CHECK(hsMode == VI_MODE_LOCAL);
      CHECK(lsMode == VI_MODE_LOCAL);
    //}
    // Disconnect Execute
    VI.Disconnect ( THsioPins );
    path = VI.GetConnectPath ( THsioPins );
    hsMode = VI.GetConnectMode ( THsioPins );
    lsMode = VI.GetConnectDZMode ( THsioPins );
    CHECK(path == VI_DISCONNECTED);
    CHECK(hsMode == VI_MODE_LOCAL);
    CHECK(lsMode == VI_MODE_LOCAL);
    // Disconnect Execute
    VI.Disconnect ( THsioPins );
    path = VI.GetConnectPath ( THsioPins );
    hsMode = VI.GetConnectMode ( THsioPins );
    lsMode = VI.GetConnectDZMode ( THsioPins );
    CHECK(path == VI_DISCONNECTED);
    CHECK(hsMode == VI_MODE_LOCAL);
    CHECK(lsMode == VI_MODE_LOCAL);

    ConnectStateM1D state;
    VISwitchModeM1D mode;

    VI.SetSwitchMode( THsioPins, VI_SWITCH_HOT );
    mode = VI.GetSwitchMode( THsioPins );
    CHECK(mode == VI_SWITCH_HOT);

    VI.SetSwitchMode( THsioPins, VI_SWITCH_AUTO );
    mode = VI.GetSwitchMode( THsioPins );
    CHECK(mode == VI_SWITCH_HOT);

    VIGateStateM1D gate;

    VI.Gate( THsioPins, VI_GATE_ON );
    gate = VI.GetGateState( THsioPins );
    CHECK(gate == VI_GATE_ON);

}


TEST( ClampsSetGetML )
{

    // Initialize all the pin groups this test will use, so checkreg will be predictable
    VI.Initialize ( HsioPin );
    VI.Initialize ( AllHsioPins );
    VI.Initialize ( THsioPins );

    printf ("\n--- ClampsSetGetML ---\n\n");

    FloatM1D maxVal;
    FloatM1D minVal;

    BoolM1D result2( 2 );
    BoolM1D result4( 4 );

    int nsites = ActiveSites.GetNumSites();

    maxVal = VI.GetClampVmax ( AllHsioPins );
    minVal = VI.GetClampVmin ( AllHsioPins );
    CHECK_CLOSE( 4.0, maxVal, 1.0e-6 );
    CHECK_CLOSE( -1.5, minVal, 1.0e-6 );

    result2 = VI.SetClampsV ( AllHsioPins, 1.15, -0.05 ); //    PASSED
    maxVal = VI.GetClampVmax ( AllHsioPins );
    minVal = VI.GetClampVmin ( AllHsioPins );
    CHECK( result2 == UTL_VOID );
    CHECK_CLOSE( 1.15, maxVal, 1.0e-6 );
    CHECK_CLOSE( -0.05, minVal, 1.0e-6 );

    result4 = VI.SetClampsV ( THsioPins, 1.0, -0.4); //    PASSED
    maxVal = VI.GetClampVmax ( THsioPins );
    minVal = VI.GetClampVmin ( THsioPins );
    CHECK( result4 == UTL_VOID );
    CHECK_CLOSE( 1.0, maxVal, 1.0e-6 );
    CHECK_CLOSE( -0.4, minVal, 1.0e-6 );

    result4 = VI.SetClampsV ( THsioPins, FloatM(UTL_VOID), FloatM(UTL_VOID) ); //    PASSED
    maxVal = VI.GetClampVmax ( THsioPins );
    minVal = VI.GetClampVmin ( THsioPins );
    CHECK_CLOSE( 4.0, maxVal, 1.0e-6 );
    CHECK_CLOSE( -1.5, minVal, 1.0e-6 );

    result4 = VI.SetClampsI ( THsioPins, 0.02); //    PASSED
    maxVal = VI.GetClampImax ( THsioPins );
    minVal = VI.GetClampImin ( THsioPins );
    CHECK( result4 == UTL_VOID );
    CHECK_CLOSE( MAX_CLAMP_I, maxVal, 1.0e-6 );
    CHECK_CLOSE( MIN_CLAMP_I, minVal, 1.0e-6 );

    result4 = VI.SetClampsI ( THsioPins, FloatM(UTL_VOID), FloatM(UTL_VOID)); //    PASSED
    maxVal = VI.GetClampImax ( THsioPins );
    minVal = VI.GetClampImin ( THsioPins );
    CHECK( result4 == UTL_VOID );
    CHECK_CLOSE( MAX_CLAMP_I, maxVal, 1.0e-6 );
    CHECK_CLOSE( MIN_CLAMP_I, minVal, 1.0e-6 );


}


TEST( ForceVForceIML )
{
	if ( !isSim()) return;

    printf ("\n--- ForceVForceIML ---\n\n");

    FloatM1D setVal;
    FloatM1D rngVal;

    FloatM1D maxVal;
    FloatM1D minVal;

    BoolM1D result2( 2 );
    BoolM1D result4( 4 );

    int nsites = ActiveSites.GetNumSites();

    VIForceTypeM1D forceType;
    VI.Initialize( THsioPins );

    // Force Execute
    //
    result4 = VI.Force ( THsioPins, VI_FORCE_V, 0.0, MAX_V, MAX_I, MIN_I ); //    nominal initial values

    forceType = VI.GetForceType( THsioPins );
    setVal = VI.GetForceV( THsioPins );
    rngVal = VI.GetForceVRange( THsioPins );
    //CHECK( result4 == true );
    CHECK( forceType == VI_FORCE_V );
    CHECK_CLOSE( 0.0, setVal, 1.0e-6 );
    CHECK_CLOSE( MAX_V, rngVal, 1.0e-6 );

    maxVal = VI.GetClampImax ( THsioPins );
    minVal = VI.GetClampImin ( THsioPins );
    CHECK_CLOSE( MAX_CLAMP_I, maxVal, 1.0e-6 );
    CHECK_CLOSE( MIN_CLAMP_I, minVal, 1.0e-6 );

    // Force Execute
    //
    result2 = VI.Force ( AllHsioPins, VI_FORCE_V, 0.0, MAX_V, 0.015 ); //    PASSES
    forceType = VI.GetForceType( AllHsioPins );
    setVal = VI.GetForceV( AllHsioPins );
    rngVal = VI.GetForceVRange( AllHsioPins );
    maxVal = VI.GetClampImax ( AllHsioPins );
    minVal = VI.GetClampImin ( AllHsioPins );
    //CHECK( result2 == true );
    CHECK( forceType == VI_FORCE_V );
    CHECK_CLOSE( 0.0, setVal, 1.0e-6 );
    CHECK_CLOSE( MAX_V, rngVal, 1.0e-6 );
    CHECK_CLOSE( MAX_CLAMP_I, maxVal, 1.0e-6 );
    CHECK_CLOSE( MIN_CLAMP_I, minVal, 1.0e-6 );


    result2 = VI.Force ( AllHsioPins, VI_FORCE_V, 0.0, MAX_V, FloatM(UTL_VOID), FloatM(UTL_VOID) ); //    PASSES
    forceType = VI.GetForceType( AllHsioPins );
    setVal = VI.GetForceV( AllHsioPins );
    rngVal = VI.GetForceVRange( AllHsioPins );
    maxVal = VI.GetClampImax ( AllHsioPins );
    minVal = VI.GetClampImin ( AllHsioPins );
    //CHECK( result2 == true );
    CHECK( forceType == VI_FORCE_V );
    CHECK_CLOSE( 0.0, setVal, 1.0e-6 );
    CHECK_CLOSE( MAX_V, rngVal, 1.0e-6 );
    CHECK_CLOSE( MAX_CLAMP_I, maxVal, 1.0e-6 );
    CHECK_CLOSE( MIN_CLAMP_I, minVal, 1.0e-6 );

    // ForceI Execute
    //
    result2 = VI.Force ( AllHsioPins, VI_FORCE_I, -0.031, MAX_I, 1.0 ); //    PASSES
    forceType = VI.GetForceType( AllHsioPins );
    setVal = VI.GetForceI( AllHsioPins );
    rngVal = VI.GetForceIRange( AllHsioPins );
    maxVal = VI.GetClampVmax ( AllHsioPins );
    minVal = VI.GetClampVmin ( AllHsioPins );
    //CHECK( result2 == true );
    CHECK( forceType == VI_FORCE_I );
    //CHECK_CLOSE( -0.003, setVal, 1.0e-6 );
    CHECK_CLOSE( 0.032, rngVal, 1.0e-6 );
    CHECK_CLOSE( 1.0, maxVal, 1.0e-6 );
    CHECK_CLOSE( -1.0, minVal, 1.0e-6 );

    // ForceI Execute
    //
    result4 = VI.Force ( THsioPins, VI_FORCE_I, 0.0, MAX_I, MAX_V, MIN_V ); //    nominal initial values
    forceType = VI.GetForceType( THsioPins );
    setVal = VI.GetForceI( THsioPins );
    rngVal = VI.GetForceIRange( THsioPins );
    maxVal = VI.GetClampVmax ( THsioPins );
    minVal = VI.GetClampVmin ( THsioPins );
    CHECK( result4 == UTL_VOID );
    CHECK( forceType == VI_FORCE_I );
    CHECK_CLOSE( 0.000, setVal, 1.0e-6 );
    CHECK_CLOSE( MAX_I, rngVal, 1.0e-6 );
    CHECK_CLOSE( MAX_V, maxVal, 1.0e-6 );
    CHECK_CLOSE( MIN_V, minVal, 1.0e-6 );

    // ForceV Execute
    //
    VI.ForceV ( THsioPins, 2.0 ); //    PASSES
    forceType = VI.GetForceType( THsioPins );
    setVal = VI.GetForceV( THsioPins );
    rngVal = VI.GetForceVRange( THsioPins );
    CHECK( forceType == VI_FORCE_V );
    CHECK_CLOSE( 2.0, setVal, 1.0e-6 );
    CHECK_CLOSE( MAX_V, rngVal, 1.0e-6 );

    VI.ForceV ( THsioPins, 2.0, 3.0 ); //    PASSES
    forceType = VI.GetForceType( THsioPins );
    setVal = VI.GetForceV( THsioPins );
    rngVal = VI.GetForceVRange( THsioPins );
    CHECK( forceType == VI_FORCE_V );
    CHECK_CLOSE( 2.0, setVal, 1.0e-6 );
    CHECK_CLOSE( 3.0, rngVal, 1.0e-6 );



    // ForceI Execute
    //
    VI.ForceI ( THsioPins, 0.02 ); //    PASSES
    forceType = VI.GetForceType( THsioPins );
    setVal = VI.GetForceI( THsioPins );
    rngVal = VI.GetForceIRange( THsioPins );
    CHECK( forceType == VI_FORCE_I );
    CHECK_CLOSE( 0.020, setVal, 1.0e-6 );
    CHECK_CLOSE( MAX_I, rngVal, 1.0e-6 );

    // ForceI Execute
    //
    VI.ForceI ( AllHsioPins, -0.002, 0.021 ); //    PASSES
    forceType = VI.GetForceType( AllHsioPins );
    setVal = VI.GetForceI( AllHsioPins );
    rngVal = VI.GetForceIRange( AllHsioPins );
    CHECK( forceType == VI_FORCE_I );
    CHECK_CLOSE( -0.002, setVal, 1.0e-6 );
    CHECK_CLOSE( 0.021, rngVal, 1.0e-6 );

    // ForceI Execute
    //
    VI.ForceI ( AllHsioPins, -0.01, 0.02499 ); //    PASSES
    forceType = VI.GetForceType( AllHsioPins );
    setVal = VI.GetForceI( AllHsioPins );
    rngVal = VI.GetForceIRange( AllHsioPins );
    CHECK( forceType == VI_FORCE_I );
    CHECK_CLOSE( -0.01000, setVal, 1.0e-6 );
    CHECK_CLOSE( 0.02499, rngVal, 1.0e-6 );

    // ForceI Execute
    //
    VI.ForceI ( THsioPins, -0.02, 0.023 ); //    PASSES
    forceType = VI.GetForceType( THsioPins );
    setVal = VI.GetForceI( THsioPins );
    rngVal = VI.GetForceIRange( THsioPins );
    CHECK( forceType == VI_FORCE_I );
    CHECK_CLOSE( -0.020, setVal, 1.0e-6 );
    CHECK_CLOSE( 0.023, rngVal, 1.0e-6 );

    // ForceI Execute
    //
    VI.ForceI ( THsioPins, 0.015, 0.021 ); //    PASSES
    forceType = VI.GetForceType( THsioPins );
    setVal = VI.GetForceI( THsioPins );
    rngVal = VI.GetForceIRange( THsioPins );
    CHECK( forceType == VI_FORCE_I );
    CHECK_CLOSE( 0.015, setVal, 1.0e-6 );
    CHECK_CLOSE( 0.021, rngVal, 1.0e-6 );

    // ForceI Execute
    //
    VI.ForceI ( THsioPins, 0.02, MAX_I ); //    PASSES
    forceType = VI.GetForceType( THsioPins );
    setVal = VI.GetForceI( THsioPins );
    rngVal = VI.GetForceIRange( THsioPins );
    CHECK( forceType == VI_FORCE_I );
    CHECK_CLOSE( 0.02, setVal, 1.0e-6 );
    CHECK_CLOSE( MAX_I, rngVal, 1.0e-6 );

    // ForceI Execute with disabled clamps
    //
    result4 = VI.Force ( THsioPins, VI_FORCE_I, 0.025, MAX_I, FloatM(UTL_VOID), FloatM(UTL_VOID) ); //    PASSES
    forceType = VI.GetForceType( THsioPins );
    setVal = VI.GetForceI( THsioPins );
    rngVal = VI.GetForceIRange( THsioPins );
    maxVal = VI.GetClampVmax ( THsioPins );
    minVal = VI.GetClampVmin ( THsioPins );
    CHECK( result4 == UTL_VOID );
    CHECK( forceType == VI_FORCE_I );
    CHECK_CLOSE( 0.025, setVal, 1.0e-6 );
    CHECK_CLOSE( MAX_I, rngVal, 1.0e-6 );
    CHECK_CLOSE( MAX_CLAMP_V, maxVal, 1.0e-6 );
    CHECK_CLOSE( MIN_CLAMP_V, minVal, 1.0e-6 );

    // Force Execute
    //
    result4 = VI.Force ( THsioPins, VI_FORCE_V, 1.5, MAX_V, 0.02 ); //    PASSES
    forceType = VI.GetForceType( THsioPins );
    setVal = VI.GetForceV( THsioPins );
    rngVal = VI.GetForceVRange( THsioPins );
    maxVal = VI.GetClampImax ( THsioPins );
    minVal = VI.GetClampImin ( THsioPins );
    CHECK( result4 == UTL_VOID );
    CHECK( forceType == VI_FORCE_V );
    CHECK_CLOSE( 1.5, setVal, 1.0e-6 );
    CHECK_CLOSE( MAX_V, rngVal, 1.0e-6 );
    CHECK_CLOSE( MIN_CLAMP_I, minVal, 1.0e-6 );

    int const forceControlLen(6);
    VIForceControlS forceControls[forceControlLen] = {
      VI_FORCE_APPLY,
      VI_FORCE_CONNECT,
      VI_FORCE_ENABLE,
      VI_FORCE_REMOVE,
      VI_FORCE_DISABLE,
      UTL_VOID};

	for (int kdx = 0; kdx < forceControlLen; ++kdx) {
	  // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
	  VI.Force(
		THsioPins,
		VI_FORCE_V,
		MAX_V,
		MAX_V, // voltage force range
		MAX_I, // current measure range
		MAX_CLAMP_I,
		MIN_CLAMP_I,
		forceControls[kdx]);
	  CHECK_EQUAL(MAX_V, VI.GetForceV(THsioPins));
	  CHECK_EQUAL(MAX_V, VI.GetForceVRange(THsioPins));
	  CHECK_EQUAL(MAX_CLAMP_I, VI.GetClampImax(THsioPins));
	  CHECK_EQUAL(MIN_CLAMP_I, VI.GetClampImin(THsioPins));
	}

    VI.Connect ( THsioPins, VI_TO_DUT, VI_MODE_LOCAL );
}



TEST( MeasureML )
{
	if ( !isSim()) return;

    printf ("\n--- MeasureML ---\n\n");

    FloatM1D value;
    FloatM1D volts;
    FloatM1D amps;
    FloatM1D delay;
    UnsignedM1D samples;
    MeasureMethodS measMethod;

    VIFilterTypeM1D filterType;
    FloatM1D filterFreq;

    int nsites = ActiveSites.GetNumSites();

    VI.InitializeMeasure( THsioPins );
    VI.ClearMeasurements( THsioPins );

    VI.SetInvalidMeasureValue( THsioPins, -99999.99 );
    value = VI.GetInvalidMeasureValue( THsioPins );
    CHECK_CLOSE( -99999.99, value, 1.0e-6 );

    VI.SetInvalidMeasureValue( THsioPins, 99999.99 );
    value = VI.GetInvalidMeasureValue( THsioPins );
    CHECK_CLOSE( 99999.99, value, 1.0e-6 );

    VI.SetInvalidMeasureValue( THsioPins, -19999999.99 );
    value = VI.GetInvalidMeasureValue( THsioPins );
    CHECK_CLOSE( -19999999.99, value, 1.0e-6 );

    VI.SetMeasureFilter( THsioPins, VI_FILTER_BYPASS, 0.0 );
    filterType = VI.GetMeasureFilterType( THsioPins );
    filterFreq = VI.GetMeasureFilterFrequency( THsioPins );
    CHECK( filterType == VI_FILTER_BYPASS );
    CHECK_CLOSE( 0.0, filterFreq, 1.0e-6 );

    VI.SetMeasureFilter( THsioPins, VI_FILTER_LOW_PASS, 10.0 );
    filterType = VI.GetMeasureFilterType( THsioPins );
    filterFreq = VI.GetMeasureFilterFrequency( THsioPins );
    CHECK( filterType == VI_FILTER_BYPASS );
    CHECK_CLOSE( 0.0, filterFreq, 1.0e-6 );

    VI.SetMeasureMethod( MEASURE_PARALLEL );
    measMethod = VI.GetMeasureMethod();
    CHECK( measMethod == MEASURE_PARALLEL );

    VI.SetMeasureMethod( MEASURE_SERIAL );
    measMethod = VI.GetMeasureMethod();
    CHECK( measMethod == MEASURE_SERIAL );

    VI.SetMeasureVRange( THsioPins, MAX_V );
    volts = VI.GetMeasureVRange( THsioPins );
    CHECK_CLOSE( MAX_V, volts, 1.0e-6 );

    VI.SetMeasureIRange( THsioPins, MAX_I );
    amps = VI.GetMeasureIRange( THsioPins );
    CHECK_CLOSE( MAX_I, amps, 1.0e-6 );

    volts = VI.GetMeasureVRange( THsioPins );

    CHECK_CLOSE( MAX_V, volts, 1.0e-6 );

    amps = VI.GetMeasureIRange( THsioPins );
    CHECK_CLOSE( MAX_I, amps, 1.0e-6 );

    VI.SetMeasureIRange( THsioPins, MAX_I );
    amps = VI.GetMeasureIRange( THsioPins ); // Read MeasureRange return Hardware setting. Need confirmation
    CHECK_CLOSE( MAX_I, amps, 1.0e-6 );

	VI.SetMeasureSamples( THsioPins, 1024 );
	samples = VI.GetMeasureSamples( THsioPins );
	CHECK_EQUAL( 1024, samples );

	VI.SetMeasureSamples( THsioPins, 256000 );
	samples = VI.GetMeasureSamples( THsioPins );
	CHECK_EQUAL( 256000, samples );

	VI.SetMeasureSamples( THsioPins, 1024000 );
	samples = VI.GetMeasureSamples( THsioPins );
	CHECK_EQUAL( 1024000, samples );

    VI.SetMeasureSamples( THsioPins, 1);
    samples = VI.GetMeasureSamples( THsioPins );
    CHECK_EQUAL( 1, samples );

    // VI.SetSamplesAverageCount(THsioPins,10); No other digital driver implemented this one
    //VI.SetMeasureDelay( THsioPins, 1.0e-5 );
    //delay = VI.GetMeasureDelay( THsioPins );
    //CHECK_CLOSE( 1.0e-5, delay, 1.0e-9 );

    //VI.SetMeasureDelay( THsioPins, 2.5e-3 );
    //delay = VI.GetMeasureDelay( THsioPins );
    //CHECK_CLOSE( 2.5e-3, delay, 1.0e-9 );

    FloatM1D mySet( 8, 1.5 );
    FloatM2D vdiff;
    FloatM2D cdiff;

    VI.MeasureVAverage( THsioPins, volts, mySet );
    CHECK_CLOSE( 1.5, volts, V_EPSILON );

    mySet = -0.0023;

    VI.MeasureIAverage( THsioPins, amps, mySet );
    CHECK_CLOSE( -0.0023, amps, I_EPSILON );

#if 0
    //????? need driver implementation
    VI.MeasureVdiffAverage( THsioPins, THsioPins, vdiff, 2.6 );
    CHECK_CLOSE( 2.6, vdiff, 1.0e-6 );

    VI.MeasureVSamples( THsioPins, vdiff, 2.4 );
    CHECK_CLOSE( 2.4, vdiff, 1.0e-6 );

    VI.MeasureVdiffSamples( THsioPins, THsioPins, vdiff, 2.5 );
    CHECK_CLOSE( 2.5, vdiff, 1.0e-6 );

    VI.MeasureISamples( THsioPins, cdiff, UTL_VOID );
    CHECK_CLOSE( -0.0023, cdiff, 1.0e-6 );
#endif

    VI.StartMeasure( THsioPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 1.5, 128, 0.0 );
    VIMeasureTypeM1D measType = VI.GetMeasureType( THsioPins );
    VIMeasureModeM1D measMode = VI.GetMeasureMode( THsioPins );
    volts = VI.GetMeasureVRange( THsioPins );
    amps = VI.GetMeasureIRange( THsioPins );
    samples = VI.GetMeasureSamples( THsioPins );
    delay = VI.GetMeasureDelay( THsioPins );
    CHECK_EQUAL( VI_MEASURE_V, measType );
    CHECK_EQUAL( VI_MEASURE_AVERAGE, measMode );
    CHECK_CLOSE( 1.5, volts, 1.0e-6 );
    CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
    CHECK_EQUAL( 128, samples );
    //CHECK_CLOSE( 1.0, delay, 1.0e-9 );

    VI.StartMeasure( THsioPins, VI_MEASURE_V, VI_MEASURE_AVERAGE );
    measType = VI.GetMeasureType( THsioPins );
    measMode = VI.GetMeasureMode( THsioPins );
    volts = VI.GetMeasureVRange( THsioPins );
    amps = VI.GetMeasureIRange( THsioPins );
    samples = VI.GetMeasureSamples( THsioPins );
    delay = VI.GetMeasureDelay( THsioPins );
    CHECK_EQUAL( VI_MEASURE_V, measType );
    CHECK_EQUAL( VI_MEASURE_AVERAGE, measMode );
    CHECK_CLOSE( 1.5, volts, 1.0e-6 );
    CHECK_CLOSE( MAX_I, amps, 1.0e-6 );
    CHECK_EQUAL( 128, samples );
    //CHECK_CLOSE( 0.0, delay, 1.0e-9 );

    VI.StartMeasure( THsioPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 0.020, 64, 0.25 );
    measType = VI.GetMeasureType( THsioPins );
    measMode = VI.GetMeasureMode( THsioPins );

    //cout << measMode << endl;
    volts = VI.GetMeasureVRange( THsioPins );
    amps = VI.GetMeasureIRange( THsioPins );
    samples = VI.GetMeasureSamples( THsioPins );
    delay = VI.GetMeasureDelay( THsioPins );
    CHECK_EQUAL( VI_MEASURE_I, measType );
    CHECK_EQUAL( VI_MEASURE_AVERAGE, measMode );
    CHECK_CLOSE( 1.5, volts, 1.0e-6 );
    CHECK_CLOSE( 0.020, amps, 1.0e-6 );
    CHECK_EQUAL( 64, samples );
    //CHECK_CLOSE( 0.25, delay, 1.0e-9 );

    VI.StartMeasure( THsioPins, VI_MEASURE_V, VI_MEASURE_AVERAGE );
    measType = VI.GetMeasureType( THsioPins );
    measMode = VI.GetMeasureMode( THsioPins );
    volts = VI.GetMeasureVRange( THsioPins );
    amps = VI.GetMeasureIRange( THsioPins );
    samples = VI.GetMeasureSamples( THsioPins );
    delay = VI.GetMeasureDelay( THsioPins );
    CHECK_EQUAL( VI_MEASURE_V, measType );
    CHECK_EQUAL( VI_MEASURE_AVERAGE, measMode );
    CHECK_CLOSE( 1.5, volts, 1.0e-6 );
    CHECK_CLOSE( 0.020, amps, 1.0e-6 );
    CHECK_EQUAL( 64, samples );
    //CHECK_CLOSE( 0.25, delay, 1.0e-9 );

    FloatM1D mySet8( 8, 3.33333 );

    VI.StartMeasure( THsioPins, VI_MEASURE_V, VI_MEASURE_AVERAGE );
    measType = VI.GetMeasureType( THsioPins );
    measMode = VI.GetMeasureMode( THsioPins );
    CHECK_EQUAL( VI_MEASURE_V, measType );
    CHECK_EQUAL( VI_MEASURE_AVERAGE, measMode );

    VI.InitializeMeasure( THsioPins );
    measType = VI.GetMeasureType( THsioPins );
    measMode = VI.GetMeasureMode( THsioPins );
    CHECK_EQUAL( VI_MEASURE_UNDEFINED, measType );
    CHECK_EQUAL( VI_MEASURE_AVERAGE, measMode );
	CHECK_EQUAL( 1, VI.GetMeasureSamples( THsioPins ) );
	CHECK_CLOSE( 0.0, VI.GetMeasureDelay( THsioPins ), 1.0e-6 );
	CHECK_CLOSE( UTL_FAIL_VALUE, VI.GetInvalidMeasureValue( THsioPins ), 1.0e-6 );
	CHECK_EQUAL( MEASURE_PARALLEL, VI.GetMeasureMethod() );


    VI.ClearMeasurements( THsioPins );

    VI.StartMeasure( THsioPins, VI_MEASURE_V, VI_MEASURE_AVERAGE );
    measType = VI.GetMeasureType( THsioPins );
    measMode = VI.GetMeasureMode( THsioPins );
    CHECK_EQUAL( VI_MEASURE_V, measType );
    CHECK_EQUAL( VI_MEASURE_AVERAGE, measMode );

    VI.ReadMeasureAverage( THsioPins, volts, 1.5 );
    CHECK_CLOSE( 1.5, volts, V_EPSILON );

    VI.StartMeasure( THsioPins, VI_MEASURE_I, VI_MEASURE_AVERAGE );
    measType = VI.GetMeasureType( THsioPins );
    measMode = VI.GetMeasureMode( THsioPins );
    CHECK_EQUAL( VI_MEASURE_I, measType );
    CHECK_EQUAL( VI_MEASURE_AVERAGE, measMode );

    VI.ReadMeasureAverage( THsioPins, amps, -0.04 );
    CHECK_CLOSE( -0.04, amps, I_EPSILON );

    FloatM myGangVal( 1.2345 );
    FloatM GangVal;
    VI.ReadMeasureGanged( THsioPins, GangVal, myGangVal );
    CHECK_CLOSE( 1.2345, GangVal, I_EPSILON );

    IntM1D myCounts( THsioPins.GetNumPins(), 1234 );
    UnsignedM1D measCount;
    VI.ReadMeasureCount( THsioPins, measCount, myCounts );
    CHECK_EQUAL( 1234, measCount );

    VI.SetMeasureSamples( THsioPins, 128 );
    samples = VI.GetMeasureSamples( THsioPins );
    CHECK_EQUAL( 128, samples );

    VI.SetMeasureDelay( THsioPins, 1.0e-5 );
    delay = VI.GetMeasureDelay( THsioPins );
    CHECK_CLOSE( 1.0e-5, delay, 1.0e-9 ); 

    VI.ReadMeasureCount( THsioPins, measCount, (UnsignedM1D)UTL_VOID );
    CHECK_EQUAL( 128, measCount );

}

TEST( Hardware_Test )
{
    cout << ".....Begin of Hardware Test " << endl;
    PinML  AllPins = AllHsioPins;
    PinML  RPins = RHsioPins;
    PinML  RPinsP = RHsioPinsP;
    PinML  RPinsN = RHsioPinsN;
    PinML  TPinsP = THsioPinsP;
    PinML  TPinsN = THsioPinsN;
    PinML  TPins = THsioPins;

    //Without the following call, we need to use BringUp Tool to set SDU DUT_SITE bit
    CHsioCtrl::HsioWrite(BPEST, UTL_GetInternalPinML(AllPins), -1, (unsigned int) 0x3000, HsioIterator::hsio_resource_grp_32, "w BPEST.%d 0x3000");

    SERDES.SetVihVil (TPins, 1.1, 0.1);
    std::cout << "vih = " << SERDES.GetVih (TPins) << std::endl;
    std::cout << "vil = " << SERDES.GetVil (TPins) << std::endl;
    RunTime.Breakpoint("Vih/Vil","Vih/Vil");

    SERDES.SetDriveMode(TPins, SERDES_DRV_MODE_LOW);
    RunTime.Breakpoint("Drive Mode Low","Drive Mode Low");
    SERDES.Connect (TPins, SERDES_DCL_TO_DUT);
    RunTime.Breakpoint("Connect DCL","Connect DCL");
    ConnectStateM1D pinsConnectPath;
    pinsConnectPath = SERDES.GetConnectState (TPins, SERDES_DCL_TO_DUT);

    int numPins = RPinsP.GetNumPins();
    FloatM1D simVolts(numPins, -999.99);
    FloatM1D simAmps(numPins, -999.99);
    FloatM1D values_p(numPins, -9900.99);
    FloatM1D values_n(numPins, -9900.99);
    FloatM1D values(numPins*2, -9900.99);

    VI.Initialize(RPins);
    VI.ClearMeasurements( RPins );

    VI.SetInvalidMeasureValue( RPins, -99999.99 );
    VI.SetMeasureMethod( MeasureMethodS( MEASURE_PARALLEL) );

    //VI.Connect ( RPins, VI_TO_DUT, VI_MODE_VM ); this is the default mode. No need to call.
    VI.SetMeasureSamples( RPins, 3);
    VI.SetMeasureDelay( RPins, 1.0e-3);
    VI.SetMeasureVRange( RPins, 3.5);

    //
    //  MV Test(Default):
    //
    VI.SetMeasureMethod( MeasureMethodS( MEASURE_PARALLEL) );
    simVolts = 0.1;
    VI.MeasureVAverage( RPinsP, values_p, simVolts );
    simVolts = 1.1;
    VI.MeasureVAverage( RPinsN, values_n, simVolts );
    dumpReg("MV Test(0.1V, 1.1V) Parallel:", AllPins, false);
    CHECK_CLOSE(0.1, values_p, V_EPSILON);
    CHECK_CLOSE(1.1, values_n, V_EPSILON);
    //cout << "measured_p:" << values_p << endl;
    //cout << "measured_n:" << values_n << endl;
    RunTime.Breakpoint("After MV Test(default)(Parallel)","After MV Test(default)(Parallel)");

    VI.SetMeasureMethod( MeasureMethodS( MEASURE_SERIAL) );
    simVolts = 0.1;
    VI.MeasureVAverage( RPinsP, values_p, simVolts );
    simVolts = 1.1;
    VI.MeasureVAverage( RPinsN, values_n, simVolts );
    dumpReg("MV Test(Default)(0.1V, 1.1V) Serial:", AllPins, false);
    CHECK_CLOSE(0.1, values_p, V_EPSILON);
    CHECK_CLOSE(1.1, values_n, V_EPSILON);
    //cout << "measured_p:" << values_p << endl;
    //cout << "measured_n:" << values_n << endl;
    RunTime.Breakpoint("After MV Test(default)(Serial)","After MV Test(default)(Serial)");

    //
    //  FIMV Test:
    //  FI = 0mA
    //  MV
    VI.ForceI (RPins, 0.0, 0.008);
    IntM1D intReadData(RPins.GetNumPins());   
    
    VI.SetMeasureMethod( MeasureMethodS( MEASURE_PARALLEL) );
    simVolts = 0.1;
    VI.MeasureVAverage( RPinsP, values_p, simVolts );
    simVolts = 1.1;
    VI.MeasureVAverage( RPinsN, values_n, simVolts );
    dumpReg("FI(0mA)MV(0.1V, 1.1V)  Parallel:", AllPins, false);
    CHECK_CLOSE(0.1, values_p, V_EPSILON);
    CHECK_CLOSE(1.1, values_n, V_EPSILON);
    CHsioCtrl::HsioRead(BPMUCFG, UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x10, intReadData & 0x10);
    CHsioCtrl::HsioRead(BPMUIRANGE,  UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x40, intReadData & 0xFF);

    //cout << "measured_p:" << values_p << endl;
    //cout << "measured_n:" << values_n << endl;
    RunTime.Breakpoint("After FIMV Test(Parallel)","After FIMV Test(Parallel)");

    VI.SetMeasureMethod( MeasureMethodS( MEASURE_SERIAL) );
    simVolts = 0.1;
    VI.MeasureVAverage( RPinsP, values_p, simVolts );
    simVolts = 1.1;
    VI.MeasureVAverage( RPinsN, values_n, simVolts );
    dumpReg("FI(0mA)MV(0.1V, 1.1V)  Serial:", AllPins, false);
    CHECK_CLOSE(0.1, values_p, V_EPSILON);
    CHECK_CLOSE(1.1, values_n, V_EPSILON);
    RunTime.Breakpoint("After FIMV Test(Serial)","After FIMV Test(Serial)");

    //
    //  FI(10mA)MV(0.6 V, 1.6 V) Test:
    //  FI = 10mA
    //  MV = 0.6V = 0.1V + 10mA * 50ohm
    //     = 1.6V = 1.1V + 10mA * 50ohm
    VI.ForceI (RPins, 0.01);
    VI.SetMeasureMethod( MeasureMethodS( MEASURE_PARALLEL) );
    simVolts = 0.6;
    VI.MeasureVAverage( RPinsP, values_p, simVolts );
    simVolts = 1.6;
    VI.MeasureVAverage( RPinsN, values_n, simVolts );
    dumpReg("FI(10mA)MV(0.6V, 1.6V)   Parallel:", AllPins, false);
    CHECK_CLOSE(0.6, values_p, V_EPSILON);
    CHECK_CLOSE(1.6, values_n, V_EPSILON);
    CHsioCtrl::HsioRead(BPMUCFG, UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x10, intReadData & 0x10);
    CHsioCtrl::HsioRead(BPMUIRANGE,  UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x80, intReadData & 0xFF);
    //cout << "measured_p:" << values_p << endl;
    //cout << "measured_n:" << values_n << endl;
    RunTime.Breakpoint("After FI(10mA)MV Test(Parallel)","After FI(10mA)MV Test(Parallel)");

    VI.SetMeasureMethod( MeasureMethodS( MEASURE_SERIAL) );
    simVolts = 0.6;
    VI.MeasureVAverage( RPinsP, values_p, simVolts );
    simVolts = 1.6;
    VI.MeasureVAverage( RPinsN, values_n, simVolts );
    dumpReg("FI(10mA)MV(0.6V, 1.6V)   Serial:", AllPins, false);
    CHECK_CLOSE(0.6, values_p, V_EPSILON);
    CHECK_CLOSE(1.6, values_n, V_EPSILON);
    RunTime.Breakpoint("After FI(10mA)MV Test(Serial)","After FI(10mA)MV Test(Serial)");

    //
    //  FI(10mA)MV(1.6, 0.6 V) Clamp at 1.2V Test - 1:
    //  FI = 10mA
    //  MV = 1.6V = 1.1V + 10mA * 50ohm
    //     = 0.6V = 0.1V + 10mA * 50ohm
    VI.ForceI (RPins, 0.01, 0.01);
    //system ("shmem +C30 bits -h ev_hsio_debug 0xffffffff");
    VI.SetClampsV(RPins, 1.2, 0.0);
    TIME.Wait(400e-6);  // may not need to be this long
    VI.SetMeasureMethod( MeasureMethodS( MEASURE_PARALLEL) );
    simVolts = 0.6;
    VI.MeasureVAverage( RPinsP, values_p, simVolts );
    simVolts = 1.2;
    VI.MeasureVAverage( RPinsN, values_n, simVolts );
    dumpReg("FI(10mA)MV(0.6, 1.2V) Clamp at 1.2V   Parallel:", AllPins, false);
    CHECK_CLOSE(0.6, values_p, V_EPSILON);
    CHECK_CLOSE(1.2, values_n, V_EPSILON);
    //cout << "measured_p:" << values_p << endl;
    //cout << "measured_n:" << values_n << endl;
    RunTime.Breakpoint("After FI(10mA)MV(1.2V, 0.6V) Clamp at 1.2V Test(Parallel)","After FI(10mA)MV(1.2V, 0.6V) Clamp at 1.2V Test(Parallel)");

    VI.SetMeasureMethod( MeasureMethodS( MEASURE_SERIAL) );
    simVolts = 0.6;
    VI.MeasureVAverage( RPinsP, values_p, simVolts );
    simVolts = 1.2;
    VI.MeasureVAverage( RPinsN, values_n, simVolts );
    dumpReg("FI(10mA)MV(0.6V, 1.2V) Clamp at 1.2V   Serial:", AllPins, false);
    CHECK_CLOSE(0.6, values_p, V_EPSILON);
    CHECK_CLOSE(1.2, values_n, V_EPSILON);
    RunTime.Breakpoint("After FI(10mA)MV(1.2V, 0.6V) Clamp at 1.2V Test(Serial)","After FI(10mA)MV(1.2V, 0.6V) Clamp at 1.2V Test(Serial)");

    //
    //  FI(10mA)MV(1.6, 0.6 V) Clamp at 0.9V method - 2:
    //  FI = 10mA
    //  MV = 1.6V = 1.1V + 10mA * 50ohm
    //     = 0.6V = 0.1V + 10mA * 50ohm

    VI.Force (RPins, VI_FORCE_I, 0.01, 0.01, 1.0);
    VI.SetMeasureMethod( MeasureMethodS( MEASURE_PARALLEL) );
    simVolts = 0.6;
    VI.MeasureVAverage( RPinsP, values_p, simVolts );
    simVolts = 1.0;
    VI.MeasureVAverage( RPinsN, values_n, simVolts );
    dumpReg("FI(10mA)MV(0.6V, 1.0V) Clamp at 1.0V method2  Parallel:", AllPins, false);    
    CHECK_CLOSE(0.6, values_p, V_EPSILON);
    CHECK_CLOSE(1.0, values_n, V_EPSILON);
    CHsioCtrl::HsioRead(BPMUCFG, UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x10, intReadData & 0x10);
    CHsioCtrl::HsioRead(BPMUIRANGE,  UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x80, intReadData & 0xFF);
    //cout << "measured_p:" << values_p << endl;
    //cout << "measured_n:" << values_n << endl;
    RunTime.Breakpoint("After FI(10mA)MV(1.0V, 0.6V) Clamp at 1.0V Test(Parallel)","After FI(10mA)MV(1.0V, 0.6V) Clamp at 1.0V Test(Parallel)");

    VI.SetMeasureMethod( MeasureMethodS( MEASURE_SERIAL) );
    simVolts = 0.6;
    VI.MeasureVAverage( RPinsP, values_p, simVolts );
    simVolts = 1.0;
    VI.MeasureVAverage( RPinsN, values_n, simVolts );
    dumpReg("FI(10mA)MV(0.6V, 1.0V) Clamp at 0.9V method2  Serial:", AllPins, false);
    CHECK_CLOSE(0.6, values_p, V_EPSILON);
    CHECK_CLOSE(1.0, values_n, V_EPSILON);
    RunTime.Breakpoint("After FI(10mA)MV(1.0V, 0.6V) Clamp at 1.0V Test(Serial)","After FI(10mA)MV(1.0V, 0.6V) Clamp at 1.0V Test(Serial)");

    //
    //  FV(1V)MI(0, 18mA) Test:
    //  FV = 1.0V
    //  MI = 18mA = 1 -   0.1V(P Channel) / 50(ohm)
    //     = -2mA = 1 -   1.1V(N Channel) / 50(ohm)
    VI.ForceV (RPins, 1.0);
    VI.SetMeasureIRange( RPins, 0.030);
    VI.SetMeasureMethod( MeasureMethodS( MEASURE_PARALLEL) );
    simAmps = 0.018;
    VI.MeasureIAverage( RPinsP, values_p, simAmps );
    simAmps = -0.002;
    VI.MeasureIAverage( RPinsN, values_n, simAmps );
    dumpReg("FV(1V)MI(18mA,-2mA) Parallel:", AllPins, false);
    CHECK_CLOSE( 0.018, values_p, I_EPSILON);
    CHECK_CLOSE( -0.002, values_n, I_EPSILON);
    CHsioCtrl::HsioRead(BPMUCFG, UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x10, intReadData & 0x10);
    CHsioCtrl::HsioRead(BPMUIRANGE,  UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x80, intReadData & 0xFF);
    //cout << "measured_p:" << values_p << endl;
    //cout << "measured_n:" << values_n << endl;
    RunTime.Breakpoint("FVMI Test(Parallel)","FVMI Test(Parallel)");

    VI.SetMeasureMethod( MeasureMethodS( MEASURE_SERIAL) );
    simAmps = 0.018;
    VI.MeasureIAverage( RPinsP, values_p, simAmps );
    simAmps = -0.002;
    VI.MeasureIAverage( RPinsN, values_n, simAmps );
    dumpReg("FV(1V)MI(18mA,-2mA) Serial:", AllPins, false);
    CHECK_CLOSE( 0.018, values_p, I_EPSILON);
    CHECK_CLOSE(-0.002, values_n, I_EPSILON);

    //
    // Measure with variations:
    //
    dumpReg("Hardware Measure Tests with Variations in sample count, delay and calling sequences...", AllPins, false);
    double measureDelay = 1.0e-1;
    VI.SetMeasureMethod( MeasureMethodS( MEASURE_PARALLEL) );
    VI.SetMeasureIRange( RPinsP, 0.03);
    VI.SetMeasureSamples( RPins, 1);
    VI.SetMeasureDelay( RPins,  measureDelay);
    simAmps = -0.002;
    TIME.StartTimer(); // reset to current time
    VI.MeasureIAverage( RPinsN, values_n, simAmps );                               // FV(still 1V) Measure I Test
    double delay1 = TIME.GetTimer();
    CHECK_CLOSE(-0.002, values_n, I_EPSILON);
    if (! isSim()) CHECK(delay1 >  measureDelay); // should be over 100ms which is the user specified delay. Check further next
    VI.SetMeasureSamples( RPins, 1000);  // Measure I with 1000 sample counts. It should take 2.5us * 1000 samples longer
    TIME.StartTimer(); // reset to current time
    VI.MeasureIAverage( RPinsN, values_n, simAmps );
    double delay2 = TIME.GetTimer();
    if (! isSim()) CHECK(delay2 >  measureDelay + 2.5e-6 * 999); // 2.5us per samples * 1000 samples = 2.5ms,

    simAmps = 0.018;
    VI.ReadMeasureAverage(RPinsP, values_p, simAmps);
    CHECK_CLOSE(simAmps, values_p, I_EPSILON);   
    FloatM oneValue;
    VI.ReadMeasureGanged(RPinsP, oneValue, 0.018*2);
    CHECK_CLOSE(0.018*2, FloatM1D(1,oneValue), I_EPSILON);  

    UnsignedM1D measCount;
    TIME.StartTimer(); // reset to current time
    VI.StartMeasure( RPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, MAX_V, 1, 0.1 );     // FV(still 1V) Measure V Test
    VI.ReadMeasureAverage(RPinsP, values_p, simAmps);
    delay1 = TIME.GetTimer();
    //cout << "1 samples:" << TIME.GetTimer() << endl;
    VI.ReadMeasureCount( RPinsP, measCount, (UnsignedM1D)UTL_VOID );
    CHECK_EQUAL(1, measCount);

    TIME.StartTimer(); // reset to current time
    VI.StartMeasure( RPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, MAX_V, 1024, 0.1 );
    VI.ReadMeasureAverage(RPinsP, values_p, simAmps);
    delay2 = TIME.GetTimer();
    VI.ReadMeasureCount( RPinsP, measCount, (UnsignedM1D)UTL_VOID );
    CHECK_EQUAL(1024, measCount); // Measure V with 1024 max sample counts. It should take 2.5us * 1024 longer
    if (! isSim()) CHECK( delay2 >  measureDelay + 2.5e-6 * 1023 );

    VI.StartMeasure( RPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, MAX_V, 1, 0.001 ); // FV(still 1V) Measure V Test
    VI.ReadMeasureAverage(RPinsN, values_n, 1.1);
    VI.ReadMeasureAverage(RPinsP, values_p, 1.1);
    CHECK_CLOSE( 1.0, values_n, V_EPSILON);
    CHECK_CLOSE( 1.0, values_p, V_EPSILON);     

    VI.StartMeasure( RPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, 8e-3, 10, 0.001 ); // FV(1V) to 1.1V N  (1 - 1.1)V/50 ohm = -2mA
    simAmps = -0.002;                                                            // FV(1V) to 0.1V P  (1 - 0.1)V/50 ohm = 18mA
    VI.ReadMeasureAverage(RPinsN, values_n, simAmps);
    CHECK_CLOSE( simAmps, values_n, I_EPSILON);   
    simAmps = 0.018;
    VI.ReadMeasureAverage(RPinsP, values_p, simAmps);
    CHECK_CLOSE( simAmps, values_p, I_EPSILON);

    //
    //  Measure from the TransmitterP pin before VI.Disconnect(Receiver) should see the Receiver PPMU force 18ma * 50ohm
    //
    VI.StartMeasure( TPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, MAX_V, 1, 0.001 ); // Measure V Test
    // somehow hardware value is around 0.8 ( less than 50ohm?)
    simVolts = 0.8;
    VI.ReadMeasureAverage(TPinsP, values_p, simVolts);
    CHECK_CLOSE( simVolts, values_p, V_EPSILON);

    VI.Disconnect(RPinsP);

    //
    // Measure from TransmitterP pin after VI.Disconnect (Receiver) should see no Receiver PPMU force1V. only the DriveLow
    //
    VI.StartMeasure( TPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, MAX_V, 1, 0.001 ); //  Measure V Test
    simVolts = 0.1;
    VI.ReadMeasureAverage(TPinsP, values_p, simVolts);
    CHECK_CLOSE( simVolts, values_p, V_EPSILON);

    //
    //  Verify there is no current anymore after disconnect
    //
    simAmps = 0.0;
    VI.ReadMeasureAverage(RPinsP, values_p, simAmps);
    CHECK_CLOSE( simAmps, values_p, I_EPSILON);

    VI.Connect ( RPinsP, VI_TO_DUT, VI_MODE_LOCAL );
    //
    //  MV Test should get the same result as before connect:
    //
    VI.SetMeasureMethod( MeasureMethodS( MEASURE_PARALLEL) );
    simVolts = 0.8;
    VI.MeasureVAverage( RPinsP, values_p, simVolts );
    CHECK_CLOSE(simVolts, values_p, V_EPSILON);

    SERDES.Disconnect (TPins, SERDES_DCL_TO_DUT);
    VI.Disconnect(RPins);

//    cout << "Pausing. Enter <CR> to Continue" << endl;
//    getchar();

    cout << ".....End   of Hardware Test " << endl;
}

TEST( Initialize_Hardware )
{
	int data;
    cout << ".....Begin of VI.Initialize Hardware Test " << endl;
    CHsioCtrl *HsioCtrl = CHsioCtrl::GetInstance();
    PinML  pins = AllHsioPins;

    //system ("shmem +C30 bits -h ev_hsio_debug 0xffffffff");
    VI.Initialize(pins);

    //system ("shmem +C30 bits -h ev_hsio_debug 0");

    const utl_IPinML iPins = UTL_GetInternalPinML(pins);
    HsioCtrl->PPmuNotBusy(iPins, 1, (HSIO_CPU_FIFO_NOT_EMPTY | HSIO_ANY_BUSY)); // Not in VI.Initialize() to save execution time 
    bool registerTest = true;
    registerTest &= checkReg(BPMUDRVCFG, pins, 0x3700, 0,     "BPMUDRVCFG"); // hiZ ppmu on X. Open relay on PHX
    registerTest &= checkReg(BPMUVF,     pins, 0xFFFF, 0,     "BPMUVF");   // force0V
    registerTest &= checkReg(BPMUCFG,    pins, 0x0001, 0,     "BPMUCFG");  // set to forceV
    registerTest &= checkReg(BPMUVRANGE, pins, 0x06D8, 0x408, "BPMUVRANGE");  

    registerTest &= checkReg(BPMUIRANGE, pins, 0x00FF, 0x140, "BPMUIRANGE"); // 8ma range
    registerTest &= checkReg(BPMUIF,     pins, 0xFFFF, 0,     "BPMUIF");     // force 0 amp
    registerTest &= checkReg(BPMUCFG,    pins, 0x4400, 0,     "BPMUCFG");    // disable I & V

    registerTest &= checkReg(BPMUICH, pins, 0xFFF0, 0x3555, "BPMUICH");      // match with system reset and VI.Initialize
    registerTest &= checkReg(BPMUICL, pins, 0xFFF0, 0xCAAB, "BPMUICL");      //Turn on shmem trace then works
    registerTest &= checkReg(BPMUVCH, pins, 0xFFF0, 0x2AAA, "BPMUVCH");      // ignore the 4 LSB
    registerTest &= checkReg(BPMUVCL, pins, 0xFFF0, 0xF555, "BPMUVCL");      // utto

    data = 0;
    if (isSim()) {
    	data = 0xFF;
    }
    registerTest &= checkReg(BFAULT,  pins, 0x00FF, data,      "BFAULT");

    CHECK(registerTest);
}

TEST(FVMVDCtest) 
{
	printf ("\nFVMV DC test...\n");

    PinML  AllPins = AllHsioPins;
    PinML  RPins = RHsioPins;
    PinML  RPinsP = RHsioPinsP;
    PinML  RPinsN = RHsioPinsN;
    PinML  TPins = THsioPins;
    PinML  TPinsP = THsioPinsP;
    PinML  TPinsN = THsioPinsN;
    int numPins = RPins.GetNumPins();    
    FloatM1D values(numPins, -9900.99);    
    IntM1D intReadData(RPins.GetNumPins());   
    FloatM1D expVal(numPins, -999);

    int 	num_pins = RPins.GetNumPins();
    const double ACC1 = 0.05;
    
    // Setup an initial condition
    VI.SetMeasureIRange (TPins, 5 mA);
    VI.ForceV (TPins, 0 V);
    VI.Disconnect (TPins);
    VI.Gate (TPins, VI_GATE_ON);

    DCTEST.Setup (RPins, VI_FORCE_V, 
		  2 V, 3 V, 
		  VI_MEASURE_V, 3 V,
                  5 mA, -5 mA, 
                  2 V * (1 + ACC1), 2 V * (1 - ACC1));

    // Test parallel: 
    FloatM1D measurements;
    DCTEST.Measure (RPins, MEASURE_PARALLEL,
		    OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 
                    0 sec, UTL_VOID, 1, measurements, 2 V);                  
	
    IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(2 V), measurements);
    CHECK(measurements > DCTEST.GetLowLimits(RPins) && 
    	  measurements < DCTEST.GetHighLimits(RPins));
    RunTime.Breakpoint("FVMVDCtest - Serial","FVMVDCtest - Serial");

    // Test serial: 
    DCTEST.Measure (RPins, MEASURE_SERIAL,
		    OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 
                    0 sec, UTL_VOID, 1, measurements, 2 V);                  
	
    IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(2 V), measurements);
    CHECK(measurements > DCTEST.GetLowLimits(RPins) && 
    	  measurements < DCTEST.GetHighLimits(RPins));
    RunTime.Breakpoint("FVMVDCtest - Parallel","FVMVDCtest - Parallel");
    VI.Gate (TPins, VI_GATE_OFF_LOZ);

    VI.Disconnect (THsioPins);
    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (RPins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    CHECK_CLOSE(2 V, info.ForceValues, 1 uV);
    CHECK_CLOSE(3 V, info.ForceRanges, 1 uV);
    CHECK_CLOSE(3 V, info.MeasureRanges, 1 uV);
    CHECK_CLOSE(-5 mA, info.ClampMinValues, 1 uA);
    CHECK_CLOSE(5 mA, info.ClampMaxValues, 1 uA);
    CHECK_CLOSE(0 sec, info.SettlingDelay, 1 usec);
    CHECK(info.MeasureDelays >= 0);
}


TEST(FVMI8uARangeTest) 
{
	printf ("\nFVMI with 8uA MeasureIRange test...\n");

    PinML  AllPins = AllHsioPins;
    PinML  RPins = RHsioPins;
    PinML  RPinsP = RHsioPinsP;
    PinML  RPinsN = RHsioPinsN;
    PinML  TPins = THsioPins;
    int numPins = RPinsP.GetNumPins();
    FloatM1D pExpVal(numPins, -999.99);
    FloatM1D nExpVal(numPins, -999.99);    
    FloatM1D values_p(numPins, -9900.99);
    FloatM1D values_n(numPins, -9900.99);
    FloatM1D values(numPins*2, -9900.99);    
    IntM1D intReadData(RPins.GetNumPins());   
    FloatM1D expVal(numPins*2, -999);
    SERDES.SetVihVil (TPins, 1.8, 0.3);
    RunTime.Breakpoint("Vih/Vil","Vih/Vil");

    SERDES.SetDriveMode(TPins, SERDES_DRV_MODE_LOW);
    RunTime.Breakpoint("Drive Mode Low","Drive Mode Low");
    SERDES.Connect (TPins, SERDES_DCL_TO_DUT);
    RunTime.Breakpoint("Connect DCL","Connect DCL");
    ConnectStateM1D pinsConnectPath;
    pinsConnectPath = SERDES.GetConnectState (TPins, SERDES_DCL_TO_DUT);

    VI.Initialize(RPins);
    VI.ClearMeasurements( RPins );

    VI.SetInvalidMeasureValue( RPins, -99999.99 );    
    VI.Connect ( RPins, VI_TO_DUT, VI_MODE_REMOTE ); // this is the default mode. No need to call.
    VI.Gate( RPins, VI_GATE_ON);
    VI.SetMeasureSamples( RPins, 3);
    VI.SetMeasureDelay( RPins, 2e-3);
    VI.SetMeasureVRange( RPins, 3.5);
    //
    //  FV(1V)MI(14mA, -16mA) Test:
    //  FV  = 1V = 1.8V + 50(ohm) * I
    //        1V = 0.3V + 50(Ohm) * I
    //  MI  = -16mA = (1V - 1.8V) / 50ohm           
    //         14mA = (1V - 0.3V) / 50ohm 
    // Per Howard, the measurements for both 8mA and 32mA range should be similar
    VI.ForceV (RPins, 1.0);
    VI.SetMeasureMethod( MeasureMethodS( MEASURE_PARALLEL) );
    VI.SetMeasureIRange( RPins, 32e-3);
    pExpVal =  0.014; 
    nExpVal = -0.016;
    VI.MeasureIAverage( RPinsP, values_p, pExpVal );
    VI.MeasureIAverage( RPinsN, values_n, nExpVal );
    dumpReg("FV(1V)MI(14mA, -16mA) Parallel:", AllPins, false);
    CHECK_CLOSE(pExpVal, values_p, I_EPSILON);  
    CHECK_CLOSE(nExpVal, values_n, I_EPSILON);
    CHsioCtrl::HsioRead(BPMUCFG, UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x10, intReadData & 0x10);
    CHsioCtrl::HsioRead(BPMUIRANGE,  UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x80, intReadData & 0x80);
    cout << "32mA range measured_p:" << values_p << endl;
    cout << "32mA range measured_n:" << values_n << endl;
    RunTime.Breakpoint("FVMI IRange = 32mA Test(Parallel)","FVMI Test(Parallel)");

    VI.SetMeasureMethod( MeasureMethodS( MEASURE_SERIAL) );
    VI.MeasureIAverage( RPinsP, values_p, pExpVal );
    VI.MeasureIAverage( RPinsN, values_n, nExpVal );
    dumpReg("FV(1V)MI(14mA, -16mA)  Serial:", AllPins, false);
    CHECK_CLOSE(pExpVal, values_p, I_EPSILON);  
    CHECK_CLOSE(nExpVal, values_n, I_EPSILON);
    CHsioCtrl::HsioRead(BPMUCFG, UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x10, intReadData & 0x10);
    CHsioCtrl::HsioRead(BPMUIRANGE,  UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x80, intReadData & 0x80);
    cout << "measured_p:" << values_p << endl;
    cout << "measured_n:" << values_n << endl;
    RunTime.Breakpoint("FVMI Irange  = 32mA Test (Serial)","FVMI Test(Serial)");

    VI.SetMeasureMethod( MeasureMethodS( MEASURE_PARALLEL) );
    VI.SetMeasureIRange( RPins, 8e-3);
    pExpVal =  0.014; 
    nExpVal = -0.016;
    VI.MeasureIAverage( RPinsP, values_p, pExpVal );
    VI.MeasureIAverage( RPinsN, values_n, nExpVal );
    dumpReg("FV(1V)MI(14mA, -16mA) Parallel:", AllPins, false);
    CHECK_CLOSE(pExpVal, values_p, I_EPSILON);  
    CHECK_CLOSE(nExpVal, values_n, I_EPSILON);
    CHsioCtrl::HsioRead(BPMUCFG, UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x10, intReadData & 0x10);
    CHsioCtrl::HsioRead(BPMUIRANGE,  UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x40, intReadData & 0x40);
    cout << "8mA range measured_p:" << values_p << endl;
    cout << "8mA range measured_n:" << values_n << endl;
    RunTime.Breakpoint("FVMI IRange = 8mA Test(Parallel)","FVMI Test(Parallel)");

    VI.SetMeasureMethod( MeasureMethodS( MEASURE_SERIAL) );
    
    VI.MeasureIAverage( RPinsP, values_p, pExpVal );
    VI.MeasureIAverage( RPinsN, values_n, nExpVal );
    dumpReg("FV(1V)MI(14mA, -16mA)  Serial:", AllPins, false);
    CHECK_CLOSE(pExpVal, values_p, I_EPSILON);  
    CHECK_CLOSE(nExpVal, values_n, I_EPSILON);
    CHsioCtrl::HsioRead(BPMUCFG, UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x10, intReadData & 0x10);
    CHsioCtrl::HsioRead(BPMUIRANGE,  UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x40, intReadData & 0x40);
    cout << "measured_p:" << values_p << endl;
    cout << "measured_n:" << values_n << endl;
    RunTime.Breakpoint("FVMI Irange  = 8mA Test (Serial)","FVMI Test(Serial)");
      
    // In 8uA tigh loop, the altual connection is 62.5K internal sense resistor +
    // 50ohm external resistos, hence 
    // MIp = (1 - 0.3)/(62.5e3 + 50) = 11.226uA
    // MIn = (1 - 1.8)/(62.5e3 + 50) = -12.8308uA        
    pExpVal =  11.226e-6;
    nExpVal = -12.8308e-6;
    
    VI.SetMeasureMethod( MeasureMethodS( MEASURE_PARALLEL) );
    VI.SetMeasureIRange( RPins, 8e-6);   
    VI.MeasureIAverage( RPinsP, values_p, pExpVal );
    VI.MeasureIAverage( RPinsN, values_n, nExpVal );
    dumpReg("FV(1V)MI(11.226e-6, -12.8308e-6) Parallel:", AllPins, false);
    CHECK_CLOSE( pExpVal, values_p, Iu_EPSILON);  
    CHECK_CLOSE( nExpVal, values_n, Iu_EPSILON);
    CHsioCtrl::HsioRead(BPMUCFG, UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x0, intReadData & 0x10);
    CHsioCtrl::HsioRead(BPMUIRANGE,  UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x2, intReadData & 0x2);
    cout << "8uA range measured_p:" << values_p << endl;
    cout << "8uA range measured_n:" << values_n << endl;

    RunTime.Breakpoint("FVMI IRange = 8uA Test(Parallel)","FVMI Test(Parallel)");

    VI.SetMeasureMethod( MeasureMethodS( MEASURE_SERIAL) );
    VI.MeasureIAverage( RPinsP, values_p, pExpVal );
    VI.MeasureIAverage( RPinsN, values_n, nExpVal );
    dumpReg("FV(1V)MI(11.226e-6, -12.8308e-6) Serial:", AllPins, false);
    CHECK_CLOSE( pExpVal, values_p, Iu_EPSILON);  
    CHECK_CLOSE( nExpVal, values_n, Iu_EPSILON);
    CHsioCtrl::HsioRead(BPMUCFG, UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x0, intReadData & 0x10);
    CHsioCtrl::HsioRead(BPMUIRANGE,  UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x2, intReadData & 0x2);
    cout << "8uA range measured_p:" << values_p << endl;
    cout << "8uA range measured_n:" << values_n << endl;
    RunTime.Breakpoint("FVMI IRange = 8uA Test(Serial)","FVMI Test(Serial)");
       
    SERDES.Disconnect (TPins, SERDES_DCL_TO_DUT);    
    VI.Disconnect(RPins);

    cout << ".....EndFVMI with 8uA MeasureIRange Test " << endl;    
}   


/* 
 * The purpose of this test was to duplicate customer 0uA load testcase
 * - disconnect the TX pins from DUT and connect RX pins (where the PMU measurement is done) to DUT
 * - FV 0V using 8uA range, measure I = 0nA on RXpins
 * - FV 2V using 8uA range, measure I = 0nA on RxPins
 * 
 * */
TEST(FVMILowCurrentTest)
{
    printf ("\nFVMI low current test...\n");

    PinML  RPins = RHsioPins;
    PinML  TPins = THsioPins;
    int numPins = RPins.GetNumPins();    
    FloatM1D values(numPins, -9900.99);    
    IntM1D intReadData(RPins.GetNumPins());   
    FloatM1D expVal(numPins, -999);
    
    // Setup an initial condition
    VI.Initialize(TPins); 
    VI.SetMeasureSamples( RPins, 3);
    VI.SetMeasureDelay( RPins, 2e-3);
 
    VI.SetMeasureIRange (TPins, 8 uA);
    VI.ForceV (RPins, 0.0, 3.5 V);
 
    VI.Connect (TPins, VI_TO_DUT, VI_MODE_VM);
    VI.Connect (RPins, VI_TO_DUT, VI_MODE_LOCAL);
 
    VI.Gate (RPins, VI_GATE_ON);
    VI.Gate (TPins, VI_GATE_ON);
  
    // Low current test 1 with long delay
    VI.ForceV (RPins, 0.0);
    VI.SetMeasureMethod( MeasureMethodS( MEASURE_PARALLEL) );
    VI.SetMeasureIRange( RPins, 8e-6);
    VI.SetMeasureDelay( RPins, 75e-3);
     
    expVal =  0.0; 
    VI.MeasureIAverage( RPins, values, expVal );
    dumpReg("FV(0V)MI(0.0)) Parallel:", RPins, false);
    CHECK_CLOSE(expVal, values, 200e-9);  
    cout << "Test1 MI for " << RPins << " at Force = 0V, Irange = 8uA:" << values << endl;
    CHsioCtrl::HsioRead(BPMUCFG, UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x0, intReadData & 0x10);
    CHsioCtrl::HsioRead(BPMUIRANGE,  UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x2, intReadData & 0x2);
    
    VI.ForceV (RPins, 2.0);
    VI.SetMeasureIRange( RPins, 8e-6);
    VI.SetMeasureDelay( RPins, 75e-3);
 
    VI.MeasureIAverage( RPins, values, expVal );
    dumpReg("FV(2V)MI(0.0)) Parallel:", RPins, false);
    CHECK_CLOSE(expVal, values, 200e-9);  
    cout << "Test1 MI for " << RPins << " at Force = 2V, Irange = 8uA:" << values << endl;
    RunTime.Breakpoint("first FVMI low current test IRange = 8uA Test","FVMI low current Test");
 
    
    // Low current test 2 with shorter delay
    VI.ForceV (RPins, 0.0);
    VI.SetMeasureMethod( MeasureMethodS( MEASURE_PARALLEL) );
    VI.SetMeasureIRange( RPins, 8e-3);
    VI.SetMeasureDelay( RPins, 100e-6);
 
    // Dummy Measure
    VI.MeasureIAverage( RPins, values, expVal );
 
    CHsioCtrl::HsioRead(BPMUCFG, UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x10, intReadData & 0x10);
    CHsioCtrl::HsioRead(BPMUIRANGE,  UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x40, intReadData & 0x40);   
    VI.SetMeasureIRange( RPins, 8e-6);
    VI.SetMeasureDelay( RPins, 2e-3);
 
    VI.MeasureIAverage( RPins, values, expVal );
    dumpReg("FV(0V)MI(0.0)) Parallel:", RPins, false);
    CHECK_CLOSE(expVal, values, 200e-9);
    cout << "Test2 MI for " << RPins << " at Force = 0V, Irange = 8uA:" << values << endl;

      
    CHsioCtrl::HsioRead(BPMUCFG, UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x0, intReadData & 0x10);
    CHsioCtrl::HsioRead(BPMUIRANGE,  UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x2, intReadData & 0x2);
    
    VI.ForceV (RPins, 2.0);
    VI.SetMeasureIRange( RPins, 8e-3);
    VI.SetMeasureDelay( RPins, 100e-6);
     
    // Dummy Measure
    VI.MeasureIAverage( RPins, values, expVal );
 
    CHsioCtrl::HsioRead(BPMUCFG, UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x10, intReadData & 0x10);
    CHsioCtrl::HsioRead(BPMUIRANGE,  UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x40, intReadData & 0x40);   
    VI.SetMeasureIRange( RPins, 8e-6);
    VI.SetMeasureDelay( RPins, 2e-3);
 
    VI.MeasureIAverage( RPins, values, expVal );
    dumpReg("FV(2V)MI(0.0)) Parallel:", RPins, false);
    CHECK_CLOSE(expVal, values, 200e-9);  
    cout << "Test2 MI for " << RPins << " at Force = 2V, Irange = 8uA:" << values << endl;
    CHsioCtrl::HsioRead(BPMUCFG, UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x0, intReadData & 0x10);
    CHsioCtrl::HsioRead(BPMUIRANGE,  UTL_GetInternalPinML(RPins), -1, intReadData, HsioIterator::hsio_resource_grp_1);
    CHECK_EQUAL(0x2, intReadData & 0x2);
    RunTime.Breakpoint("second FVMI low current test IRange = 8uA Test","FVMI low current Test");
 
    VI.Gate (TPins, VI_GATE_OFF_LOZ);
    VI.Gate (TPins, VI_GATE_OFF_LOZ);
    VI.Disconnect(RPins);

    VI.Disconnect(TPins);

    cout << ".....EndFVMI low current Test " << endl;    
}
 
