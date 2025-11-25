// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "StdAfx.h"             // Ssba Checker includes
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry
#include "UilbDutSiteChecker.h"
#include "genericDlog.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/InstrumentTable.h"
#undef  AUTONUM
#define AUTONUM SSBA_AUTONUM

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

namespace
{
    //SPR 159612
    //When Testscape DCV programs were ported to Unison a change was made to the order of task
    //execution.  In enVision all tasks were executed in sequence on one board board at a time,
    //i.e. the board was the outer loop and the tasks were the inner loop.  In Unison this was
    //reversed, i.e. each task is executed on all boards before moving to the next task.  This
    //created an issue for the temperature swing test as it relied on a previous test to set
    //the initial temperature in the global static g_temperature.  The problem is that
    //g_temperature is reset to INVALID_FLOAT in the function InitializeChecker which is called
    //by the dispatcher before EVERY task.  Changed g_temperature to a std::map so it will
    //be saved on a per-slot basis and moved its init to InitializeSystem which is only called
    //once when the first task is executed.
    std::map <int, double> g_temperature;
};
static CCV_STATE g_ccvStatus = CCV_ABORTED;
static UINT     g_firstBoardSlot = 0;
static UINT     g_slot = 0;
       BOOL     g_passFlag;

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
    g_temperature.clear();
    g_temperature[1] = INVALID_FLOAT;
    g_temperature[33] = INVALID_FLOAT;
    g_temperature[65] = INVALID_FLOAT;
    g_temperature[97] = INVALID_FLOAT;
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
    // WatchDog Thread.

	setDcvDlogPntrs(localRegistry);
	DcvLoadboardInterface::Initialize();
	tester->DLogSetChansPerSlot(1+1);

    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! g_firstBoardSlot)
            if (sba->IsSsba(i))
                g_firstBoardSlot = i;
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Setup for when slot is specified, and mode variable can be ignored.
    // Ignor or delete if this is not a check / cal program.
    g_slot = slot;
}

extern "C" TESTAPP_API CCV_STATE CheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.
    // Ignor or delete if this is not a check / cal program.
    return g_ccvStatus;
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends
	StiIDriver::SetTIP(FALSE);
	return g_ccvStatus;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

UINT GetSlotNumber ()
{   // logic required to determine wheather slot number has been set by system or mode variable.
    if (g_slot)
        return g_slot;
    char message[128];
    UINT slot = 0;
    slot = tester->GetGParmInt("Slot");
    if (slot < 1)
    {
        slot = g_firstBoardSlot;
        sprintf (message, "Slot not specified, using first xxx board found in slot %d.", slot);
        tester->DLogTestMessage(0, message);
    }
    if (sba->IsSsba(slot))
        return slot;
    sprintf (message, "Slot %d is not an Ssba board.", slot);
    tester->DLogTestMessage(1,message);
    return 0;
}

