//-----------------------------------------------------------------------------
// digitalDpin96LIB.cpp  
//----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "DPIN96.h"
#include <unit_test/LtxUtso.h>
#include <limits>
#include "utl_support/UTLDMDGlobals.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace std;
//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

  bool isVerbose = false; // for debug verbose mode
  std::string const DRIVERS[] = {"dmd_system", "awgmw", ""};
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

  FloatM1D& VarigateFloatM1D(FloatM1D& v) {
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
      SITE site = (*siter);
      for (int i = 0; i < v.GetSize(); ++i) 
	v[site][i] += float(site) / 10.0 + (float(i) / 100.0);
    }
    return v;
  }
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

TEST(InstrumentNames)
{
    if (isSim() == true) { // only run as EUT
        cout << "Running InstrumentNames Test..." << endl;
	// Check 32M
        int hwtype = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32);
        CHECK (hwtype != UTL_INVALID_HARDWARE_TYPE);
        const char * hwtype_name = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeName(hwtype);
        CHECK_EQUAL (hwtype_name, UTL_DMD_HWTYPE_DD1096_32);
        const char * hwtype_family_name = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(hwtype);
        CHECK_EQUAL (hwtype_family_name, UTL_DMD_DIGITAL_TYPE_DD1096);

	// Check 32M
        hwtype = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64);
        CHECK (hwtype != UTL_INVALID_HARDWARE_TYPE);
        hwtype_name = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeName(hwtype);
        CHECK_EQUAL (hwtype_name, UTL_DMD_HWTYPE_DD1096_64);
        hwtype_family_name = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(hwtype);
        CHECK_EQUAL (hwtype_family_name, UTL_DMD_DIGITAL_TYPE_DD1096);
    }
}

TEST(Defaults)
{
    // run both on simulator amd tester
	cout << "Running Defaults Test..." << endl;
	PinML pins("pinGroup1");
	//cout << "The pin group is " << pins << endl;
	CHECK(pins.Valid());

	for (int cnt = 0; cnt < 3; ++cnt)
	{
		dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

		//Connect
		CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

		// Pin Modes
		CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));
		CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(pins));
		CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

		//Pin States
		CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));
#if 0
		// invalid test, will add driver off test by using ppmu. 
		// Levels
		CHECK_CLOSE(0.0, DIGITAL.GetVih(pins), 0.01);
		CHECK_CLOSE(0.0, DIGITAL.GetVil(pins), 0.01);
		CHECK_CLOSE(0.5, DIGITAL.GetVoh(pins), 0.01);
		CHECK_CLOSE(-0.5, DIGITAL.GetVol(pins), 0.01);
#endif
		CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIoh(pins));
		CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIohRange(pins));
		CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIol(pins));
		CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIolRange(pins));
		CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 0.01);
		CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetVch(pins));
		CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetVcl(pins));
		CHECK_CLOSE(0.0, DIGITAL.GetRlv(pins), 0.01); // default, no hardware set
	}
	// testing default driver off state. since DIGITAL.GetDriveMode() reads
	// from cache.  use DIGITAL.GetComparestate() reads from hardware.
	// use ppmu to force the 2.5V. set VOL to 1V, VOH to 3V. set the ppmu
	// current range to 512uA.  The voltage should be around 2.5V.  Check
	// against the compare state, should be FLOAT.
	DIGITAL.SetVihVil(pins, 0.0 V, 0.0 V); // to be sure the level is at 0V.
	DIGITAL.SetVohVol(pins, 3.0 V, 1.0 V);
	VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
	VI.ForceV( pins, 2.5 V);
	VI.SetMeasureIRange( pins, 512.0e-6 ); // set to 512uA range
	TIME.Wait(20 msec);
	DigitalCmpStateM1D cmpState(pins.GetNumPins(), DIGITAL_CMP_STATE_REVERSE); // Force different than expected return value
	DigitalCmpStateM1D expState(pins.GetNumPins(), DIGITAL_CMP_STATE_FLOAT); // Expected return value
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);
}


// Test APIs which are not supported or partially not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
	cout << "Running NoOp Test..." << endl;
	PinML pins("pinGroup1");

	// Verify that IOH and IOH Range arguments have no effect
	FloatM1D range(pins.GetNumPins(), 40 A);
	FloatM1D high(pins.GetNumPins(), 20 A);
	DIGITAL.SetIoh(pins, high, range);
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIoh(pins));
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIohRange(pins));

	// Verify that IOH has no effect
	high = 30 A;
	DIGITAL.SetIoh(pins, high);
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIoh(pins));

	// Verify that IOL and IOL Range arguments have no effect
	FloatM1D low(pins.GetNumPins(), -20 A);
	DIGITAL.SetIol(pins, low, range);
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIol(pins));
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIolRange(pins));

	// Verify that IOL has no effect
	low = -30 A;
	DIGITAL.SetIol(pins, low);
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIol(pins));

	// Verify that VREF argment is set and IOH and IOL arguments have no effect in SetIohIol
	FloatM1D vref(pins.GetNumPins(), 2 V);
	high = 40 A;
	low  = -40 A;
	DIGITAL.SetIohIol(pins, high, low, vref);
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIoh(pins));
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIol(pins));
	CHECK_CLOSE(vref, DIGITAL.GetVref(pins), 1e-3);

	// Verify that VCH has no effect
	FloatM1D vch(pins.GetNumPins(), 50 V);
	DIGITAL.SetVch(pins, vch);
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetVch(pins));

	// Verify that VCL has no effect
	FloatM1D vcl(pins.GetNumPins(), -50 V);
	DIGITAL.SetVcl(pins, vcl);
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetVcl(pins));

	vch = 100 V;
	vcl = -100 V;
	DIGITAL.SetVchVcl(pins, vch, vcl);
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetVch(pins));
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetVcl(pins));
}


const double RLV_MAX = 500050.0;
const double RLV_MIN = 0.0;

#undef DEBUG_CONSTRAINTS

