//-----------------------------------------------------------------------------
// digital TornadoLIB.cpp
//-----------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include "mp1_digital_levels.h"
#include <unit_test/LtxUtso.h>
#include <dev/UTLDigitalSupport.h>
#include "config/phx_mp1/MP1Globals.h"

using namespace LTXC;

//#define DISPLAY_TIME 1
//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

	std::vector<std::pair<const char*, double> > _tagTable;
	class TimeCapture {
		Cosmos::CpuTickTime start;
		const char *_name;
	public:
		TimeCapture(const char *n): _name(n) {}
		~TimeCapture() {
			Cosmos::CpuTickTime stop;
			_tagTable.push_back(std::pair<const char*, double>(_name,stop.time(start)));
		}
	private: // Disallow copies of any kind.
		TimeCapture(const TimeCapture&);
		TimeCapture &operator=(const TimeCapture&);
	};

  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

  void Breakpoint (const char* BPName)
  {
    if (RunTime.BreakpointActive(BPName)) 
    {
      StringS UserStr = "At Breakpoint: ";
      UserStr += BPName;
      RunTime.Breakpoint(BPName, UserStr);
    }
  }

  FloatM1D& VarigateFloatM1D(FloatM1D& v) {
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
      SITE site = (*siter);
      for (int i = 0; i < v.GetSize(); ++i)
	v[site][i] += float(site) / 10.0 + (float(i) / 100.0);
    }
    return v;
  }
  UTL_PROPERTY_MANAGER* GetDigitalPropertyManager()
  {
    static UTL_PROPERTY_MANAGER* DigitalPropMgr = NULL;
    if (DigitalPropMgr == NULL) {
      DigitalPropMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("digital");
    }
    return (DigitalPropMgr);
  }
  
  void DIGITAL_SetDifferentialMode(const PinML& Pins, const DigitalDiffModeM1D& Mode)
  {
    UTL_PROPERTY_MANAGER* DigitalPropMgr = GetDigitalPropertyManager();
    if (DigitalPropMgr != NULL) {
      DigitalPropMgr->WriteProperty(DIGITAL_PR_DIFFMODE, Pins, Mode);
    }
    else {
      cout << "Error: Failed to write DIGITAL_PR_DIFFMODE property..." << endl;
    }
  }
  
  void DIGITAL_SetDifferentialMode(const PinML& Pins, const DigitalDiffModeM& Mode)
  {
    DigitalDiffModeM1D a_Mode (Pins.GetNumPins(), Mode);
    DIGITAL_SetDifferentialMode(Pins, a_Mode);
  }
  
  DigitalDiffModeM1D DIGITAL_GetDifferentialMode(const PinML& Pins)
  {
    DigitalDiffModeM1D DiffMode(Pins.GetNumPins()); 
    UTL_PROPERTY_MANAGER* DigitalPropMgr = GetDigitalPropertyManager();
    if (DigitalPropMgr != NULL) {
      DigitalPropMgr->GetProperty(DIGITAL_PR_DIFFMODE, Pins, DiffMode); 
    }
    else {
      cout << "Error: Failed to read DIGITAL_PR_DIFFMODE property..." << endl;
    }
    return (DiffMode);
  }
}

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

TEST(InstrumentNames)
{
    if (isSim() == true) { // only run as EUT
        cout << "Running InstrumentNames Test..." << endl;
        int hwtype = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_MP1);
        CHECK (hwtype != UTL_INVALID_HARDWARE_TYPE);

        const char * hwtype_name = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeName(hwtype);
        CHECK_EQUAL (hwtype_name, UTL_PHX_HWTYPE_MP1);

        const char * hwtype_family_name = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(hwtype);
        CHECK_EQUAL (hwtype_family_name, UTL_PHX_DIGITAL_TYPE_MP1);
    }
}

