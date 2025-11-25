//########################################################################################
//
//   Copyright (C) Trillium A Division of LTX 2004. All rights reserved.
//
//   Module :   vx6RegisterContext.hxx
//
//   Author :   Harrison T. Chu
//
//   Created:   Jan 7, 2004
//
//   Purpose:   Header file for diagRegister and DiagRegisterCrossTalk function call.
//
//   History:
//
//   01/07/04   -htc-  Created
//
//########################################################################################

#ifndef vx6RegisterContext_hxx
#define vx6RegisterContext_hxx


#include "VX6_RegisterDiagnostics.hxx"
#include "diagCriteria.hxx"
#include "diagPinInfo.hxx"

#include "registers_diagnostic.h"
#include "std_cal.h"
//#include "tr_sw_test.h"
#include <memory.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>


#define  VX6_MAX_BOARD_TYPE 7
#define  VX6_MAX_NUMBER_REGISTER 1000

struct vx6RegisterContext {
   
     // Here are the copied 'parameters' from the TestMethod. to pass down to function call
      tm_rslt* const                                  TestResult;
      boolean* const                                  TestEnabled;
      int* const                                      NumberOfTests;
      int* const                                      NumberOfFails;
      dcv_RegisterTest* const                         TestFunction;
      int                                             TestHead;                 // Must be before pinInfo
      DiagPinInfo                                     pinInfo;
      int* const                                      WriteData;
      VX6_RegisterDiagnostics::RegGenericEnum*  const genericEnum;              // Generic enum for SubTests
      int* const                                      genericInt;
      int32 &                                         BoardId;
      int* const                                      BoardRev;
      int32 &                                         CrossTalkBoardId;
      EV_String*                                      BoardName;
      EV_String*                                      CrossTalkBoardName;
      int &                                           TestRegister;
      boolean&                                        NotUseSkipList;
//      BaseSymbol* const *                             ExactInteger;
      boolean &                                       DebugMode;
      boolean &                                       Loop;
      boolean &                                       WriteOrRead;
      const char*                                     DebugRegister;
      int &                                           DebugData;
      int                                             number_of_columns;
      int                                             col;
      boolean                                         simulateMode;
      DCV::DiagCriteriaInt                                 MemLogger;
      char*                                           SubTestTitle;
	vx6RegisterContext(); //for HSIO regtest.
      vx6RegisterContext(VX6_RegisterDiagnostics& vx6reg);
     ~vx6RegisterContext();

      void SetupExecute();
      
      };


#endif // _VX6_REGISTERDIAGNOSTICS_HXX_
