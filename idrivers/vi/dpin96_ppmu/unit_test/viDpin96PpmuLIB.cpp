//-----------------------------------------------------------------------------
// TestDPIN96Lib.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the dpin96_ppmu driver.
// Requires a tester with at least 2 dd1096_16 and 1 dd1096_32 boards, in order to pass.
// The TestDPIN96.uno file must be adjusted to match the dpin96 boards in the
// particular tester.
//
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>

#include "DPIN96.h"

#include "unit_test/LtxUtso.h"

#include "cosmlib/numeric/Random.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace std;

// Product Spec Values
//
// These values are copied from dpin96_ppmu.h to ensure against accidental updating of the specification with no test error.
// Spec values must be updated in dpin96_ppmu.h and here when a spec change is intended.

#define DPIN96_PPMU_VRANGE_8V          DPIN96_VRANGE_8V_PPMU_MAX  // Spec (cache) oriented range value
#define DPIN96_PPMU_VRANGE_8V_MIN      DPIN96_VRANGE_8V_MIN
#define DPIN96_PPMU_VRANGE_8V_MAX      DPIN96_VRANGE_8V_PPMU_MAX
#define DPIN96_PPMU_VRANGE_12V         DPIN96_VRANGE_16V_MAX        // Defacto cache oriented range value = 12.0V
#define DPIN96_PPMU_VRANGE_12V_MIN     DPIN96_VRANGE_16V_MIN        // Defacto product Spec = -2.0V (Spec says -1V but users depend on -2.0V.)
#define DPIN96_PPMU_VRANGE_12V_MAX     DPIN96_VRANGE_16V_MAX        // Defacto Product Spec = 12V (Spec says 11V but users depend on 12V.)
#define DPIN96_PPMU_VRANGE_DFLT        DPIN96_PPMU_VRANGE_8V      // Spec (cache) oriented range value
#define DPIN96_PPMU_IRANGE_DFLT        DPIN96_IRANGE_128UA        // Spec (cache) and Venus oriented range value

#define DPIN96_PPMU_VCLAMP             DPIN96_PPMU_VRANGE_12V     // Spec (cache) oriented range value
#define DPIN96_PPMU_VCLAMP_MIN         DPIN96_PPMU_VRANGE_12V_MIN
#define DPIN96_PPMU_VCLAMP_MAX         DPIN96_PPMU_VRANGE_12V_MAX

#define DPIN96_PPMU_VRANGE_DFLT        DPIN96_PPMU_VRANGE_8V
#define DPIN96_PPMU_IRANGE_DFLT        DPIN96_IRANGE_128UA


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

  //------------------------------------------------------------------------------
  bool isHUT() {
      static bool val = UTL::SYS.GetProgramFileName().Length() != 0;
      return val;
  }

}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6433, 0, 100))); // PPMU_Fixture
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
	char const pinname16[] = "pinGroup16";
	char const pinname32[] = "pinGroup32";
	char const pinname64[] = "pinGroup64";
	char const IU_NAME_16[] = "dd1096_16";
	char const IU_NAME_32[] = "dd1096_32";
	char const IU_NAME_64[] = "dd1096_64";
	char const drivername[] = "dpin96_ppmu";

//	PinML pins16(pinname16);
	int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IU_NAME_16);
	UTL_AddValidationTypes(pinname16, &hwType, 1);

	hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IU_NAME_32);
	UTL_AddValidationTypes(pinname32, &hwType, 1);

	hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IU_NAME_64);
	UTL_AddValidationTypes(pinname64, &hwType, 1);
	dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);
}

