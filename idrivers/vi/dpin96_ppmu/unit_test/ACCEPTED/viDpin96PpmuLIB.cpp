//-----------------------------------------------------------------------------
// TestDPIN96Lib.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the dpin96_ppmu driver.
// Requires a tester with at least 2 dd1096_16 and 1 dd1096_32 boards, in order to pass.
// The TestDPIN96.uno file must be adjusted to match the dpin96 boards in the
// particular tester.
//
//-----------------------------------------------------------------------------

#include "DPIN96.h"
#include "UnisonDriver.h"
#include "UTLDriverManager.h"
#include <unit_test/LtxUtso.h>

#define DPIN96_VRANGE_DFLT		DPIN96_VRANGE_8V_PPMU_MAX
#define DPIN96_IRANGE_DFLT		DPIN96_IRANGE_128UA

#define VCLAMP_MIN_DFLT			DPIN96_VRANGE_16V_MIN
#define VCLAMP_MAX_DFLT			DPIN96_VRANGE_16V_MAX

#define VOLTAGE_EPSILON 0.5 // uncalibrated -
#define TOLLERANCE		0.1 // 10 %

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  bool isVerbose = false; // for debug verbose mode
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
	char const pinname16[] = "pinGroup16";
	char const pinname32[] = "pinGroup32";
	char const IU_NAME_16[] = "dd1096_16";
	char const IU_NAME_32[] = "dd1096_32";
	char const drivername[] = "dpin96_ppmu";

//	PinML pins16(pinname16);
	int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IU_NAME_16);
	UTL_AddValidationTypes(pinname16, &hwType, 1);

	hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IU_NAME_32);
	UTL_AddValidationTypes(pinname32, &hwType, 1);
	dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);
}

// Test the default status values
TEST(Defaults)
{
	printf ("\n--- Defaults ---\n\n");
	// run both on simulator amd tester

	// test using pinlist
	PinML pins("pinGroup1");
	CHECK(pins.Valid());
	VI.Initialize( pins );

	// loop twice: first loop for POST_LOAD and second loop for PROGRAM_START
	for (int cnt = 0; cnt < 2; ++cnt)
	{
	// Config
		CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode( pins ) );
		CHECK_CLOSE( DPIN96_VRANGE_16V_MAX, VI.GetConfigV( pins ), 1e-10 );
		CHECK_CLOSE( DPIN96_IRANGE_32MA_MAX, VI.GetConfigI( pins ), 1e-10 );

	// Connect
		CHECK_EQUAL( VI_DISCONNECTED, VI.GetConnectPath( pins ) );
		CHECK_EQUAL( VI_MODE_LOCAL, VI.GetConnectMode( pins ) );
		CHECK_EQUAL( VI_MODE_LOCAL, VI.GetConnectDZMode( pins ) );
		CHECK_EQUAL( VI_SWITCH_HOT, VI.GetSwitchMode( pins ) );
		CHECK_EQUAL( VI_GATE_ON, VI.GetGateState( pins ) );

	// Clamp / Force
		CHECK_CLOSE( DPIN96_IRANGE_32MA_MAX, VI.GetClampImax( pins ), 1e-10 );
		CHECK_CLOSE( DPIN96_IRANGE_32MA_MIN, VI.GetClampImin( pins ), 1e-10 );
		CHECK_CLOSE( VCLAMP_MAX_DFLT, VI.GetClampVmax( pins ), 1e-10 );
		CHECK_CLOSE( VCLAMP_MIN_DFLT, VI.GetClampVmin( pins ), 1e-10 );
		CHECK_EQUAL( VI_FORCE_V, VI.GetForceType( pins ) );
		CHECK_CLOSE( 0.0, VI.GetForceV( pins ), 1e-10 );
		CHECK_CLOSE( DPIN96_VRANGE_DFLT, VI.GetForceVRange( pins ), 1e-10 );
		CHECK_CLOSE( 0.0, VI.GetForceI( pins ), 1e-10 );
		CHECK_CLOSE( DPIN96_IRANGE_DFLT, VI.GetForceIRange( pins ), 1e-10 );

	// Measure
		CHECK_CLOSE( 2e33, VI.GetInvalidMeasureValue( pins ), 1e-10 );
		CHECK_CLOSE( DPIN96_VRANGE_8V, VI.GetMeasureVRange( pins ), 1e-10 );
		CHECK_CLOSE( DPIN96_IRANGE_DFLT, VI.GetMeasureIRange( pins ), 1e-10 );
		CHECK_EQUAL( 1, VI.GetMeasureSamples( pins ) );
		CHECK_CLOSE( 0.0, VI.GetMeasureDelay( pins ), 1e-10 );
		CHECK_EQUAL( VI_FILTER_BYPASS, VI.GetMeasureFilterType( pins ) );
		CHECK_CLOSE( 0.0, VI.GetMeasureDelay( pins ), 1e-10 );
		CHECK_EQUAL( MEASURE_PARALLEL, VI.GetMeasureMethod() );

	// Misc
	    CHECK_EQUAL( 1.0, VI.GetTimeout() );
	    CHECK_EQUAL( VI_ALARM_NONE, VI.ReadAlarms( pins ) );
	    CHECK_EQUAL( 1.0, VI.ReadDutyCycleCredit( pins ) );
	    CHECK_EQUAL( DPIN96_VRANGE_16V_MAX, VI.GetRailVmax( pins ) );
	    CHECK_EQUAL( DPIN96_VRANGE_16V_MIN, VI.GetRailVmin( pins ) );
	    CHECK_EQUAL( VI_ACCURACY_HIGH, VI.GetAccuracy( pins ) );


		// test again after sot
		dvrMgr->GetDriver("dpin96_ppmu")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
	}

  // no need to test using single pin to test get default values
  // test using single pin performed when testing get apis

} // TEST(Defaults)

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
  // run on simulator only
//  if (!isSim())
//    return;

	printf ("\n--- NoOp ---\n\n");
	// run both on simulator amd tester

	// test using pinlist
	PinML pins("pinGroup1");