TEST(Defaults)
{
  //This is needed to initialize the Driver. This is needed for the .ut test.
  UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);

    // run both on simulator and tester
	cout << "Running Defaults Test..." << endl;
	PinML pins("pinGroup1");

	CHECK(pins.Valid());

	//Connect
	CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

		// Pin Modes
	CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));
	CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));
	CHECK_EQUAL(DIGITAL_DIFF_NONE, DIGITAL_GetDifferentialMode(pins));

	//Drive State
	CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

	// Levels
	CHECK_CLOSE(0.0, DIGITAL.GetVih(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVil(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVoh(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 0.01);
}

// Test APIs which are not supported and not issuing an error (bypass)
TEST(NoOp)
{
	// run on simulator only
	if (!isSim())
		return;

	cout << "Running NoOp Test..." << endl;
	PinML pins("pinGroup1");

	CHECK(DIGITAL.GetVol(pins) == UTL_VOID_VALUE);
	CHECK(DIGITAL.GetVch(pins) == UTL_VOID_VALUE);
	CHECK(DIGITAL.GetVcl(pins) == UTL_VOID_VALUE);

	CHECK(DIGITAL.GetIoh(pins) == UTL_VOID_VALUE);
	CHECK(DIGITAL.GetIol(pins) == UTL_VOID_VALUE);

	CHECK(DIGITAL.GetIohRange(pins) == UTL_VOID_VALUE);
	CHECK(DIGITAL.GetIolRange(pins) == UTL_VOID_VALUE);
}

TEST(Constraints)
{
	// run on simulator only
	if (!isSim())
		return;

	cout << "Running Constraints Test..." << endl;
	PinML pins("pinGroup1");

	FloatS1D fmin, fmax;

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VIL, fmax, fmin);
    CHECK_EQUAL(VIL_MIN, fmin);
    CHECK_EQUAL(VIL_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VIH, fmax, fmin);
    CHECK_EQUAL(VIH_MIN, fmin);
    CHECK_EQUAL(VIH_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VOL, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VOH, fmax, fmin);
    CHECK_EQUAL(VOH_MIN, fmin);
    CHECK_EQUAL(VOH_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_IOH, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_IOHR, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_IOL, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_IOLR, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VREF, fmax, fmin);
    CHECK_EQUAL(VREF_MIN, fmin);
    CHECK_EQUAL(VREF_MAX, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VCL, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_VCH, fmax, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MIN_CONSTRAINT, fmin);
    CHECK_EQUAL(UTL_DIGITAL_LEVEL_MAX_CONSTRAINT, fmax);
}


TEST(Connect)
{
	cout << "Running Connect/Disconnect Test..." << endl;
	PinML pins("pinGroup1");

	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));
	CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));
	CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));
	CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));
	CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

	DigitalDrvModeM1D driveMode(pins.GetNumPins());
	driveMode.SetValue(0 ,DIGITAL_DRV_MODE_HIGH);
	driveMode.SetValue(1 ,DIGITAL_DRV_MODE_LOW);
	driveMode.SetValue(2 ,DIGITAL_DRV_MODE_PATTERN);
	driveMode.SetValue(3 ,DIGITAL_DRV_MODE_OFF);

	DigitalLoadModeM1D loadMode(pins.GetNumPins());
	loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
	loadMode.SetValue(1, DIGITAL_LD_MODE_VTT);
	loadMode.SetValue(2, DIGITAL_LD_MODE_VTT);
	loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);

	DIGITAL.SetLoadMode(pins, loadMode);
	CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

	CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

	DIGITAL.SetDriveMode(pins, driveMode);
	CHECK_EQUAL(driveMode, DIGITAL.GetDriveMode(pins));

	// make sure previous mode should be restored.
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	CHECK_EQUAL(driveMode, DIGITAL.GetDriveMode(pins));

	// Disconnect all
	DIGITAL.Disconnect(pins, DIGITAL_ALL_PATHS);
	CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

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

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
}