// Test the default status values
TEST(Defaults)
{
  Sites mySites(NO_SITES);
  mySites += SITE_1;
  mySites += SITE_2;
  RunTime.SetActiveSites(mySites); // just run the first two sites for all of the tests.  run all four sites just in the last test.
  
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
		CHECK_CLOSE( DPIN96_PPMU_VRANGE_12V_MAX, VI.GetConfigV( pins ), 1e-10 );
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
		CHECK_CLOSE( DPIN96_PPMU_VCLAMP_MAX, VI.GetClampVmax( pins ), 1e-10 );
		CHECK_CLOSE( DPIN96_PPMU_VCLAMP_MIN, VI.GetClampVmin( pins ), 1e-10 );
		CHECK_EQUAL( VI_FORCE_R, VI.GetForceType( pins ) );
		CHECK_CLOSE( 0.0, VI.GetForceV( pins ), 1e-10 );
		CHECK_CLOSE( DPIN96_PPMU_VRANGE_DFLT, VI.GetForceVRange( pins ), 1e-10 );
		CHECK_CLOSE( 0.0, VI.GetForceI( pins ), 1e-10 );
		CHECK_CLOSE( DPIN96_PPMU_IRANGE_DFLT, VI.GetForceIRange( pins ), 1e-10 );

	// Measure
		CHECK_CLOSE( UTL_FAIL_VALUE, VI.GetInvalidMeasureValue( pins ), 1e-10 );
		CHECK_CLOSE( DPIN96_PPMU_VRANGE_8V, VI.GetMeasureVRange( pins ), 1e-10 );
		CHECK_CLOSE( DPIN96_PPMU_IRANGE_DFLT, VI.GetMeasureIRange( pins ), 1e-10 );
		CHECK_EQUAL( 1, VI.GetMeasureSamples( pins ) );
		CHECK_CLOSE( 0.0, VI.GetMeasureDelay( pins ), 1e-10 );
		CHECK_EQUAL( VI_FILTER_BYPASS, VI.GetMeasureFilterType( pins ) );
		CHECK_CLOSE( 0.0, VI.GetMeasureDelay( pins ), 1e-10 );
		CHECK_EQUAL( MEASURE_PARALLEL, VI.GetMeasureMethod() );

	// Misc
	    CHECK_EQUAL( 1.0, VI.GetTimeout() );
	    CHECK_EQUAL( VI_ALARM_NONE, VI.ReadAlarms( pins ) );
	    CHECK_EQUAL( 1.0, VI.ReadDutyCycleCredit( pins ) );
	    CHECK_EQUAL( DPIN96_PPMU_VRANGE_12V_MAX, VI.GetRailVmax( pins ) );
	    CHECK_EQUAL( DPIN96_PPMU_VRANGE_12V_MIN, VI.GetRailVmin( pins ) );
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
	CHECK_EQUAL( DPIN96_PPMU_VRANGE_12V_MAX, VI.GetConfigV( pins ) );
	CHECK_EQUAL( DPIN96_IRANGE_32MA_MAX, VI.GetConfigI( pins ) );
	CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode( pins ) );

	VI.SetConfig ( pins, 3.0, 0.01, VI_CONFIG_PULSED );
	CHECK_EQUAL( DPIN96_PPMU_VRANGE_12V_MAX, VI.GetConfigV( pins ) );
	CHECK_EQUAL( DPIN96_IRANGE_32MA_MAX, VI.GetConfigI( pins ) );
	CHECK_EQUAL( VI_CONFIG_CONTINUOUS, VI.GetConfigMode( pins ) );

	VI.SetConfigIndependent( pins );
	CHECK_EQUAL( DPIN96_PPMU_VRANGE_12V_MAX, VI.GetConfigV( pins ) );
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
	VI.SetRailsV( pins, DPIN96_PPMU_VRANGE_12V_MAX, DPIN96_PPMU_VRANGE_12V_MIN );
	VI.SetRailsV( pins, DPIN96_PPMU_VRANGE_12V_MAX, DPIN96_PPMU_VRANGE_12V_MIN, VI_RAILS_POSITIVE );
	VI.SetRailsV( pins, DPIN96_PPMU_VRANGE_12V_MAX, DPIN96_PPMU_VRANGE_12V_MIN, VI_RAILS_NEGATIVE );
	VI.SetRailsV( pins, DPIN96_PPMU_VRANGE_12V_MAX, DPIN96_PPMU_VRANGE_12V_MIN, VI_RAILS_BALANCED );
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
	CHECK(fmax == DPIN96_PPMU_VRANGE_12V_MAX );
	CHECK(fmin == DPIN96_PPMU_VRANGE_12V_MIN );

	VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, fmax, fmin);
	CHECK(fmax == DPIN96_IRANGE_32MA_MAX );
	CHECK(fmin == DPIN96_IRANGE_32MA_MIN );

	// Connect

	// Force
	// TODO use constants from .h
	VI.GetConstraints(pins, VI_CONSTR_VFORCE, fmax, fmin);
	CHECK(fmax == DPIN96_PPMU_VRANGE_12V_MAX);
	CHECK(fmin == DPIN96_PPMU_VRANGE_12V_MIN);

	VI.GetConstraints(pins, VI_CONSTR_IFORCE, fmax, fmin);
	CHECK(fmax == DPIN96_IRANGE_32MA_MAX);
	CHECK(fmin == DPIN96_IRANGE_32MA_MIN);

	VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MAX, fmax, fmin);
	CHECK(fmax ==  DPIN96_PPMU_VRANGE_12V_MAX);
	CHECK(fmin ==  DPIN96_PPMU_VRANGE_12V_MIN);

	VI.GetConstraints(pins, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
	CHECK(fmax == DPIN96_PPMU_VRANGE_12V_MAX);
	CHECK(fmin == DPIN96_PPMU_VRANGE_12V_MIN);

	VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
	CHECK(fmax ==  DPIN96_IRANGE_32MA_MAX);
	CHECK(fmin ==  DPIN96_IRANGE_32MA_MIN);

	VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
	CHECK(fmax ==  DPIN96_IRANGE_32MA_MAX);
	CHECK(fmin ==  DPIN96_IRANGE_32MA_MIN);

	// SPR 144141: Restore check to orinal check for testprogram compatibility.
	VI.GetConstraints(pins, VI_CONSTR_VMEASURE, fmax, fmin);
	CHECK(fmax == DPIN96_VRANGE_8V);
	CHECK(fmin == -DPIN96_VRANGE_8V);

	VI.GetConstraints(pins, VI_CONSTR_IMEASURE, fmax, fmin);
	CHECK(fmax == DPIN96_IRANGE_32MA_MAX);
	CHECK(fmin == DPIN96_IRANGE_32MA_MIN);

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
	if (!isSim() || isHUT())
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
	ConnectStateM1D csv = VI.GetMSState( pins );
    CHECK(csv == (int)UTL_VOID_VALUE);
	VI.DisconnectMS( pins );
	VI.Gate( pins, VI_GATE_OFF_HIZ );

	VI_GATE_MODE gateModes[ VIGateModeSize ] = {	VI_GATE_NO_AUTO_OFF,
													VI_GATE_AUTO_OFF,
													VI_GATE_TRIGGERED};
	for ( int gdx = 0; gdx < VIGateModeSize; ++gdx )
		VI.SetGateMode( pins, gateModes[ gdx ] );
	VIGateModeM1D gmv = VI.GetGateMode( pins );
    CHECK(gmv == (int)UTL_VOID_VALUE);
	VI.SetGateTime( pins, 1.0);
	FloatM1D fv = VI.GetGateTime( pins );
    CHECK(fv == UTL_VOID_VALUE);

	VI_TRIGGER_TYPE trigTypes[VITrigTypeSize] = {	VI_TRIGGER_START,
													VI_TRIGGER_STEP,
													VI_TRIGGER_GATE };
	UnitTestSetupObjects setupObjects("SyncTable1");
	CHECK(setupObjects.Valid());
	DIGITAL.ConnectSyncRefTrigger(
      "Sync1", "mixPin", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

    for ( int tdx = 0; tdx < VIMeasTrigTypeSize; ++tdx )
	{
		VI.ConnectMeasureTrigger( pins, trigTypes[ tdx ], "Sync1");
		csv = VI.GetMeasureTriggerConnectState( pins, trigTypes[ tdx ] );
        CHECK(csv == (int)UTL_VOID_VALUE);
		StringS1D sv = VI.GetMeasureTriggerSyncRef( pins, trigTypes[ tdx ] );
        CHECK(sv == "");
	}
	for ( int tdx = 0; tdx < VITrigTypeSize; ++tdx )
	{
		VI.ConnectSourceTrigger( pins, trigTypes[ tdx ], "Sync1");
		csv = VI.GetSourceTriggerConnectState( pins, trigTypes[ tdx ] );
        CHECK(csv == (int)UTL_VOID_VALUE);
		StringS1D sv = VI.GetSourceTriggerSyncRef( pins, trigTypes[ tdx ] );
        CHECK(sv == "");
	}
	DIGITAL.DisconnectSyncRef("Sync1");


// Force

        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

        // Test ForceV

        double orig_force = 0.0;
        double orig_range = DPIN96_PPMU_VRANGE_8V;

        VI.ForceV(pins, orig_force);

        const int vrangeLen = 4;
        double vforces[vrangeLen] = {   -0.9, 6.0, -0.8, 10.0 };
        double vranges[vrangeLen] = {   0.8, -5.9, -0.7, 9.9     };
        FloatM1D vforce;
        FloatM1D vrange;

        for (int vdx = 0; vdx < vrangeLen; ++vdx)
        {
                double force = vforces[vdx];
                double range = vranges[vdx];

                // Test ForceV(PinML, FloatM1D, FloatM1D)
                VI.ForceV(pins, force, range);
                vforce = VI.GetForceV( pins );
                vrange = VI.GetForceVRange( pins );
                if (!((vforce == orig_force) && (vrange == orig_range)) || isVerbose)
                         cout << " VI.ForceV((" << pins << "), " << force << ", " << range << "), should fail, but changes state to (\n  ForceV     (" << vforce << "),\n  ForceVRange(" << vrange << "))" << endl;
                CHECK((vforce == orig_force) && (vrange == orig_range));

                // Test ForceV(PinML, FloatM1D, FloatM1D)
                VI.ForceV(pins, force, -range);
                vforce = VI.GetForceV( pins );
                vrange = VI.GetForceVRange( pins );
                if (!((vforce == orig_force) && (vrange == orig_range)) || isVerbose)
                        cout << " VI.ForceV((" << pins << "), " << force << ", " << -range << "), should fail, but changes state to (\n  ForceV     (" << vforce << "),\n  ForceVRange(" << vrange << "))" << endl;
                CHECK((vforce == orig_force) && (vrange == orig_range));
        } // for (int vdx = 0; vdx < vrangeLen - 1; ++vdx)

        // Test ForceI

        orig_force = 0.0;
        orig_range = DPIN96_IRANGE_2UA;
        FloatM1D iforce;
        FloatM1D irange;

        VI.ForceI(pins, orig_force, orig_range);



        const int irangeLen = 4;
        double iforces[vrangeLen] = {   -1.5e-6, 300e-6, -9e-3, 33e-3 };
        double iranges[vrangeLen] = {   1e-6, -200e-6, -8e-3, 35e-3 };

        for (int idx = 0; idx < irangeLen; ++idx)
        {
                 double force = iforces[idx];
                 double range = iranges[idx];

                 // Test ForceI(PinML, FloatM1D, FloatM1D)
                 VI.ForceI(pins, force, range);
                 iforce = VI.GetForceI( pins );
                 irange = VI.GetForceIRange( pins );
                 if (!((iforce == orig_force) && (irange == orig_range)) || isVerbose)
                          cout << " VI.ForceI((" << pins << "), " << force << ", " << range << "), should fail, but changes state to (\n  ForceI     (" << iforce << "),\n  ForceIRange(" << irange << "))" << endl;
                 CHECK((iforce == orig_force) && (irange == orig_range));

                 // Test ForceI(PinML, FloatM1D, FloatM1D)
                 VI.ForceI(pins, force, -range);
                 iforce = VI.GetForceI( pins );
                 irange = VI.GetForceIRange( pins );
                 if (!((iforce == orig_force) && (irange == orig_range)) || isVerbose)
                         cout << " VI.ForceI((" << pins << "), " << force << ", " << -range << "), should fail, but changes state to (\n  ForceI     (" << iforce << "),\n  ForceIRange(" << irange << "))" << endl;
                 CHECK((iforce == orig_force) && (irange == orig_range));
         } // for (int idx = 0; idx < irangeLen; ++idx)


// Clamps - none

         // Test Current Clamps

         double origMaxClamp = 32e-3;
         double origMinClamp = -32e-3;
         FloatM1D iClampMax;
         FloatM1D iClampMin;

         VI.Force(pins, VI_FORCE_V, 0.0, 7.0, origMaxClamp);

         VI.SetClampsI(pins, 20e-3, FloatM(UTL_VOID));
         iClampMax = VI.GetClampImax( pins );
         iClampMin = VI.GetClampImin( pins );
         if (!((iClampMax == origMaxClamp) && (iClampMin == origMinClamp)) || isVerbose)
                  cout << " VI.SetClampsI(pins, 20e-3, FloatM(UTL_VOID), 0.0), should fail, but changes state to (\n  ClampIMax     (" << iClampMax << "),\n  ClampIMin(" << iClampMin << "))" << endl;
         CHECK((iClampMax == origMaxClamp) && (iClampMin == origMinClamp));

         VI.SetClampsI(pins, FloatM(UTL_VOID), -20e-3);
         iClampMax = VI.GetClampImax( pins );
         iClampMin = VI.GetClampImin( pins );
         if (!((iClampMax == origMaxClamp) && (iClampMin == origMinClamp)) || isVerbose)
                  cout << " VI.SetClampsI(pins, FloatM(UTL_VOID), -20e-3), should fail, but changes state to (\n  ClampIMax     (" << iClampMax << "),\n  ClampIMin(" << iClampMin << "))" << endl;
         CHECK((iClampMax == origMaxClamp) && (iClampMin == origMinClamp));

         const int iclamplen = 5;
         double iClampMaxValues[iclamplen] = {   2.00e-6, -3.01e-3, -6e-3,  32e-3,  33e-3 };
         double iClampMinValues[iclamplen] = {   2.01e-6, -3.00e-3, -5e-3, -33e-3, -32e-3 };


         for (int icdx = 0; icdx < iclamplen; ++icdx)
         {
                 double maxClamp = iClampMaxValues[icdx];
                 double minClamp = iClampMinValues[icdx];

                 // Test SetClampsI(PinML, FloatM1D, FloatM1D)
                 VI.SetClampsI(pins, maxClamp, minClamp);
                 iClampMax = VI.GetClampImax( pins );
                 iClampMin = VI.GetClampImin( pins );
                 if (!((iClampMax == origMaxClamp) && (iClampMin == origMinClamp)) || isVerbose)
                          cout << " VI.SetClampsI((" << pins << "), " << maxClamp << ", " << minClamp << "), should fail, but changes state to (\n  ClampIMax     (" << iClampMax << "),\n  ClampIMin(" << iClampMin << "))" << endl;
                 CHECK((iClampMax == origMaxClamp) && (iClampMin == origMinClamp));
         } // for (int idx = 0; idx < irangeLen; ++idx)

         // Test Voltage Clamps

         origMaxClamp = 7.0;
         origMinClamp = -1.0;
         FloatM1D vClampMax;
         FloatM1D vClampMin;

         VI.Force(pins, VI_FORCE_I, 0.0, 32e-3, origMaxClamp, origMinClamp);

         VI.SetClampsV(pins, 6.0, FloatM(UTL_VOID));
         vClampMax = VI.GetClampVmax( pins );
         vClampMin = VI.GetClampVmin( pins );
         if (!((vClampMax == origMaxClamp) && (vClampMin == origMinClamp)) || isVerbose)
                 cout << " VI.SetClampsV(pins, 6.0, FloatM(UTL_VOID)), should fail, but changes state to (\n  ClampVMax     (" << vClampMax << "),\n  ClampVMin(" << vClampMin << "))" << endl;
                 CHECK((vClampMax == origMaxClamp) && (vClampMin == origMinClamp));

         CHECK((vClampMax == origMaxClamp) && (vClampMin == origMinClamp));

         VI.SetClampsV(pins, FloatM(UTL_VOID), 0.0);
         vClampMax = VI.GetClampVmax( pins );
         vClampMin = VI.GetClampVmin( pins );
         if (!((vClampMax == origMaxClamp) && (vClampMin == origMinClamp)) || isVerbose)
                cout << " VI.SetClampsV(pins, FloatM(UTL_VOID), 0.0), should fail, but changes state to (\n  ClampVMax     (" << vClampMax << "),\n  ClampVMin(" << vClampMin << "))" << endl;
         CHECK((vClampMax == origMaxClamp) && (vClampMin == origMinClamp));

         int const vclamplen = 5;
         double vClampMaxValues[vclamplen] = { 1.1, -0.5, -1.0,  12.0, 12.01 };
         double vClampMinValues[vclamplen] = { 1.1, -0.5,  7.0, -2.01,  -2.0 };


         for (int vcdx = 0; vcdx < vclamplen; ++vcdx)
         {
                 double maxClamp = vClampMaxValues[vcdx];
                 double minClamp = vClampMinValues[vcdx];

                 // Test SetClampsV(PinML, FloatM1D, FloatM1D)
                 VI.SetClampsV(pins, maxClamp, minClamp);
                 vClampMax = VI.GetClampVmax( pins );
                 vClampMin = VI.GetClampVmin( pins );
                 if (!((vClampMax == origMaxClamp) && (vClampMin == origMinClamp)) || isVerbose)
                          cout << " VI.SetClampsV((" << pins << "), " << maxClamp << ", " << minClamp << "), should fail, but changes state to (\n  ClampVMax     (" << vClampMax << "),\n  ClampVMin(" << vClampMin << "))" << endl;
                 CHECK((vClampMax == origMaxClamp) && (vClampMin == origMinClamp));
         } // for (int vdx = 0; vdx < vrangeLen; ++vdx)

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
			VIRippleConnectPathM1D rcv = VI.GetRippleConnectPath( pins );
            CHECK(rcv == (int)UTL_VOID_VALUE);
			VIRippleModeM1D rmv = VI.GetRippleMode( pins );
            CHECK(rmv == (int)UTL_VOID_VALUE);
			VI.DisconnectRipple( pins );
		}
	VI.SetRippleGain( pins, utlVoidM1D );
	fv = VI.GetRippleGain( pins );
    CHECK(fv == UTL_VOID_VALUE);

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
	VI.EnableAutomaticRails( pins );
	VI.SetSource( pins, VI_SOURCE_VIS );
	VI.SetSource( pins, VI_SOURCE_PAS );
	VISourceM1D srcv = VI.GetSource( pins );
    CHECK(srcv == (int)UTL_VOID_VALUE);

// Test Sequence

// SPR 143517: ForceV using Sequencer should fail for DIGITAL PPMU
/*
 * This test behaves differently on Phx and Diamond, so I need to figure out how to handle this in
 * the error files.
 *
	static bool first_run = true;

	if (first_run)
	        first_run = false;
	else
	        SEQ.DeleteAll();

        orig_force   = 0.0;
        orig_range   = 7.0;
        origMaxClamp = 32e-3;
        origMinClamp = -32e-3;
        VI.Force(pins, VI_FORCE_V, orig_force, orig_range, origMaxClamp, origMinClamp);

        SEQ.SetTimeout(100e-3);
        SEQ.BeginRecording ("Vi_Sequence_ForceV");
                 VI.Initialize(pins);
                 VI.InitializeMeasure(pins);
                 VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
                 VI.ForceV(pins, 1.0);
                 VI.ForceV(pins, 3.0, 4.0);
                 VI.Force(pins, VI_FORCE_V, 4.0, 8.0, 10e-3, -10e-3);
                 VI.SetClampsI(pins, 20e-3, -20e-3);

                 vforce    = VI.GetForceV( pins );
                 vrange    = VI.GetForceVRange( pins );
                 iClampMax = VI.GetClampImax( pins );
                 iClampMin = VI.GetClampImin( pins );
                 SEQ.Wait(3e-3);// faster than TIME.Wait
         SEQ.EndRecording ();

         SEQ.SetTimeout(100e-3);
         SEQ.Start ("Vi_Sequence_ForceV");
         if(SEQ.Wait())  SEQ.Stop();

         vforce    = VI.GetForceV( pins );
         vrange    = VI.GetForceVRange( pins );
         iClampMax = VI.GetClampImax( pins );
         iClampMin = VI.GetClampImin( pins );

         if (!((vforce == orig_force) && (vrange == orig_range) && (iClampMax == origMaxClamp) && (iClampMin == origMinClamp)) || isVerbose)
                 cout << " All VI commands for DIGITAL PPMU in the VI.SEQUENCE should fail, but changes state to (\n  ForceV     (" << vforce << "),\n  ForceVRange     (" << vrange << "),\n  ClampIMax     (" << iClampMax << "),\n  ClampIMin     (" << iClampMin << "))" << endl;
         CHECK((vforce == orig_force) && (vrange == orig_range) && (iClampMax == origMaxClamp) && (iClampMin == origMinClamp));

         orig_force   = 0.0;
         orig_range   = 32e-3;
         origMaxClamp = 7.0;
         origMinClamp = -1.0;
         VI.Force(pins, VI_FORCE_I, orig_force, orig_range, origMaxClamp, origMinClamp);

         SEQ.SetTimeout(100e-3);
	 SEQ.BeginRecording ("Vi_Sequence_ForceI");
                VI.Initialize(pins);
                VI.InitializeMeasure(pins);
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
                VI.ForceI(pins, 1e-6);
                VI.ForceI(pins, 3e-6, 10e-6);
                VI.Force(pins, VI_FORCE_I, 5e-6, 15e-6, 5.0, -0.5);
                VI.SetClampsV(pins, 6.0, 0.0);
                iforce = VI.GetForceI( pins );
                irange = VI.GetForceIRange( pins );
                vClampMax = VI.GetClampVmax( pins );
                vClampMin = VI.GetClampVmin( pins );
	        SEQ.Wait(3e-3);// faster than TIME.Wait
	 SEQ.EndRecording ();

	 SEQ.SetTimeout(100e-3);
	 SEQ.Start ("Vi_Sequence_ForceI");
	 if(SEQ.Wait())  SEQ.Stop();

         iforce = VI.GetForceI( pins );
         irange = VI.GetForceIRange( pins );
         vClampMax = VI.GetClampVmax( pins );
         vClampMin = VI.GetClampVmin( pins );

         if (!((iforce == orig_force) && (irange == orig_range) && (vClampMax == origMaxClamp) && (vClampMin == origMinClamp)) || isVerbose)
                cout << " All VI commands for DIGITAL PPMU the VI.SEQUENCE should fail, but changes state to (\n  ForceI     (" << iforce << "),\n  ForceIRange("     << irange << "),\n  ClampVMax     (" << vClampMax << "),\n  ClampVMin     (" << vClampMin << "))" << endl;
         CHECK((iforce == orig_force) && (irange == orig_range) && (vClampMax == origMaxClamp) && (vClampMin == origMinClamp));
*/

}