TEST(Constraints)
{

	cout << "Running Constraints Test..." << endl;
	PinML pins("pinGroup1");


	FloatS1D fmin, fmax;
	int modes[3] = { DIGITAL_LD_MODE_OFF, DIGITAL_LD_MODE_VTT, DIGITAL_LD_MODE_RLOAD };
        for ( int n = 0; n < 3; n++) {
        int mode = modes[n];
	    DIGITAL.SetLoadMode(pins, (UTL::DIGITAL_LOAD_MODE)mode);
            //cout<<"Load Mode "<< mode <<endl;
	    for(int i = 0; i <= int(DIGITAL_CONSTR_VCL); i++) {
		DIGITAL.GetConstraints(pins, (DIGITAL_CONSTR)i , fmax, fmin);
#ifdef DEBUG_CONSTRAINTS
                std::cout<<"DIGITAL_CONSTR: "<<i<<" Max = "<<fmax<< " Min = " << fmin <<std::endl;
#endif // DEBUG_CONSTRAINTS

                double maxConstraint = DPIN96_VRANGE_8V_DRCMP_MAX; // Default to 8V range
                double minConstraint = DPIN96_VRANGE_8V_MIN;       // Default to 8V range

                switch(i) {
                case DIGITAL_CONSTR_IOH:
                case DIGITAL_CONSTR_IOHR:
                case DIGITAL_CONSTR_IOL:
                case DIGITAL_CONSTR_IOLR:
                case DIGITAL_CONSTR_VCH:
                case DIGITAL_CONSTR_VCL:
                    maxConstraint = UTL_VOID_VALUE;
                    minConstraint = -static_cast<double>(UTL_VOID_VALUE);
                    break;
                case DIGITAL_CONSTR_VREF:
                    if ( mode == DIGITAL_LD_MODE_RLOAD ) {
                        maxConstraint = DPIN96_VRANGE_16V_MAX ;
                        minConstraint =  DPIN96_VRANGE_16V_MIN;
                    }
                    break;
                case DIGITAL_CONSTR_RLV:
                    maxConstraint = RLV_MAX;
                    minConstraint = RLV_MIN;
                    break;
                }

            CHECK(fmax == maxConstraint );
            CHECK(fmin == minConstraint );
            }
	}

        // test different load mode and constraints.
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RLOAD);
        DIGITAL.SetVref(pins, 9);
        FloatM1D value1(pins.GetNumPins(), 9);
        FloatM1D value2(pins.GetNumPins(), 4);
        FloatM1D value3(pins.GetNumPins(), 10);
        CHECK_CLOSE(DIGITAL.GetVref(pins), value1, 0.1);

        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetVref(pins, 10);
        CHECK_CLOSE(DIGITAL.GetVref(pins), value3, 0.1);
        
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT);
        DIGITAL.SetVref(pins, 4);
        CHECK_CLOSE(DIGITAL.GetVref(pins), value2, 0.1);
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
        DIGITAL.SetVref(pins, 4);

        CHECK_CLOSE(DIGITAL.GetVref(pins), value2, 0.1);
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RLOAD);
        DIGITAL.SetVref(pins, 9);
        CHECK_CLOSE(DIGITAL.GetVref(pins), value1, 0.1);
}


TEST(Connect)
{
	cout << "Running Connect/Disconnect Test..." << endl;
	PinML pins("pinGroup1");
	
        DIGITAL.Initialize(pins);

	//Default modes on connect
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	CHECK_EQUAL(CONNECT_ON,DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));
	CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));
	CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	CHECK_EQUAL(CONNECT_OFF,DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

        CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));
        CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	DigitalDrvModeM1D driveMode(pins.GetNumPins());
	driveMode.SetValue(0 ,DIGITAL_DRV_MODE_HIGH);
	driveMode.SetValue(1 ,DIGITAL_DRV_MODE_LOW);
	driveMode.SetValue(2 ,DIGITAL_DRV_MODE_PATTERN);
	driveMode.SetValue(3 ,DIGITAL_DRV_MODE_PATTERN);
	DigitalLoadModeM1D loadMode(pins.GetNumPins());
	loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
	loadMode.SetValue(1, DIGITAL_LD_MODE_VTT);
	loadMode.SetValue(2, DIGITAL_LD_MODE_VTT);
	loadMode.SetValue(3, DIGITAL_LD_MODE_VTT);

	DIGITAL.SetDriveMode(pins, driveMode);
	DIGITAL.SetLoadMode(pins, loadMode);
        // check the load mode is set when connect.
        CHECK_EQUAL(driveMode, DIGITAL.GetDriveMode(pins));
        CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

        CHECK_EQUAL(driveMode, DIGITAL.GetDriveMode(pins));
        CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

        // make sure prev mode should be restored.
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(driveMode, DIGITAL.GetDriveMode(pins));
        CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
	
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
        driveMode.SetValue(0 ,DIGITAL_DRV_MODE_LOW);
        driveMode.SetValue(1 ,DIGITAL_DRV_MODE_HIGH);
        driveMode.SetValue(2 ,DIGITAL_DRV_MODE_PATTERN);
        driveMode.SetValue(3 ,DIGITAL_DRV_MODE_PATTERN);
        loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
        loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
        loadMode.SetValue(2, DIGITAL_LD_MODE_VTT);
        loadMode.SetValue(3, DIGITAL_LD_MODE_VTT);

        //Check states not set when disconnected but set on following connect
        DIGITAL.SetDriveMode(pins, driveMode);
        DIGITAL.SetLoadMode(pins, loadMode);
       
        CHECK_EQUAL(driveMode, DIGITAL.GetDriveMode(pins));
        CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	CHECK_EQUAL(driveMode, DIGITAL.GetDriveMode(pins));
	CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

	// Disconnect all
	DIGITAL.Disconnect(pins, DIGITAL_ALL_PATHS);
	CHECK_EQUAL(CONNECT_OFF,DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

	// Check connected state on a per pin basis
	PinM p1 = pins[0];
	DIGITAL.Connect(p1, DIGITAL_DCL_TO_DUT);
	PinM p2 = pins[1];
	DIGITAL.Disconnect(p2, DIGITAL_DCL_TO_DUT);
	PinM p3 = pins[2];
	DIGITAL.Connect(p3, DIGITAL_DCL_TO_DUT);
	PinM p4 = pins[3];
	DIGITAL.Disconnect(p4, DIGITAL_ALL_PATHS);

	CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(p1, DIGITAL_DCL_TO_DUT));
	CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(p2, DIGITAL_DCL_TO_DUT));
	CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(p3, DIGITAL_DCL_TO_DUT));
	CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(p4, DIGITAL_DCL_TO_DUT));

	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

	dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
}

#define DEBUG_PINMODES false
#define CheckMode(mode, value)\
	DIGITAL.Set##mode##Mode(pins, value);\
