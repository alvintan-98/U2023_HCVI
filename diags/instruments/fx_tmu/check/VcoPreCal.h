#pragma once
/*************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VcoPreCal.h
//
// Purpose: Calibrate the FX digital patgen VCO, but do not save
// the cal values in the cal file.
//
//////////////////////////////////////////////////////////////////////////

#include "vx6DiagTestObjectBase.hxx"
#include "dev/DcvTaskBase.h"

class VcoPreCal : public LTXC::DCVAPI::DcvTaskBase
{
public:
  VcoPreCal(/*Vx6DiagContext& pwtctx*/);
 ~VcoPreCal() {}

  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
};

