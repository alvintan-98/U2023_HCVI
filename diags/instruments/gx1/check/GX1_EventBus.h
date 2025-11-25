#pragma once

/*************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_EventBus.h
//
// Purpose: 
//
// History:
//          02/07/2018 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"


class utl_IPinML;
class DcvMeter;

// this class is for the Continuity DAC mesurement for cal 
class GX1_EventBus : public LTXC::DCVAPI::DcvTaskBase
{
public:
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
  virtual void SaveCalDataToFile(int slot,int channel, double value) {};
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&);
  bool init(const utl_IPinML& iPins) { return true; };
  GX1_EventBus();
  virtual ~GX1_EventBus() {};

private:
  bool runtest(const utl_IPinML& iPins);
};

