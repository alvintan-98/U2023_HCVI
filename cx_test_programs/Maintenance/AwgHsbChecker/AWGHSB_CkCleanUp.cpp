
// ---------------------------------------------------------------------------------------
//  Revision History
//    Date    Revision   Author      Description
// ---------------------------------------------------------------------------------------

#include "LbSupport.h"
#include "AwgHsbChecker.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API CCV_STATE AWGHSB_CleanUp() 
{
  // Initialize Board and Checker

  DcvLoadboardInterface::Initialize();
  tester->DLogSetChansPerSlot(2+1);

  tester->DLogTestTitle("awghsb: Checker Clean Up Test");

  if (!g_sysPhx)
	  sba -> BoardInit(g_sbaSlot);

  if(awghsb->BoardInit(g_slot, FALSE, FALSE) != STISTATUS_OK)
  {
    tester->DLogFailMessage(g_slot,0, 2, "AWGHSB could not be initialized","");
    return CCV_FAILED;
  }

  tester->DLog(0, "Clean up is done.", 1, 1, 1, U_NULL, NULL, g_slot, 0);

  return CCV_PASSED;
}