if(DEBUG_PINMODES){\
	cout << "DIGITAL.Set"#mode"Mode " << value << endl;\
	cout << "DIGITAL.Get"#mode"Mode " << DIGITAL.Get##mode##Mode(pins) << endl; }\
CHECK( value == DIGITAL.Get##mode##Mode(pins) ); 

TEST(DPIN96_pinmodes)
{
	PinML pins("pinGroup1");

	cout << "Running Pin Modes Test..." << endl;

	
	CHECK(pins.Valid());
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

	DigitalDrvModeM1D drvMode(pins.GetNumPins());

	drvMode = DIGITAL_DRV_MODE_OFF;
	CheckMode(Drive, drvMode);

	drvMode[SITE_1] = DIGITAL_DRV_MODE_LOW;
	drvMode[SITE_2] = DIGITAL_DRV_MODE_HIGH;
	drvMode[SITE_3] = DIGITAL_DRV_MODE_OFF;
	CheckMode(Drive, drvMode);

        drvMode[SITE_1] = DIGITAL_DRV_MODE_ON;
        drvMode[SITE_2] = DIGITAL_DRV_MODE_LOW;
        drvMode[SITE_3] = DIGITAL_DRV_MODE_ON;
        CheckMode(Drive, drvMode);

	DigitalCmpModeM1D cmpMode(pins.GetNumPins(), DIGITAL_CMP_MODE_PATTERN);
	CheckMode(Compare, cmpMode);
	cmpMode[SITE_1] = DIGITAL_CMP_MODE_MASK;
	CheckMode(Compare, cmpMode);

	DigitalLoadModeM1D loadMode(pins.GetNumPins());
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
	{
		loadMode[*siter] = DIGITAL_LD_MODE_OFF;
    }
	CheckMode(Load, loadMode);

	loadMode[SITE_1] = DIGITAL_LD_MODE_VTT;
    loadMode[SITE_2] = DIGITAL_LD_MODE_RLOAD;
    loadMode[SITE_3] = DIGITAL_LD_MODE_OFF;

	CheckMode(Load, loadMode);
}


#define DEBUG_LEVELS false
#define CheckLevel(level, voltage)\
	DIGITAL.Set##level(pins, voltage);\
if(DEBUG_LEVELS){\
	cout << "DIGITAL.Set"#level"      " << voltage << endl;\
	cout << "DIGITAL.Get"#level"      " << DIGITAL.Get##level(pins) << endl;}\
CHECK_CLOSE( voltage, DIGITAL.Get##level(pins), 0.01 ); 

#define CheckLevels(vh, vl, high, low)\
	DIGITAL.Set##vh##vl(pins, high, low);\
if(DEBUG_LEVELS){\
	cout << "DIGITAL.Set"#vh#vl" High " << high << endl;\
	cout << "DIGITAL.Get"#vh"         " << DIGITAL.Get##vh(pins) << endl;\
	cout << "DIGITAL.Set"#vh#vl" Low  " << low << endl;\
	cout << "DIGITAL.Get"#vl"         " << DIGITAL.Get##vl(pins) << endl;}\
CHECK_CLOSE( high, DIGITAL.Get##vh(pins), 0.01 );\
CHECK_CLOSE( low, DIGITAL.Get##vl(pins), 0.01 );


#define PRINT_DRV_MODE(dm) \
  (((dm) == DIGITAL_DRV_MODE_OFF) ? "DIGITAL_DRV_MODE_OFF": (((dm) == DIGITAL_DRV_MODE_PATTERN) ? "DIGITAL_DRV_MODE_PATTERN": \
   (((dm) == DIGITAL_DRV_MODE_LOW) ? "DIGITAL_DRV_MODE_LOW": (((dm) == DIGITAL_DRV_MODE_HIGH) ? "DIGITAL_DRV_MODE_HIGH": (((dm) == DIGITAL_DRV_MODE_ON) ? "DIGITAL_DRV_MODE_ON": "")))))

#define PRINT_DRV_STATE(ds) \
  (((ds) == DIGITAL_DRV_STATE_OFF) ? "DIGITAL_DRV_STATE_OFF": (((ds) == DIGITAL_DRV_STATE_LOW) ? "DIGITAL_DRV_STATE_LOW": (((ds) == DIGITAL_DRV_STATE_HIGH) ? "DIGITAL_DRV_STATE_HIGH": "")))

#define PRINT_CMP_STATE(cs) \
  (((cs) == DIGITAL_CMP_STATE_LOW) ? "DIGITAL_CMP_STATE_LOW": (((cs) == DIGITAL_CMP_STATE_HIGH) ? "DIGITAL_CMP_STATE_HIGH": \
   (((cs == DIGITAL_CMP_STATE_FLOAT) ? "DIGITAL_CMP_STATE_FLOAT": (((cs) == DIGITAL_CMP_STATE_REVERSE) ? "DIGITAL_CMP_STATE_REVERSE": "DIGITAL_CMP_STATE_UNKNOWN")))))


TEST(DPIN96_levels)
{
	// TBD: Workaround the nightly build error. Need to remove this checking after SPR136667 is fixed.
	if (isSim())
		return;

	PinML pins("pinGroup1");
	cout << "Running Levels Test..." << endl;

	FloatM1D high(pins.GetNumPins(), 4 V);
	FloatM1D low(pins.GetNumPins(), 1 V);

	CheckLevels(Vih,Vil, high, low); 

	VarigateFloatM1D(high);
	VarigateFloatM1D(low);
	CheckLevels(Vih,Vil, high, low);

	high = 1.5; 
	low = 1;

	CheckLevels(Voh,Vol, high, low); 

	VarigateFloatM1D(high);
	VarigateFloatM1D(low);
	CheckLevels(Voh,Vol, high, low); 


	FloatM1D vihh(pins.GetNumPins(), 3.5 V);

	DigitalLoadModeM1D loadMode(pins.GetNumPins());
	loadMode[SITE_1] = DIGITAL_LD_MODE_OFF;
	loadMode[SITE_2] = DIGITAL_LD_MODE_OFF;
	loadMode[SITE_3] = DIGITAL_LD_MODE_OFF;
	DIGITAL.SetLoadMode(pins,  loadMode);

	CheckLevel(Vref, vihh); 

	VarigateFloatM1D(vihh);
	CheckLevel(Vref, vihh);
}


//#define DEBUG_LEVELS_LOAD
TEST(DPIN96_levelsAndLodeModes)
{
	PinML pins("pinGroup1");
	cout << "Running Levels and Load Modes Dependancy test..." << endl;

	FloatM1D vihh(pins.GetNumPins(), 3.5 V);
	FloatM1D getVihh (pins.GetNumPins());
	DigitalLoadModeM1D loadMode(pins.GetNumPins());

	FloatM1D high(pins.GetNumPins(), 4 V);
	FloatM1D low(pins.GetNumPins(), 2 V);

	loadMode[SITE_1] = DIGITAL_LD_MODE_OFF;
	loadMode[SITE_2] = DIGITAL_LD_MODE_OFF;
	loadMode[SITE_3] = DIGITAL_LD_MODE_OFF;

	DIGITAL.SetVih(pins, high);
	DIGITAL.SetVil(pins, low);
	DIGITAL.SetVref(pins, vihh);
	getVihh = DIGITAL.GetVref(pins);
	CHECK_CLOSE( vihh, getVihh, 0.01);

	//Test that load mode update resets vihh(vref) value with respect to the mode i, e. 
	//vihh(vref) is set to vih/vil value on on pins with DIGITAL_LD_MODE_PUP_NAL/DIGITAL_LD_MODE_PDN_NAL respectively 
	loadMode[SITE_1] = DIGITAL_LD_MODE_VTT;
	DIGITAL.SetLoadMode(pins,  loadMode);
	getVihh = DIGITAL.GetVref(pins);
	CHECK_CLOSE( vihh[SITE_1] , getVihh[SITE_1], 0.01);
#ifdef DEBUG_LEVELS_LOAD
	cout << "VIHH    " << vihh << endl;
	cout << "getVIHH " << getVihh << endl;
#endif

	//Test that vih/vil updates update VIHH(vref) values for pins with DIGITAL_LD_MODE_PUP_NAL/DIGITAL_LD_MODE_PUN_NAL
	high = 5.5 V;
	low = 1.5 V;
	//		VarigateFloatM1D(high);
	DIGITAL.SetVih(pins, high);
	DIGITAL.SetVil(pins, low);
	getVihh = DIGITAL.GetVref(pins);
	CHECK_CLOSE( vihh[SITE_1] , getVihh[SITE_1], 0.01);
#ifdef DEBUG_LEVELS_LOAD
	cout << "VIHH    " << vihh << endl;
	cout << "getVIHH " << getVihh << endl;
#endif
	//Test that with VIHH(vref) update pins with DIGITAL_LD_MODE_PUP_NAL/DIGITAL_LD_MODE_PUN_NAL keep there values
	vihh = 3.4 V;
	DIGITAL.SetVref(pins, vihh);
	getVihh = DIGITAL.GetVref(pins);

	CHECK_CLOSE( vihh[SITE_1] , getVihh[SITE_1], 0.01);
#ifdef DEBUG_LEVELS_LOAD
	cout << "VIHH    " << vihh << endl;
	cout << "getVIHH " << getVihh << endl;
#endif
}

//#define DEBUG_PIN_STATES 1
TEST(DPIN96_PIN_STATES)
{
	PinML pins("pinGroup1");
	cout << "Running Pin States Test..." << endl;

	CHECK(pins.Valid());

        // Test Compare States

        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetVihVil(pins, 2.5 V, 0.5 V);
	DIGITAL.SetVohVol(pins, 2.0 V, 1.0 V);
        DIGITAL.SetVref(pins, 1.5 V);
        CHECK_CLOSE( 1.5 V , DIGITAL.GetVref(pins), 0.01);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
	DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT);

	DigitalCmpStateM1D cmpState(pins.GetNumPins(), DIGITAL_CMP_STATE_REVERSE); // reverse state not currently supported by D96
	DigitalCmpStateM1D expState(pins.GetNumPins(), DIGITAL_CMP_STATE_LOW);

	// DriveMode Pattern - DriveState Low - CompareState Low
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW); 
	CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
	expState = DIGITAL_CMP_STATE_LOW;
	TIME.Wait(2 msec);
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);
#ifdef DEBUG_PIN_STATES
	cout << "Running Pin Compare States Test..." << endl;
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
		SITE site = (*siter);
		for (int i = 0; i < cmpState.GetSize(); ++i) {
 			cout << "Site = " << site << " Pin = " << i << " CmpState = " << cmpState[site][i] << " ExpState = " << expState[site][i] << endl;
		}
	}
#endif
	TMResultM result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
	CHECK_EQUAL(TMResultM(TM_FAIL), result);
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_FAIL));
	CHECK_EQUAL(TMResultM(TM_FAIL), result);
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_FAIL));
	CHECK_EQUAL(TMResultM(TM_FAIL), result);

	// CompareStateSequential test
	FloatM1D delay(pins.GetNumPins(), 0.01);
        DigitalDrvStateM1D seqDrvState(pins.GetNumPins(), DIGITAL_DRV_STATE_LOW);
	result = DIGITAL.TestCompareStateSequential(pins, seqDrvState, expState, delay, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

	// DriveMode Pattern - DriveState High - CompareState High
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
	CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));
	expState = DIGITAL_CMP_STATE_HIGH;
	TIME.Wait(2 msec);
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);
#ifdef DEBUG_PIN_STATES
	cout << "Running Pin Compare States Test..." << endl;
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
		SITE site = (*siter);
		for (int i = 0; i < cmpState.GetSize(); ++i) {
 			cout << "Site = " << site << " Pin = " << i << " CmpState = " << cmpState[site][i] << " ExpState = " << expState[site][i] << endl;
		}
	}
