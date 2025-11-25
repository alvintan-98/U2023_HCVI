////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2001 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  breakOnFail.cxx
//
// Purpose: Singleton which contains current value of BreakOnFail at beginning of Test
//
// History:
//          6/28/01  rrvt   Rev. 1.0  Created 
//          2/02/06  -mpb-  Rev. 1.1  Added new now function for new diag breakpoint.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(breakOnFail_hxx)
#include "breakOnFail.hxx"
#include "include/RunTimeData.hxx"
#endif

#if !defined(diagOpVar_hxx)
#include "diagOpVar.hxx"
#endif

#if !defined(TESTPROG_HXX)
#endif

BreakOnFail* BreakOnFail::singleton = 0;

BreakOnFail::BreakOnFail() {
DiagOpVar var("BreakOnFail", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);  
  
  enabled = var.Boolean();
  }



// If either method for enabling this breakpoint are true, then break
// One method is to set the break on fail only in the button on the Flow Tool or Test Tool.  
// The second method is to set the Operator Variable BreakOnFail.
// Returns true if a break occurred.

bool BreakOnFail::now(const char* description, const char* testName) {
 
  if (enabled || EV_CURTP->GetBreakFilter() == EV_FILTER_FAIL_ONLY) {
    
    printf("BREAKPOINT --> %s\n", testName ? testName : "AT ERROR");

    EV_BreakPoint(description ? description : "Halt On Error After Testing"); return TRUE;
    }

  return FALSE;
  }

bool BreakOnFail::now(const char *bpText, const evR_DiagLoopDef *loopDefs, const int32 loopSize, const char *testName)
{
   if (enabled || EV_CURTP->GetBreakFilter() == EV_FILTER_FAIL_ONLY)
   {

      printf("BREAKPOINT --> %s\n", testName ? testName : "AT ERROR");

      ev_RunTime.DiagBreakpoint (bpText, loopDefs, loopSize);
      return TRUE;
   }
   
   return FALSE;
}
