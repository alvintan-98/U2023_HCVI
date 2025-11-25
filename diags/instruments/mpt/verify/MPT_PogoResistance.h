#pragma once

/*************************************************************************\
* (c) Copyright 2016, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_PogoResistance.h
//
// Purpose: Contains MPT Resistance test IO Test definition. Code based on DutIOTest
//
// History:
//          06/16/2016 Adel Sawaya.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class MPT_PogoResistance : public LTXC::DCVAPI::DcvTaskBase
{
public:
  int verbose;

  MPT_PogoResistance() {};
  ~MPT_PogoResistance() {};

  void InitParams(const utl_IPinML&);
  void GetParams();
  void TaskSetup(const utl_IPinML&);
  LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  void TaskCleanup(const utl_IPinML&);
  void UpdateCharParams(const utl_IPinML&);
};