TEST(Tornado_Pin_Modes)
{
	cout << "Running Pin Modes Test..." << endl;

	PinML pins("pinGroup1");
	CHECK(pins.Valid());

	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	DigitalDrvModeM1D drvMode(pins.GetNumPins(), DIGITAL_DRV_MODE_PATTERN);
	DIGITAL.SetDriveMode(pins, drvMode);
	CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));

	drvMode[SITE_1] = DIGITAL_DRV_MODE_LOW;
	drvMode[SITE_2] = DIGITAL_DRV_MODE_HIGH;
	drvMode[SITE_3] = DIGITAL_DRV_MODE_OFF;

	DIGITAL.SetDriveMode(pins, drvMode);
	CHECK_EQUAL(drvMode, DIGITAL.GetDriveMode(pins));

	DigitalCmpModeM1D cmpMode(pins.GetNumPins(), DIGITAL_CMP_MODE_PATTERN);
	DIGITAL.SetCompareMode(pins, cmpMode);
	CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(pins));

	cmpMode[SITE_1] = DIGITAL_CMP_MODE_MASK;
	DIGITAL.SetCompareMode(pins, cmpMode);
	CHECK_EQUAL(cmpMode, DIGITAL.GetCompareMode(pins));

	DigitalLoadModeM1D loadMode(pins.GetNumPins(), DIGITAL_LD_MODE_OFF);
	DIGITAL.SetLoadMode(pins, loadMode);
	CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

	loadMode[SITE_1] = DIGITAL_LD_MODE_VTT;
	loadMode[SITE_3] = DIGITAL_LD_MODE_VTT;
	DIGITAL.SetLoadMode(pins, loadMode);
	CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

	DigitalDiffModeM1D diffMode(pins.GetNumPins(), DIGITAL_DIFF_NONE);
	DIGITAL_SetDifferentialMode(pins, diffMode);
	CHECK_EQUAL(DIGITAL_DIFF_NONE, DIGITAL_GetDifferentialMode(pins));

	diffMode[SITE_1] = DIGITAL_DIFF_INPUT;
	diffMode[SITE_2] = DIGITAL_DIFF_OUTPUT;
	DIGITAL_SetDifferentialMode(pins, diffMode);
	CHECK_EQUAL(diffMode, DIGITAL_GetDifferentialMode(pins));

	drvMode.SetValue(0 ,DIGITAL_DRV_MODE_HIGH);
	drvMode.SetValue(1 ,DIGITAL_DRV_MODE_LOW);
	drvMode.SetValue(2 ,DIGITAL_DRV_MODE_PATTERN);
	drvMode.SetValue(3 ,DIGITAL_DRV_MODE_OFF);

	loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
	loadMode.SetValue(1, DIGITAL_LD_MODE_VTT);
	loadMode.SetValue(2, DIGITAL_LD_MODE_VTT);
	loadMode.SetValue(3, DIGITAL_LD_MODE_VTT);

	DIGITAL.SetDriveMode(pins, drvMode);
	DIGITAL.SetLoadMode(pins, loadMode);

	CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

	DIGITAL.SetLoadMode(pins, loadMode);
	DIGITAL.SetDriveMode(pins, drvMode);

	CHECK_EQUAL(drvMode, DIGITAL.GetDriveMode(pins));
	CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
	DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);
	DIGITAL_SetDifferentialMode(pins, DIGITAL_DIFF_NONE);
}

