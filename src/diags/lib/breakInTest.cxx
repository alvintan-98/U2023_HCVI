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
// Module:  breakInTest.cxx
//
// Purpose: Singleton which contains current value of BreakOnFail at beginning of Test
//
// History:
//          6/28/01  rrvt   Rev. 1.0  Created 
//          2/02/06  -mpb-  Rev. 1.1  Added new now function for new diag breakpoint.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(breakInTest_hxx)
#include "breakInTest.hxx"
#include "include/RunTimeData.hxx"
#endif

#if !defined(diagOpVar_hxx)
#include "diagOpVar.hxx"
#endif

#if !defined(TESTPROG_HXX)
#endif


BreakInTest* BreakInTest::singleton = 0;


BreakInTest::BreakInTest() {
DiagOpVar var("BreakInTest", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);       
  
  enabled = var.Boolean();
  }



// If either method for enabling this breakpoint are true, then break
// One method is to set the break on trigger in the button on the Flow Tool or Test Tool.  
// The second method is to set the Operator Variable BreakInTest. 
// Returns true if break occurred.

bool BreakInTest::now(const char* description, const char* testName) {
 
  if (enabled || EV_CURTP->GetBreakFilter() == EV_FILTER_AS_TRIG) {

    printf("BREAKPOINT --> %s\n", (!testName) ? "AT TEST" : testName);

    EV_BreakPoint((!description) ? "Halt On Test Before Testing" : description); return TRUE;
    }

  return FALSE;
  }

bool BreakInTest::now(const char *bpText, const evR_DiagLoopDef *loopDefs, const int32 loopSize, const char *testName)
{
   if (enabled || EV_CURTP->GetBreakFilter() == EV_FILTER_AS_TRIG)
   {

      printf("BREAKPOINT --> %s\n", (!testName) ? "AT TEST" : testName);

      ev_RunTime.DiagBreakpoint (bpText, loopDefs, loopSize);
      return TRUE;
   }
   
   return FALSE;
}
