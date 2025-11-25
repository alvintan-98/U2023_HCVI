// --------------------------------------------------------------------------------------------------------------------
//  DIGHSB Checker Revision History
//    Date    Revision   Author      Description
//   031706      1H     McFarland   Added some fault status info to the ADC test.
//   031606      1G     McFarland   Added Overrange check to the Relay test.
//   030706      1F     McFarland   Added error handling in ADCBitsTest.
//                                  Added board serial number printing in Init.  
//   030606      1E     McFarland   Fixed bug where the checker always exits with Aborted status with Envision.
//                                  Set verbose mode to default to off in maintenance\cd_data\DigHsbChecker.var.
//                                  Added board serial number printing in Init. 
//   022406      1D     McFarland   Fixed a bug with Abus SE Pos relay test.  An SBA relay was left closed after the CBus test.
//                                  Fixed a problem with CbusDiff relay test where the driver was closing cal force low to 
//                                  ground when selecting calbusdiff, so adding dighsb->CalForceLowToGnd(slot, false) took care 
//                                  of that. 
//                                  Updated ClkGen test to move Dig Start out of the sequencer loop.  Start reads a register, and
//                                  that's an illegal thing to do inside of a sequence.
//                                  Added verbosemode to keep Envision columns clean.
//                                  This version requires rev 1018 firmware or later.
//   022006      1C     McFarland   Added SetCalType.
//   021606      1B     McFarland   Added gain measurement to the Offset test.  
// --------------------------------------------------------------------------------------------------------------------
//
//  DIGHSB_Init Revision History
//    Date     Author      Description
//   031004   McFarland   New file, adapted from DigHsChecker.
// --------------------------------------------------------------------------------------------------------------------
// This code segment sets the checker software and the HSB hardware to a consistent state suitable for running any 
// of the following tests.  Included in this function is a board ID test.
// --------------------------------------------------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "LbSupport.h"
#include "DigHsbChecker.h"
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

extern "C" TESTAPP_API CCV_STATE DIGHSB_InitTask()
{
  // Per task Initialize.
  // Anything to initialize before every task needs to go here. 
  int  slot = GetSlotNumber();   
  g_initialized     = g_initializedBySlot[slot];
  g_ccvStatus       = CCV_ABORTED;

  g_testPassed      = g_testPassedBySlot[slot];
  
  return CCV_PASSED;
}
extern "C" TESTAPP_API CCV_STATE DIGHSB_Init()
{
  // Start writing your test function here.
  int  slot = GetSlotNumber();
  StiFlashHeader hsbHeader;

  setDcvDlogPntrs(localRegistry);

  //-----------------------------------------------------------------------------------------
  UINT     sbaSlot;
  USHORT   data;
  UINT     channel;
  char     buff[128];

  char     revision[10]="1H";

  tester->DLogTestMessage(1, "");
  tester->DLogTestTitle("DIGHSB Initialization");
  tester->DLogTestMessage(0, "  DIGHSB Checker Rev: %s", revision );

  DcvLoadboardInterface::Initialize();
  tester->DLogSetChansPerSlot(2+1);

  g_initializedBySlot[slot]     = false;
  g_testPassedBySlot[slot]      = false;
  
  if (g_pmu != NULL)
  {
	  if (g_pmu->init(slot) == true)
  	{
      g_pmuChan1 = VI_CHAN1;
      g_pmuChan2 = VI_CHAN2;
      if (g_sysPhx)
        g_pmuChan2 = VI_CHAN1; // for Phoenix system there is only one Channel.
  	}
  	else
  	{
  		tester->DLogTestMessage(0, "DIG-HSB Checker: Failure to Initialize PMU");
  		g_testPassedBySlot[slot] = false;
  	}
  }
  else
  {
  	tester->DLogTestMessage(0, "DIG-HSB Checker: PMU not Detected");
  	g_testPassedBySlot[slot] = false;
      return CCV_FAILED;
  }

  sbaSlot = SbaSlotForCageSlot(slot);
  if (!g_sysPhx)
	  sba->BoardInit (sbaSlot);

  // Check the return status of the dighsb->boardInit
  if(dighsb->BoardInit(slot, FALSE) == STISTATUS_ERROR)
  {
    tester->DLogFailMessage(slot,0,DIGHSBCK_AUTONUM,
      "DIGHSB could not be initialized","");
    return CCV_FAILED;
  }

  WaitWithSlotWrite(20000, slot);

  if (dighsb->ReadEEPromHeader(slot, hsbHeader) != STISTATUS_ERROR)
  {
	LbLogHeader(slot, "DIGHSB", hsbHeader);
        const char* partNum = hsbHeader.GetPartNumber();
        if(strcmp(partNum,"974-1004"))
        {
          tester->DLogFailMessage(slot,0,DIGHSBCK_AUTONUM,
            "Bad part number read from EEPROM", partNum);
          return CCV_FAILED;
        }
  }

  dighsb->ReadRegister  (slot, DIGHSB_BD_ID, &data);   
  if (tester->IsEmulating()) {
    data = 1004;
  }
  g_testPassedBySlot[slot] = tester->DLog(DIGHSBCK_AUTONUM, "Board ID", data, 1004, 1004, U_INT, "", slot,0);

  for (channel = 1; channel<=2; channel++)
  {
    dighsb->ReadRegister  (slot, DIGHSB_MEM_DELAY, &data);   // Low order transfers from the RAM, so we do this one first.
    sprintf (buff,"    CH %d QKCal Status: %d", channel, data );
    tester->DLogTestMessage(0,buff);
  }

  // Change DLOG Mode to Immediate for In-House Testing
  if (tester->GetModeVarBool (FACTORY_TEST_MODE))
    tester->DLogMode(DLOG_MODE_IMMEDIATE);

  g_initializedBySlot[slot] = g_testPassedBySlot[slot];
  return g_initializedBySlot[slot] ? CCV_PASSED : CCV_FAILED;

  //-----------------------------------------------------------------------------------------
}

