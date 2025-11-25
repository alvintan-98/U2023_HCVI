#pragma once

/*************************************************************************\
* (c) Copyright 2014, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "dev/DcvTaskBase.h"
namespace UTL {
  class FloatM1D;
};

class GX1_FixtureCal : public LTXC::DCVAPI::DcvTaskBase
{
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&);
  virtual bool getCompareLevelAt75pct(const utl_IPinML&, UTL::FloatM1D& cmpLvl, double dVih, double dVil) ;
 
};
