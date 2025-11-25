#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_ForceVoltageMeasureVoltage.h
//
// Purpose: Calibrates the force and measure voltages’s 7 ranges (100mV, 1V, 2.5V, 5V, 10V, 25V, 60V).
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class utl_IPinML;

// ---------------------------------------------------------------------------
class HCVI_ForceVoltageMeasureVoltage : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};