TEST(Tornado_Levels)
{
	PinML pins("pinGroup1");
	cout << "Running Levels Test..." << endl;

	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF); //pin direction is "Output", so Vih and Vil will not affect on Vref

	////////////Level Object Testing//////////////
	UnitTestSetupObjects setupObjects("lvl_mpt");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid() == false) return;

	CHECK_CLOSE(2.2, DIGITAL.GetVih(pins), 0.01);
	CHECK_CLOSE(0.8, DIGITAL.GetVil(pins), 0.01);
	CHECK_CLOSE(1.7, DIGITAL.GetVoh(pins), 0.01);
	CHECK_CLOSE(1.4, DIGITAL.GetVref(pins), 0.01);

	CHECK(DIGITAL.GetVol(pins) == UTL_VOID_VALUE);
	CHECK(DIGITAL.GetIoh(pins) == UTL_VOID_VALUE);
	CHECK(DIGITAL.GetIol(pins) == UTL_VOID_VALUE);
	//////////end of Level Object Testing/////////

	FloatM1D high(pins.GetNumPins(), 2 V);
	FloatM1D low(pins.GetNumPins(), 1 V);

	_tagTable.clear();

	{
		TimeCapture tag("Tornado_Levels:setVihVil single");
		DIGITAL.SetVihVil(pins, high, low);
	}
	CHECK_CLOSE(high, DIGITAL.GetVih(pins), 0.01);
	CHECK_CLOSE(low, DIGITAL.GetVil(pins), 0.01);

	VarigateFloatM1D(high);
	VarigateFloatM1D(low);

	{
		TimeCapture tag("Tornado_Levels:setVihVil unique");
		DIGITAL.SetVihVil(pins, high, low);
	}
	CHECK_CLOSE(high, DIGITAL.GetVih(pins), 0.01);
	CHECK_CLOSE(low, DIGITAL.GetVil(pins), 0.01);

	high = 1.5;
	low = 1;

	{
		TimeCapture tag("Tornado_Levels:setVohVol single");
		DIGITAL.SetVohVol(pins, high, low);
	}
	CHECK_CLOSE(high, DIGITAL.GetVoh(pins), 0.01);
	CHECK(DIGITAL.GetVol(pins) == UTL_VOID_VALUE);

	VarigateFloatM1D(high);
	VarigateFloatM1D(low);

	{
		TimeCapture tag("Tornado_Levels:setVohVol unique");
		DIGITAL.SetVohVol(pins, high, low);
	}
	CHECK_CLOSE(high, DIGITAL.GetVoh(pins), 0.01);
	CHECK(DIGITAL.GetVol(pins) == UTL_VOID_VALUE);

	FloatM1D vref(pins.GetNumPins(), 2.5 V);

	{
		TimeCapture tag("Tornado_Levels:setVref single");
		DIGITAL.SetVref(pins, vref);
	}
	CHECK_CLOSE(vref, DIGITAL.GetVref(pins), 0.01);

	FloatM1D vref1(pins.GetNumPins(), 2.0 V);
	VarigateFloatM1D(vref1);
	{
		TimeCapture tag("Tornado_Levels:setVref unique");
		DIGITAL.SetVref(pins, vref1);
	}
	CHECK_CLOSE(vref1, DIGITAL.GetVref(pins), 0.01);
}

TEST(Tornado_Pin_States)
{
	cout << "Running Pin States Test..." << endl;

	PinML pins("pinGroup1");
	CHECK(pins.Valid());

	//In the start of test PMU is connected(Safe Mode) and comparator is not available, so
	//there is need to disconnect PMU
	VI.Disconnect(pins); //This line should be removed after figuring out with Safe Mode

	// Test Drive States
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
	CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(pins));

	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
	CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
	CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
	CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);

	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
	CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
	CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));

	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);

    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));

    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);

    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));
    DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

    // Test Compare States
    DIGITAL.SetVihVil(pins, 2.5 V, 0.5 V);
    DIGITAL.SetVoh(pins, 1.5 V);
	DIGITAL.SetVref(pins, 1.5 V);
	CHECK_CLOSE( 1.5 V , DIGITAL.GetVref(pins), 0.01);
    DIGITAL.SetLoadMode (pins, DIGITAL_LD_MODE_OFF);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);

	DigitalCmpStateM1D cmpState(pins.GetNumPins());
	DigitalCmpStateM1D expState(pins.GetNumPins());

	// DriveMode Pattern - DriveState Low - CompareState Low
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_LOW);
	CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(pins));
	expState = DIGITAL_CMP_STATE_LOW;
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);

	TMResultM result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
	CHECK_EQUAL(TMResultM(TM_FAIL), result);

	// CompareStateSequential test
	FloatM1D delay(pins.GetNumPins(), 0.01);
	DigitalDrvStateM1D seqDrvState(pins.GetNumPins(), DIGITAL_DRV_STATE_LOW);
	result = DIGITAL.TestCompareStateSequential(pins, seqDrvState, expState, delay, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

	// DriveMode Pattern - DriveState High - CompareState High
	DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_HIGH);
    TIME.QueueDelay("Pin_States", 0.001);  // 1 msec
    TIME.Wait("Pin_States");
	CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(pins));
	expState = DIGITAL_CMP_STATE_HIGH;
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);

	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_FAIL));
	CHECK_EQUAL(TMResultM(TM_FAIL), result);
	result = DIGITAL.TestCompareState(pins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

	// CompareStateSequential test
	seqDrvState = DIGITAL_DRV_STATE_HIGH;
	result = DIGITAL.TestCompareStateSequential(pins, seqDrvState, expState, delay, TMResultM(TM_PASS));
	CHECK_EQUAL(TMResultM(TM_PASS), result);

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
	DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);
}

