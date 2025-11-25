//-----------------------------------------------------------------------------
// dmd_systemLIB.cpp
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include "UnisonDriver.h"
//#include "UTLDriverManager.h"
//#include "CSCRM_ResMap.h"
//#include "UODResMapInterface.h"
//#include "UTLDMDHelpers.h"

using namespace std;
//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
#include <EVO_SyncReference.hxx>
#include <UTLSyncManager.h>

#include <unit_test/LtxUtso.h>
// *****************************************************************************

bool SetupEntryObject(const char *Name)
{
    BaseSymbol *symb = TR_FindSymbol(Name);
    bool ret = false;
    if (symb != NULL) {
        switch(symb -> GetType()) {
            case EV_PAT_SEQ: {
                EVO_PSeq *pseq = (EVO_PSeq *)symb;
                pseq->Execute(EVS_PATTERN_EXEC);
                int cid = ev_RunTime.GetLastSpecCxt ();
                pseq->LoadTiming(cid);
                ev_RunTime.RegisterPSeq(pseq);
                ret = true;
            }
            break;
            case EV_PAT_SETUP: {
                EVO_PatSetup *setup = (EVO_PatSetup *)symb;
                ev_RunTime. SetLastPatSetup(setup, true);
                boolean stat = symb -> Execute();
                int cid = ev_RunTime.GetLastSpecCxt ();
                setup -> LoadTiming(cid);
                ev_RunTime.RegisterPatSetup(setup);
                ret = true;
            }
            break;
            case EV_THREAD:
            break;
            case EV_SPEC:
            break;
            case EV_MASK:
                ((EVO_Mask *)symb) -> Setup();
                ret = true;
            break;
            case EV_LEVELS:
                symb -> Execute();
                ret = true;
            break;
            case EV_FLOWNODE:
                ev_RunTime.RegisterFlowNode((EVO_FlowNode *)symb);
                ((EVO_FlowNode *)symb) -> ExecSpec();
                ret = true;
            break;
            case EV_SYNC_REFERENCE:
                ev_RunTime.RegisterSyncRef((EVO_SyncReference *) symb);
                ret = ((EVO_SyncReference *) symb) -> Execute();
            break;
        }
    }
    return ret;
}

// ***************************************************************************** *************************

namespace {
  bool isVerbose = false; // for debug verbose mode
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }
}

TEST(TesterSimulated)
{
//	printf ("\n--- \"TesterSimulated\" ---\n\n");
    if (!isSim())
    {
//        printf ("\n--- Using tester ---\n\n");
        CHECK_EQUAL(false, SYS.TesterSimulated().GetScalarValue());
    }
    else
    {
//        printf ("\n--- Simulating tester ---\n\n");
        CHECK_EQUAL(true, SYS.TesterSimulated().GetScalarValue());
    }
}

void process_event_PROGRAM_START() {

    dvrMgr->GetDriver("dmd_system")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
}

void process_event_END_OF_TEST() {

    dvrMgr->GetDriver("dmd_system")->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
	char const drivername[] = "dmd_system";
	int hwType;

	hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("DIBUP12V");
	UTL_AddValidationTypes("pin1", &hwType, 1);
	hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("DIBUF24V");
	UTL_AddValidationTypes("pin2", &hwType, 1);
	hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("DIBUP5V");
	UTL_AddValidationTypes("pin3", &hwType, 1);
	hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("DIBUN5V");
	UTL_AddValidationTypes("pin4", &hwType, 1);
	hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("DIBUR5V");
	UTL_AddValidationTypes("pin5", &hwType, 1);
	hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("DIBUCAL");
	UTL_AddValidationTypes("pin6", &hwType, 1);
	hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("DMM34401A");
	UTL_AddValidationTypes("pin7", &hwType, 1);
	hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SYSTRIGOUT");
	UTL_AddValidationTypes("trOut1", &hwType, 1);
	UTL_AddValidationTypes("trOut2", &hwType, 1);
	UTL_AddValidationTypes("trOut3", &hwType, 1);
	UTL_AddValidationTypes("trOut4", &hwType, 1);
	UTL_AddValidationTypes("trOut5", &hwType, 1);
	UTL_AddValidationTypes("trOut6", &hwType, 1);
	UTL_AddValidationTypes("trOut7", &hwType, 1);
	UTL_AddValidationTypes("trOut8", &hwType, 1);
	hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("SYSTRIGIN");
	UTL_AddValidationTypes("trIn1", &hwType, 1);
	UTL_AddValidationTypes("trIn2", &hwType, 1);
	UTL_AddValidationTypes("trIn3", &hwType, 1);
	UTL_AddValidationTypes("trIn4", &hwType, 1);
	UTL_AddValidationTypes("trIn5", &hwType, 1);
	UTL_AddValidationTypes("trIn6", &hwType, 1);
	UTL_AddValidationTypes("trIn7", &hwType, 1);
	UTL_AddValidationTypes("trIn8", &hwType, 1);
	dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);
}