// Config
	VI.SetConfig( pins, 0.0, 0.0, VI_CONFIG_PULSED );
	CHECK_EQUAL( DPIN96_VRANGE_16V_MAX, VI.GetConfigV( pins ) );
	CHECK_EQUAL( DPIN96_IRANGE_32MA_MAX, VI.GetConfigI( pins ) );
	CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode( pins ) );

	VI.SetConfig ( pins, 3.0, 0.01, VI_CONFIG_PULSED );
	CHECK_EQUAL( DPIN96_VRANGE_16V_MAX, VI.GetConfigV( pins ) );
	CHECK_EQUAL( DPIN96_IRANGE_32MA_MAX, VI.GetConfigI( pins ) );
	CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode( pins ) );

	VI.SetConfigIndependent( pins );
	CHECK_EQUAL( DPIN96_VRANGE_16V_MAX, VI.GetConfigV( pins ) );
	CHECK_EQUAL( DPIN96_IRANGE_32MA_MAX, VI.GetConfigI( pins ) );
	CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode( pins ) );

// Connect
	VI.ConnectDZ( pins, VI_MODE_REMOTE );
	CHECK_EQUAL( VI_DISCONNECTED, VI.GetConnectPath( pins ) );
	CHECK_EQUAL( VI_MODE_LOCAL, VI.GetConnectMode( pins ) );
	CHECK_EQUAL( VI_MODE_LOCAL, VI.GetConnectDZMode( pins ) );
	VI.Disconnect( pins);

	VI.SetSwitchMode( pins, VI_SWITCH_AUTO );
	CHECK_EQUAL( VI_SWITCH_HOT, VI.GetSwitchMode( pins ) );

	VI.Gate( pins, VI_GATE_OFF_LOZ );
	CHECK_EQUAL( VI_GATE_ON, VI.GetGateState( pins ) );

	enum { VIMeasureTriggerTypeSize = 2, VISourceTriggerTypeSize = 3 };
	VI_TRIGGER_TYPE triggerTypes[VISourceTriggerTypeSize] = {VI_TRIGGER_START, VI_TRIGGER_STEP, VI_TRIGGER_GATE};
	for (int mtdx = 0; mtdx < VIMeasureTriggerTypeSize; ++mtdx)
	{
	  VI.DisconnectMeasureTrigger(pins, triggerTypes[mtdx]);
	}
	for (int stdx = 0; stdx < VISourceTriggerTypeSize; ++stdx)
	{
	  VI.DisconnectSourceTrigger(pins, triggerTypes[stdx]);
	}

	  // Clamps
    VI.SetClampsI( pins, 0.01 );
    CHECK_CLOSE( DPIN96_IRANGE_32MA_MAX, VI.GetClampImax( pins ), 1e-10 );
    CHECK_CLOSE( DPIN96_IRANGE_32MA_MIN, VI.GetClampImin( pins ), 1e-10 );

// Measure
	VI.SetMeasureDelay( pins, 1.0e-3);
	VI.SetMeasureFilter( pins, VI_FILTER_LOW_PASS, 1.0);
    CHECK_CLOSE( 1.0e-3, VI.GetMeasureDelay( pins ), 1e-10 );
	CHECK_EQUAL( VI_FILTER_BYPASS, VI.GetMeasureFilterType( pins ) );
    CHECK_CLOSE( 1.0, VI.GetMeasureFilterFrequency( pins ), 1e-10 );

// Compensation
	VI.SetDefaultBandwidth( pins );

// Miscellaneous
	VI.WaitForCharge( pins );
	VI.SetRailsV( pins, DPIN96_VRANGE_16V_MAX, DPIN96_VRANGE_16V_MIN );
	VI.SetRailsV( pins, DPIN96_VRANGE_16V_MAX, DPIN96_VRANGE_16V_MIN, VI_RAILS_POSITIVE );
	VI.SetRailsV( pins, DPIN96_VRANGE_16V_MAX, DPIN96_VRANGE_16V_MIN, VI_RAILS_NEGATIVE );
	VI.SetRailsV( pins, DPIN96_VRANGE_16V_MAX, DPIN96_VRANGE_16V_MIN, VI_RAILS_BALANCED );
	VI.SetAccuracy( pins, VI_ACCURACY_LOW );
	CHECK_EQUAL( VI_ACCURACY_HIGH, VI.GetAccuracy( pins ) );
}

