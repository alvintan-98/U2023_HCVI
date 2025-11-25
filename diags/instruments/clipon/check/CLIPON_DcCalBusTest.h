#pragma once
/*************************************************************************\
* (c) Copyright 2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Anthony Thongkham
// Module: CLIPON_DcCalBusTest.h
// Created: April 27, 2015
// Description:
//             Definition of class related to CLIPON DC_Bus
//
// History:
//            2015/04/27  -Anthony T. - Created.
//
//////////////////////////////////////////////////////////////////////////////////////

//#include "DCVBase.h"
#include "DcvPmu.h"
#include "dev/DcvTaskBase.h"

struct CLIPON_Relay_Info
{
  const char *rlyName;    // Name of relay - matches bit chart name
  bool testRly;           // Test this relay?  Used to screen out THCTL relays
  bool abusRly;           // Is this an legacy X-Series analog bus relay?
  const char *testDescr;  // Test description
};

class CLIPON_DcCalBusTest : public LTXC::DCVAPI::DcvTaskBase
{
private:

public:

  void SetupTestCurrent(
    DcvPmu *g_pmu,
    int testSlot,
    float current,
    float range);

  virtual void InitParams(const utl_IPinML& pins) {}; // Used to initialize Task data
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
};