// Test the default status values
TEST(Defaults)
{
//	printf("\n>>> Defaults >>>\n");
  // run both on simulator amd tester

  // test using pinlist
  PinML pins("pinGroup1");
  CHECK(pins.Valid());

  for (int cnt = 3; --cnt;) {

    // <add checks here>

    // test again after sot
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
  }
//  printf("<<< Defaults <<<\n");
}

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
// No noop for dmd_system
TEST(NoOp)
{
  // run on simulator only
  if (!isSim())
    return;

  // <add checks here>
}

// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
// CHECK_EQUAL() may be used as constraints are never rounded
TEST(Constraints)
{
  // run on simulator only
  if (!isSim())
    return;

  // test using pinlist
//  PinML pins("<pinname>");
//  FloatS1D fmin, fmax;

  // <add checks here>
  // TODO no constraints test for enums yet

  //<DRV>.GetConstraints(pins, <DRV>_CONSTR_<API_NAME>, fmax, fmin);
  //CHECK_EQUAL(<min double value>, fmin);
  //CHECK_EQUAL(<max double value>, fmax);
}

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate TestEut.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   TestEut.ut
//   unsetenv LTX_UT_ERROR_HANDLER
// NegativeTests may be broken down into many TEST blocks, one per API section
TEST(NegativeTests)
{
  // run on simulator only
  if (!isSim())
    return;

  // only test for error generated in physical idriver
  // some generic idriver may be tested here (idriver/apps UT)
  // do not test dmd services and utl_support layers ($DMD/src/services/UT)

  // <add checks here>

}

TEST(DUTPower)
{
  // run both on hardware and simulator

  PinML pins("pinGroup1");

  SYS.DisableDUTPower(pins);
  TIME.WaitForAllDelays();
  CHECK_EQUAL(SYS_POWER_OFF, SYS.ReadDUTPowerStatus(pins));
  CHECK_EQUAL(false, SYS.DUTBoardPowered());

  SYS.EnableDUTPower(pins);
  TIME.WaitForAllDelays();
  CHECK_EQUAL(SYS_POWER_ON, SYS.ReadDUTPowerStatus(pins));
  CHECK_EQUAL(true, SYS.DUTBoardPowered());

  SYS.DisableDUTPower(pins);
  TIME.WaitForAllDelays();
  CHECK_EQUAL(SYS_POWER_OFF, SYS.ReadDUTPowerStatus(pins));
  CHECK_EQUAL(false, SYS.DUTBoardPowered());

  // test using single pin
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr) {
    PinM pin(*pItr);
    SYS.EnableDUTPower(pin);
    TIME.WaitForAllDelays();
    CHECK_EQUAL(SYS_POWER_ON, SYS.ReadDUTPowerStatus(pin));
    CHECK_EQUAL(SYS_POWER_OFF, SYS.ReadDUTPowerStatus(pins - pin));
    SYS.DisableDUTPower(pin);
    TIME.WaitForAllDelays();
    CHECK_EQUAL(SYS_POWER_OFF, SYS.ReadDUTPowerStatus(pins));
  }

  // always true for the Diamond tester
  CHECK_EQUAL(true, SYS.TestHeadPowered());
}

