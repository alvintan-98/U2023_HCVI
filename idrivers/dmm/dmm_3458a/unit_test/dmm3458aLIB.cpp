///////////////////////////////////////////////////////////////////////////////
//
// dmm34401aLIB.cpp/dmm3458aLIB.cpp/dmm34461aLIB.cpp
//
///////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "support_lib/dmm_support/DMMDiagEnum.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"
#include "testerbus/manager/TesterBusIf.h"
// diags/include
#include "DCVBase.h"

/*#define DEBUG_GDT

#ifdef DEBUG_GDT
extern void EV_BreakPoint(const char* breakPointName);
#else
#define EV_BreakPoint(str)
#endif
*/

using namespace LTXC;
using namespace DMM_Enum;

namespace {
	UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());

	PinM pinDMM;
	PinML ForcePinML;

	// return true is on simulator
	bool isSim() {
		static bool isSim = dvrMgr->isSimulator();
		return isSim;
	}

	// This delay related functions should be part of utility programs.
	UTL_DELAY_MANAGER * DelayManager = UTL_DELAY_MANAGER::GetDelayManager();

	void WaituSec(unsigned int useconds)
	{
		float   period = 1.0E-6;
		DelayManager->QueueSystemDelay(period * (float)useconds);
		DelayManager->WaitForSystem();
	}
}

//This test should be called first because it initializes required pins for all tests.
TEST(Pins)
{
	// EUT is using user supplied adapterboard declaring user pin "DmmPin".
	// HUT on real tester is using diag autogen adapterboard declaring dmm pin group "All_dmm". First pin of"All_dmm" pingroup is used.
	// pinDMM name in EUT adapterboard must be different than the one provided by diag autogen adapterboard because diag autogen needs unique tr base symbol name and tr base symbol pin name is global, not per adapterboard.
	StringS programName(SYS.GetProgramFileName());
	if (!isSim() || programName.Length() != 0)
	{
		pinDMM = PinML("ALL_dmm")[0];
		if (!testerType.compare("Xseries"))
		{
			ForcePinML = ("Slot3_VI_1");
		}
		else if (!testerType.compare("PHX"))
		{
			if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
				ForcePinML = ("Slot31_VTREF_1");
			else
			ForcePinML = ("Slot30_THCTL_1");
		}
		else if (!testerType.compare("DMD"))
		{
			ForcePinML = ("Slot0_DP_80");
		}
	} else
	{
		pinDMM = "DmmPin";
		ForcePinML = ("FPin");
	}
	CHECK(pinDMM.Valid());
	CHECK(ForcePinML.Valid());

	// if HUT on real tester, check if expected system DMM has databus connection
	if (!isSim() || programName.Length() != 0) {
		StringS hwTypeS(programName), ext("HUT.una");
		hwTypeS.Erase(hwTypeS.RFind(ext), ext.Length());
		std::string hwType(hwTypeS);
		for (std::string::iterator itr(hwType.begin()), iEnd(hwType.end()); itr != iEnd; ++itr)
			*itr = toupper(*itr);

		BoolS isValid(false);
		StringS hwTypeSsystem(SYS.GetHardwareType(pinDMM.GetSlotNumber()[SITE_1], isValid)[0]);
		if (hwType.c_str() != hwTypeSsystem)
			std::cout << "Error: Invalid DMM type " << hwTypeSsystem << " detected on the system. Please connect a " << hwType << " as a system DMM."<< std::endl;
		CHECK_EQUAL(hwType.c_str(), hwTypeSsystem);
		CHECK(isValid);
	}
}

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-test
// CHECK_EQUAL() may be used as defaults are never rounded
TEST(Defaults)
{
	CHECK_EQUAL(DMM_DISCONNECTED, DMM.GetMeasureMode(pinDMM));
	CHECK_EQUAL(CONNECT_OFF, DMMDIAG.GetConnectState(pinDMM));
	// test again after sot
	dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
}

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
	// run on simulator only
	if (!isSim())
		return;
}


// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
// CHECK_EQUAL() may be used as constraints are never rounded
TEST(Constraints)
{
	//no  GetConstraints() for dmm
}

// Negative tests of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate TestEut.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   dmm3434aEUT.ut or dmm3458aHUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
TEST(NegativeTestsDMM)
{
	// run on simulator EUT only
	if (!isSim() || SYS.GetProgramFileName().Length() != 0)
		return;

	DMM.SetMeasureMode(pinDMM, DMM_MODE_MEASURE_POWER);
	DMM.SetMeasureSamples(pinDMM, 0);
	DMM.SetMeasureSamples(pinDMM, 1500);
	DMM.SetMeasureMode(pinDMM, DMM_DISCONNECTED);
}

