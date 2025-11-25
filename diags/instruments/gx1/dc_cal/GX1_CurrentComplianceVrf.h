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
// Module: GX1_CurrentComplianceVrf.h
//
// Purpose: Header of Current Compliance Vrf
//
// History:
//          06/03/2013   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class GX1_CurrentComplianceVrf : public LTXC::DCVAPI::DcvTaskBase
{
  public:
  void InitParams(const utl_IPinML&) {};
  void GetParams(const utl_IPinML&) {};

  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML& Pins);
};