// Test the Constraints routines
TEST(Constraints)
{
	printf ("\n--- Constraints ---\n\n");
	// run both on simulator and tester

	// test using pinlist
	PinML pins("pinGroup1");
	FloatS1D fmin, fmax;

	// TODO no constraints test for enums?

	// Config
	VI.GetConstraints(pins, VI_CONSTR_CONFIG_V, fmax, fmin);
	CHECK(fmax == DPIN96_VRANGE_16V_MAX );
	CHECK(fmin == DPIN96_VRANGE_16V_MIN );

	VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, fmax, fmin);
	CHECK(fmax == DPIN96_IRANGE_32MA_MAX );
	CHECK(fmin == DPIN96_IRANGE_32MA_MIN );

	// Connect

	// Force
	// TODO use constants from .h
	VI.GetConstraints(pins, VI_CONSTR_VFORCE, fmax, fmin);
	CHECK(fmax == DPIN96_VRANGE_16V_MAX);
	CHECK(fmin == DPIN96_VRANGE_16V_MIN);

	VI.GetConstraints(pins, VI_CONSTR_IFORCE, fmax, fmin);
	CHECK(fmax == DPIN96_IRANGE_32MA);
	CHECK(fmin == - DPIN96_IRANGE_32MA);

	VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, fmax, fmin);
	CHECK(fmax ==  DPIN96_VRANGE_16V_MAX);
	CHECK(fmin ==  DPIN96_VRANGE_16V_MIN);

	VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
	CHECK(fmax == DPIN96_VRANGE_16V_MAX);
	CHECK(fmin == DPIN96_VRANGE_16V_MIN);

	VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
	CHECK(fmax ==  DPIN96_IRANGE_32MA_MAX);
	CHECK(fmin ==  DPIN96_IRANGE_32MA_MIN);

	VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
	CHECK(fmax ==  DPIN96_IRANGE_32MA_MAX);
	CHECK(fmin ==  DPIN96_IRANGE_32MA_MIN);

	//Measure
	VI.GetConstraints(pins, VI_CONSTR_VMEASURE, fmax, fmin);
	CHECK(fmax == DPIN96_VRANGE_8V);
	CHECK(fmin == -DPIN96_VRANGE_8V);

	VI.GetConstraints(pins, VI_CONSTR_IMEASURE, fmax, fmin);
	CHECK(fmax == DPIN96_IRANGE_32MA);
	CHECK(fmin == - DPIN96_IRANGE_32MA);

	UnsignedS1D nmax, nmin;
	VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, nmax, nmin);
	CHECK(nmax == 1024);
	CHECK(nmin == 1);

	VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
	CHECK(fmax == 10.5e-3 );
	CHECK(fmin == 0.0);


} // TEST(Constraints)

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate viDpin96PpmuEUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   viDpin96PpmuEUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
TEST(NegativeTests)
{
	// run on simulator only
	if (!isSim())
		return;

	printf ("\n--- NegativeTests ---\n\n");

	PinML pins("pinGroup1");

// Config - none

// Connect
	enum { VIConnectModeSize = 3, VIGateModeSize = 3, VIMeasTrigTypeSize = 2, VITrigTypeSize = 3 };

	VI_CONNECT_MODE modes[ VIConnectModeSize ] = { 	VI_MODE_REMOTE_HIZ,
													VI_MODE_VM,
													VI_MODE_THROUGH };
	VI.Connect( pins, VI_LOOPBACK, VI_MODE_LOCAL);
	for ( int mdx = 0; mdx < VIConnectModeSize; ++mdx )
		VI.Connect( pins, VI_TO_DUT, modes[ mdx ] );
	VI.ConnectMS( pins );
	VI.GetMSState( pins );
	VI.DisconnectMS( pins );
	VI.Gate( pins, VI_GATE_OFF_HIZ );

	VI_GATE_MODE gateModes[ VIGateModeSize ] = {	VI_GATE_NO_AUTO_OFF,
													VI_GATE_AUTO_OFF,
													VI_GATE_TRIGGERED};
	for ( int gdx = 0; gdx < VIGateModeSize; ++gdx )
		VI.SetGateMode( pins, gateModes[ gdx ] );
	VI.GetGateMode( pins );
	VI.SetGateTime( pins, 1.0);
	VI.GetGateTime( pins );

	VI_TRIGGER_TYPE trigTypes[VITrigTypeSize] = {	VI_TRIGGER_START,
													VI_TRIGGER_STEP,
													VI_TRIGGER_GATE };
	for ( int tdx = 0; tdx < VIMeasTrigTypeSize; ++tdx )
	{
		VI.ConnectMeasureTrigger( pins, trigTypes[ tdx ], "syncRef1");
		VI.GetMeasureTriggerConnectState( pins, trigTypes[ tdx ] );
		VI.GetMeasureTriggerSyncRef( pins, trigTypes[ tdx ] );
	}
	for ( int tdx = 0; tdx < VITrigTypeSize; ++tdx )
	{
		VI.ConnectSourceTrigger( pins, trigTypes[ tdx ], "syncRef1");
		VI.GetSourceTriggerConnectState( pins, trigTypes[ tdx ] );
		VI.GetSourceTriggerSyncRef( pins, trigTypes[ tdx ] );
	}

// Clamps - none

// Force - none

// Measure
	FloatM1D utlVoidM1D( pins.GetNumPins());
	utlVoidM1D = UTL_VOID;
	FloatM2D utlVoidM2D( pins.GetNumPins() );
	utlVoidM2D = UTL_VOID;

	VI.MeasureVdiffAverage( pins, pins, utlVoidM1D, 1.0 );
	VI.MeasureVdiffSamples( pins, pins, utlVoidM2D, 1.0 );

	enum { VIMeasTypeSize = 5 };

	VI_MEASURE_TYPE measTypes[ VIMeasTypeSize ] = { VI_MEASURE_RAIL_MAX,
													VI_MEASURE_RAIL_MIN,
													VI_MEASURE_MS_HS,
													VI_MEASURE_MS_LS,
													VI_MEASURE_VCHARGE };
	VI.StartMeasure( pins, VI_MEASURE_V, VI_MEASURE_SAMPLES );
	for ( int mdx = 0; mdx < VIMeasTypeSize; ++mdx )
		VI.StartMeasure( pins, measTypes[ mdx ], VI_MEASURE_AVERAGE );
	VI.StartMeasureDiff( pins, pins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, 7.0, 4, 1.0 );
	VI.StartMeasureDiff( pins, pins, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES, 7.0, 4, 1.0 );
	VI.GetMeasureRefPins();

// Ripple
	enum { VIRipPathSize = 5, VIRipModeSize = 2 };
	VI_RIPPLE_CONNECT_PATH ripPath[ VIRipPathSize ] = { VI_RIPPLE_TO_DUT,
														VI_RIPPLE_TO_DUT_DIFF,
														VI_RIPPLE_TO_ABUS,
														VI_RIPPLE_TO_ABUS_DIFF,
														VI_RIPPLE_SOURCE };
	VI_RIPPLE_MODE ripMode[ VIRipModeSize ] = {	VI_RIPPLE_NONINVERTED, VI_RIPPLE_INVERTED };
	for( int pdx = 0; pdx < VIRipPathSize; pdx ++ )
		for( int mdx = 0; mdx < VIRipModeSize; mdx ++ )
		{
			VI.ConnectRipple( pins, ripPath[ pdx ], ripMode[ mdx ] );
			VI.GetRippleConnectPath( pins );
			VI.GetRippleMode( pins );
			VI.DisconnectRipple( pins );
		}
	VI.SetRippleGain( pins, utlVoidM1D );
	VI.GetRippleGain( pins );

// Waveform
	enum { VIForceTypeSize = 2 };
	VI_FORCE_TYPE forceType[ VIForceTypeSize ] = { VI_FORCE_V, VI_FORCE_I };
	for( int fdx = 0; fdx < VIForceTypeSize; fdx ++ )
	{
		VI.DefineWaveform( "WaveForm", pins, forceType[ fdx ] );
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
    VI.GetWaveformRange( "WaveForm", pins );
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
    VI.LoadWaveform( "WaveForm", utlVoidM1D );
    VI.SelectWaveform( "WaveForm", pins, 1, 15 );
    VI.PrepareWaveform();
    VI.StartWaveform( pins );
    VI.StopWaveform( pins );
	PinM pin("pin10");
    VI.GetWaveformNames( pin );
    VI.DeleteWaveform( "WaveForm" );
    VI.DeleteAllWaveforms();

// Compensation
	enum { VICompTypeSize = 3 };
	VI_COMPENSATION_TYPE compType[ VICompTypeSize ] = { 	VI_COMP_MIN_RISE_TIME,
															VI_COMP_MIN_SETTLING_TIME,
															VI_COMP_MIN_OVERSHOOT };
	for( int cdx = 0; cdx < VICompTypeSize; cdx ++ )
	{
		VI.SetBandwidthV( pins, compType[ cdx ], 0.1 );
		VI.GetCompensationVType( pins );
	}
	VI.GetCompensationVCload( pins );
	VI.SetBandwidth( pins, utlVoidM1D );
	VI.GetBandwidth( pins );
	VI.SetAmmeterCompensation( pins, true );
	VI.SetAmmeterCompensation( pins, false );
	VI.GetAmmeterCompensationState( pins );
	VI.SetBandwidthFactors( pins, utlVoidM1D, utlVoidM1D, utlVoidM1D );
	VI.GetBandwidthFactors( pins, utlVoidM1D, utlVoidM1D, utlVoidM1D );

// Miscellaneous
	VI.EnableAutomaticRails( pins );
	VI.SetSource( pins, VI_SOURCE_VIS );
	VI.SetSource( pins, VI_SOURCE_PAS );
	VI.GetSource( pins );
}

// Test the Connect routines
TEST(Connect)
{
	printf ("\n--- Connect ---\n\n");
	// run both on simulator and tester

	// cout << "test using pinlist";
	PinML pins("pinGroup1");

	// have to test connect before disconnect, because of cached defaults
	VIConnectPathM1D path;
	VIConnectModeM1D modehs;
	VIConnectModeM1D models;

//	cout << "test VI.Connect(PinML, path, mode)";
	VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
	VI.ConnectDZ(pins, VI_MODE_LOCAL);
	path = VI.GetConnectPath( pins );
	modehs = VI.GetConnectMode( pins );
	models = VI.GetConnectDZMode( pins );
	if (!(path == VI_TO_DUT && modehs == VI_MODE_LOCAL && models == VI_MODE_LOCAL) || isVerbose)
		cout << " VI.Connect((" << pins << "), " << VI_TO_DUT << ", " << VI_MODE_LOCAL << ") but get(\n  path  (" << path << "),\n  modehs(" << modehs << "),\n  models(" << models << "))" << endl;
	CHECK(path == VI_TO_DUT && modehs == VI_MODE_LOCAL && models == VI_MODE_LOCAL);

	// test Disconnect
	// need to test modes?
	VI.Disconnect( pins );
	path = VI.GetConnectPath( pins );
	modehs = VI.GetConnectMode( pins );
	models = VI.GetConnectDZMode( pins );
	if (!(path == VI_DISCONNECTED && modehs == VI_MODE_LOCAL && models == VI_MODE_LOCAL) || isVerbose)
		cout << " VI.Disconnect(" << pins << ") but get(\n  path  (" << path << "),\n  modehs(" << modehs << "),\n  models(" << models << "))" << endl;
	CHECK(path == VI_DISCONNECTED && modehs == VI_MODE_LOCAL && models == VI_MODE_LOCAL);

//	cout << "test using single pin";
	for (int idx = 0; idx < pins.GetNumPins(); ++idx)
	{
		PinM pin(pins[idx]);
		VIConnectPathM1D path;
		VIConnectModeM1D modehs;
		VIConnectModeM1D models;

		// test VI.Connect(PinM, path, mode)
		VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);
		VI.ConnectDZ(pin, VI_MODE_LOCAL);
		path = VI.GetConnectPath( pins );
		modehs = VI.GetConnectMode( pins );
		models = VI.GetConnectDZMode( pins );
		VIConnectPathM1D setPath(pins.GetNumPins(), VI_DISCONNECTED);
		VIConnectModeM1D setMode(pins.GetNumPins(), VI_MODE_LOCAL);
		setPath[SITE_1][idx] = VI_TO_DUT;
		setPath[SITE_2][idx] = VI_TO_DUT;
		setMode[SITE_1][idx] = VI_MODE_LOCAL;
		setMode[SITE_2][idx] = VI_MODE_LOCAL;
		if (!(path == setPath && modehs == setMode && models == setMode) || isVerbose)
			cout << " VI.Connect((" << pin << "), " << VI_TO_DUT << ", " << VI_MODE_LOCAL << ") but get(\n  path  (" << path << "),\n  modehs(" << modehs << "),\n  models(" << models << "))" << endl;
		CHECK(path == setPath && modehs == setMode && models == setMode);

		// test by site ?

		// test Disconnect to restore the pin's setup to default
		VI.Disconnect(pin);
		path = VI.GetConnectPath( pins );
		modehs = VI.GetConnectMode( pins );
		models = VI.GetConnectDZMode( pins );
		if (!(path == VI_DISCONNECTED && modehs == VI_MODE_LOCAL && models == VI_MODE_LOCAL) || isVerbose)
		  cout << " VI.Disconnect(" << pins << ") but get(path(" << path << "), modehs(" << modehs << "), models(" << models << "))" << endl;
		CHECK(path == VI_DISCONNECTED && modehs == VI_MODE_LOCAL && models == VI_MODE_LOCAL);
	}

	VI.Disconnect( pins );

} // TEST(Connect)