#endif
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_FAIL));
	CHECK_EQUAL(TMResultM(TM_FAIL), result);
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_FAIL));
	CHECK_EQUAL(TMResultM(TM_FAIL), result);
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_FAIL));
	CHECK_EQUAL(TMResultM(TM_FAIL), result);

	// CompareStateSequential test
        seqDrvState = DIGITAL_DRV_STATE_HIGH;
	result = DIGITAL.TestCompareStateSequential(pins, seqDrvState, expState, delay, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

	// DriveMode Pattern - DriveState Off - CompareState Off
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
	CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));
	expState = DIGITAL_CMP_STATE_FLOAT;
	TIME.Wait(2 msec);
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);
#ifdef DEBUG_PIN_STATES
	cout << "Running Pin Compare States Test..." << endl;
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
		SITE site = (*siter);
		for (int i = 0; i < cmpState.GetSize(); ++i) {
 			cout << "Site = " << site << " Pin = " << i << " CmpState = " << cmpState[site][i] << " ExpState = " << expState[site][i] << endl;
		}
	}
#endif
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_FAIL));
	CHECK_EQUAL(TMResultM(TM_FAIL), result);
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
	CHECK_EQUAL(TMResultM(TM_FAIL), result);
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_FAIL));
	CHECK_EQUAL(TMResultM(TM_FAIL), result);

	// CompareStateSequential test
        seqDrvState = DIGITAL_DRV_STATE_OFF;
	result = DIGITAL.TestCompareStateSequential(pins, seqDrvState, expState, delay, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);
      
	// DriveMode Pattern - DriveState Off - CompareState Reverse
	DIGITAL.SetVohVol(pins, 1.0 V, 2.0 V); // set voh below vol
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
	CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));
	expState = DIGITAL_CMP_STATE_REVERSE;
	TIME.Wait(2 msec);
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);
#ifdef DEBUG_PIN_STATES
	cout << "Running Pin Compare States Test..." << endl;
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
		SITE site = (*siter);
		for (int i = 0; i < cmpState.GetSize(); ++i) {
 			cout << "Site = " << site << " Pin = " << i << " CmpState = " << cmpState[site][i] << " ExpState = " << expState[site][i] << endl;
		}
	}