// Digital pins are one-based
TEST(DigitalPinBase)
{
  int pinIdx(0);
  int adapterChanExpect[2][2] = { {4, 36}, {5, 37} };
  PinM pin("pin10");
  IntM chans(pin.GetSlotChannel());
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
  //std::cout << "DPIN96 GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;

  PinML pins("pin10+pin20");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
    //std::cout << "DPIN96 GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
  }

  int chanExpects[4] = {4, 36, 5, 37};
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  utl_IPinMLIter ipinItr;
  int chanId(0);
  for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
    int chan = (*ipinItr).GetBoardChannel();
    CHECK_EQUAL(chanExpects[chanId], chan);
    //std::cout << "DPIN96 GetBoardChannel, IPinML: chan = " << chan << std::endl;
  }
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

	// SHN - VI.MeasureISamples and VI.MeasureVSamples are not supposed to work for PPMU for any digital instrument, therefor removing the test for them
	//VI.MeasureISamples (pins, measuredSamples, FloatM2D (pins.GetNumPins(), 2, 1.0e-4));
	//CHECK_CLOSE( 1.0e-4, measuredSamples, (1.0e-4) * TOLLERANCE );

	//VI.MeasureVSamples (pins, measuredSamples, FloatM2D (pins.GetNumPins(), 2, 5.62));
	//CHECK_CLOSE( 5.62, measuredSamples, VOLTAGE_EPSILON);
	VI.SetMeasureSamples( pins, 1 );	// restore default value

	VI.ForceV( pins, 6.0 );
	VI.MeasureVAverage ( pins, measuredAverage, FloatM1D (pins.GetNumPins(), 6.0 ) );
	CHECK_CLOSE( 6.0, measuredAverage, VOLTAGE_EPSILON);

	//measuredAverage.Resize( 0 );
	
	VI.Initialize( mixPinGr );
	VI.Connect(mixPinGr, VI_TO_DUT, VI_MODE_LOCAL);
	VI.SetMeasureDelay( mixPinGr, 12.8e-6 );
	VI.SetMeasureSamples( mixPinGr, 100 );
	VI.ForceI( mixPinGr, 1.0e-3 );

	measuredAverage.Resize( mixPinGr.GetNumPins() );
	VI.ForceV( mixPinGr, 6.0 );
	//std::cout << "before first mixPinGr measure" << endl;
	VI.MeasureVAverage ( mixPinGr, measuredAverage, FloatM1D (mixPinGr.GetNumPins(), 6.0 ) );
	//std::cout << "after first mixPinGr measure" << endl;
	CHECK_CLOSE( 6.0, measuredAverage, VOLTAGE_EPSILON);
	
	VI.MeasureIAverage ( mixPinGr, measuredAverage, FloatM1D (mixPinGr.GetNumPins(), 1.0e-3 ) );
	VI.MeasureVAverage ( mixPinGr, measuredAverage, FloatM1D (mixPinGr.GetNumPins(), 6.0 ) );
	simValue = mixPinGr.GetNumPins() * 6.0;
	VI.ReadMeasureGanged( mixPinGr, measG, simValue );
	CHECK_CLOSE( simValue, measG, VOLTAGE_EPSILON);

	//measuredAverage.Resize( 0 );
	measuredAverage.Resize( mixPins.GetNumPins() );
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
	//VI.MeasureVSamples (pins, measuredSamples, FloatM2D (pins.GetNumPins(), 2, 5.62));
	//CHECK_CLOSE( 5.62, measuredSamples, VOLTAGE_EPSILON);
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
	BoolM1D result( pins.GetNumPins());

	VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

	// Point N1
	VI.ForceI( pins, 1.0e-4 );
	VI.MeasureIAverage (pins, measuredAverage, FloatM1D (pins.GetNumPins(), 1.0e-4 ));
	CHECK_CLOSE( 1.0e-4, measuredAverage, (1.0e-4) * TOLLERANCE );

	VI.MeasureVAverage ( pins, measuredAverage, FloatM1D (pins.GetNumPins(), 5.62 ) );
	CHECK_CLOSE( 5.62, measuredAverage, VOLTAGE_EPSILON);

	VI.SetClampsV( pins, 5.0, 0.0 );
	TIME.Wait(20e-6); // Avoid occassional fail. This delay fit with user scenario(details in SPR134819).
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

	// SPR 142647: Test disable IClamps using VI.SetClampsI

	result = VI.SetClampsI( pins,  FloatM(UTL_VOID), FloatM(UTL_VOID) ); // nominal initial values

	CHECK( result == UTL_VOID );
	CHECK_CLOSE( DPIN96_IRANGE_32MA_MAX, VI.GetClampImax ( pins ), 1.0e-6 );
	CHECK_CLOSE( DPIN96_IRANGE_32MA_MIN, VI.GetClampImin ( pins ), 1.0e-6 );

	// Point N4
	VI.ForceI( pins, 1.0e-4 );
	VI.MeasureVAverage ( pins, measuredAverage, FloatM1D (pins.GetNumPins(), 4.0 ) );
	CHECK_CLOSE( 4.0, measuredAverage, VOLTAGE_EPSILON);

	// SPR 142647: Test disable VClamps using VI.SetClampsV

	result = VI.SetClampsV ( pins,  FloatM(UTL_VOID), FloatM(UTL_VOID) ); // nominal initial values

	CHECK( result == UTL_VOID );
	CHECK_CLOSE( DPIN96_PPMU_VRANGE_12V_MAX,  VI.GetClampVmax ( pins ), 1.0e-6 );
	CHECK_CLOSE( DPIN96_PPMU_VRANGE_12V_MIN,  VI.GetClampVmin ( pins ), 1.0e-6 );

	// SPR 162273: VClamps get lost when switching to FV mode and back to FI
	{
		FloatM1D v_sda;
		FloatM1D v_sda_clamp;
		PinML SDA_FX1 = pins;
		int numPins = SDA_FX1.GetNumPins();

		// set vclamps
		VI.SetClampsV(SDA_FX1, 3.4 V, -0.5 V);
		TIME.Wait(1e-3);

		// FIMV with vclamps prioly set
		VI.ForceI(SDA_FX1, 1e-4);
		VI.MeasureVAverage(SDA_FX1, v_sda, 3.4);
		CHECK_CLOSE( 3.4, v_sda, 0.1);


		// FV disables vclamps
		VI.ForceV(SDA_FX1, 2 V);
		TIME.Wait(1e-3);
		v_sda_clamp = VI.GetClampVmax ( SDA_FX1 );

		// FIMV with vclamps restored
		VI.ForceI(SDA_FX1, 1e-4);
		VI.MeasureVAverage(SDA_FX1, v_sda, 3.4);
		CHECK_CLOSE( 3.4, v_sda, 0.1);

		// SPR168406: VClamps reinited at sot/eot and Initialize
		// FV disables vclamps
		VI.ForceV(pins, 2 V);

		// imitate eot/sot
		// Warning: cannot test after eot only because sot is required for hw setup
		std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
		char const *const sysDrvName((!testerType.compare("DMD")) ? "dmd_system" : (!testerType.compare("PHX")) ? "system_phx" : 0);
		CHECK(0 != sysDrvName);
		dvrMgr->GetDriver(sysDrvName)->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
		dvrMgr->GetDriver("dpin96_ppmu")->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
		dvrMgr->GetDriver(sysDrvName)->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
		dvrMgr->GetDriver("dpin96_ppmu")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

		// FIMV with defaulted vclamps
		VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
		VI.ForceI(pins, 1e-4);
		VI.MeasureVAverage(pins, v_sda, 5.6);
		CHECK_CLOSE(5.6, v_sda, 0.5); // default vclamps

		// recondition vclamps, FV disables vclamps
		VI.SetClampsV(pins, 3.4 V, -0.5 V);
		VI.ForceI(pins, 1e-4);
		VI.MeasureVAverage(pins, v_sda, 3.4);
		CHECK_CLOSE(3.4, v_sda, 0.1); // user vclamps
		VI.ForceV(pins, 2 V);

		VI.Initialize(pins);

		// FIMV with defaulted vclamps
		VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
		VI.ForceI(pins, 1e-4);
		VI.MeasureVAverage(pins, v_sda, 5.6);
		CHECK_CLOSE(5.6, v_sda, 0.5); // default vclamps
	}

	VI.Disconnect(pins);
}