// Test the Parallel and serial measure routines
TEST(Measure_SPR_129592)
{
	printf ("\n--- Measure Parallel / Serial ---\n\n");
	// run both on simulator and tester

	// test using pinlist
	PinML pins("grp_56_2K");	// R = 56.2e+3
	PinML mixPinGr("mixedGrp");
	PinML mixPins("mixPin");
	FloatM1D measuredAverage;
    FloatM2D measuredSamples;
    FloatM measG;
    double simValue;

	VI.Initialize( pins );
	VI.Initialize( mixPinGr );
	VI.Initialize( mixPins );
	VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
	VI.Connect(mixPinGr, VI_TO_DUT, VI_MODE_LOCAL);
	VI.Connect(mixPins, VI_TO_DUT, VI_MODE_LOCAL);

	// MEASURE_PARALLEL mode
	CHECK_EQUAL( MEASURE_PARALLEL, VI.GetMeasureMethod() );
	VI.ForceI( pins, 1.0e-4 );
	VI.MeasureIAverage (pins, measuredAverage, FloatM1D (pins.GetNumPins(), 1.0e-4 ));
	CHECK_CLOSE( 1.0e-4, measuredAverage, (1.0e-4) * TOLLERANCE );

	VI.MeasureVAverage ( pins, measuredAverage, FloatM1D (pins.GetNumPins(), 5.62 ) );
	CHECK_CLOSE( 5.62, measuredAverage, VOLTAGE_EPSILON);

	VI.SetMeasureDelay( pins, 1.28e-6 );
	VI.SetMeasureSamples( pins, 10 );

	VI.MeasureISamples (pins, measuredSamples, FloatM2D (pins.GetNumPins(), 2, 1.0e-4));
	CHECK_CLOSE( 1.0e-4, measuredSamples, (1.0e-4) * TOLLERANCE );

	VI.MeasureVSamples (pins, measuredSamples, FloatM2D (pins.GetNumPins(), 2, 5.62));
	CHECK_CLOSE( 5.62, measuredSamples, VOLTAGE_EPSILON);
	VI.SetMeasureSamples( pins, 1 );	// restore default value

	VI.ForceV( pins, 6.0 );
	VI.MeasureVAverage ( pins, measuredAverage, FloatM1D (pins.GetNumPins(), 6.0 ) );
	CHECK_CLOSE( 6.0, measuredAverage, VOLTAGE_EPSILON);

	measuredAverage.Resize( 0 );
	VI.ForceV( mixPinGr, 6.0 );
	VI.MeasureVAverage ( mixPinGr, measuredAverage, FloatM1D (mixPinGr.GetNumPins(), 6.0 ) );
	CHECK_CLOSE( 6.0, measuredAverage, VOLTAGE_EPSILON);
	simValue = mixPinGr.GetNumPins() * 6.0;
	VI.ReadMeasureGanged( mixPinGr, measG, simValue );
	CHECK_CLOSE( simValue, measG, VOLTAGE_EPSILON);

	measuredAverage.Resize( 0 );
	VI.ForceV( mixPins, 6.0 );
	VI.MeasureVAverage ( mixPins, measuredAverage, FloatM1D (mixPins.GetNumPins(), 6.0 ) );
	CHECK_CLOSE( 6.0, measuredAverage, VOLTAGE_EPSILON);

	VI.StartMeasure( mixPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 7, 10, 0.001 );
	VI.ReadMeasureAverage( mixPins, measuredAverage, FloatM1D (mixPins.GetNumPins(), 6.0 ) );
	CHECK_CLOSE( 6.0, measuredAverage, VOLTAGE_EPSILON);

	FloatM2D measuredSamplesRead;
	VI.StartMeasure( mixPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 7.0, 10, 1.28e-4 );
	VI.ReadMeasureSamples( mixPins, measuredSamplesRead, FloatM2D (mixPins.GetNumPins(), 2, 6.0 ) );
	CHECK_CLOSE( 6.0, measuredSamplesRead, VOLTAGE_EPSILON);
	VI.SetMeasureSamples( mixPins, 1 );	// restore default value

	VI.ClearMeasurements( pins );
	VI.ClearMeasurements( mixPinGr );
	VI.ClearMeasurements( mixPins );

	// MEASURE_SERIAL mode
	VI.SetMeasureMethod( MeasureMethodS( MEASURE_SERIAL ) );
	CHECK_EQUAL( MEASURE_SERIAL, VI.GetMeasureMethod() );
	VI.ForceI( pins, 1.0e-4 );
	measuredAverage.Resize( 0 );
	VI.MeasureIAverage (pins, measuredAverage, FloatM1D (pins.GetNumPins(), 1.0e-4 ));
	CHECK_CLOSE( 1.0e-4, measuredAverage, (1.0e-4) * TOLLERANCE );

	VI.MeasureVAverage ( pins, measuredAverage, FloatM1D (pins.GetNumPins(), 5.62 ) );
	CHECK_CLOSE( 5.62, measuredAverage, VOLTAGE_EPSILON);

	VI.SetMeasureSamples( pins, 10 );
	VI.MeasureVSamples (pins, measuredSamples, FloatM2D (pins.GetNumPins(), 2, 5.62));
	CHECK_CLOSE( 5.62, measuredSamples, VOLTAGE_EPSILON);
	VI.SetMeasureSamples( pins, 1 );	// restore default value

	VI.ForceV( pins, 6.0 );
	VI.MeasureVAverage ( pins, measuredAverage, FloatM1D (pins.GetNumPins(), 6.0 ) );
	CHECK_CLOSE( 6.0, measuredAverage, VOLTAGE_EPSILON);

	measuredAverage.Resize( 0 );
	VI.ForceV( mixPinGr, 6.0 );
	VI.MeasureVAverage ( mixPinGr, measuredAverage, FloatM1D (mixPinGr.GetNumPins(), 6.0 ) );
	CHECK_CLOSE( 6.0, measuredAverage, VOLTAGE_EPSILON);
	simValue = mixPinGr.GetNumPins() * 6.0;
	VI.ReadMeasureGanged( mixPinGr, measG, simValue );
	CHECK_CLOSE( simValue, measG, VOLTAGE_EPSILON);

	measuredAverage.Resize( 0 );
	VI.ForceV( mixPins, 6.0 );
	VI.MeasureVAverage ( mixPins, measuredAverage, FloatM1D (mixPins.GetNumPins(), 6.0 ) );
	CHECK_CLOSE( 6.0, measuredAverage, VOLTAGE_EPSILON);

// 	This part will be failed because VI.StartMeasure connect ADC only for first pin from
// 	the pinGroup in the serial mode.

//	VI.StartMeasure( mixPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 7, 10, 0.001 );
//	VI.ReadMeasureAverage( mixPins, measuredAverage, FloatM1D (mixPins.GetNumPins(), 6.0 ) );

//	VI.StartMeasure( mixPins, VI_MEASURE_V, VI_MEASURE_AVERAGE );
//	VI.ReadMeasureAverage( mixPins, measuredAverage, FloatM1D (mixPins.GetNumPins(), 6.0 ) );

	VI.Disconnect( mixPins );
	VI.Disconnect( mixPinGr );
        // Restore back the parallel measure method
	VI.SetMeasureMethod( MeasureMethodS( MEASURE_PARALLEL ) );
	CHECK_EQUAL( MEASURE_PARALLEL, VI.GetMeasureMethod() );

	VI.Disconnect( pins );
}