TEST(VIH_Measurement)
{
	PinML pins("pinGroup1");
	cout << "Running Driver High Level Measurement Test..." << endl;

	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	DIGITAL.SetVih(pins, 2.15);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);

	VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
	VI.ConnectDZ(pins, VI_MODE_LOCAL);
	VI.InitializeMeasure(pins);

	FloatM1D result;
	FloatM1D sim(pins.GetNumPins(), 2.15);

	VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 2.5, 4, 100e-6);
	VI.ReadMeasureAverage(pins, result, sim);

	CHECK_CLOSE(2.15, result, 2.15 * 0.15); // 15% of value 

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	VI.Disconnect(pins);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
}

TEST(VIL_Measurement)
{
	PinML pins("pinGroup1");
	cout << "Running Driver Low Level Measurement Test..." << endl;

	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	DIGITAL.SetVil(pins, 0.75);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);

	VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
	VI.ConnectDZ(pins, VI_MODE_LOCAL);
	VI.InitializeMeasure(pins);

	FloatM1D result;
	FloatM1D sim(pins.GetNumPins(), 0.75);

	VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 1.0, 4, 100e-6);
	VI.ReadMeasureAverage(pins, result, sim);

	CHECK_CLOSE(0.75, result, 0.75 * 0.15);

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	VI.Disconnect(pins);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
}

TEST(VOH_Test)
{
	PinML pins("pinGroup1");
	cout << "Running Comparator Level Test..." << endl;

	DigitalCmpStateM1D cmpState(pins.GetNumPins());
	DigitalCmpStateM1D expState(pins.GetNumPins());

	FloatM1D high(pins.GetNumPins(), 1.8 V);
	FloatM1D low(pins.GetNumPins(), 0.7 V);
	const FloatS tolerance = 10.0e-02;

	// check comparator level by using high level of driver
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	DIGITAL.SetVih(pins, high);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
	DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);

	DIGITAL.SetVoh(pins, high + 2*tolerance);
	expState = DIGITAL_CMP_STATE_LOW;
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);

	DIGITAL.SetVoh(pins, high - 2*tolerance);
	expState = DIGITAL_CMP_STATE_HIGH;
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);

	// check comparator level by using low level of driver
	DIGITAL.SetVil(pins, low);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);

	DIGITAL.SetVoh(pins, low + 2*tolerance);
	expState = DIGITAL_CMP_STATE_LOW;
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);

	DIGITAL.SetVoh(pins, low - 2*tolerance);
	expState = DIGITAL_CMP_STATE_HIGH;
	DIGITAL.ReadCompareState(pins, cmpState, expState);
	CHECK_EQUAL(expState, cmpState);

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
}

