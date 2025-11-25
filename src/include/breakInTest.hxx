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
// Module:  breakInTest.hxx
//
// Purpose: Singleton which contains current value of BreakInTest at beginning of Test
//
// History:
//          6/28/01  rrvt   Rev. 1.0  Created 
//          2/02/06  -mpb-  Rev. 1.1  Added new now function for new diag breakpoint.
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef breakInTest_hxx
#define breakInTest_hxx

#include "primitives.h"

#if !defined(RUNTIMEDATA_HXX)
#endif


class BreakInTest {

static BreakInTest* singleton;

bool enabled;                              // True when BreakInTest is true

  BreakInTest();

public:

  static BreakInTest* create() 
                     {if (!singleton) singleton = new BreakInTest;    return singleton;}

  static void kill() {if (singleton) {delete singleton; singleton = 0;}}

 ~BreakInTest() {}

  // If either method for enabling this breakpoint are true, then break.
  // One method is to set the break on trigger in the button on the Flow Tool or Test Tool.  
  // The second method is to set the Operator Variable BreakInTest.
  // Returns true if break occurred.

  bool now(const char* description = 0, const char* testName = 0);

  bool now(const char *bpText, const evR_DiagLoopDef *loopDefs, const int32 loopSize, const char* testName = 0);

  // isEnabled returns the state of the Operator Variable BreakInTest.  Note, it does not
  // test the state of the button on the Flow Tool or Test Tool.

  bool isEnabled() {return enabled;}
  };


#endif