// Test the Clamp routines
TEST(Clamp_SPR_127975)
{
	printf ("\n--- Clamp ---\n\n");
	// run both on simulator and tester

	// test using pinlist
	PinML pins("grp_56_2K");	// R = 56.2e+3
	FloatM1D   measuredAverage;

	VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

	// Point N1
	VI.ForceI( pins, 1.0e-4 );
	VI.MeasureIAverage (pins, measuredAverage, FloatM1D (pins.GetNumPins(), 1.0e-4 ));
	CHECK_CLOSE( 1.0e-4, measuredAverage, (1.0e-4) * TOLLERANCE );

	VI.MeasureVAverage ( pins, measuredAverage, FloatM1D (pins.GetNumPins(), 5.62 ) );
	CHECK_CLOSE( 5.62, measuredAverage, VOLTAGE_EPSILON);

	VI.SetClampsV( pins, 5.0, 0.0 );
	VI.MeasureVAverage ( pins, measuredAverage, FloatM1D (pins.GetNumPins(), 5.0 ) );
	CHECK_CLOSE( 5.0, measuredAverage, VOLTAGE_EPSILON );
	CHECK_CLOSE( 5.0, VI.GetClampVmax( pins ), 1e-10 );
	CHECK_CLOSE( 0.0, VI.GetClampVmin( pins ), 1e-10 );

	// Point N2 & N3
	VI.ForceV( pins, 6.0 );
	VI.MeasureVAverage ( pins, measuredAverage, FloatM1D (pins.GetNumPins(), 6.0 ) );
	CHECK_CLOSE( 6.0, measuredAverage, VOLTAGE_EPSILON );

	VI.SetClampsV( pins, 4.0, 0.0 );
	VI.MeasureVAverage ( pins, measuredAverage, FloatM1D (pins.GetNumPins(), 6.0 ) );
	CHECK_CLOSE( 6.0, measuredAverage, VOLTAGE_EPSILON );
	CHECK_CLOSE( 4.0, VI.GetClampVmax( pins ), 1e-10 );
	CHECK_CLOSE( 0.0, VI.GetClampVmin( pins ), 1e-10 );

	// Point N4
	VI.ForceI( pins, 1.0e-4 );
	VI.MeasureVAverage ( pins, measuredAverage, FloatM1D (pins.GetNumPins(), 4.0 ) );
	CHECK_CLOSE( 4.0, measuredAverage, VOLTAGE_EPSILON);

	VI.Disconnect( pins );
}

