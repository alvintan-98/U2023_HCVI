/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//******************************************************************************
//
//  Module : CheckerCleanUp.cxx
//  Purpose: Source file for CheckerCleanUp
//
// Revision History:
//   20110622 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110621 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "StdAfx.h"
#include "TestExecApi.h"
#include "InitTester.h"

extern bool g_sysPhx;
//------------------------------------------------------------------------------
CCV_STATE CheckerCleanUp( UINT Slot)
{
  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);
  UINT sbaSlot = SbaSlotForCageSlot(Slot);

  // Initialize the board
  qfvi->BoardInit(Slot);
  if (!g_sysPhx)
	  sba-> BoardInit(sbaSlot);

  return CCV_PASSED;

} // CheckerCleanUp(Slot)*/