TEST(Connect)
{
	PinML Pins1("pinGroup2");
	PinML Pins2("pinGroup3");

//	printf("\n>>> Connect test>>>\n");

	SYSConnectPathS Path1(SYS_PATH_DUT);
	SYSConnectPathS Path2(SYS_PATH_INSTRUMENT);
	SYSConnectModeS Mode1(SYS_MODE_ABUS);
	SYSConnectModeS Mode2(SYS_DMM_MODE_MEASURE_R2W);
	SYS.Connect(Pins1, Path1, Mode1, Pins2, Path2, Mode2);

	ConnectStateM1D connectState;

//	printf("\n--- GetConnectState(Pins1) ---\n");
	connectState = SYS.GetConnectState(Pins1);
	CHECK_EQUAL(CONNECT_ON, connectState);

//	printf("\n--- GetConnectState(Pins2) ---\n");
	connectState = SYS.GetConnectState(Pins2);
	CHECK_EQUAL(CONNECT_ON, connectState);

//	printf("\n--- Disconnect(Pins1, Pins2) ---\n");
	SYS.Disconnect(Pins1, Pins2);

//	printf("\n--- GetConnectState(Pins1) ---\n");
	connectState = SYS.GetConnectState(Pins1);
	CHECK_EQUAL(CONNECT_OFF, connectState);

//	printf("\n--- GetConnectState(Pins2) ---\n");
	connectState = SYS.GetConnectState(Pins2);
	CHECK_EQUAL(CONNECT_OFF, connectState);

	Mode2 = SYS_DMM_MODE_MEASURE_I;
	SYS.Connect(Pins1, Path1, Mode1, Pins2, Path2, Mode2);
	connectState = SYS.GetConnectState(Pins1);
	CHECK_EQUAL(CONNECT_ON, connectState);

	connectState = SYS.GetConnectState(Pins2);
	CHECK_EQUAL(CONNECT_ON, connectState);

	SYS.Disconnect(Pins1, Pins2);

	Mode2 = SYS_DMM_MODE_MEASURE_V;
	SYS.Connect(Pins1, Path1, Mode1, Pins2, Path2, Mode2);
	connectState = SYS.GetConnectState(Pins1);
	CHECK_EQUAL(CONNECT_ON, connectState);

	connectState = SYS.GetConnectState(Pins2);
	CHECK_EQUAL(CONNECT_ON, connectState);

	SYS.Disconnect(Pins1, Pins2);

	Mode2 = SYS_DMM_MODE_MEASURE_R4W;
	SYS.Connect(Pins1, Path1, Mode1, Pins2, Path2, Mode2);
	connectState = SYS.GetConnectState(Pins1);
	CHECK_EQUAL(CONNECT_ON, connectState);

	connectState = SYS.GetConnectState(Pins2);
	CHECK_EQUAL(CONNECT_ON, connectState);

	SYS.Disconnect(Pins1, Pins2);
	SYS.DisconnectAll();
//	printf("\n<<< End Connect test <<<\n");
}