// Test the Force routines
TEST(Force)
{
	printf ("\n--- Force ---\n\n");
	// run both on simulator and tester

	// test using pinlist
	PinML pins("pinGroup1");

	VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
	// Test ForceV
	int const vrangeLen = 4;
	double vforces[vrangeLen] = {	-0.9, 6.0, -0.8, 10.0 };
	double vranges[vrangeLen] = {	1.0, 7, 0, 11	};
	double vcacheranges[vrangeLen] = {	7.0, 7, 7.0, 12.0	};
	for (int vdx = 0; vdx < vrangeLen; ++vdx)
	{
		double force = vforces[vdx];
		double range = vranges[vdx];
		double cacherange = vcacheranges[vdx];

	// Test VI.ForceV( Pins, VForce )
		VI.ForceV(pins, force);
		FloatM1D vforce = VI.GetForceV( pins );
		FloatM1D vrange = VI.GetForceVRange( pins );
		if (!(vforce == force && vrange == cacherange) || isVerbose)
			cout << " VI.ForceV((" << pins << "), " << force << "), but get(\n  ForceV     (" << force << "),\n  ForceVRange(" << vrange << "))" << endl;
		CHECK(vforce == force && vrange == cacherange);

	// Test ForceV(PinML, FloatM1D, FloatM1D)
		VI.ForceV(pins, force, range);
		vforce = VI.GetForceV( pins );
		vrange = VI.GetForceVRange( pins );
		if (!(vforce == force && vrange == cacherange) || isVerbose)
			cout << " VI.ForceV((" << pins << "), " << force << ", " << range << "), but get(\n  ForceV     (" << vforce << "),\n  ForceVRange(" << vrange << "))" << endl;
		CHECK(vforce == force && vrange == cacherange);

	// Test Force(Pins, ForceType, ForceValue, ForceRange, ClampValue)
		VI.Force(pins, VI_FORCE_V, force, range, 0.0);
		vforce = VI.GetForceV( pins );
		vrange = VI.GetForceVRange( pins );
		if (!(vforce == force && vrange == cacherange) || isVerbose)
			cout << " VI.ForceV((" << pins << "), " << force << ", " << range << "), but get(\n  ForceV     (" << vforce << "),\n  ForceVRange(" << vrange << "))" << endl;
		CHECK(vforce == force && vrange == cacherange);
	} // for (int vdx = 0; vdx < vrangeLen - 1; ++vdx)

	// reset
	dvrMgr->GetDriver("dpin96_ppmu")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

	// Test ForceI
	int const irangeLen = 8;
	double vClamps[irangeLen] = {	0.8, 0.9, 0.5, 0.7, 0.6, 0.9, 0.4, 0.3 };
	double iforces[irangeLen] = {	0.0, 3.0e-6, -16.0e-6, 68.0e-6, -410.1e-6, 1.0e-3, 5.0e-3, -19.0e-3};
	double iranges[irangeLen] = {	DPIN96_IRANGE_2UA,
									DPIN96_IRANGE_8UA,
									DPIN96_IRANGE_32UA,
									DPIN96_IRANGE_128UA,
									DPIN96_IRANGE_512UA,
									DPIN96_IRANGE_2MA,
									DPIN96_IRANGE_8MA,
									DPIN96_IRANGE_32MA	};
	int const vclampLen = 4;

	double vclamps[vclampLen] = {	-0.7, 1.5, 0.2, 0.9 };
	for (int idx = 0; idx < irangeLen; ++idx)
	{
		double force = iforces[idx];
		double range = iranges[idx];

	// Test ForceI(Pins, Iforce)
		VI.SetClampsV( pins, vClamps[ idx ], -vClamps[ idx ]);
		VI.ForceI( pins, force );
		FloatM1D iforce = VI.GetForceI( pins );
		FloatM1D irange = VI.GetForceIRange( pins );
		if (!(iforce == force && irange == range) || isVerbose)
			cout << " VI.ForceI((" << pins << "), " << force << "), range=" << range << " but get(\n  ForceI     (" << iforce << "),\n  ForceIRange(" << irange << "))" << endl;
		CHECK(iforce == force && irange == range);
		CHECK_CLOSE( vClamps[ idx ], VI.GetClampVmax( pins ), 1e-10);
		CHECK_CLOSE( -vClamps[ idx ], VI.GetClampVmin( pins ), 1e-10);

		if (force)
		{
			VI.ForceI(pins, -force);
			iforce = VI.GetForceI( pins );
			irange = VI.GetForceIRange( pins );
			if (!(iforce == -force && irange == range) || isVerbose)
				cout << " VI.ForceI((" << pins << "), " << -force << "), range=" << range << " but get(\n  ForceI     (" << iforce << "),\n  ForceIRange(" << irange << "))" << endl;
			CHECK(iforce == -force && irange == range);
		} // if (force)

	// Test ForceI(Pins, Iforce, Irange)
		VI.ForceI(pins, force, force + 10e-9);
		iforce = VI.GetForceI( pins );
		irange = VI.GetForceIRange( pins );
		if (!(iforce == force && irange == range) || isVerbose)
			cout << " VI.ForceI((" << pins << "), " << force << ", " << (force + 10e-9) << "), range=" << range << " but get(\n  ForceI     (" << iforce << "),\n  ForceIRange(" << irange << "))" << endl;
		CHECK(iforce == force && irange == range);

		if (force)
		{
			VI.ForceI(pins, -force, -force - 10e-9);
			iforce = VI.GetForceI( pins );
			irange = VI.GetForceIRange( pins );
			if (!(iforce == -force && irange == range) || isVerbose)
				cout << " VI.ForceI((" << pins << "), " << -force << ", " << (-force - 10e-9) << "), range=" << range << " but get(\n  ForceI     (" << iforce << "),\n  ForceIRange(" << irange << "))" << endl;
			CHECK(iforce == -force && irange == range);
		} // if (force)

		for (int vdx = 1; vdx < vclampLen; vdx+= 2)
		{
			int jdx = irangeLen - vdx;
			force = iforces[jdx];
			range = iranges[jdx];

		// Test Force(Pins, ForceType, ForceValue, ForceRange, ClampValue)
			VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamps[vdx]);
			iforce = VI.GetForceI( pins );
			irange = VI.GetForceIRange( pins );
			FloatM1D vclampmax = VI.GetClampVmax( pins );
			FloatM1D vclampmin = VI.GetClampVmin( pins );
			if (!(iforce == force && irange == range &&
					vclampmax == vclamps[vdx] && vclampmin == -vclamps[vdx]) || isVerbose)
				cout << " VI.Force((" << pins << "), VI_FORCE_I, " << force << ", " << (force + 10e-9) << ", " << vclamps[vdx] << "), rangehw=" << range << " but get(\n  ForceI     (" << iforce << "),\n  ForceIRange(" << irange << "),\n  ClampVmax  (" << vclampmax << "),\n  ClampVmin  (" << vclampmin << "))" << endl;
			CHECK(iforce == force && irange == range &&
					vclampmax == vclamps[vdx] && vclampmin == -vclamps[vdx]);

		// Test Force(Pins, ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue)
			VI.Force(pins, VI_FORCE_I, force, force + 10e-9, vclamps[vdx], vclamps[vdx-1]);
			iforce = VI.GetForceI( pins );
			irange = VI.GetForceIRange( pins );
			vclampmax = VI.GetClampVmax( pins );
			vclampmin = VI.GetClampVmin( pins );
			if (!(iforce == force && irange == range &&
					vclampmax == vclamps[vdx] && vclampmin == vclamps[vdx-1]) || isVerbose)
				cout << " VI.Force((" << pins << "), VI_FORCE_I, " << force << ", " << (force + 10e-9) << ", " << vclamps[vdx] << ", " << vclamps[vdx-1] << "), rangehw=" << range << " but get(\n  ForceI     (" << iforce << "),\n  ForceIRange(" << irange << "),\n  ClampVmax  (" << vclampmax << "),\n  ClampVmin  (" << vclampmin << "))" << endl;
			CHECK(iforce == force && irange == range &&
					vclampmax == vclamps[vdx] && vclampmin == vclamps[vdx-1]);
		} // for (int vdx = 0; vdx < vclampLen; vdx++ ) clamps iterration
	} // for (int idx = 0; idx < irangeLen - 1; ++idx) ranges and forces iteration
	VI.Disconnect( pins );
} // TEST(Force)