#endif
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_FAIL));
	CHECK_EQUAL(TMResultM(TM_FAIL), result);
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
	CHECK_EQUAL(TMResultM(TM_FAIL), result);
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_FAIL));
	CHECK_EQUAL(TMResultM(TM_FAIL), result);
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

	// CompareStateSequential test
        seqDrvState = DIGITAL_DRV_STATE_OFF;
	result = DIGITAL.TestCompareStateSequential(pins, seqDrvState, expState, delay, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);


	DIGITAL.SetVohVol(pins, 2.0 V, 1.0 V); // restore
        
	// Test Drive States

	// Drive mode pattern
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH); 
	CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW); 
	CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF); 
	CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

	// Drv Mode High

	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW); 
	CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));
        expState = DIGITAL_CMP_STATE_HIGH;
	TIME.Wait(2 msec);
        DIGITAL.ReadCompareState(pins, cmpState, expState);
        CHECK_EQUAL(expState, cmpState);
#ifdef DEBUG_PIN_STATES
        cout << "Running Pin Compare States Test..." << endl;
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
                SITE site = (*siter);
                for (int i = 0; i < cmpState.GetSize(); ++i) {
                        cout << "Site = " << site << " Pin = " << i << " CmpState = " << cmpState[site][i] << " ExpState = " << expState[site][i] << endl;
                }
        }
#endif
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_PASS));
        CHECK_EQUAL(TMResultM(TM_PASS), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);

        // CompareStateSequential test for DRV_MODE_HIGH, DRV_STATE_LOW
        seqDrvState = DIGITAL_DRV_STATE_LOW;
        result = DIGITAL.TestCompareStateSequential(pins, seqDrvState, expState, delay, TMResultM(TM_PASS));
        CHECK_EQUAL(TMResultM(TM_PASS), result);

	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF); 
	CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));
	TIME.Wait(2 msec);
        DIGITAL.ReadCompareState(pins, cmpState, expState);
        CHECK_EQUAL(expState, cmpState);
#ifdef DEBUG_PIN_STATES
        cout << "Running Pin Compare States Test..." << endl;
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
                SITE site = (*siter);
                for (int i = 0; i < cmpState.GetSize(); ++i) {
                        cout << "Site = " << site << " Pin = " << i << " CmpState = " << cmpState[site][i] << " ExpState = " << expState[site][i] << endl;
                }
        }
#endif
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_PASS));
        CHECK_EQUAL(TMResultM(TM_PASS), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);

        // CompareStateSequential test for DRV_MODE_HIGH, DRV_STATE_LOW
        seqDrvState = DIGITAL_DRV_STATE_OFF;
        result = DIGITAL.TestCompareStateSequential(pins, seqDrvState, expState, delay, TMResultM(TM_PASS));
        CHECK_EQUAL(TMResultM(TM_PASS), result);

	// Drv Mode Low

	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH); 
	CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
        expState = DIGITAL_CMP_STATE_LOW;
	TIME.Wait(2 msec);
        DIGITAL.ReadCompareState(pins, cmpState, expState);
        CHECK_EQUAL(expState, cmpState);

#ifdef DEBUG_PIN_STATES
        cout << "Running Pin Compare States Test..." << endl;
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
                SITE site = (*siter);
                for (int i = 0; i < cmpState.GetSize(); ++i) {
                        cout << "Site = " << site << " Pin = " << i << " CmpState = " << cmpState[site][i] << " ExpState = " << expState[site][i] << endl;
                }
        }
#endif
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_PASS));
        CHECK_EQUAL(TMResultM(TM_PASS), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);

        // CompareStateSequential test for DRV_MODE_LOW, DRV_STATE_HIGH
        seqDrvState = DIGITAL_DRV_STATE_LOW;
        result = DIGITAL.TestCompareStateSequential(pins, seqDrvState, expState, delay, TMResultM(TM_PASS));
        CHECK_EQUAL(TMResultM(TM_PASS), result);

	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF); 
	CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
	TIME.Wait(2 msec);
        DIGITAL.ReadCompareState(pins, cmpState, expState);
        CHECK_EQUAL(expState, cmpState);

#ifdef DEBUG_PIN_STATES
        cout << "Running Pin Compare States Test..." << endl;
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
                SITE site = (*siter);
                for (int i = 0; i < cmpState.GetSize(); ++i) {
                        cout << "Site = " << site << " Pin = " << i << " CmpState = " << cmpState[site][i] << " ExpState = " << expState[site][i] << endl;
                }
        }
#endif
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_PASS));
        CHECK_EQUAL(TMResultM(TM_PASS), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);

        // CompareStateSequential test for DRV_MODE_LOW, DRV_STATE_OFF
        seqDrvState = DIGITAL_DRV_STATE_OFF;
        result = DIGITAL.TestCompareStateSequential(pins, seqDrvState, expState, delay, TMResultM(TM_PASS));
        CHECK_EQUAL(TMResultM(TM_PASS), result);

	// Drv Mode Off

	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH); 
	CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));
       
	// Drv Mode on

        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_ON);
        DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
        CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
        expState = DIGITAL_CMP_STATE_LOW;
	TIME.Wait(2 msec);
        DIGITAL.ReadCompareState(pins, cmpState, expState);
        CHECK_EQUAL(expState, cmpState);

#ifdef DEBUG_PIN_STATES
        cout << "Running Pin Compare States Test..." << endl;
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
                SITE site = (*siter);
                for (int i = 0; i < cmpState.GetSize(); ++i) {
                        cout << "Site = " << site << " Pin = " << i << " CmpState = " << cmpState[site][i] << " ExpState = " << expState[site][i] << endl;
                }
        }