TEST(DMMInitialize)
{
	PinM pinCAL("pin6");
	PinM pinDMM("pin7");
	if (!isSim())
	{
		DMM.Initialize(pinDMM);
	}

	DMMMeasureModeM measureMode;

	DMM.SetMeasureMode(pinDMM, DMM_MODE_MEASURE_I);
	measureMode = DMM.GetMeasureMode(pinDMM);
	CHECK_EQUAL(DMM_MODE_MEASURE_I, measureMode);

	DMM.SetMeasureMode(pinDMM, DMM_MODE_MEASURE_V);
	measureMode = DMM.GetMeasureMode(pinDMM);
	CHECK_EQUAL(DMM_MODE_MEASURE_V, measureMode);

	DMM.SetMeasureMode(pinDMM, DMM_MODE_MEASURE_R2W);
	measureMode = DMM.GetMeasureMode(pinDMM);
	CHECK_EQUAL(DMM_MODE_MEASURE_R2W, measureMode);

	DMM.SetMeasureMode(pinDMM, DMM_MODE_MEASURE_R4W);
	measureMode = DMM.GetMeasureMode(pinDMM);
	CHECK_EQUAL(DMM_MODE_MEASURE_R4W, measureMode);

	SYS.Connect(pinCAL, SYS_PATH_DUT, SYS_MODE_ABUS, pinDMM, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
	measureMode = DMM.GetMeasureMode(pinDMM);
	CHECK_EQUAL(DMM_MODE_MEASURE_V, measureMode);

	UnsignedS samples(1);
	DMM.SetMeasureSamples(pinDMM, samples);

	UnsignedM samplesResult(0);
	samplesResult = DMM.GetMeasureSamples(pinDMM);
	CHECK(samplesResult == 1);

	if (!isSim())
	{
		FloatM measure;
		DMM.Measure(pinDMM, FloatS(5 V), FloatS(10 uV) , measure, FloatM(2 V));

		FloatM Range = DMM.GetMeasureRange(pinDMM);
		CHECK(Range == 5 V);

		FloatM Resolution = DMM.GetMeasureResolution(pinDMM);
		CHECK(Resolution == 10 uV);
	}

	samples = 12;
	DMM.SetMeasureSamples(pinDMM, samples);

	samplesResult = 0;
	samplesResult = DMM.GetMeasureSamples(pinDMM);
	CHECK(samplesResult == 12);

	SYS.Disconnect(pinCAL, pinDMM);
	CHECK_ERRORS;
}

TEST(DUTBoardInfoTest)
{
	printf("\n>>> DUTBoardInfoTest >>>\n");
	BoolS saPresent = SYS.DUTBoardPresent ();
	std::cout << "The loadboard is ";
	if (saPresent == true)
		std::cout << "present!";
	else
		std::cout << "NOT present!";
	std::cout << std::endl;
	// DUTBoardPresent() returns true on simulator
	CHECK_EQUAL(true, saPresent);

	// the rest only with hardware
	if (isSim())
		return;

	BoardInfoStruct Info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
	std::cout << "DUT board:" << std::endl
			  << "Prefix:      " << Info.Prefix << std::endl
			  << "Part Number: " << Info.PartNumber << std::endl
			  << "Variation:   " << Info.Variation << std::endl
			  << "Revision:    " << Info.Revision << std::endl
			  << "Serial Num:  " << Info.SerialNumber << std::endl
			  << "Date:        " << Info.Date
			  << std::endl;
	printf("\n<<< DUTBoardInfoTest <<<\n");
}

TEST(DutBusTest)
{
	// only HUT
	if (isSim())
		return;

	SYSBusConfigInfoStruct Config;	// I2C
	PinM pin("pinI2C1");
	Config.ClockFrequency = 1 MHz;
	Config.SlaveID = 0;
	Config.AddressLength = 2;
	SYS.ConfigDUTBus(pin, Config);
	UnsignedS DataAddress(0);
	UnsignedM Data(0xAAAAAAAA);
	UnsignedM ReadData(0);
	UnsignedM SimulatedData(0x33333333);
//	Data[0] = 0xAAAAAAAA;
//	Data[1] = 0x55555555;
	SYS.WriteDUTBus(pin, DataAddress, Data);
	SYS.ReadDUTBus(pin, DataAddress, ReadData, SimulatedData);
}

TEST(SystemBifTests)
{
	StringS tmpStr("Initial string");
	StringS1D tmpStr1D;
	BoolS sim_flag, tmpBool;
	IntM tmpIntM;
	IntS fp;
	int waitf = 1, tmp_int;
	const char *res_str;

	printf("Entering system bif test\n");

	sim_flag = SYS.TesterSimulated();
	cout << "Tester Simulated returns " << sim_flag << endl;

	tmpStr = SYS.GetTesterName();
	res_str = tmpStr;
	cout << "Tester name = " << tmpStr << endl;

	tmpStr = SYS.GetProgramFileName();
	res_str = tmpStr;
	cout << "Program filename is " << tmpStr << endl;

	tmpStr = SYS.GetTesterOS();
	res_str = tmpStr;
	cout << "Tester OS = " << tmpStr << endl;

	tmpStr = SYS.GetTestHeadType();
	res_str = tmpStr;
	cout << "Testhead type = " << tmpStr << endl;

	tmpStr = SYS.GetProgramPath();
	res_str = tmpStr;
	cout << "Program Path = " << tmpStr << endl;

	tmpStr = SYS.GetStatementName();
	res_str = tmpStr;
	cout << "Statement Name = " << tmpStr << endl;

	tmpIntM = SYS.GetSoftwareBin();
	cout << "" << tmpStr << endl;
	printf("Software Bins = ");
	for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++)
	{
		cout << "" << tmpStr << endl;
		tmp_int = tmpIntM[*si1];
		printf("%d ", tmp_int);
	}
	printf("\n");

}