TEST(VTERM_Measurement)
{
	PinML pins("pinGroup1");
	cout << "Running Termination Level Measurement Test..." << endl;

	UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
	UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	DIGITAL.SetVref(pins, 1.3);
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_VTT);

	VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
	VI.ConnectDZ(pins, VI_MODE_LOCAL);
	VI.InitializeMeasure(pins);

	delayMgr.Wait(10e-3);

	FloatM1D result;
	FloatM1D sim(pins.GetNumPins(), 1.3);

	VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 2.0, 4, 100e-6);
	VI.ReadMeasureAverage(pins, result, sim);

	CHECK_CLOSE(1.3, result, 1.3 * 0.15);

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	VI.Disconnect(pins);
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
}

TEST(DCL_Disconnect_Test)
{
	// run on HW only
	if (isSim())
		return;

	PinML pins("pinGroup1");
	cout << "Running DCL Disconnect Test..." << endl;

	VI.Force(pins, VI_FORCE_V, 0.0, 3.5, 40.75e-3);
	VI.Force(pins, VI_FORCE_I, 0.0, 40.75e-3, 3.65, -1.5);

	double vih(2.15);

	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	DIGITAL.SetVih(pins, vih);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);

	VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
	VI.ConnectDZ(pins, VI_MODE_LOCAL);
	VI.Gate(pins, VI_GATE_ON);
	VI.InitializeMeasure(pins);
    
	VI.Force(pins, VI_FORCE_I, 5e-3, 40e-3, 2.8, -1.5);

	FloatM1D result;
	FloatM1D sim(pins.GetNumPins(), vih);

	VI.ClearMeasurements(pins);
	VI.SetMeasureMethod(MEASURE_SERIAL);
	VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 2.5, 4, 10e-6);
	VI.ReadMeasureAverage(pins, result, 2.4);
	//Vih = 2.15 V
	//i_force = 5 mA
	//DCL driver output source impedance = 50 Ohm
	CHECK_CLOSE(2.4, result, 2.4 * 0.15); // 2.15 + 5e-3 * 50 = 2.4

        vih = 2.3;
        DIGITAL.SetVih(pins, vih);
	VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.5, 4, 10e-6);
	VI.ReadMeasureAverage(pins, result, 2.55);
	//Vih = 2.3 V
	//i_force = 5 mA
	//DCL driver output source impedance = 50 Ohm
	CHECK_CLOSE(2.55, result, 2.55 * 0.15); // 2.3 + 5e-3 * 50 = 2.55

        vih = 3.0;
        DIGITAL.SetVih(pins, vih);
	VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.5, 4, 10e-6);
	VI.ReadMeasureAverage(pins, result, 2.8);
	//Vih = 3.0 V
	//i_force = 5 mA
	//DCL driver output source impedance = 50 Ohm
	CHECK_CLOSE(2.8, result, 2.8 * 0.15); // 3.0 + 5e-3 * 50 = 3.25 but clamp at 2.8

        vih = 1.0;
        DIGITAL.SetVih(pins, vih);
	VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.5, 4, 10e-6);
	VI.ReadMeasureAverage(pins, result, 1.25);
	//Vih = 1.0 V
	//i_force = 5 mA
	//DCL driver output source impedance = 50 Ohm
	CHECK_CLOSE(1.25, result, 1.25 * 0.15); // 1.0 + 5e-3 * 50 = 1.25

	//check the disconnect state
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
        Breakpoint("after disconnect_dcl_to_DUT");
	VI.ClearMeasurements(pins);
	VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 2.0, 4, 10e-6);
	VI.ReadMeasureAverage(pins, result, 2.8);
	CHECK_CLOSE(2.8, result, 2.8 * 0.15); // v_clamp = 2.8

	//check the connect state
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 2.0, 4, 10e-6);
	VI.ReadMeasureAverage(pins, result, 1.25);
	//Vih = 1.0 V
	//i_force = 5 mA
	//DCL driver output source impedance = 50 Ohm
	CHECK_CLOSE(1.25, result, 1.25 * 0.15); // 1.0 + 5e-3 * 50 = 1.25

	vih = 3.0;
	DIGITAL.SetVih(pins, vih);
	VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.5, 4, 10e-6);
	VI.ReadMeasureAverage(pins, result, 2.8);
	//Vih = 3.0 V
	//i_force = 5 mA
	//DCL driver output source impedance = 50 Ohm
	CHECK_CLOSE(2.8, result, 2.8 * 0.15); // 3.0 + 5e-3 * 50 = 3.25 but clamp at 2.8

        vih = 1.0;
        DIGITAL.SetVih(pins, vih);
	VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.5, 4, 10e-6);
	VI.ReadMeasureAverage(pins, result, 1.25);
	//Vih = 1.0 V
	//i_force = 5 mA
	//DCL driver output source impedance = 50 Ohm
	CHECK_CLOSE(1.25, result, 1.25 * 0.15); // 1.0 + 5e-3 * 50 = 1.25

	//check the disconnect state
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	VI.Disconnect(pins);
	VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
	VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 2.0, 4, 10e-6);
	VI.ReadMeasureAverage(pins, result, 2.8);
	CHECK_CLOSE(2.8, result, 2.8 * 0.15); // v_clamp = 2.8

	//check the connect state
	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
	VI.Disconnect(pins);
	VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 2.0, 4, 10e-6);
	VI.ReadMeasureAverage(pins, result, 1.25);
	//Vih = 1.0 V
	//i_force = 5 mA
	//DCL driver output source impedance = 50 Ohm
	CHECK_CLOSE(1.25, result, 1.25 * 0.15); // 1.0 + 5e-3 * 50 = 1.25

	VI.Force(pins, VI_FORCE_V, 0.0, 3.5, 40.75e-3);
	VI.Force(pins, VI_FORCE_I, 0.0, 40.75e-3, 3.65, -1.5);

	VI.Disconnect(pins);
	VI.Gate(pins, VI_GATE_OFF_LOZ);
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
}

