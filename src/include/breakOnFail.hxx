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
// Module:  breakOnFail.hxx
//
// Purpose: Singleton which contains current value of BreakOnFail at beginning of Test
//
// History:
//          6/28/01  rrvt   Rev. 1.0  Created 
//          2/02/06  -mpb-  Rev. 1.1  Added new now function for new diag breakpoint.
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef breakOnFail_hxx
#define breakOnFail_hxx

#ifndef   ENABLE_DIAG_BREAKTOOL
#define   ENABLE_DIAG_BREAKTOOL 1
#endif /* ENABLE_DIAG_BREAKTOOL */

#if       ENABLE_DIAG_BREAKTOOL
#if !defined(RUNTIMEDATA_HXX)
#endif
#endif /* ENABLE_DIAG_BREAKTOOL */
#include <primitives.h>             // for evR_DiagLoopDef

class BreakOnFail {

static BreakOnFail* singleton;

bool    enabled;                                        // True when BreakOnFail is true

  BreakOnFail();

public:

  static BreakOnFail* create() 
                     {if (!singleton) singleton = new BreakOnFail;    return singleton;}

  static void kill() {if (singleton) {delete singleton; singleton = 0;}}

 ~BreakOnFail() {}

  // If either method for enabling this breakpoint are true, then break.
  // One method is to set the break on fail only in the button on the Flow Tool or Test 
  // Tool.  The second method is to set the Operator Variable BreakOnFail.
  // Returns true if a break occurred.

  bool    now(const char* description = 0, const char* testName = 0);

#if       ENABLE_DIAG_BREAKTOOL
  bool    now(const char *bpText, const evR_DiagLoopDef *loopDefs, const int32 loopSize, const char *testName = 0);
#else  /* ENABLE_DIAG_BREAKTOOL */
  // Temporarily discard the extra parameter */
  bool    now(const char *bpText, void *loopDefs, const int32 loopSize, const char *testName = 0) { return now(bpText, testName); };
#endif /* ENABLE_DIAG_BREAKTOOL */

  // isEnabled() returns the BreakOnFail enable state as describe in the Unison Diag Core Concept document.
  bool    isEnabled() {return enabled;}

}; // end class BreakOnFail


#endif