TEST( Measure )
{
	PinML pins("grp_750K");

	//if(DEBUG_FLAG)
	printf ("\n--- Measure ---\n\n");

	VI.Initialize( pins );
	VI.InitializeMeasure( pins );
	VI.Connect( pins, VI_TO_DUT, VI_MODE_LOCAL );

	VI.SetInvalidMeasureValue( pins, 2e10 );	// Change default value
	CHECK_CLOSE( 2e10, VI.GetInvalidMeasureValue( pins), 1.0e-6 );
	VI.SetInvalidMeasureValue( pins, 2e33 );	// Restore default value
	CHECK_CLOSE( 2e33, VI.GetInvalidMeasureValue( pins), 1.0e-6 );

	VI.SetMeasureVRange( pins, 8.0 );	// Change default value
	CHECK_CLOSE( DPIN96_VRANGE_8V, VI.GetMeasureVRange( pins ), 1.0e-6 );

	VI.SetMeasureIRange( pins, 12.0e-6 );	// Change default value
	CHECK_CLOSE( 32.0e-6, VI.GetMeasureIRange( pins ), 1.0e-6 );
	VI.SetMeasureIRange( pins, DPIN96_IRANGE_DFLT );	// Restore default value
	CHECK_CLOSE( DPIN96_IRANGE_DFLT, VI.GetMeasureIRange( pins ), 1.0e-6 );

	VI.SetMeasureSamples( pins, 10 );
	CHECK_EQUAL( 10, VI.GetMeasureSamples( pins ) );

	VI.SetMeasureDelay( pins, 0.1e-3 );
	CHECK_CLOSE( 0.1e-3, VI.GetMeasureDelay( pins ), 1.0e-6 );

	VI.SetMeasureFilter( pins, VI_FILTER_BYPASS, 0.1 );
	CHECK_CLOSE( 0.1, VI.GetMeasureFilterFrequency( pins ), 1.0e-6 );

	FloatM1D   measuredAverageM;
	double simValue;
	PinML pins47("grp_4_7K");
	VI.Initialize( pins47 );
	VI.Connect( pins47, VI_TO_DUT, VI_MODE_LOCAL );
	for( double n = 1.0; n < 5.0; n += 1.0)
	{
		VI.ForceV (pins47, n, 6.0 );
		VI.MeasureVAverage (pins47, measuredAverageM, FloatM1D (pins47.GetNumPins(), n ));
		CHECK_CLOSE( n, measuredAverageM, VOLTAGE_EPSILON);
		simValue = n / ( 4700 );
		VI.SetMeasureIRange( pins47, simValue * 1.1 );
		VI.MeasureIAverage (pins47, measuredAverageM, FloatM1D (pins47.GetNumPins(), simValue ));
		CHECK_CLOSE( simValue, measuredAverageM, simValue * TOLLERANCE );
	}
	measuredAverageM.Resize( 0 );

	VI.SetInvalidMeasureValue (pins, 123456789.0);
	FloatM1D invalid = VI.GetInvalidMeasureValue ( pins );
	CHECK(invalid == 123456789.0);

	double iForce = 5.0e-6;
	VI.ForceI(pins, iForce, 1.1 * iForce );
	CHECK_CLOSE( iForce, VI.GetForceI( pins ), iForce * TOLLERANCE );
	VI.MeasureIAverage (pins, measuredAverageM, FloatM1D (pins.GetNumPins(), iForce ) );
	CHECK_CLOSE( iForce, measuredAverageM, iForce * TOLLERANCE );
	CHECK_EQUAL( VI_MEASURE_I, VI.GetMeasureType( pins ) );
	CHECK_EQUAL( VI_MEASURE_AVERAGE, VI.GetMeasureMode( pins ) );

	iForce = 4.0e-6;
	VI.ForceI(pins, iForce, 1.1 * iForce );
	CHECK_CLOSE( iForce, VI.GetForceI( pins ), iForce * TOLLERANCE );

	VI.InitializeMeasure( pins );
	CHECK_CLOSE( DPIN96_IRANGE_DFLT, VI.GetMeasureIRange ( pins ), 1e-10 );
	CHECK_CLOSE( DPIN96_VRANGE_8V, VI.GetMeasureVRange ( pins ), 1e-10 );
	CHECK_EQUAL( 1, VI.GetMeasureSamples( pins ) );
	CHECK_CLOSE( 0.0, VI.GetMeasureDelay( pins ), 1.0e-6 );
	CHECK_CLOSE( 2e33, VI.GetInvalidMeasureValue( pins ), 1.0e-6 );
	CHECK_EQUAL( MEASURE_PARALLEL, VI.GetMeasureMethod() );

	VI.Disconnect ( pins47 );
	VI.Disconnect ( pins );
} // TEST(Measure)