// Test the Force routines
TEST(Force)
{

	printf ("\n--- Force ---\n\n");

	double force;
	double range;
	double clampmax;
	double clampmin;
	double cacherange;
        FloatM1D vforce, vrange, vclampmax, vclampmin;
        FloatM1D iforce, irange, iclampmax, iclampmin;
        VIForceTypeM1D forceType;

	// run both on simulator and tester

	// test using pinlist
	PinML pins("pinGroup1");
	BoolM1D result( pins.GetNumPins());

	VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
	// Test ForceV
	int const vrangeLen = 4;
	double iclampmaxs[vrangeLen] = {  50e-6,  500e-6,  3e-3, 32e-3};
	double iclampmins[vrangeLen] = { -30e-6, -600e-6, -8e-3, -30e-3};
	double vforces[vrangeLen] = {	-0.9, 6.0, -0.8, 10.0 };
	double vranges[vrangeLen] = {	 1.0, 7.0, 1.0, 11.0	};
	double vcacheranges[vrangeLen] = { DPIN96_PPMU_VRANGE_8V, DPIN96_PPMU_VRANGE_8V, DPIN96_PPMU_VRANGE_8V, DPIN96_PPMU_VRANGE_12V	};
	for (int vdx = 0; vdx < vrangeLen; ++vdx)
	{
		force = vforces[vdx];
		range = vranges[vdx];
		cacherange = vcacheranges[vdx];
		clampmax = iclampmaxs[vdx];
		clampmin = iclampmins[vdx];

	// Test VI.ForceV( Pins, VForce )
		VI.ForceV(pins, force);
		vforce = VI.GetForceV( pins );
		vrange = VI.GetForceVRange( pins );
		if (!((vforce == force) && (vrange == cacherange)) || isVerbose)
			cout << " VI.ForceV((" << pins << "), " << force << "), but get(\n  ForceV     (" << force << "),\n  ForceVRange(" << vrange << "))" << endl;
		CHECK((vforce == force) && (vrange == cacherange));

	// Test ForceV(PinML, FloatM1D, FloatM1D)
		VI.ForceV(pins, force, range);
		vforce = VI.GetForceV( pins );
		vrange = VI.GetForceVRange( pins );
		if (!((vforce == force) && (vrange == cacherange)) || isVerbose)
			cout << " VI.ForceV((" << pins << "), " << force << ", " << range << "), but get(\n  ForceV     (" << vforce << "),\n  ForceVRange(" << vrange << "))" << endl;
		CHECK((vforce == force) && (vrange == cacherange));

	// Test Force(Pins, ForceType, ForceValue, ForceRange, ClampMaxValue)
		VI.Force(pins, VI_FORCE_V, force, range, clampmax);
		vforce    = VI.GetForceV( pins );
		vrange    = VI.GetForceVRange( pins );
		iclampmax = VI.GetClampImax( pins );
		iclampmin = VI.GetClampImin( pins );
		if (!((vforce == force) && (vrange == cacherange) && (iclampmax == clampmax) && (iclampmin == -clampmax)) || isVerbose)
			cout << " VI.ForceV(" << pins << ", " << force << ", " << range << ". " << clampmax << "), but get(\n  ForceV     (" << vforce << "),\n  ForceVRange(" << vrange << "),\n  ClampIMax(" << iclampmax << "),\n  ClampIMin(" << iclampmin << ") )" << endl;
		CHECK((vforce == force) && (vrange == cacherange) && (iclampmax == clampmax) && (iclampmin == -clampmax));

	// Test Force(Pins, ForceType, ForceValue, ForceRange, ClampMaxValue ClampMinValue)
		VI.Force(pins, VI_FORCE_V, force, range, clampmax, clampmin);
		vforce = VI.GetForceV( pins );
		vrange = VI.GetForceVRange( pins );
	        iclampmax = VI.GetClampImax( pins );
	        iclampmin = VI.GetClampImin( pins );
		if (!((vforce == force) && (vrange == cacherange) && (iclampmax == clampmax) && (iclampmin == clampmin)) || isVerbose)
		                        cout << " VI.ForceV((" << pins << ", " << force << ", " << range << ". " << clampmax << ". " << clampmin << "), but get(\n  ForceV     (" << vforce << "),\n  ForceVRange(" << vrange << "),\n  ClampIMax(" << iclampmax << "),\n  ClampIMin(" << iclampmin << ") )" << endl;
		                CHECK((vforce == force) && (vrange == cacherange) && (iclampmax == clampmax) && (iclampmin == clampmin));
	} // for (int vdx = 0; vdx < vrangeLen - 1; ++vdx)

	// SPR 142647: Force V with Disabled IClamps (IClamps do not exist for DPIN96 but interface must work for devices with IClamps.)

	force = 0.3;
	range = 6.0;

	cacherange = DPIN96_PPMU_VRANGE_8V;

	result = VI.Force ( pins, VI_FORCE_V, force, range, FloatM(UTL_VOID), FloatM(UTL_VOID) ); // nominal initial values

	forceType = VI.GetForceType( pins);
	vforce = VI.GetForceV( pins);
	vrange = VI.GetForceVRange( pins );
	CHECK( forceType == VI_FORCE_V );
	CHECK(result == UTL_VOID );
	CHECK_CLOSE( force, vforce, 1.0e-6 );
	CHECK_CLOSE( cacherange, vrange, 1.0e-6 );
	iclampmax = VI.GetClampImax ( pins);
	iclampmin = VI.GetClampImin ( pins );
	CHECK_CLOSE( DPIN96_IRANGE_32MA_MIN, iclampmin, 1.0e-6 );
	CHECK_CLOSE( DPIN96_IRANGE_32MA_MAX, iclampmax, 1.0e-6 );


	// reset
	dvrMgr->GetDriver("dpin96_ppmu")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

	// Test ForceI
	int const irangeLen = 8;
	double vClamps[irangeLen] = {  0.8, 0.9, 0.5, 0.7, 0.6, 0.9, 0.4, 0.3 };
	double iforces[irangeLen]    = { 0.0, 3.0e-6, -16.0e-6, 68.0e-6, -410.1e-6, 1.0e-3, 5.0e-3, -19.0e-3};
	double iranges[irangeLen]    = {	DPIN96_IRANGE_2UA,
						DPIN96_IRANGE_8UA,
						DPIN96_IRANGE_32UA,
						DPIN96_IRANGE_128UA,
						DPIN96_IRANGE_512UA,
						DPIN96_IRANGE_2MA,
						DPIN96_IRANGE_8MA,
						DPIN96_IRANGE_32MA	};
	int const vclampLen = 4;
	double vclamps[vclampLen] = {	-0.7, 1.0, 0.2, 0.9 };


	for (int idx = 0; idx < irangeLen; ++idx)
	{
		force     = iforces[idx];
		range     = iranges[idx];
		clampmax  = vClamps[idx];
		clampmin  = -clampmax;

	// Test ForceI(Pins, Iforce)
		VI.SetClampsV( pins, clampmax, clampmin);
		VI.ForceI( pins, force );
		iforce = VI.GetForceI( pins );
		irange = VI.GetForceIRange( pins );
		if (!(iforce == force && irange == range) || isVerbose)
			cout << " VI.ForceI((" << pins << "), " << force << "), range=" << range << " but get(\n  ForceI     (" << iforce << "),\n  ForceIRange(" << irange << "))" << endl;
		CHECK(iforce == force && irange == range);
		CHECK_CLOSE( clampmax, VI.GetClampVmax( pins ), 1e-10);
		CHECK_CLOSE( clampmin, VI.GetClampVmin( pins ), 1e-10);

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
		VI.ForceI(pins, force, force);
		iforce = VI.GetForceI( pins );
		irange = VI.GetForceIRange( pins );
		if (!(iforce == force && irange == range) || isVerbose)
			cout << " VI.ForceI((" << pins << "), " << force << ", " << force << "), range=" << range << " but get(\n  ForceI     (" << iforce << "),\n  ForceIRange(" << irange << "))" << endl;
		CHECK(iforce == force && irange == range);

		if (force)
		{
			VI.ForceI(pins, -force, -force);
			iforce = VI.GetForceI( pins );
			irange = VI.GetForceIRange( pins );
			if (!(iforce == -force && irange == range) || isVerbose)
				cout << " VI.ForceI((" << pins << "), " << -force << ", " << -force << "), range=" << range << " but get(\n  ForceI     (" << iforce << "),\n  ForceIRange(" << irange << "))" << endl;
			CHECK(iforce == -force && irange == range);
		} // if (force)

		for (int vdx = 1; vdx < vclampLen; vdx+= 2)
		{
			int jdx = irangeLen - vdx;
			force = iforces[jdx];
			range = iranges[jdx];
			clampmax = vclamps[vdx];
			clampmin = vclamps[vdx-1];

		// Test Force(Pins, ForceType, ForceValue, ForceRange, ClampValue)
			VI.Force(pins, VI_FORCE_I, force, force, clampmax);
			iforce = VI.GetForceI( pins );
			irange = VI.GetForceIRange( pins );
			FloatM1D vclampmax = VI.GetClampVmax( pins );
			FloatM1D vclampmin = VI.GetClampVmin( pins );
			if (!(iforce == force && irange == range &&
					vclampmax == clampmax && vclampmin == -clampmax) || isVerbose)
				cout << " VI.Force((" << pins << "), VI_FORCE_I, " << force << ", " << force << ", " << clampmax << "), rangehw=" << range << " but get(\n  ForceI     (" << iforce << "),\n  ForceIRange(" << irange << "),\n  ClampVmax  (" << vclampmax << "),\n  ClampVmin  (" << vclampmin << "))" << endl;
			CHECK(iforce == force && irange == range &&
					vclampmax == clampmax && vclampmin == -clampmax);

		// Test Force(Pins, ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue)
			VI.Force(pins, VI_FORCE_I, force, force, clampmax, clampmin);
			iforce = VI.GetForceI( pins );
			irange = VI.GetForceIRange( pins );
			vclampmax = VI.GetClampVmax( pins );
			vclampmin = VI.GetClampVmin( pins );
			if (!(iforce == force && irange == range &&
					vclampmax == clampmax && vclampmin == clampmin) || isVerbose)
				cout << " VI.Force((" << pins << "), VI_FORCE_I, " << force << ", " << force << ", " << clampmax << ", " << clampmin << "), rangehw=" << range << " but get(\n  ForceI     (" << iforce << "),\n  ForceIRange(" << irange << "),\n  ClampVmax  (" << vclampmax << "),\n  ClampVmin  (" << vclampmin << "))" << endl;
			CHECK(iforce == force && irange == range &&
					vclampmax == clampmax && vclampmin == clampmin);
		} // for (int vdx = 0; vdx < vclampLen; vdx++ ) clamps iterration
	} // for (int idx = 0; idx < irangeLen - 1; ++idx) ranges and forces iteration


	// SPR 142647: Force I with Disabled VClamps
	force = 3e-6;
	range = 5e-6;
	cacherange = DPIN96_IRANGE_8UA;

	result = VI.Force ( pins, VI_FORCE_I, force, range, FloatM(UTL_VOID), FloatM(UTL_VOID) ); // nominal initial values

	forceType = VI.GetForceType( pins);
	iforce = VI.GetForceI( pins);
	irange = VI.GetForceIRange( pins );
	CHECK( forceType == VI_FORCE_I );
	CHECK( result == UTL_VOID );
	CHECK_CLOSE( force, iforce, 1.0e-6 );
	CHECK_CLOSE( cacherange, irange, 1.0e-6 );
	vclampmax = VI.GetClampVmax ( pins);
	vclampmin = VI.GetClampVmin ( pins );
	CHECK_CLOSE( DPIN96_PPMU_VRANGE_12V_MAX, vclampmax, 1.0e-6 );
	CHECK_CLOSE( DPIN96_PPMU_VRANGE_12V_MIN, vclampmin, 1.0e-6 );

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

	VI.SetMeasureVRange( pins, DPIN96_PPMU_VRANGE_8V );	// Change default value
	CHECK_CLOSE( DPIN96_PPMU_VRANGE_8V, VI.GetMeasureVRange( pins ), 1.0e-6 );

	VI.SetMeasureIRange( pins, 12.0e-6 );	// Change default value
	CHECK_CLOSE( DPIN96_IRANGE_32UA, VI.GetMeasureIRange( pins ), 1.0e-6 );

	VI.SetMeasureSamples( pins, 10 );
	CHECK_EQUAL( 10, VI.GetMeasureSamples( pins ) );

	VI.SetMeasureDelay( pins, 0.1e-3 );
	CHECK_CLOSE( 0.1e-3, VI.GetMeasureDelay( pins ), 1.0e-6 );

	VI.SetMeasureFilter( pins, VI_FILTER_BYPASS, 0.1 );
	CHECK_CLOSE( 0.1, VI.GetMeasureFilterFrequency( pins ), 1.0e-6 );

	VI.SetMeasureMethod(MEASURE_SERIAL);
	CHECK_EQUAL( MEASURE_SERIAL, VI.GetMeasureMethod() );

	VI.ForceV(pins, 0.1);

	FloatM1D measIrng =  VI.GetMeasureIRange ( pins );

	// SPR 143607: Prove that VI.InitializeMeasure does full initialization when forcing voltage
	VI.InitializeMeasure( pins );
	CHECK_CLOSE( DPIN96_PPMU_IRANGE_DFLT, VI.GetMeasureIRange ( pins ), 1e-10 );
	CHECK_CLOSE( DPIN96_PPMU_VRANGE_8V, VI.GetMeasureVRange ( pins ), 1e-10 );
	CHECK_EQUAL( 1, VI.GetMeasureSamples( pins ) );
	CHECK_CLOSE( 0.0, VI.GetMeasureDelay( pins ), 1.0e-6 );
	CHECK_CLOSE( UTL_FAIL_VALUE, VI.GetInvalidMeasureValue( pins ), 1.0e-6 );
	CHECK_EQUAL( MEASURE_PARALLEL, VI.GetMeasureMethod() );

	FloatM1D   measuredAverageM;
	double simValue;
	PinML pins47("grp_4_7K");
	VI.Initialize( pins47 );
	VI.Connect( pins47, VI_TO_DUT, VI_MODE_LOCAL );
	for( double n = 1.0; n < 5.0; n += 1.0)
	  {
		VI.SetMeasureSamples( pins47, (int)n);
		VI.ForceV (pins47, n, 6.0 );
		VI.MeasureVAverage (pins47, measuredAverageM, FloatM1D (pins47.GetNumPins(), n ));
		CHECK_CLOSE( n, measuredAverageM, VOLTAGE_EPSILON);
		simValue = n / ( 4700 );
		VI.SetMeasureIRange( pins47, simValue * 1.1 );
		VI.MeasureIAverage (pins47, measuredAverageM, FloatM1D (pins47.GetNumPins(), simValue ));
		CHECK_CLOSE( simValue, measuredAverageM, simValue * TOLLERANCE );
	}
	measuredAverageM.Resize( 0 );
	
	PinML pins4_7("grp_4_7K");
	PinML pins56_2("grp_56_2K");
	PinML pins324("grp_324");
	PinML pins750("grp_750K");
	PinML lotsOPins = pins4_7+pins56_2+pins324+pins750;
	FloatM1D vals4_7(pins4_7.GetNumPins());
	FloatM1D vals56_2(pins56_2.GetNumPins());
	FloatM1D vals324(pins324.GetNumPins());
	FloatM1D vals750(pins750.GetNumPins());
	//FloatM1D lotsOVals(pins4_7.GetNumPins() + pins56_2.GetNumPins() + pins324.GetNumPins() + pins750.GetNumPins());
	VI.Initialize( lotsOPins );
	VI.Connect( lotsOPins, VI_TO_DUT, VI_MODE_LOCAL );
	VI.SetMeasureIRange( pins324, DPIN96_IRANGE_32MA);   //the default 128uA range is too small for 324ohm forceVoltage to have enough current to force 1V
	        
	for( double n = 1.0; n < 5.0; n += 1.0)
	  {
		VI.SetMeasureSamples( pins4_7, (int)n);
		VI.SetMeasureSamples( pins56_2, (int)n+1);
		VI.SetMeasureSamples( pins324, (int)n+2);
		VI.SetMeasureSamples( pins750, (int)n+3);
		vals4_7 =  n / ( 4700 );
		simValue = n / ( 4700 );
		vals56_2 = n / ( 56200 );
		vals324 = n / ( 324 ); // 5V / 324ohms = 15mA OK?
		vals750 = n / ( 750000 );
		//lotsOVals[0] = val4_7;
		//+ vals56_2 + vals324 + vals750;
		
		VI.SetMeasureIRange( pins4_7, vals4_7 * 1.1 );
		VI.SetMeasureIRange( pins56_2, vals56_2 * 1.1 );
		VI.SetMeasureIRange( pins324, vals324 * 1.1 );
		VI.SetMeasureIRange( pins750, vals750 * 1.1 );
		
		VI.ForceV (lotsOPins, n, 6.0 );
		VI.MeasureVAverage (lotsOPins, measuredAverageM, FloatM1D (lotsOPins.GetNumPins(), n ));
		CHECK_CLOSE( n, measuredAverageM, VOLTAGE_EPSILON);
		
		VI.MeasureIAverage (lotsOPins, measuredAverageM, FloatM1D (lotsOPins.GetNumPins(), simValue ));
		CHECK_CLOSE( vals4_7, measuredAverageM.Slice(0,1), vals4_7 * TOLLERANCE );
		if (!isSim()) {
		  CHECK_CLOSE( vals56_2, measuredAverageM.Slice(2,3), vals56_2 * TOLLERANCE );
		  CHECK_CLOSE( vals324, measuredAverageM.Slice(4,5), vals324 * TOLLERANCE );
		  CHECK_CLOSE( vals750, measuredAverageM.Slice(6,7), vals750 * TOLLERANCE );
		}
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

	// SPR 143607: Prove that VI.InitializeMeasure will not change IFORCE range when forcing current
	VI.InitializeMeasure( pins );
	CHECK_CLOSE( DPIN96_IRANGE_8UA, VI.GetMeasureIRange ( pins ), 1e-10 );
	CHECK_CLOSE( DPIN96_PPMU_VRANGE_8V, VI.GetMeasureVRange ( pins ), 1e-10 );
	CHECK_EQUAL( 1, VI.GetMeasureSamples( pins ) );
	CHECK_CLOSE( 0.0, VI.GetMeasureDelay( pins ), 1.0e-6 );
	CHECK_CLOSE( UTL_FAIL_VALUE, VI.GetInvalidMeasureValue( pins ), 1.0e-6 );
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
	CHECK_EQUAL( DPIN96_PPMU_VRANGE_12V_MAX, VI.GetRailVmax( pins ) );
	CHECK_EQUAL( DPIN96_PPMU_VRANGE_12V_MIN, VI.GetRailVmin( pins ) );
	VI.SetAccuracy( pins, VI_ACCURACY_HIGH);
	CHECK_EQUAL( VI_ACCURACY_HIGH, VI.GetAccuracy( pins ) );
	FloatM1D outputResistanceM1D = VI.ReadOutputResistance(pins);
	CHECK_CLOSE(5.0, outputResistanceM1D, 5.0);
//	cout << "Output Resistance = " << outputResistanceM1D << endl;
}


// verify we can the methods in the service layer perform the correct register writes
TEST(DiamondServiceLayer)
{
  //if (isSim()) // the register simulator doesn't seem to be working, so do this only on hardware
  //	return;
  
  //CSCMessageDriverInterface *testRegInterface = CSCMessageDriverInterface::getInstance();
  unsigned int val1;
  unsigned int val2;
  
  // val1 = testRegInterface->readData(0, 1, BI_CAL_BUS_RLY);
  //testRegInterface->writeData((int)0, (int)1, BI_CAL_BUS_RLY, 0xFFFF);
  //val2 = testRegInterface->readData(0, 1, BI_CAL_BUS_RLY);
  
  //CHECK(val1 != val2); //shoul
  //cout << "before: " << val1 << ", after: " << val2 << endl;
}

TEST(PinWithSameChan)
{
  printf ("\n--- Pin With Same Channel on multiple sites ---\n\n");
  PinML pins4_7("grp_56_2K");
  PinML sameChans("grp_sameChans");
  PinML mixPins = sameChans + pins4_7;
  FloatM1D measuredAverage;
  FloatM noValue (UTL_VOID);

  VI.Initialize( mixPins );
  VI.Connect(mixPins, VI_TO_DUT, VI_MODE_LOCAL);
  
  VI.ForceI( mixPins, 1.0e-4 );
  VI.MeasureIAverage ( mixPins, measuredAverage, FloatM1D (mixPins.GetNumPins(), 1.0e-4 ));
  CHECK_CLOSE( 1.0e-4, measuredAverage, (1.0e-4) * TOLLERANCE );
  
  if (isSim()) // turn on DEBUG_FLAG and will stuff some values into the imeasure
	VI.MeasureIAverage ( mixPins, measuredAverage, FloatM1D (mixPins.GetNumPins(), noValue ));
  
  VI.MeasureVAverage ( mixPins, measuredAverage, FloatM1D (mixPins.GetNumPins(), 5.62 ) );
  CHECK_CLOSE( 5.62, measuredAverage, VOLTAGE_EPSILON );
}

TEST(MeasureWithSiteDisabled)
{
  printf ("\n--- Measure with site disabled ---\n\n");
  PinML pins56_2("grp_56_2K");
  PinML pins4_7("grp_4_7K");
  PinML sameChans("grp_sameChans");
  PinML mixPins = sameChans + pins56_2;
  PinML still2bdsAfterSite1Disabled("grp_twobds"); 
  FloatM1D measuredAverage;
  FloatM noValue (UTL_VOID);

  VI.Initialize( mixPins );
  VI.Connect(mixPins, VI_TO_DUT, VI_MODE_LOCAL);
  
  VI.ForceI( mixPins, 1.0e-4 );
  VI.MeasureIAverage ( mixPins, measuredAverage, FloatM1D (mixPins.GetNumPins(), 1.0e-4 ));
  CHECK_CLOSE( 1.0e-4, measuredAverage, (1.0e-4) * TOLLERANCE );
    
  VI.MeasureVAverage ( mixPins, measuredAverage, FloatM1D (mixPins.GetNumPins(), 5.62 ) );
  CHECK_CLOSE( 5.62, measuredAverage, VOLTAGE_EPSILON );

  Sites mySites(NO_SITES);
  mySites += SITE_1;
  RunTime.SetActiveSites(mySites); // disable 2nd site

  VI.MeasureIAverage ( mixPins, measuredAverage, FloatM1D (mixPins.GetNumPins(), 1.0e-4 ));
  CHECK_CLOSE( 1.0e-4, measuredAverage, (1.0e-4) * TOLLERANCE );

  if (isSim()) // turn on DEBUG_FLAG and will stuff some values into the imeasure
	VI.MeasureIAverage ( mixPins, measuredAverage, FloatM1D (mixPins.GetNumPins(), noValue ));

  VI.MeasureIAverage( pins4_7, measuredAverage, FloatM1D (pins4_7.GetNumPins(), 1.0e-4));
  
  mySites += SITE_2;
  mySites -= SITE_1;
  RunTime.SetActiveSites(mySites);

  if (isSim()) // don't know why this is necessary in the EUT/SIM environment
	measuredAverage.Resize(mixPins.GetNumPins());
  
  VI.MeasureIAverage ( mixPins, measuredAverage, FloatM1D (mixPins.GetNumPins(), 1.0e-4 ));
  CHECK_CLOSE( 1.0e-4, measuredAverage, (1.0e-4) * TOLLERANCE );

  VI.MeasureIAverage ( still2bdsAfterSite1Disabled, measuredAverage, FloatM1D (still2bdsAfterSite1Disabled.GetNumPins(), 1.0e-4 ));
 


  
  mySites += SITE_1; // put the sites back to two at the end.
  RunTime.SetActiveSites(mySites);

  if (isSim()) { // turn on DEBUG_FLAG and will stuff some values into the imeasure
	measuredAverage.Resize(mixPins.GetNumPins());
	VI.MeasureIAverage ( mixPins, measuredAverage, FloatM1D (mixPins.GetNumPins(), noValue ));
  }
}

TEST(adapterboard_constructs) // because the ppmu measurement has a check to validate the correct unmber of channels
{
  printf ("\n--- Adpater Board Constructs ---\n\n");
  FloatM1D measuredValue;
  const int allPinMLsLength = 17;
  PinML allPinMLs[allPinMLsLength];
  allPinMLs[0] = PinML("pin10");
  allPinMLs[1] = PinML("pin20");
  allPinMLs[2] = PinML("pin30");
  allPinMLs[3] = PinML("pin40");
  allPinMLs[4] = PinML("pin11");
  allPinMLs[5] = PinML("pin12");
  allPinMLs[6] = PinML("pin21");
  allPinMLs[7] = PinML("pin31");
  allPinMLs[8] = PinML("pin41");
  allPinMLs[9] = PinML("pin5");
  allPinMLs[10] = PinML("pin6");
  allPinMLs[11] = PinML("pin7");
  allPinMLs[12] = PinML("mixPin");
  allPinMLs[13] = PinML("sameChan1");
  allPinMLs[14] = PinML("sameChan2");
  allPinMLs[15] = PinML("sameChan3");
  allPinMLs[16] = PinML("sameChan4");
  
  vector < pair<int, int> > invalidPairs;
  vector < pair<int, int> >::iterator invalidPairsIter;
  invalidPairs.push_back(make_pair(4,5));
  invalidPairs.push_back(make_pair(9,10));
  invalidPairs.push_back(make_pair(14,15));
  invalidPairs.push_back(make_pair(14,16));
  invalidPairs.push_back(make_pair(15,16));

  int percentRun = 10; // only run 10% of the 16^3 combinations of 3 pins, but still run all combinations of 1 and 2 pins, 16^1 and 16^2 combinations
  
  // Iterate through all single site combinations to multiple site combinations for Sites 1 to 4.
  for (char stidx = 1; stidx < 16; stidx++ ) {
	Sites mySites(NO_SITES);
	//cout << "no site + " ;
	if (stidx & 0x1) {
	  mySites += SITE_1;
	  //cout << "site1 + " ;
	}
	if (stidx & 0x2) {
	  mySites += SITE_2;
	  //cout << "site2 + " ;
	}
	if (stidx & 0x4) {
	  mySites += SITE_3;
	  //cout << "site3 + " ;
	}
	if (stidx & 0x8) {
	  mySites += SITE_4;
	  //cout << "site4 " ;
	}
	//cout << endl;
	RunTime.SetActiveSites(mySites);
  
	for (int i = 0; i < allPinMLsLength; i++ ) {
	  PinML pin = allPinMLs[i];
	  measuredValue.Resize(pin.GetNumPins());
	  VI.MeasureIAverage ( pin, measuredValue, FloatM1D (pin.GetNumPins() ));
	}
	
	for (int i = 0; i < allPinMLsLength; i++ ) {
	  for (int j = 0; j < allPinMLsLength; j++ ) {
		bool valid = true;
		for (invalidPairsIter = invalidPairs.begin(); invalidPairsIter != invalidPairs.end(); invalidPairsIter++) {
		  if (((invalidPairsIter->first == i) && (invalidPairsIter->second == j)) || ((invalidPairsIter->first == j) && (invalidPairsIter->second == i)) ){
			valid = false;
			break;
		  }
		}
		if (valid) {
		  PinML pin1 = allPinMLs[i];
		  PinML pin2 = allPinMLs[j];
		  PinML pins = pin1 + pin2;
		  measuredValue.Resize(pins.GetNumPins());
		  VI.MeasureIAverage ( pins, measuredValue, FloatM1D (pins.GetNumPins() ));
		}
	  }
	} 
	for (int i = 0; i < allPinMLsLength; i++ ) {
	  for (int j = 0; j < allPinMLsLength; j++ ) {
		for (int k = 0; k < allPinMLsLength; k++ ) {
		  if ((LTXC::Cosmos::rand_r() % 100) > percentRun)
			break;
		  bool valid = true;
		  for (invalidPairsIter = invalidPairs.begin(); invalidPairsIter != invalidPairs.end(); invalidPairsIter++) {
			if (((invalidPairsIter->first == i) && (invalidPairsIter->second == j)) ||
				((invalidPairsIter->first == i) && (invalidPairsIter->second == k)) ||
				((invalidPairsIter->first == j) && (invalidPairsIter->second == k)) ||
				((invalidPairsIter->second == i) && (invalidPairsIter->first == j)) ||
				((invalidPairsIter->second == i) && (invalidPairsIter->first == k)) ||
				((invalidPairsIter->second == j) && (invalidPairsIter->first == k)) ){
			  valid = false;
			  break;
			}
		  }
		  if (valid) {
			PinML pin1 = allPinMLs[i];
			PinML pin2 = allPinMLs[j];
			PinML pin3 = allPinMLs[k];
			PinML pins = pin1 + pin2 + pin3;
			measuredValue.Resize(pins.GetNumPins());
			VI.MeasureIAverage ( pins, measuredValue, FloatM1D (pins.GetNumPins() ));
		  }
		}
	  } 
	}
  }
}

const double ACC3 = 0.15; // remove this two lines ???
const double ACC4 = 0.25;

TEST(SYSConnectDPIN96toDVM)
{
    // run on tester
	if (isSim())
	  return;

	printf ("\n---  VI connect to DVM using SYS.Connect API test...\n");

	PinML Pin1 ("pin50");
	CHECK(Pin1.Valid());

	PinM dvmPin ("dvmPin");
	CHECK(dvmPin.Valid());

	VIConnectPathM1D connect_path;
	VIConnectModeM1D connect_mode;
	ConnectStateM1D connect_state;
	FloatS forceVal;
	FloatM simVal, measuredVal;
	FloatM1D measVal, measVal1;

	VI.Initialize (Pin1);

	// making sure to disconnect from the DUT
	// do not want to fry anything out at DUT
	VI.Disconnect(Pin1);

	// Configure DMM
	DMM.Initialize    	  (dvmPin);
	DMM.SetMeasureMode    (dvmPin, DMM_MODE_MEASURE_V);
	DMM.SetMeasureSamples (dvmPin, 5); // 10

	VI.Force (Pin1, VI_FORCE_V, 0.0, 6.0, 0.025, -0.025);

	//double testVal[] = { 5.0, 4.0, 3.0, 2.0, 0.31415926, 1.0 };	//tmankuly - SPR 163397 - too many voltage checking points. Reduced version is below
	double testVal[] = { 5.0, 2.0, 0.31415926, 1.0 };

	Sites saved_sites = ActiveSites;
	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
	{
		RunTime.SetActiveSites (*siter);
//		cout << "  Site = " << *siter << endl;
		for (int idx = 0; idx <= 3; idx++)
		{
			forceVal = testVal[idx];
			VI.ForceV (Pin1, forceVal, 6.0);
			TIME.Wait(0.01);
			simVal = forceVal;
			measuredVal = 0.0;

			// connect qfvi and dvm via cal bus
			SYS.Connect(Pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
						dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
			TIME.Wait(0.01);

			connect_path = VI.GetConnectPath (Pin1);
			CHECK_EQUAL(VI_TO_ABUS, connect_path);
			connect_mode = VI.GetConnectMode (Pin1);
			CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);
			connect_state = SYS.GetConnectState(Pin1);
			CHECK_EQUAL(CONNECT_ON, connect_state);

			// Measure with range 5.0V
			DMM.Measure (dvmPin, FloatS(5.0), FloatS(0.0001), measuredVal, simVal);
			CHECK_CLOSE (simVal, measuredVal, simVal*0.05);//tmankuly - SPR 163397 - 0.03 was changed to 0.05. The limit was too tight for HUT.
//			IO.Print (IO.Stdout, "  V Exp: %10.6f V,  Meas: %10.6f V\n", simVal, measuredVal);

			SYS.Disconnect(Pin1, dvmPin);
			connect_path = VI.GetConnectPath (Pin1);
			CHECK_EQUAL(VI_DISCONNECTED, connect_path);
			connect_mode = VI.GetConnectDZMode (Pin1);
			CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);
			connect_state = SYS.GetConnectState(Pin1);
			CHECK_EQUAL(CONNECT_OFF, connect_state);
		}
	}
	RunTime.SetActiveSites (saved_sites);
	VI.Force (Pin1, VI_FORCE_V, 0.0, 6.0, 0.032, -0.032);
	VI.Disconnect(Pin1);
	cout << endl;
}