#endif
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_PASS));
        CHECK_EQUAL(TMResultM(TM_PASS), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);

        // CompareStateSequential test for DRV_MODE_ON, DRV_STATE_LOW
        seqDrvState = DIGITAL_DRV_STATE_LOW;
        result = DIGITAL.TestCompareStateSequential(pins, seqDrvState, expState, delay, TMResultM(TM_PASS));
        CHECK_EQUAL(TMResultM(TM_PASS), result);

        DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
        CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
	TIME.Wait(2 msec);
        DIGITAL.ReadCompareState(pins, cmpState, expState);
        CHECK_EQUAL(expState, cmpState);

#ifdef DEBUG_PIN_STATES
        cout << "Running Pin Compare States Test..." << endl;
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
                SITE site = (*siter);
                for (int i = 0; i < cmpState.GetSize(); ++i) {
                        cout << "Site = " << site << " Pin = " << i << " CmpState = " << cmpState[site][i] << " ExpState = " << expState[site][i] << endl;
                }
        }
#endif
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_PASS));
        CHECK_EQUAL(TMResultM(TM_PASS), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_FLOAT, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);
        result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_REVERSE, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);

        // CompareStateSequential test for DRV_MODE_ON, DRV_STATE_OFF
        seqDrvState = DIGITAL_DRV_STATE_OFF;
        result = DIGITAL.TestCompareStateSequential(pins, seqDrvState, expState, delay, TMResultM(TM_PASS));
        CHECK_EQUAL(TMResultM(TM_PASS), result);

	//Skip testing non scalars on simulator. Fails on simulator because of simulator error:
	//The values for different channels in simulator mode seem to be written over each other -
	//the last writen value is read bask for all channels though different values 
	//are set per channel that are read back correctly in hardware mode 
	if (isSim()) 
		return;

	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
        DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);

	DigitalDrvModeM1D mode(pins.GetNumPins());
	DigitalDrvStateM1D state (pins.GetNumPins());
        DIGITAL_DRV_STATE lastDrvOnState = DIGITAL_DRV_STATE_LOW;

	int totalCount = 0;
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
		for (int i = 0; i < pins.GetNumPins(); ++i) { 
			state[*siter][i] = DIGITAL_DRV_STATE(totalCount % 3); // Drv State settings of Off/Low/High
			mode[*siter][i] = DIGITAL_DRV_MODE(totalCount++ % 5); // Drv_Mode settings of Pattern/Low/High/Off/On
		}
	}

	DIGITAL.SetDriveMode(pins, mode);
	DIGITAL.SetDriveState(pins, state); 

	DigitalDrvModeM1D getMode = DIGITAL.GetDriveMode(pins);
	DigitalDrvStateM1D getState = DIGITAL.GetDriveState(pins);
	

	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	{
		for (int i = 0; i < pins.GetNumPins(); ++i)
		{ 
			CHECK_EQUAL(getMode, mode);
			DIGITAL_DRV_MODE m = mode[*siter][i];
			DIGITAL_DRV_MODE gm = getMode[*siter][i];
			DIGITAL_DRV_STATE s = state[*siter][i];
			DIGITAL_DRV_STATE gs = getState[*siter][i];


#if DEBUG_PIN_STATES
			cout << "DRV_MODE = " << PRINT_DRV_MODE(m) << ", DRV_STATE = " << PRINT_DRV_STATE(s) << ", LAST_DRV_STATE = " << PRINT_DRV_STATE(lastDrvOnState) << ", GET_DRIVE_STATE = " << PRINT_DRV_STATE(gs) << endl;
#endif
			switch (m)
			{
				case DIGITAL_DRV_MODE_PATTERN:
					CHECK_EQUAL(s, gs);
					break;
				case DIGITAL_DRV_MODE_HIGH:
					CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, gs);
					break;
				case DIGITAL_DRV_MODE_LOW:
					CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, gs);
					break;
				case DIGITAL_DRV_MODE_ON:
				        if (s == DIGITAL_DRV_STATE_OFF)
				            s = lastDrvOnState;     // Use state prior to off setting.
				        CHECK_EQUAL(s, gs);
				        break;
				case DIGITAL_DRV_MODE_OFF:
					CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, gs);
					break;
			}

		
		}
	}

	// Mixed pin states test
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);  // Setup previous drvMode to constant
        DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);   // Setup previous drvState to constant

	DigitalDrvModeM1D  drvMode (pins.GetNumPins());
	DigitalDrvStateM1D drvState (pins.GetNumPins());
	DigitalDrvStateM1D expDrvState (pins.GetNumPins());
	int drvModes[7]     = { DIGITAL_DRV_MODE_PATTERN, DIGITAL_DRV_MODE_PATTERN, DIGITAL_DRV_MODE_PATTERN, DIGITAL_DRV_MODE_HIGH,  DIGITAL_DRV_MODE_LOW,   DIGITAL_DRV_MODE_ON,   DIGITAL_DRV_MODE_ON    };
	int drvStates[7]    = { DIGITAL_DRV_STATE_OFF,    DIGITAL_DRV_STATE_LOW,    DIGITAL_DRV_STATE_HIGH,   DIGITAL_DRV_STATE_OFF,  DIGITAL_DRV_STATE_HIGH, DIGITAL_DRV_STATE_LOW, DIGITAL_DRV_STATE_OFF  };
	int expDrvStates[7] = { DIGITAL_DRV_STATE_OFF,    DIGITAL_DRV_STATE_LOW,    DIGITAL_DRV_STATE_HIGH,   DIGITAL_DRV_STATE_HIGH, DIGITAL_DRV_STATE_LOW,  DIGITAL_DRV_STATE_LOW, DIGITAL_DRV_STATE_HIGH   };
        int cmpStates[7]    = { DIGITAL_CMP_STATE_FLOAT,  DIGITAL_CMP_STATE_LOW,    DIGITAL_CMP_STATE_HIGH ,  DIGITAL_CMP_STATE_HIGH, DIGITAL_CMP_STATE_LOW,  DIGITAL_CMP_STATE_LOW, DIGITAL_CMP_STATE_HIGH };

	int cum_idx = 0;
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
		for (int i = 0; i < pins.GetNumPins(); ++i) { 
		        drvMode[*siter][i]     = DIGITAL_DRV_MODE(drvModes[cum_idx % 7]);
			drvState[*siter][i]    = DIGITAL_DRV_STATE(drvStates[cum_idx % 7]);
			expDrvState[*siter][i] = DIGITAL_DRV_STATE(expDrvStates[cum_idx % 7]);
			expState[*siter][i]    = DIGITAL_CMP_STATE(cmpStates[cum_idx % 7]);
			cum_idx++;
		}
	}

	DIGITAL.SetDriveMode(pins, drvMode);
	DIGITAL.SetDriveState(pins, drvState);

	CHECK_EQUAL(expDrvState, DIGITAL.GetDriveState(pins));
	TIME.Wait(2 msec);
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);
#ifdef DEBUG_PIN_STATES
	cout << "Running Pin Compare States Test..." << endl;
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
		SITE site = (*siter);
		for (int i = 0; i <  pins.GetNumPins(); ++i, ++cum_idx) {
		  cout << "Site = " << site << " Pin = " << i << " drvMode = " <<  PRINT_DRV_MODE(drvMode[site][i]) << " drvState = " <<  PRINT_DRV_STATE(drvState[site][i])  
		       << " expDrvState = " <<  PRINT_DRV_STATE(expDrvState[site][i]) << " cmpState = " <<  PRINT_CMP_STATE(cmpState[site][i]) << " expState = " <<  PRINT_CMP_STATE(expState[site][i]) << endl;
		}
	}