static CCV_STATE InitializeChecker (UINT slot)
{
    const char * ConfigurationCheckName = "SSBA Configuration Check";
	BOOL testPassed = true;

    g_passFlag = TRUE;
    char msg[512];
    sprintf(msg, "Slot %d", slot);
    const char* bType = "SSBA Check Slot Number";
    tester->DLogTestMessage(1, "");
    tester->DLogTestTitle (ConfigurationCheckName);
    testPassed &= tester->DLog(SSBA_AUTONUM, bType, slot, 1, 97, U_INT, msg, slot, 0);

    SYS_TYPE sysType = GetSysType();
    const char* sysName = StiInstrumentConfig::GetSysLongName(sysType);
	if (sysType == SYS_UNKNOWN) {
		char typeMsg[128];
		sprintf(typeMsg, "Unknown system type (%d)", sysType);
		tester->DLogFailMessage(slot, 0, AUTONUM, typeMsg, sysName);
	    testPassed = false;
	}
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE Initialize() 
{
	UINT slot = GetSlotNumber();
	if (slot)
	{
		StiIDriver::SetTIP(TRUE);
		return InitializeChecker(slot);
	}
	return CCV_NOT_RUN;
}

static CCV_STATE EepromCheck(UINT sbaSlot)
{
  BOOL testPassed = TRUE;

  StiFlashHeader sba_eeprom;
  STISTATUS sba_status = sba->ReadEEPromHeader(sbaSlot,sba_eeprom);
  if (sba_status == STISTATUS_OK) {
    LbLogHeader(sbaSlot, "SBA EEProm", sba_eeprom);
  }
  else {
    testPassed &= tester->DLog(AUTONUM, "SBA EEprom", sba_status, STISTATUS_OK, STISTATUS_OK, U_NULL, "read status fail", sbaSlot, 0);
  }

  UINT sbbSlot = sbaSlot - 1;
  StiFlashHeader sbb_eeprom;
  STISTATUS sbb_status = ovi->ReadEEPromHeader(sbbSlot,sbb_eeprom);
  if (sbb_status == STISTATUS_OK) {
    LbLogHeader(sbbSlot, "SBB EEProm", sbb_eeprom);
  }
  else {
    testPassed &= tester->DLog(AUTONUM, "SBB EEprom", sbb_status, STISTATUS_OK, STISTATUS_OK, U_NULL, "read status fail", sbaSlot, 0);
  }

  if (testPassed) {
	// Datalog something to avoid "untested" in the summary.
    testPassed &= tester->DLog(AUTONUM, "EEprom Test", testPassed, TRUE, TRUE, U_BOOL, "Passed", sbaSlot, 0);
  }

  g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE EEProm()
{
	UINT slot = GetSlotNumber();
	if (slot)
	{
		tester->DLogTestTitle("SSBA EEPROM Test");
		return EepromCheck(slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE SSBA_DutPowerTest()
{
	UINT slot = GetSlotNumber();
	if (!slot)
		return CCV_NOT_RUN;
	
	trumped_result rslt = UilbDutPowerTest(slot);
	BOOL testPassed = (rslt != Fail_result);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

static CCV_STATE ThermometerTest (UINT slot)
{
    const char *thisTest = "SSBA Thermometer Test";
    tester->DLogTestTitle(thisTest);

    g_temperature[slot] = sba->ReadTemperature(slot);
	BOOL testPassed = tester->DLog(SSBA_AUTONUM, "SBA Thermometer", g_temperature[slot], 10.0, 70.0, U_INT, "", slot, 0);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE Thermometer()
{
	UINT slot = GetSlotNumber();
	if (slot)
        return ThermometerTest(slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE DutIOCheck()
{
	UINT slot = GetSlotNumber();
	if (slot) {
		trumped_result rslt = UilbSbaSsbaTest(slot);
		BOOL testPassed = (rslt != Fail_result);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

static char MakeNibbleAscii (ULONG hex, int nibble)
{
    int nibbleBit = nibble * 4;
    return (char) (0x0030 + ((hex >> nibbleBit) & 0x000F));
}


static CCV_STATE FPGACheck (UINT slot)
{
    char comment [128];
    STEPREG fpgaRev;
    ULONG timeStamp(0);
    const char *thisTest = "SSBA FPGA Test";
    tester->DLogTestTitle(thisTest);
    LTXC::Core::Instrument *ssba(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(1));
    if (ssba != 0)
    {
        LTXC::Core::RegisterBus *edt32(ssba->getBus().findRegisterBus("Edt32"));
	if (edt32 != 0)
        {
            LTXC::Core::HwAccess reg;
            reg.setRegisterBus(*edt32);
            timeStamp = reg.read(0xf50028);
	}
    } 
    comment[0] = MakeNibbleAscii (timeStamp, 7);
    comment[1] = MakeNibbleAscii (timeStamp, 6);
    comment[2] = MakeNibbleAscii (timeStamp, 5);
    comment[3] = MakeNibbleAscii (timeStamp, 4);
    comment[4] = '-';
    comment[5] = MakeNibbleAscii (timeStamp, 3);
    comment[6] = MakeNibbleAscii (timeStamp, 2);
    comment[7] = '-';
    comment[8] = MakeNibbleAscii (timeStamp, 1);
    comment[9] = MakeNibbleAscii (timeStamp, 0);
    comment[10] = '\0';

    /* Hex to decimal date format */
    int pn1,pn2,pn3, timeStamp_int;
    sscanf(comment,"%d %d %d",&pn1,&pn2,&pn3);
    pn1 = abs(pn1);
    pn2 = abs(pn2)*1000000;
    pn3 = abs(pn3)*10000;
    timeStamp_int =pn1+pn2+pn3;

    /* Set minimum so no failure will show, until it is decided what if any min is needed */
	BOOL testPassed = TRUE;
    testPassed &= tester->DLog (SSBA_AUTONUM, "Hss TimeStamp", timeStamp_int, 0, TR_NO_INT, U_HEX16, comment, slot, 0);

//    fpgaRev = sba->ReadSsbiFpgaRev();
    ReadSsbiRegister (0x0002, &fpgaRev);
    fpgaRev >>= 8;
    sprintf (comment, "%d decimal", fpgaRev);
    testPassed &= tester->DLog(SSBA_AUTONUM, "SSBI FPGA Rev", fpgaRev, 21, TR_NO_INT, U_HEX16, comment, slot, 0);
    fpgaRev = sba->ReadInterfaceFpgaRev(slot);
    sprintf (comment, "%d decimal", fpgaRev);
    testPassed &= tester->DLog(SSBA_AUTONUM, "SSBA FPGA Rev", fpgaRev, 20, TR_NO_INT, U_HEX16, comment, slot, 0);

	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE FPGA()
{
	UINT slot = GetSlotNumber();
	if (slot)
        return FPGACheck(slot);
	return CCV_NOT_RUN;
}

static CCV_STATE TemperatureSwing (UINT slot)
{
    const char *thisTest = "SSBA Temperature Swing";
    tester->DLogTestTitle(thisTest);

	BOOL testPassed = true;
    if (g_temperature[slot] != INVALID_FLOAT)
    {
        double tempEnd = sba->ReadTemperature(slot);
//      Temperature change should not change from start to end of test
//      Limits are +- 5% delta from temperature reading at start of program
		char buf[100];
		snprintf(buf, sizeof(buf), "Start=%gC, End=%gC",
			g_temperature[slot], tempEnd);
		testPassed &= tester->DLog(SSBA_AUTONUM, "SBA Temperature rise", tempEnd-g_temperature[slot], -5.0, 5.0, U_deg_C, buf, slot, 0);
	}
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE TemperatureSwing()
{
	UINT slot = GetSlotNumber();
	if (slot)
		return TemperatureSwing(slot);
	return CCV_NOT_RUN;
}

static void CleanupChecker (UINT slot)
{
    sba->BoardInit(slot);
}

extern "C" TESTAPP_API CCV_STATE CleanUp()
{
	UINT slot = GetSlotNumber();
	if (slot)
		CleanupChecker(slot);

	g_ccvStatus = g_passFlag ? CCV_PASSED : CCV_FAILED;
	return g_ccvStatus;
}

// Log a pass, so the timestamp and cal interval get logged to PDB for the cal
// expiration checker.
extern "C" TESTAPP_API CCV_STATE CleanupPdb()
{
	int slot = GetSlotNumber();
	int channel = 0;
	int testId = 0;
	DCV::GenericDlog::DLogPassMessage(slot, channel, testId, "Cleanup", "");
	return CCV_PASSED;
}