//SPT 162269   DP96 RLOAD and PPMU switching and status issues
//Verifies that upon VI.Disconnect caches RLOAD
TEST(RLOADandPPMUswitching)
{
	PinML pins("grp_56_2K");
	PinML SDA_FX1 = pins;
	int numPins = SDA_FX1.GetNumPins();

	printf ("\n--- DP96 RLOAD and PPMU switching ---\n\n");

	if(1)
	{
		FloatM1D v(numPins, 0);
		FloatM1D vih(numPins,4);
		FloatM1D vil(numPins,0);
		FloatM1D voh(numPins,3);
		FloatM1D vol(numPins,1);
		FloatM1D vref(numPins,1.5);
		FloatM1D rvl(numPins,175);

		DigitalCmpStateM1D cmp_state(numPins, DIGITAL_CMP_STATE_FLOAT);
		DigitalLoadModeM1D load_mode;


		// find out voltage DIGITAL_LD_MODE_RLOAD, DIGITAL_DRV_STATE_OFF
		{
			DIGITAL.SetVihVil(SDA_FX1, vih, vil);
			DIGITAL.SetVohVol(SDA_FX1, voh, vol);
			DIGITAL.SetVref(SDA_FX1, 2);
			DIGITAL.SetRlv(SDA_FX1, rvl);
			DIGITAL.Connect(SDA_FX1, DIGITAL_DCL_TO_DUT);
			DIGITAL.SetDriveMode(SDA_FX1, DIGITAL_DRV_MODE_PATTERN);
			TIME.Wait(0.001);
			DIGITAL.SetDriveState(SDA_FX1, DIGITAL_DRV_STATE_OFF);
			TIME.Wait(0.001);
			DIGITAL.SetLoadMode(SDA_FX1, DIGITAL_LD_MODE_RLOAD);
			TIME.Wait(0.001);

			VI.Connect(SDA_FX1, VI_TO_DUT, VI_MODE_LOCAL);
			TIME.Wait(0.001);
			VI.MeasureVAverage(SDA_FX1, v, v);
			VI.Disconnect(SDA_FX1);
			DIGITAL.Disconnect(SDA_FX1, DIGITAL_DCL_TO_DUT);
		}

		// set voh above that voltage, vol below that voltage
	    {
			voh = v * 1.5;
			vol = v * 0.5;
			vref = (voh + vol) / 2;
		}

		//  now use ReadCompareState to determine DIGITAL_LD_MODE programmed in hardware
		//  for DIGITAL_LD_MODE_RLOAD  the result should be  DIGITAL_CMP_STATE_FLOAT
		//  for DIGITAL_LD_MODE_OFF    the result should be  DIGITAL_CMP_STATE_LOW
		{
			FloatM1D v(numPins, 1);
			DIGITAL.SetVihVil(SDA_FX1, vih, vil);
			DIGITAL.SetVohVol(SDA_FX1, voh, vol);
			DIGITAL.SetVref(SDA_FX1, vref);
			DIGITAL.SetRlv(SDA_FX1, rvl);
			DIGITAL.Connect(SDA_FX1, DIGITAL_DCL_TO_DUT);
			DIGITAL.SetDriveMode(SDA_FX1, DIGITAL_DRV_MODE_PATTERN);
			TIME.Wait(0.001);

			DIGITAL.SetDriveState(SDA_FX1, DIGITAL_DRV_STATE_OFF);
			TIME.Wait(0.001);
			DIGITAL.SetLoadMode(SDA_FX1, DIGITAL_LD_MODE_OFF);
			TIME.Wait(0.001);

			{
				DigitalCmpStateM1D cmp_state(numPins, DIGITAL_CMP_STATE_LOW);
				DIGITAL.ReadCompareState(SDA_FX1, cmp_state, cmp_state);
				load_mode = DIGITAL.GetLoadMode(SDA_FX1);
				CHECK_EQUAL(DIGITAL_LD_MODE_OFF, load_mode);
				CHECK_EQUAL(DIGITAL_CMP_STATE_LOW, cmp_state);
			}

			DIGITAL.SetLoadMode(SDA_FX1, DIGITAL_LD_MODE_RLOAD);
			TIME.Wait(0.001);

			{
				DigitalCmpStateM1D cmp_state(numPins, DIGITAL_CMP_STATE_FLOAT);
				DIGITAL.ReadCompareState(SDA_FX1, cmp_state, cmp_state);
				load_mode = DIGITAL.GetLoadMode(SDA_FX1);
				CHECK_EQUAL(DIGITAL_LD_MODE_RLOAD, load_mode);
				CHECK_EQUAL(DIGITAL_CMP_STATE_FLOAT, cmp_state);
			}

			// Turn on and turn off VI
			VI.Connect(SDA_FX1, VI_TO_DUT, VI_MODE_LOCAL);
			VI.MeasureVAverage(SDA_FX1, v, v);
			VI.Disconnect(SDA_FX1);


			// Check that RLOAD is turned off
			{
				DigitalCmpStateM1D cmp_state(numPins, DIGITAL_CMP_STATE_LOW);
				DIGITAL.ReadCompareState(SDA_FX1, cmp_state, cmp_state);
				load_mode = DIGITAL.GetLoadMode(SDA_FX1);
				CHECK_EQUAL(DIGITAL_LD_MODE_OFF, load_mode);
				CHECK_EQUAL(DIGITAL_CMP_STATE_LOW, cmp_state);
			}

			DIGITAL.SetLoadMode(SDA_FX1, DIGITAL_LD_MODE_RLOAD);
			TIME.Wait(0.001);

			// Check that RLOAD is turned on
			{
				DigitalCmpStateM1D cmp_state(numPins, DIGITAL_CMP_STATE_FLOAT);
				DIGITAL.ReadCompareState(SDA_FX1, cmp_state, cmp_state);
				load_mode = DIGITAL.GetLoadMode(SDA_FX1);
				CHECK_EQUAL(DIGITAL_LD_MODE_RLOAD, load_mode);
				CHECK_EQUAL(DIGITAL_CMP_STATE_FLOAT, cmp_state);
			}

			DIGITAL.Disconnect(SDA_FX1, DIGITAL_DCL_TO_DUT);
		}

		//  now use ReadCompareState to determine DIGITAL_LD_MODE programmed in hardware
		//  for DIGITAL_LD_MODE_VTT    the result should be  DIGITAL_CMP_STATE_FLOAT
		//  for DIGITAL_LD_MODE_OFF    the result should be  DIGITAL_CMP_STATE_LOW
		{
			FloatM1D v(numPins, 1);
			DIGITAL.SetVihVil(SDA_FX1, vih, vil);
			DIGITAL.SetVohVol(SDA_FX1, voh, vol);
			DIGITAL.SetVref(SDA_FX1, vref);
			DIGITAL.SetRlv(SDA_FX1, rvl);
			DIGITAL.Connect(SDA_FX1, DIGITAL_DCL_TO_DUT);
			DIGITAL.SetDriveMode(SDA_FX1, DIGITAL_DRV_MODE_PATTERN);
			TIME.Wait(0.001);

			DIGITAL.SetDriveState(SDA_FX1, DIGITAL_DRV_STATE_OFF);
			TIME.Wait(0.001);
			DIGITAL.SetLoadMode(SDA_FX1, DIGITAL_LD_MODE_OFF);
			TIME.Wait(0.001);

			{
				DigitalCmpStateM1D cmp_state(numPins, DIGITAL_CMP_STATE_LOW);
				DIGITAL.ReadCompareState(SDA_FX1, cmp_state, cmp_state);
				load_mode = DIGITAL.GetLoadMode(SDA_FX1);
				CHECK_EQUAL(DIGITAL_LD_MODE_OFF, load_mode);
				CHECK_EQUAL(DIGITAL_CMP_STATE_LOW, cmp_state);
			}

			DIGITAL.SetLoadMode(SDA_FX1, DIGITAL_LD_MODE_VTT);
			TIME.Wait(0.001);

			{
				DigitalCmpStateM1D cmp_state(numPins, DIGITAL_CMP_STATE_FLOAT);
				DIGITAL.ReadCompareState(SDA_FX1, cmp_state, cmp_state);
				load_mode = DIGITAL.GetLoadMode(SDA_FX1);
				CHECK_EQUAL(DIGITAL_LD_MODE_VTT, load_mode);
				CHECK_EQUAL(DIGITAL_CMP_STATE_FLOAT, cmp_state);
			}

			// Turn on and turn off VI
			VI.Connect(SDA_FX1, VI_TO_DUT, VI_MODE_LOCAL);
			VI.MeasureVAverage(SDA_FX1, v, v);
			VI.Disconnect(SDA_FX1);

			// Check that VTT is not turned off
			{
				DigitalCmpStateM1D cmp_state(numPins, DIGITAL_CMP_STATE_FLOAT);
				DIGITAL.ReadCompareState(SDA_FX1, cmp_state, cmp_state);
				load_mode = DIGITAL.GetLoadMode(SDA_FX1);
				CHECK_EQUAL(DIGITAL_LD_MODE_VTT, load_mode);
				CHECK_EQUAL(DIGITAL_CMP_STATE_FLOAT, cmp_state);
			}
			DIGITAL.Disconnect(SDA_FX1, DIGITAL_DCL_TO_DUT);
		}
	}
}