TEST(NegativeTestsDMMDIAG)
{
	// run on simulator EUT only
	if (!isSim() || SYS.GetProgramFileName().Length() != 0)
		return;

	DMMDIAG.SetMeasureResolution(pinDMM, -200);
	DMMDIAG.SetMeasureResolution(pinDMM, 2000);
}


// TODO all valid values/enum must be test
TEST(DMM)
{
	// run on simulator EUT only
	if (!isSim() || SYS.GetProgramFileName().Length() != 0)
		return;

	FloatM resultM;
	FloatM simValM(0.1234567);

	DMM.Initialize(pinDMM);
	enum { DMMMeasureModeSize = 5 };
	DMM_MEASURE_MODE modes[DMMMeasureModeSize] =  { DMM_MODE_MEASURE_V, DMM_MODE_MEASURE_I, DMM_MODE_MEASURE_R2W, DMM_MODE_MEASURE_R4W,  DMM_DISCONNECTED};
	for (int mdx = 0; mdx < DMMMeasureModeSize; ++mdx) {
		DMM.SetMeasureMode(pinDMM, modes[mdx]);
		CHECK_EQUAL(modes[mdx], DMM.GetMeasureMode(pinDMM));
		if (DMM_DISCONNECTED == modes[mdx])
			break;
		DMM.SetMeasureSamples(pinDMM, 1 + mdx);
		CHECK_EQUAL(mdx + 1, DMM.GetMeasureSamples(pinDMM));
	}
}

TEST(DMMDIAG)
{
	if (isSim())
		return;
	DMM.Initialize(pinDMM);

	DMMDIAG.SetMeasureResolution(pinDMM, 0.00001);
	CHECK_EQUAL(0.00001, DMM.GetMeasureResolution(pinDMM));
	DMMDIAG.SetMeasureRate(pinDMM, DMM_RATE_SLOW);
	DMMDIAG.SetAutoZero(pinDMM, DMM_AUTO_ZERO_ONCE);
	DMMDIAG.SetInputImpedance(pinDMM, 10.0e+9);
	CHECK_EQUAL(10.0e+9 ,DMMDIAG.GetInputImpedance(pinDMM, 10.0e+9));
	CHECK_EQUAL(true, DMMDIAG.UsingRearTerminals(pinDMM, false));
	//DMMDIAG.LockFrontPanel(pinDMM, true);
	DMMDIAG.setNPLC(pinDMM, DMM_MODE_MEASURE_V, 10);
	CHECK_EQUAL(10, DMMDIAG.getNPLC(pinDMM, DMM_MODE_MEASURE_V, 10));
	CHECK_EQUAL("000000", DMMDIAG.GetSerialNum(pinDMM, "000000"));
	//DMMDIAG.LockFrontPanel(pinDMM, false);
}

// Test the default status values at eot
// CHECK_EQUAL() may be used as defaults are never rounded
TEST(DefaultAtEndOfTest)
{
	dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

	CHECK_EQUAL(DMM_DISCONNECTED, DMM.GetMeasureMode(pinDMM));
	CHECK_EQUAL(CONNECT_OFF, DMMDIAG.GetConnectState(pinDMM));
}