TEST(Cnannel_Mode_Test)
{
	// dut pin directions associated with driver modes:
	// DIGITAL_DRV_MODE_PATTERN - Input(Bidirectional)
	// DIGITAL_DRV_MODE_HIGH	- Input(Bidirectional)
	// DIGITAL_DRV_MODE_LOW		- Input(Bidirectional)
	// DIGITAL_DRV_MODE_ON		- Input(Bidirectional)
	// DIGITAL_DRV_MODE_OFF		- Output

	PinML pins("pinGroup2");
	cout << "Running Channel Mode Test..." << endl;

	FloatM1D high(pins.GetNumPins(), 2.25 V);
	FloatM1D low(pins.GetNumPins(), 0.75 V);
	FloatM1D vref(pins.GetNumPins(), 1.7 V);

	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	DIGITAL.SetVih(pins, high);
	DIGITAL.SetVil(pins, low);
	DIGITAL.SetVref(pins, vref);

	//testing input channel mode
	PinM input("pin1");
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
	CHECK_CLOSE((high + low)/2, DIGITAL.GetVref(input), 0.01);

	//testing output channel mode
	PinM output("pin2");
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
	CHECK_CLOSE(vref, DIGITAL.GetVref(output), 0.01);

	//testing bi-directional channel mode
	PinM bidirect("pin3");
	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);
	CHECK_CLOSE((high + low)/2, DIGITAL.GetVref(bidirect), 0.01);

	DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

