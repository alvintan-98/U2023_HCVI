#pragma once

/*************************************************************************\
* (c) Copyright 2018, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: SD_PpmuBasicTests.h
//
// Purpose: Contains HSI2x PPmu Basic Test definition.
//
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class utl_IPinML;

// Temperature Test
class SD_PmuTemperatureTest : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&);
    virtual void TaskCleanup(const utl_IPinML&);
};

//===========================================================================
// PE Internal Voltages Test
//===========================================================================
class SD_PeIntVoltagesTest : public LTXC::DCVAPI::DcvTaskBase
{
public:
  bool testAllVolts;
  int  verbose;

  SD_PeIntVoltagesTest() {};
  ~SD_PeIntVoltagesTest() {};

  void InitParams(const utl_IPinML&);
  void GetParams();
  void TaskSetup(const utl_IPinML&);
  LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  void TaskCleanup(const utl_IPinML&);
  void UpdateCharParams(const utl_IPinML&);
};



