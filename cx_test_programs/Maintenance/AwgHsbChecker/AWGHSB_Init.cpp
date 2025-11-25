
// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date    Revision   Author      Description
// --------------------------------------------------------------------------------------------------------------------

#include "LbSupport.h"
#include "AwgHsbChecker.h"
#include "DcvPmu.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
// To store the status per slot. The initialize will happen once per slot at the begining of the tasks.
static std::map< UINT /*slot*/, bool > g_initializedBySlot;
static std::map< UINT /*slot*/, bool > g_testPassedBySlot;

extern "C" TESTAPP_API CCV_STATE AWGHSB_InitTask() 
{
  // Per task Initialize.
  // Anything to initialize before every task needs to go here.

  g_slot = GetSlotNumber();
  g_initialized     = g_initializedBySlot[g_slot];
  g_testPassed       = g_testPassedBySlot[g_slot] ;
  
  // get sba slot number for sba in same cage
  g_sbaSlot = SbaSlotForCageSlot(g_slot);
  setDcvDlogPntrs(localRegistry);
  if (g_pmu != NULL)
    if (g_pmu->init(g_slot) == false)
      return CCV_FAILED;

	g_board = awghsb->GetBoard(g_slot);
	g_calibrationState = g_board->GetCalibrated();
	g_board->SetCalibrated(CCV_NOT_RUN);

  return CCV_PASSED;
}

extern "C" TESTAPP_API CCV_STATE AWGHSB_Init() 
{
  // Initialize Board and Checker

  char outStr[128];
  StiFlashHeader hsbHeader;
  USHORT data;
  int test_result;
  bool testPassed = true;

  g_testChan1 = tester -> GetGParmBool("TestChannel1");
  g_testChan2 = tester -> GetGParmBool("TestChannel2");

  g_factoryTestMode = tester -> GetGParmBool("FactoryTestMode");
  g_verbosemode = tester -> GetGParmBool("VerboseMode");
  g_stopOnError	= tester -> GetModeVarBool(STOP_ON_ERROR);
  g_maxErrors = tester -> GetModeVarInt(MAX_ERRORS);
  

  DcvLoadboardInterface::Initialize();
  tester->DLogSetChansPerSlot(2+1);

  // Change DLOG Mode to Immediate for In-House Testing

  if (g_factoryTestMode)
    tester -> DLogMode(DLOG_MODE_IMMEDIATE);

  tester->DLogTestTitle("awghsb: Initialization.");

  g_initializedBySlot[g_slot] = false;
  g_testPassedBySlot[g_slot] = false;

  const DcvPmu::PmuInfo *pmu_info;
	
	if (g_pmu != NULL)
	{
		if (g_pmu->init(g_slot) == false)
		{	
			tester->DLogTestMessage(0,"AWGHSB Checker: Failure to Initalize PMU");
			return CCV_FAILED;
		}	
		pmu_info = g_pmu->get_pmu_info();
       	g_sysPhx = (pmu_info->pmu_type == DcvPmu::PHX_THCTL) ? true : false;
		g_pmuChan1 = VI_CHAN1;
		g_pmuChan2 = VI_CHAN2;
		if (g_sysPhx)
			g_pmuChan2 = VI_CHAN1; // for Phoenix system there is only one Channel.
	}
	else
	{	
		tester->DLogTestMessage(0,"AWGHSB Checker: PMU not Detected");
		return CCV_FAILED;
	}	

  
  if ((g_sbaSlot == 0)&&(!g_sysPhx))
  {
    tester->DLogFailMessage(g_slot,0,0, "Initialization failed", "SBA not found");
    return CCV_FAILED;
  }

  if (!g_sysPhx)
	  sba -> BoardInit(g_sbaSlot);



	if(!g_pmu ->is_pmu_calibrated(g_slot)&&(!tester->IsEmulating()))
	{
		sprintf(outStr, "PMU is not calibrated. Please run pmu calibrate before running this checker.");
		tester->DLogFailMessage(g_slot,0,0,"Initialization failed: ", outStr);
		return CCV_FAILED;
	}
	
  // Check AWGHSB EEPROM
  if (!tester->IsEmulating()){
  if (awghsb -> ReadEEPromHeader(g_slot, hsbHeader) == STISTATUS_OK)
  {
	LbLogHeader(g_slot, "AwgHsb", hsbHeader);

    const char *partNum = hsbHeader.GetPartNumber();

    if ((strcmp(partNum, "974-1005")) && (strcmp(partNum, "974-1157")))  // 2/25/08 Chuck Brooks SPR 118851 add support for SWG.
    {
      sprintf(outStr, "Bad part number %s read from EEPROM", partNum);
      tester->DLogFailMessage(g_slot,0,0, "Initialization failed", outStr);
      return CCV_FAILED;
    }
  }

  else
  {
    tester->DLogFailMessage(g_slot,0,0, "Initialization failed", "Board EEPROM header read failed");
    return CCV_FAILED;
  }
  
  // Check AWGHSB board ID register

  awghsb -> ReadRegister(g_slot, AWGHSB_BD_ID, &data);  
  }
  else  
	  data=1005;// is in simulation
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, "Board ID", data, 1005, 1005, U_INT, "", g_slot, 0);

  // Initialize AWG with driver
  // awghsb -> BoardInit does the following:
  //
  //		1. Sets 10MHz reference clock to internal
  //		2. Sets DDS clock to 75MHz
  //		3. Sets all filter relays to open
  //		4. Sets all attenuation relays to open
  //		5. Connects compensation DACs (ch1_comp_out+/- and ch2_comp_out+/-) to differential amplifier circuit
  //		6. Sets offset reference to none (no offset source connected)
  //		7. Sets offset DAC to 0V
  //		8. Sets gain on data DAC to 8.66mA
  //		9. Disconnects all DUT lines

  test_result = awghsb -> BoardInit(g_slot, FALSE, FALSE);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, "Initialization", test_result,
                                STISTATUS_OK, STISTATUS_OK, U_INT, "", g_slot, 0);

  g_testPassedBySlot[g_slot]  = testPassed;
  g_initializedBySlot[g_slot] = testPassed;

  if ( !g_initializedBySlot[g_slot]) {
    return CCV_FAILED;
  }

  return testPassed ? CCV_PASSED : CCV_FAILED;
}