TEST(TriggerTest)
{
	printf("\n>>> TriggerTest >>>\n");

	const UTLSyncReferenceSupport::SyncType syncType = UTLSyncReferenceSupport::PinSyncType;

	UTL_SyncManager* syncMgr = UTL_SyncManager::Instance();

	// check successful SyncTable sync line allocation
	CHECK(SetupEntryObject("SyncTable1") == true);

	const PinML PinsTrigOut("pinTrigsOut");
//	cout << "  validate pinTrigsOut pins..." << endl;
	CHECK(PinsTrigOut.Valid());

	const PinML PinsTrigIn("pinTrigsIn");
//	cout << "  validate pinTrigsIn pins..." << endl;
	CHECK(PinsTrigIn.Valid());

	const PinML PinsIn1("trIn1");
//	cout << "ConnectSyncRef(\"Sync1\")..." << endl;
	SYS.ConnectSyncRef(PinsIn1, "Sync1");
	const PinML PinsOut1("trOut2");
//	cout << "ConnectSyncRef(\"Sync2\")..." << endl;
	SYS.ConnectSyncRef(PinsOut1, "Sync2");

	SYS.DisconnectSyncRef(PinsIn1);
	SYS.DisconnectSyncRef(PinsOut1);

//	cout << "  ClearTrigger(PinsTrigIn)..." << endl;
	SYS.ClearTrigger(PinsTrigIn);

//	cout << "  GenerateTrigger(PinsTrigOut)..." << endl;
	SYS.GenerateTrigger(PinsTrigOut);

	BoolM1D triggerState(PinsTrigIn.GetNumPins(), true);
	BoolM1D triggerExpected(PinsTrigIn.GetNumPins(), false);
	if (!isSim())
	{
		triggerExpected.SetValue(0, true);	// expected true for the 1st trigger
	}
//	cout << "  ReadTriggerState(PinsTrigIn)..." << endl;
	// got unstable on diamond1-lnx recently,
	// on diamond3-lnx doesn't work at all
	for (int i = 0; i < 7; i++)
	{
		triggerState = SYS.ReadTriggerState(PinsTrigIn, BoolM1D(PinsTrigIn.GetNumPins(), false));
		if (triggerState == triggerExpected)
			break;
	}
//	triggerState.Print();
	CHECK_EQUAL(triggerExpected, triggerState);

//	cout << "  ClearTrigger(PinsTrigIn)..." << endl;
	triggerExpected = false;
	SYS.ClearTrigger(PinsTrigIn);
	SYS.ClearTrigger(PinsTrigIn);
//	cout << "  ReadTriggerState(PinsTrigIn)..." << endl;
	for (int i = 0; i < 7; i++)
	{
		triggerState = SYS.ReadTriggerState(PinsTrigIn, BoolM1D(PinsTrigIn.GetNumPins(), false));
		if (triggerState == triggerExpected)
			break;
	}
//	triggerState.Print();
	CHECK_EQUAL(triggerExpected, triggerState);

	printf("<<< TriggerTest <<<\n");
}
