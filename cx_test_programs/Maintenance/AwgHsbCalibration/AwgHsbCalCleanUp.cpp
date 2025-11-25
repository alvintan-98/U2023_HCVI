
// -----------------------------------------------------------------------------------------
//  Revision History
//    Date    Revision   Author      Description
// -----------------------------------------------------------------------------------------

#include "LbSupport.h"
#include "AwgHsbCalibration.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API CCV_STATE AWGHSB_CleanUp() 
{
  // Initialize Board and Checker

  // Had to do this so I don't create a dependencies on DCVAPI
  DiagRegistry localRegistryCleanUp[]
    = {
    //////////////////////////////////////////////////////////////////////////
    // Description                                     First    Last+1
    // ------------------------------------------    --------  --------
    { "AWGHSB Calibrate Clean Up Test",              12000000, 60000000 },
    
    //////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
  };
  
  DcvLoadboardInterface::Initialize();
  setDcvDlogPntrs(localRegistryCleanUp);
  tester->DLogSetChansPerSlot(2+1);

  tester->DLogTestTitle("AWGHSB Calibrate Clean Up Test");

  if( (g_sbaSlot != 0) && (!g_sysPhx) ) //SPR158965: g_sbaSlot==0 is not valid
	  sba -> BoardInit(g_sbaSlot);

  if(awghsb->BoardInit(g_slot, FALSE, FALSE) != STISTATUS_OK)
  {
    tester->DLogFailMessage(g_slot,0, 2, "AWGHSB could not be initialized","");
    return CCV_FAILED;
  }

  tester->DLog(0, "Clean up is done.", 1, 1, 1, U_NULL, NULL, g_slot, 0);

  return CCV_PASSED;
}