// Test the miscellaneous routines
TEST(Miscellaneous)
{
	// run both on simulator and tester

	PinML pins("pinGroup1");

	//if(DEBUG_FLAG)
	printf ("\n--- Miscellaneous ---\n\n");

	VI.SetTimeout( 0.001 );
	CHECK_EQUAL( 0.001, VI.GetTimeout() );
	VI.SetTimeout( 1.0 );
	VI.Wait( pins );
	CHECK_EQUAL( VI_ALARM_NONE, VI.ReadAlarms( pins ) );
	CHECK_EQUAL( 1.0, VI.ReadDutyCycleCredit( pins ) );
	CHECK_EQUAL( DPIN96_VRANGE_16V_MAX, VI.GetRailVmax( pins ) );
	CHECK_EQUAL( DPIN96_VRANGE_16V_MIN, VI.GetRailVmin( pins ) );
	VI.SetAccuracy( pins, VI_ACCURACY_HIGH);
	CHECK_EQUAL( VI_ACCURACY_HIGH, VI.GetAccuracy( pins ) );
	FloatM1D outputResistanceM1D = VI.ReadOutputResistance(pins);
	CHECK_CLOSE(5.0, outputResistanceM1D, 5.0);
//	cout << "Output Resistance = " << outputResistanceM1D << endl;
}