TEST(Tornado_Initialize)
{
	PinML pins("pinGroup1");
	cout << "Running Initialize Test..." << endl;

	{
		TimeCapture tag("Tornado_Init:setVil/h/oh/vref single");
		DIGITAL.SetVih(pins, 2.5 V);
		DIGITAL.SetVil(pins, 0.9 V);
		DIGITAL.SetVoh(pins, 2.3 V);
		DIGITAL.SetVref(pins, 1.7 V);
	}

	DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
	DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_MASK);
	DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);

	DIGITAL.Initialize(pins);

	//Connect
	CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

	// Pin Modes
	CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));
	CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(pins));
	CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));
	CHECK_EQUAL(DIGITAL_DIFF_NONE, DIGITAL_GetDifferentialMode(pins));

	// Drive State
	CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

	// Levels
	CHECK_CLOSE(0.0, DIGITAL.GetVih(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVil(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVoh(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 0.01);
}


TEST(Tornado_LoopLevels)
{
	PinML pins("allPins");
	cout << "Running LoopLevels Test..." << endl;

	{
		TimeCapture tag("Tornado_LoopLevels:setting1");
		DIGITAL.SetVih(pins, 1.5 V);
		DIGITAL.SetVil(pins, 0.4 V);
		DIGITAL.SetVoh(pins, 1.8 V);
		DIGITAL.SetVref(pins, 1.3 V);
	}
	{
		TimeCapture tag("Tornado_LoopLevels:setting1");
		DIGITAL.SetVih(pins, 2.5 V);
		DIGITAL.SetVil(pins, 0.9 V);
		DIGITAL.SetVoh(pins, 2.3 V);
		DIGITAL.SetVref(pins, 1.7 V);
	}
	{
		TimeCapture tag("Tornado_LoopLevels:setting1");
		DIGITAL.SetVih(pins, 1.5 V);
		DIGITAL.SetVil(pins, 0.4 V);
		DIGITAL.SetVoh(pins, 1.8 V);
		DIGITAL.SetVref(pins, 1.3 V);
	}
	double firstTag = _tagTable.back().second;
	Cosmos::MicroSecDelay testTime(10000000); // Run for 10 seconds.
	for (int i(100); (--i > 0) && !testTime.isDone(); ) {
		{
			TimeCapture tag("Tornado_LoopLevels:setting1");
			DIGITAL.SetVih(pins, 2.5 V);
			DIGITAL.SetVil(pins, 0.9 V);
			DIGITAL.SetVoh(pins, 2.3 V);
			DIGITAL.SetVref(pins, 1.7 V);
		}
		{
			TimeCapture tag("Tornado_LoopLevels:setting2");
			DIGITAL.SetVih(pins, 1.5 V);
			DIGITAL.SetVil(pins, 0.4 V);
			DIGITAL.SetVoh(pins, 1.8 V);
			DIGITAL.SetVref(pins, 1.3 V);
		}
	}
	double lastTag = _tagTable.back().second;

	{
		TimeCapture tag("Tornado_LoopLevels:shutdown");
		DIGITAL.SetVih(pins, 0.0 V);
		DIGITAL.SetVil(pins, 0.0 V);
		DIGITAL.SetVoh(pins, 0.0 V);
		DIGITAL.SetVref(pins, 0.0 V);
	}

#ifdef DISPLAY_TIME
	std::cout<<"\n TagTimer Table: "<<_tagTable.size()<<" entries:"<<std::endl;
	for(int i(0); i< _tagTable.size(); i+=10) 
		std::cout<<"  "<<Cosmos::SecondsValue(_tagTable[i].second)<<" == "<<_tagTable[i].first<<std::endl;
	std::cout<<std::endl;
	std::cout<<"  First / last delta= "<<Cosmos::SecondsValue(lastTag-firstTag)<<std::endl;
	std::cout<<std::endl;
#endif
}

TEST(DefaultsAtEndOfTest)
{
	// run both on simulator and tester
	cout << "Running Defaults At End of Test..." << endl;
	PinML pins("pinGroup1");
	CHECK(pins.Valid());

	//Connect
	CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

	// Pin Modes
	CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));
	CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(pins));
	CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));
	CHECK_EQUAL(DIGITAL_DIFF_NONE, DIGITAL_GetDifferentialMode(pins));

	//Drive State
	CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

	// Levels
	CHECK_CLOSE(0.0, DIGITAL.GetVih(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVil(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVoh(pins), 0.01);
	CHECK_CLOSE(0.0, DIGITAL.GetVref(pins), 0.01);
}