// Test to make sure that only numeric data (no unit string) are being sent to
// the DMM.
TEST(ScalarData)
{
	FloatM resultM;
	FloatM simValM(0.0);
	std::string rangeResponse;
	std::string resResponse;
	double range=0.0;
	double resolution=0.0;
	BoolS   slotValid=false;
	DMM.SetMeasureMode    (pinDMM, DMM_MODE_MEASURE_V);
	DMM.SetMeasureSamples (pinDMM, 1);
	//                     range            resolution
	DMM.Measure (pinDMM, FloatS("1.0V"), FloatS("0.1mV"), resultM, simValM);
	// We don't care what the measured value is.  We want to know what the
	// programmed meter range and resolution are.  Those queries are
	// meter-specific.

	if (SYS.GetHardwareType(208, slotValid) == "DMM3458A") {
		DMMDIAG.WriteString(pinDMM, "FUNC?");
		rangeResponse = DMMDIAG.ReadString(pinDMM, "1, 1.0");
		CHECK_EQUAL ( "1, 1.0", rangeResponse );
		DMMDIAG.WriteString(pinDMM, "RES?");
		resResponse = DMMDIAG.ReadString(pinDMM, "100.000000E-06");
		resolution = atof(resResponse.c_str());
		CHECK_EQUAL ( 100.0E-06, resolution );
	}
	else {  // 34401A, 34461A
		DMMDIAG.WriteString(pinDMM, "VOLT:RANGE?");
		rangeResponse = DMMDIAG.ReadString(pinDMM, "1, 1.0");
		range = atof(rangeResponse.c_str());
		CHECK_EQUAL ( 1.0, range );
		DMMDIAG.WriteString(pinDMM, "VOLT:RESOLUTION?");
		resResponse = DMMDIAG.ReadString(pinDMM, "100.000000E-06");
		resolution = atof(resResponse.c_str());
		CHECK_EQUAL ( 100.0E-06, resolution );
	}

	// Change to a different range, and check again.
	DMM.Measure (pinDMM, FloatS("10.0V"), FloatS("1.0mV"), resultM, simValM);

	if (SYS.GetHardwareType(208, slotValid) == "DMM3458A") {
		DMMDIAG.WriteString(pinDMM, "FUNC?");
		rangeResponse = DMMDIAG.ReadString(pinDMM, "1, 10");
		CHECK_EQUAL ( "1, 10", rangeResponse );
		DMMDIAG.WriteString(pinDMM, "RES?");
		resResponse = DMMDIAG.ReadString(pinDMM, "1.00000000E-03");
		resolution = atof(resResponse.c_str());
		CHECK_EQUAL ( 1.0E-03, resolution );
	}
	else {  // 34401A, 34461A
		DMMDIAG.WriteString(pinDMM, "VOLT:RANGE?");
		rangeResponse = DMMDIAG.ReadString(pinDMM, "10");
		range = atof(rangeResponse.c_str());
		CHECK_EQUAL ( 10, range );
		DMMDIAG.WriteString(pinDMM, "VOLT:RESOLUTION?");
		resResponse = DMMDIAG.ReadString(pinDMM, "1.000000E-03");
		resolution = atof(resResponse.c_str());
		CHECK_EQUAL ( 1.0E-03, resolution );
	}
}

