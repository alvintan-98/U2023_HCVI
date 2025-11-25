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
// Module: PRISM_EventBus.h
//
// Purpose: Check CPIQ FPGA and PRISM FPGA event bus communication.
//
// History:
//          09/10/2018 Sukhjot Bassi  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class utl_IPinML;
class DcvMeter;

// ---------------------------------------------------------------------------

// this class is for the Continuity DAC mesurement for cal
class PRISM_EventBus : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);
    bool init(const utl_IPinML& iPins) { return true; };
    PRISM_EventBus();
    virtual ~PRISM_EventBus() {};

private:
    bool runtest(const utl_IPinML& iPins);
};

// ---------------------------------------------------------------------------
