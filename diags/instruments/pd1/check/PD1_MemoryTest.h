#pragma once

/*************************************************************************\
* (c) Copyright 2014-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PD1_MemoryTest.h
//
// Purpose: Contains PD Memory Test definition.
//
// History:
//          10/13/2014 Anthony T.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

// XPAT sodimm memory test
class PD_CaptureMemoryTest : public LTXC::DCVAPI::DcvTaskBase
{
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
};

