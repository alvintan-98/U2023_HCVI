#pragma once

/*************************************************************************\
* (c) Copyright 2022, LTX-Credence Corporation                            *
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

class SwitchDelayTest : public LTXC::DCVAPI::DcvTaskBase
{
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&);
  static void useCalMode(const utl_IPinML &ipins, int mode);
 
};

