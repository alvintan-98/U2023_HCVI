#pragma once

/*************************************************************************\
* (c) Copyright 2021-, LTX-Credence Corporation                           *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_EventBus.h
//
// Purpose: Check CPIQ FPGA and VI100 FPGA event bus communication.
//
// History:
//          05/20/2021  -Wayne Wang  -Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class utl_IPinML;
class DcvMeter;

// ---------------------------------------------------------------------------

// this class is for the Continuity DAC mesurement for cal
class VI100_EventBus : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&){};

private:
    bool runtest(const utl_IPinML& iPins);
};

// ---------------------------------------------------------------------------
