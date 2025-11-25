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
// Module: PD1_DutIoTest.h
//
// Purpose: Contains PD DUT IO Test definition.
//
// History:
//          10/13/2014 Anthony T.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class PD_DutIoTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
  int verbose;

  PD_DutIoTest() {};
  ~PD_DutIoTest() {};

  void InitParams(const utl_IPinML&);
  void GetParams();
  void TaskSetup(const utl_IPinML&);
  LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  void TaskCleanup(const utl_IPinML&);
  void UpdateCharParams(const utl_IPinML&);
};