#endif
	result = DIGITAL.TestCompareState(pins, expState, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

	// CompareStateSequential test
	result = DIGITAL.TestCompareStateSequential(pins, drvState, expState, delay, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

        // raising Voh (CmpState High --> CmpState Float)
        DIGITAL.SetVoh(pins, 3.0 V);
        CHECK_CLOSE(3.0 V,  DIGITAL.GetVoh(pins), 0.01);
	cum_idx = 0;
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
		for (int i = 0; i < pins.GetNumPins(); ++i) { 
                    expState[*siter][i] = DIGITAL_CMP_STATE((cmpStates[cum_idx % 7] == DIGITAL_CMP_STATE_HIGH) ? DIGITAL_CMP_STATE_FLOAT : cmpStates[cum_idx % 7]);
		    cum_idx++;
		}
	}
	TIME.Wait(2 msec);
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);
#ifdef DEBUG_PIN_STATES
	cout << "Running Pin Compare States Test..." << endl;
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
		SITE site = (*siter);
		for (int i = 0; i < cmpState.GetSize(); ++i) {
 			cout << "Site = " << site << " Pin = " << i << " CmpState = " << cmpState[site][i] << " ExpState = " << expState[site][i] << endl;
		}
	}
#endif
	result = DIGITAL.TestCompareState(pins, expState, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

	// CompareStateSequential test
	result = DIGITAL.TestCompareStateSequential(pins, drvState, expState, delay, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

        DIGITAL.SetVoh(pins, 2.0 V); // restore

        // lowering Vol (CmpState Low --> CmpState Float)
        DIGITAL.SetVol(pins, 0.0 V);
        CHECK_CLOSE(0.0 V,  DIGITAL.GetVol(pins), 0.01);
	cum_idx = 0;
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
		for (int i = 0; i < pins.GetNumPins(); ++i) { 
                    expState[*siter][i] = DIGITAL_CMP_STATE((cmpStates[cum_idx % 7] == DIGITAL_CMP_STATE_LOW) ? DIGITAL_CMP_STATE_FLOAT : cmpStates[cum_idx % 7]);
		    cum_idx++;
		}
	}
	TIME.Wait(2 msec);
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);
#ifdef DEBUG_PIN_STATES
	cout << "Running Pin Compare States Test..." << endl;
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
		SITE site = (*siter);
		for (int i = 0; i < cmpState.GetSize(); ++i) {
 			cout << "Site = " << site << " Pin = " << i << " CmpState = " << cmpState[site][i] << " ExpState = " << expState[site][i] << endl;
		}
	}
#endif
	result = DIGITAL.TestCompareState(pins, expState, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

	// CompareStateSequential test
	result = DIGITAL.TestCompareStateSequential(pins, drvState, expState, delay, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

        DIGITAL.SetVol(pins, 1.0 V); // restore

	// lowering Voh and raising Vol (CmpState Float --> CmpState Reverse)
	DIGITAL.SetVohVol(pins, 1.0 V, 2.0 V); // reverse

	cum_idx = 0;
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
		for (int i = 0; i < pins.GetNumPins(); ++i) { 
			expState[*siter][i] = DIGITAL_CMP_STATE((cmpStates[cum_idx % 7] == DIGITAL_CMP_STATE_FLOAT) ? DIGITAL_CMP_STATE_REVERSE : cmpStates[cum_idx % 7]);
			cum_idx++;
		}
	}
        TIME.Wait(2 msec);
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);
#ifdef DEBUG_PIN_STATES
	cout << "Running Pin Compare States Test..." << endl;
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
		SITE site = (*siter);
		for (int i = 0; i < cmpState.GetSize(); ++i) {
 			cout << "Site = " << site << " Pin = " << i << " CmpState = " << cmpState[site][i] << " ExpState = " << expState[site][i] << endl;
		}
	}
#endif
	result = DIGITAL.TestCompareState(pins, expState, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

	// CompareStateSequential test
	result = DIGITAL.TestCompareStateSequential(pins, drvState, expState, delay, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);        

	DIGITAL.SetVohVol(pins, 2.0 V, 1.0 V); // restore

        // raising Vtt (CmpState Float --> CmpState High)
        DIGITAL.SetVref(pins, 3.0 V);
        CHECK_CLOSE(3.0 V,  DIGITAL.GetVref(pins), 0.01);
	cum_idx = 0;
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
		for (int i = 0; i < pins.GetNumPins(); ++i) { 
                    expState[*siter][i] = DIGITAL_CMP_STATE((cmpStates[cum_idx % 7] == DIGITAL_CMP_STATE_FLOAT) ? DIGITAL_CMP_STATE_HIGH : cmpStates[cum_idx % 7]);
		    cum_idx++;
		}
	}
	TIME.Wait(2 msec);
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);
#ifdef DEBUG_PIN_STATES
	cout << "Running Pin Compare States Test..." << endl;
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
		SITE site = (*siter);
		for (int i = 0; i < cmpState.GetSize(); ++i) {
 			cout << "Site = " << site << " Pin = " << i << " CmpState = " << cmpState[site][i] << " ExpState = " << expState[site][i] << endl;
		}
	}
