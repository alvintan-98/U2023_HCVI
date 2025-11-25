//
//  DIGHSB_CleanUp Revision History
//    Date     Author      Description
// --------------------------------------------------------------------------------------------------------------------
// This code segment sets the checker software and the HSB hardware to a consistent state suitable for running any 
// of the following tests.  Included in this function is a board ID test.
// --------------------------------------------------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "LbSupport.h"
#include "DigHsbCalibration.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// To store the status per slot. The initialize will happen once per slot at the begining of the tasks.
static std::map< UINT /*slot*/, bool > g_initializedBySlot;
static std::map< UINT /*slot*/, bool > g_testPassedBySlot;

extern "C" TESTAPP_API CCV_STATE DIGHSB_CleanUp()
{
  // Start writing your test function here.
  int  slot = GetSlotNumber();
  // Had to do this so I don't create a dependencies on DCVAPI
  DiagRegistry localRegistryCleanUp[]
    = {
    //////////////////////////////////////////////////////////////////////////
    // Description                                     First    Last+1
    // ------------------------------------------    --------  --------
    {	"DIGHSB Calibrate Clean Up Test",				30000000, 30010000 },
    //////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
  };
  
  //-----------------------------------------------------------------------------------------
  UINT     sbaSlot;

  setDcvDlogPntrs(localRegistryCleanUp);
  tester->DLogTestMessage(1, "");
  tester->DLogTestTitle("DIGHSB Calibrate Clean Up Test");

  DcvLoadboardInterface::Initialize();

  sbaSlot = SbaSlotForCageSlot(slot);
  if (!g_sysPhx)
	  sba->BoardInit (sbaSlot);

  // Check the return status of the dighsb->boardInit
  if(dighsb->BoardInit(slot, FALSE) == STISTATUS_ERROR)
  {
    tester->DLogFailMessage(slot,0,2, "DIGHSB could not be initialized","");
    return CCV_FAILED;
  }
  tester->DLog(0, "Clean up is done.", 1, 1, 1, U_NULL, NULL, slot, 0);

  return CCV_PASSED;

  //-----------------------------------------------------------------------------------------
}

