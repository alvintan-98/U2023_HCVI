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
// Module: PD1_VClamp.h
//
// Purpose: Contains PD VClamp Test definition.
//
// History:
//          10/31/2014   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class PD_VClampDiodesTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
  int verbose;

  PD_VClampDiodesTest() {};
  ~PD_VClampDiodesTest() {};

  void InitParams(const utl_IPinML&);
  void GetParams();
  void TaskSetup(const utl_IPinML&) {};
  LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  void TaskCleanup(const utl_IPinML&) {};
  void UpdateCharParams(const utl_IPinML&) {};
};