#endif
	result = DIGITAL.TestCompareState(pins, expState, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

	// CompareStateSequential test
	result = DIGITAL.TestCompareStateSequential(pins, drvState, expState, delay, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

        DIGITAL.SetVref(pins, 1.5 V); // restore
}

// Test Load Mode, including serialization iterators and "current clamp" settings using IRange
TEST(LoadMode)
{
    PinML pins("pinGroup1");
     cout << "The pin group is " << pins << endl;
     DigitalLoadModeM1D loadMode(pins.GetNumPins());

     DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

     cout << "Test 1, all 4 pins parallel" << endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
     DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RLOAD);
     CHECK_EQUAL(DIGITAL_LD_MODE_RLOAD, DIGITAL.GetLoadMode(pins));

     cout << "Test 2, turn off 2 pins" << endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     cout << "Test 3, turn off other 2 pins" << endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(1, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     cout << "Test 4, serialize 2 pins by site, 2 pins parallel" << endl;
     loadMode[SITE_1][0] = DIGITAL_LD_MODE_RLOAD;
     loadMode[SITE_1][1] = DIGITAL_LD_MODE_RLOAD;
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     cout << "Test 5, turn them all off, should serialize 2 pins due to cached values, other 2 pins should not change" << endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(1, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     cout << "Test 6, all 4 pins on. Should be parallel again" << endl;
     FloatM1D rlv(pins.GetNumPins(), 31000);
     FloatM1D exp_rlv(pins.GetNumPins(),31300.00);
     FloatM1D Irange(pins.GetNumPins(), DPIN96_IRANGE_32UA); 

     DIGITAL.SetRlv (pins, rlv); 
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
     CHECK_CLOSE(exp_rlv, DIGITAL.GetRlv(pins), 1e-9);
     CHECK_EQUAL(Irange, VI.GetForceIRange(pins));

     cout << "Test 7, turn them all off, should be parallel" << endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(1, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     cout << "Test 8, all 4 pins on. Should be parallel writes" << endl;
     rlv =  50.0;
     exp_rlv = 81.25;
     Irange = DPIN96_IRANGE_32MA;
     DIGITAL.SetRlv (pins, rlv); 
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
     CHECK_CLOSE(exp_rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());
     CHECK_CLOSE(Irange, VI.GetForceIRange(pins), std::numeric_limits<double>::epsilon()); // IRange cache value should be updated based on RLV setting (SPR 147778)

     cout << "Test 9, all 4 pins on. Should be multiple writes due to rlv being different" << endl;
     rlv.SetValue(0, 100.0);
     exp_rlv.SetValue(0, 175.0);
     Irange.SetValue(0, DPIN96_IRANGE_8MA);
     DIGITAL.SetRlv (pins, rlv); 
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
     CHECK_CLOSE(exp_rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());
     CHECK_CLOSE(Irange, VI.GetForceIRange(pins), std::numeric_limits<double>::epsilon()); // IRange cached value should be update based on the RLV setting (SPR 147778)

     cout << "Test 10, turn them all off, should still serialize" << endl;
     loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(1, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(2, DIGITAL_LD_MODE_OFF);
     loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

     cout << "Test 10, all 4 pins on. Should be parallel again" << endl;
     rlv = 1000.0;
     exp_rlv = 2000.0;
     Irange = DPIN96_IRANGE_512UA;

     DIGITAL.SetRlv (pins, rlv); 
     loadMode.SetValue(0, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(1, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
     loadMode.SetValue(3, DIGITAL_LD_MODE_RLOAD);
     DIGITAL.SetLoadMode(pins, loadMode);
     CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));
     CHECK_CLOSE(exp_rlv, DIGITAL.GetRlv(pins), std::numeric_limits<double>::epsilon());
     CHECK_CLOSE(Irange, VI.GetForceIRange(pins), std::numeric_limits<double>::epsilon()); // IRange cached value should be update based on the RLV setting (SPR 147778)
}

TEST(DPIN96_Initialize)
{
	PinML pins("pinGroup1");
	cout << "Running Initialize to defaults test..." << endl;
#if 0
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RLOAD);
        CHECK_CLOSE(81.25, DIGITAL.GetRlv(pins), 0.01);
#endif
	DIGITAL.SetVih(pins, 4 V);
	DIGITAL.SetVil(pins, 1 V);
	DIGITAL.SetVoh(pins, 3 V);
	DIGITAL.SetVol(pins, 2 V);
	DIGITAL.SetIoh(pins, 20 A, 40 A);
	DIGITAL.SetIol(pins, -20 A, 40 A);
	DIGITAL.SetVref(pins, 3.5 V);
	DIGITAL.SetVch(pins, 4.5 V);
	DIGITAL.SetVcl(pins, 1.5 V);

	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
	DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RLOAD);

	DIGITAL.Initialize(pins);

        CHECK_CLOSE(81.25, DIGITAL.GetRlv(pins), 0.01);

        DIGITAL.SetRlv(pins, 1950.0);

	CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

	// Pin Modes
	CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));
	CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(pins));
	CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

	// Drive State
	CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

	// Levels
	CHECK_CLOSE(0.0, DIGITAL.GetVih(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVil(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVoh(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVol(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 0.01);
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIoh(pins));
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIohRange(pins));
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIol(pins));
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIolRange(pins));
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetVch(pins));
	CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetVcl(pins));
	CHECK_CLOSE(2000, DIGITAL.GetRlv(pins), 0.0);

}

TEST(DefaultsAtEndOfTest)
{
	cout << "Running Defauts At End of Test..." << endl;
    // run both on simulator amd tester
	PinML pins("pinGroup1");
	CHECK(pins.Valid());

	for (int cnt = 0; cnt < 3; ++cnt)
	{
		dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

		CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

		// Pin Modes
		CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));
		CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(pins));
		CHECK_EQUAL(DIGITAL_LD_MODE_VTT, DIGITAL.GetLoadMode(pins));

		//Drive State
		CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

		// Levels
		CHECK_CLOSE(0.0, DIGITAL.GetVih(pins), 0.01);
		CHECK_CLOSE(0.0, DIGITAL.GetVil(pins), 0.01);
		CHECK_CLOSE(0.5, DIGITAL.GetVoh(pins), 0.01);
		CHECK_CLOSE(-0.5, DIGITAL.GetVol(pins), 0.01);
		CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIoh(pins));
		CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIohRange(pins));
		CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIol(pins));
		CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetIolRange(pins));
		CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 0.01);
		CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetVch(pins));
		CHECK_EQUAL(UTL_VOID_VALUE, DIGITAL.GetVcl(pins));
		CHECK_CLOSE(0, DIGITAL.GetRlv(pins), 0.01);
	}
}