TEST(GrossTestDMM)
{
	dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
	int thcSlot = FIRST_THCTL_SLOT;
	if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
	  thcSlot = 31; // Vtref slot on DxV.

	if (!testerType.compare("Xseries"))
	{
		FloatM resultM;
		FloatM simValM(0.1234567);

		VI.Initialize (ForcePinML);

		FloatM voltageVal = 2.35;

		// Configure OVI to source 2.35V
		//    VI.SetMeasureIRange (ForcePinML, 0.01);
		VI.SetClampsI (ForcePinML, 0.0050);  
		VI.ForceV     (ForcePinML, voltageVal);
		VI.Gate       (ForcePinML, VI_GATE_ON);

		SYS.Connect(ForcePinML,      SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
				pinDMM, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
		// Configure DMM 
		DMM.SetMeasureMode    (pinDMM, DMM_MODE_MEASURE_V);
		DMM.SetMeasureSamples (pinDMM, 10);
		simValM = voltageVal;

		// Measure with range 5.0V
		DMM.Measure (pinDMM, FloatS(5.0), FloatS(0.0001), resultM, simValM);
		CHECK_CLOSE ( voltageVal, resultM, voltageVal*0.05 );

		DMM.SetMeasureMode(pinDMM, DMM_DISCONNECTED);
		SYS.Disconnect(ForcePinML, pinDMM);
	}
	else if (!testerType.compare("DMD")) {
		float rangeI=0.00008; // small Current range
		float forceV=2.5; // start with 1V.

		VI.ForceI(ForcePinML,0,rangeI); // Opens Force connection. Must be before SYS.Connect
		VI.ForceV(ForcePinML,forceV); // Opens Force connection. Must be before SYS.Connect

		SYS.Connect( pinDMM, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, ForcePinML, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);

		VI.Connect(ForcePinML,VI_TO_DUT,VI_MODE_LOCAL); // This is needed, SYS.Connect is not enough
		if (!isSim()) {
			FloatM expectValM = forceV;
			FloatM simValM = expectValM;
			float  resolution = 10e-6; // 10uV
			float  marginErr = 0.10;    
			FloatM resultM;
			DMMDIAG.DisplayOff(pinDMM, true, "Not updating");
			//DMMDIAG.DisplayOff(pinDMM, true, "Disable updating, to speed up throughput");
			DMM.Measure (pinDMM, 5.0, resolution, resultM, simValM); // Make the measurements
			//TODO CHECK_CLOSE(5, DMM.GetMeasureRange(pinDMM));
			CHECK_CLOSE(resolution, DMM.GetMeasureResolution(pinDMM), 1e-10);
			CHECK_CLOSE ( expectValM, resultM, expectValM * marginErr );
			DMMDIAG.DisplayOff(pinDMM, false  , "Not updating");

		}
		SYS.Disconnect(ForcePinML, pinDMM);
		VI.Disconnect(ForcePinML);

	}else if (!testerType.compare("PHX"))
	{
		if (isSim())
			return;
		thctl_dcvpmu m_pmu;

		SYSTEMDIAG.InitDCSubSystem(thcSlot);
		if (!SYSTEMDIAG.TesterSimulated()) {
			m_pmu.init(thcSlot);
			m_pmu.set_measure_mode_voltage(thcSlot, 1, 10.0);
		}
			SYS.Connect(pinDMM, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, ForcePinML, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);

		double voltage_force = 8;
		double force_range = 10;
		double expectVal = voltage_force;
		float  marginErr = 0.10;
		double result;
		FloatM resultM;

		m_pmu.force(thcSlot, 1, voltage_force, force_range, 10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
		SYSTEMDIAG.SetVoltageForceConfig(thcSlot, 10, 16);
		m_pmu.close_relay_cal_bus(thcSlot, 1);
		WaituSec(500);
		m_pmu.gate_on(thcSlot, 1);

		DMM.Measure(pinDMM, force_range, 0.00001, resultM, resultM);
		//result = DMMDIAG.Measure(pinDMM, voltage_force);
		CHECK_CLOSE ( expectVal, resultM, expectVal * marginErr );

		//CHECK_EQUAL(1e+06, DMM.GetPowerFrequency(pinDMM));
		//CHECK_EQUAL(0,  DMM.GetPowerLevel(pinDMM));
		SYS.Disconnect(ForcePinML, pinDMM);
	}
	dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}

TEST(GrossTestDMMDIAG)
{
	dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
	float rangeI=0.00008; // small Current range
	float forceV=1.00; // start with 1V.

	FloatS voltageSet =FloatS(forceV); // set the AwgHsb to drive a 0.8v differential
	FloatM voltageVal =FloatM(forceV * 2); // the expected voltage measured on the ForceCal Low and ForceCal High is double (ie:0.8*2).
	//FloatM simValM = voltageVal;
	FloatM resultM;
	int thcSlot = FIRST_THCTL_SLOT;
	if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
	  thcSlot = 31; // Vtref slot on DxV.

	DMM.Initialize(pinDMM);

// --------------------------------
//  X-Series test
// --------------------------------
	if (!testerType.compare("Xseries"))
	{
		FloatM resultM;
		FloatM simValM(0.1234567);

		VI.Initialize (ForcePinML);

		FloatM voltageVal = 2.35;

		// Configure OVI to source 2.35V
		//    VI.SetMeasureIRange (ForcePinML, 0.01);
		VI.SetClampsI (ForcePinML, 0.0050);  
		VI.ForceV     (ForcePinML, voltageVal);
		VI.Gate       (ForcePinML, VI_GATE_ON);

		SYS.Connect(ForcePinML,      SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
				pinDMM, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);

		DMM.SetMeasureMode    (pinDMM, DMM_MODE_MEASURE_V);
		DMM.SetMeasureSamples (pinDMM, 10);
		simValM = voltageVal;

		// Measure with range 5.0V
		DMM.Measure (pinDMM, FloatS(5.0), FloatS(0.0001), resultM, simValM);
		CHECK_CLOSE ( voltageVal, resultM, voltageVal*0.05 );

		SYS.Disconnect(ForcePinML, pinDMM);
	}
// --------------------------------
//  DMD test
// --------------------------------
	else if (!testerType.compare("DMD"))
	{
		float rangeI=0.00008; // small Current range
		float forceV=1.00; // start with 1V.

		//loop on few voltages.
		for (int loopcnt=0; loopcnt<2; loopcnt++){

			forceV=forceV +  1.50;

			VI.ForceI(ForcePinML,0,rangeI); // Opens Force connection. Must be before SYS.Connect
			VI.ForceV(ForcePinML,forceV); // Opens Force connection. Must be before SYS.Connect

			SYS.Connect(pinDMM, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, ForcePinML, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
			if (!isSim()) {

				CHECK_EQUAL(CONNECT_ON, DMMDIAG.GetConnectState(pinDMM));
				CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(ForcePinML));
				CHECK_EQUAL(true, DMMDIAG.UsingRearTerminals(pinDMM, false));
			}
			VI.Connect(ForcePinML,VI_TO_DUT,VI_MODE_LOCAL); // This is needed, SYS.Connect is not enough

			// Configure DMM 
			DMM.SetMeasureMode(pinDMM, DMM_MODE_MEASURE_V);
			CHECK_EQUAL(DMM_MODE_MEASURE_V, DMM.GetMeasureMode(pinDMM));

			(UTL_DELAY_MANAGER::GetDelayManager())->Wait(10.0e-3); // wait 10mS

			// Measure with range 5.0V
			if (!isSim()) {
				FloatM expectValM = forceV;
				FloatM simValM = expectValM;
				float  resolution = 10e-6; // 10uV
				float  marginErr = 0.10;    
				FloatM resultM;
				DMMDIAG.DisplayOff(pinDMM, true, "Not updating");
				//DMMDIAG.DisplayOff(pinDMM, true, "Disable updating, to speed up throughput");
				DMM.Measure (pinDMM, 5.0, resolution, resultM, simValM); // Make the measurements
				//TODO CHECK_CLOSE(5, DMM.GetMeasureRange(pinDMM));
				CHECK_CLOSE(resolution, DMM.GetMeasureResolution(pinDMM), 1e-10);
				CHECK_CLOSE ( expectValM, resultM, expectValM * marginErr );
				DMMDIAG.DisplayOff(pinDMM, false  , "Disable updating, to speed up throughput");

			}

			SYS.Disconnect(pinDMM, ForcePinML);
			if (!isSim()) {
				CHECK_EQUAL(CONNECT_OFF, DMMDIAG.GetConnectState(pinDMM));
				CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(ForcePinML));
			}

			SYS.Connect(pinDMM, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, ForcePinML, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
			if (!isSim()) {
				CHECK_EQUAL(CONNECT_ON, DMMDIAG.GetConnectState(pinDMM));
				CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(ForcePinML));
			
				FloatM expectValM = forceV;
				FloatM simValM = expectValM;
				float  resolution = 10e-6; // 10uV
				float  marginErr = 0.10;    
				FloatM resultM;

				resultM = DMMDIAG.Measure(pinDMM, forceV);
				CHECK_CLOSE ( expectValM, resultM, expectValM * marginErr );
			}

			SYS.DisconnectAll();

			if (!isSim()) {
				CHECK_EQUAL(CONNECT_OFF, DMMDIAG.GetConnectState(pinDMM));
				CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(ForcePinML));

				DMMDIAG.SetAutoZero(pinDMM, DMM_AUTO_ZERO_ON);
				DMMDIAG.SetInputImpedance(pinDMM, 10.0e+9);
				CHECK_EQUAL(10.0e+9 ,DMMDIAG.GetInputImpedance(pinDMM, 10.0e+9));
				DMMDIAG.SetVoltageConfig(pinDMM, 5.0, 0.00002);
				DMMDIAG.SetResistanceConfig(pinDMM,two_Wire, 5.0, 0.0002);

				DMMDIAG.SetMeasureResolution(pinDMM, 0.00001);
				CHECK_EQUAL(0.00001, DMM.GetMeasureResolution(pinDMM));

				DMMDIAG.setNPLC(pinDMM, DMM_MODE_MEASURE_V, 10);
				CHECK_EQUAL(10, DMMDIAG.getNPLC(pinDMM, DMM_MODE_MEASURE_V, 10));
				DMMDIAG.SetMeasureRange(pinDMM, 16);
			}

			SYS.Connect( ForcePinML, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, pinDMM, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
			if (!isSim()) {
				ConnectStateM cs = DMMDIAG.GetConnectState(pinDMM);
				CHECK_EQUAL(CONNECT_ON, cs);
				CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(ForcePinML));
			}

			SYS.DisconnectAll();
			VI.Disconnect(ForcePinML);
		}
	} 
// --------------------------------
//  PHX test
// --------------------------------
	else if (!testerType.compare("PHX"))
	{
		thctl_dcvpmu m_pmu;
		eVrng vrange = tenVolt;
		double range_res =  0.00001;
		double nplc;

		SYSTEMDIAG.InitDCSubSystem(thcSlot);

		if (!SYSTEMDIAG.TesterSimulated()) {
			CHECK_EQUAL(true, DMMDIAG.UsingRearTerminals(pinDMM, false));
			DMM.SetMeasureSamples(pinDMM, 10);
			CHECK_EQUAL(10, DMM.GetMeasureSamples(pinDMM));
			DMMDIAG.SetVoltageConfig(pinDMM, 10.0, 0.00001);
			DMMDIAG.SetVoltageConfig(pinDMM, 1E+1, -1.0);
			DMM.SetMeasureMode(pinDMM, DMM_MODE_MEASURE_V);
			CHECK_EQUAL(DMM_MODE_MEASURE_V, DMM.GetMeasureMode(pinDMM));
			DMMDIAG.SetMeasureResolution(pinDMM, 0.00001);
			CHECK_EQUAL(0.00001, DMM.GetMeasureResolution(pinDMM));
			DMMDIAG.setNPLC(pinDMM, DMM_MODE_MEASURE_V, 10);
			CHECK_EQUAL(10, DMMDIAG.getNPLC(pinDMM, DMM_MODE_MEASURE_V, 10));
			DMMDIAG.SetMeasureRange(pinDMM, 10);
			CHECK_EQUAL(10, DMM.GetMeasureRange(pinDMM));
			CHECK_EQUAL(CONNECT_OFF, DMMDIAG.GetConnectState(pinDMM));
			DMM.SetMeasureSamples(pinDMM, 1);
		}

		// Initialize DC subsystems
		SYSTEMDIAG.InitDCSubSystem(thcSlot);
		if (!SYSTEMDIAG.TesterSimulated()) {
			m_pmu.init(thcSlot);
			m_pmu.set_measure_mode_voltage(thcSlot, 1, 10.0);
		}
		SYS.DisconnectAll();
		if (!SYSTEMDIAG.TesterSimulated()) {
			SYS.Connect(pinDMM, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, ForcePinML, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
			CHECK_EQUAL(DMM_MODE_MEASURE_V, DMM.GetMeasureMode(pinDMM));
			CHECK_EQUAL(CONNECT_ON, DMM.GetConnectState(pinDMM));

			//SYS.Connect(pinDMM, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, ForcePinML, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
			
			//SYSTEMDIAG.SetRelay(thcSlot, "R_BHF_DHF", true);     // high force
			//SYSTEMDIAG.SetRelay(thcSlot, "R_BLF_DLF", true);     // low force
			double voltage_force = 8;
			double force_range = 10;
			double expectVal = voltage_force;
			float  marginErr = 0.10;
			double result;

			m_pmu.force(thcSlot, 1, voltage_force, force_range, 10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
			SYSTEMDIAG.SetVoltageForceConfig(thcSlot, 10, 16);
			m_pmu.close_relay_cal_bus(thcSlot, 1);
			WaituSec(500);
			m_pmu.gate_on(thcSlot, 1);
			DMMDIAG.SetMeasureRate(pinDMM, DMM_RATE_FAST);
			result = DMMDIAG.Measure(pinDMM, voltage_force);
			CHECK_CLOSE ( expectVal, result, expectVal * marginErr );

			CHECK_EQUAL(1e+06, DMM.GetPowerFrequency(pinDMM));
			CHECK_EQUAL(0,  DMM.GetPowerLevel(pinDMM));

			FloatM resultM;
			voltage_force = 5;
			force_range = 10;
			expectVal = voltage_force;
			m_pmu.force(thcSlot, 1, voltage_force, force_range, 10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
			DMM.Measure(pinDMM, force_range, 0.00001, resultM, resultM);
			CHECK_CLOSE ( expectVal, resultM, expectVal * marginErr );

			DMMDIAG.SetAutoZero(pinDMM, DMM_AUTO_ZERO_ON);
			DMMDIAG.SetInputImpedance(pinDMM, 10.0e+9);
			CHECK_EQUAL( 10.0e+9 ,DMMDIAG.GetInputImpedance(pinDMM, 10.0e+9));

			DMMDIAG.SetVoltageConfig(pinDMM, 5.0, 0.00002);
			DMMDIAG.SetResistanceConfig(pinDMM,two_Wire, 5.0, 0.0002);

			SYS.DisconnectAll();
		}
	}
	DMM.SetMeasureMode(pinDMM, DMM_DISCONNECTED);
	dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}
